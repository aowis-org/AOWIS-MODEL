# Canonical model serialization (current pre-release format)

AOWIS-MODEL **owns** the one typed `aowis::model::ModelCodec<T>` and
hydraulic model validation. Both GUI and DVMDB link `AOWIS::Model`; neither
owns a competing implementation. Model schema manifest, enum generation,
field-aware comparisons and numeric value rules live here. DVMDB only supplies
storage-specific record envelopes, revisions, working-copy state and HTTP.

The typed canonical codec envelope is **format 2** since A3: format 1
(pre-release, with `HydraulicMapLabel` in the hydraulic network) is rejected
without migration. Old development repositories must be recreated; all MODEL
consumers must use matching codecs before exchanging payloads.

Entity-attached annotation extensions use **format 3 only for** `MapAnnotation`,
`MapAnnotationAnchor` and `MapAnnotationStyle` values that actually use a link
fraction or disable `show_on_map`. All other typed payloads, including existing
free and point-attached annotations, continue using the exact format 2 layout.
Format 2 decodes the new fields as absent fraction and `show_on_map = true`.
Encoding a value with those defaults uses format 2; redundant format 3 images
are rejected. This preserves existing revision payload hashes and journal
before-images. Older consumers cannot decode format 3; rebuild all consumers
with matching MODEL before using these features.

Positive annotation flag heights use **format 4 only for** `MapAnnotation`
and `MapAnnotationStyle`. The v4 payload appends the height (double, metres)
to the v3 style layout. The v2 and v3 readers default height to zero, and
zero-height records retain their exact prior canonical format and hashes.
All consumers must be rebuilt with the same MODEL sources.

Timestamps (`QDateTime`) are stored as milliseconds since 1970 in UTC. A local time is
rejected, not converted; see rule B2 in [boundaries.md](../standard/boundaries.md).
Pre-release change of 2026-12-29: `HydrologyRainSeries` has `value_kind`, `source_uuid`,
`start_utc` and `time_zone_iana` instead of a date and time of day. Older payloads of a
rain series or a catchment with rain series can't be read.

The canonical entity payload uses deterministic binary `QDataStream` fields,
not ZIP-compressed JSON. Small logical editing transactions are kept as
uncompressed, bounded binary frames with integrity checks. Use compression on
larger transport batches only when benchmarks justify it. JSON is for human
inspection and API envelopes, not persisted model semantics.

AOWIS has **no production-format compatibility obligation before v1**. During
pre-release development we may change the magic, layout or version and reject
obsolete data rather than maintain old readers. Current tests validate current
schema, corruption checks, round-tripping and rejects for invalid values, not
historical fixtures. This migration deliberately does not alter current bytes;
that is a refactor risk-management choice, not a guarantee about future formats.

Configure-time `tools/check_model_codec.py` verifies fields and numeric rules.
`docs/model_codec_fields.json` is the authoritative field manifest; the
`model_enum_values.inc` table is generated for the current Model definitions.

## Entity collections are sets

The 17 entity collections of `NetworkHydraulicDistribution` (`pipe_materials`
… `controls_rules`) are **sets keyed by UUID**. The position of an entity in
its collection carries no model meaning; everything order-dependent lives
inside an entity (pattern multipliers, curve points, rule premises and
actions, demand lists). An editor may keep any in-memory order.

The canonical encoding writes each collection in ascending UUID order:
`canonicalUuidLess()` compares the 16 RFC 4122 bytes as unsigned bytes, most
significant first (creation-time order for UUIDv7). Encoding sorts an
unsorted collection itself; decoding rejects a collection in any other
order. Two networks holding the same entities therefore have identical
canonical bytes and digests, and a merge never has to reconcile an order.
`sortHydraulicDistributionCollections()` puts an in-memory network into the
canonical order. Lists *inside* an entity keep their order.

The collections of `NetworkHydraulicDrainage` and `HydrologyCatchment` follow the
same rules.

Where a simulator needs an order (for example EPANET resolves simple
controls acting on the same link at the same time by input order), an
exporter should write the canonical order so that the result is reproducible.

`DrainageSimulationSetup` is a single entity in no collection. Its merge kind is
`simulation.drainage_setup`. Simulation results have no canonical encoding.

## Project units

`NetworkHydraulicDistribution::presentation_units` (`NetworkPresentationUnits`, empty by
default) stores the network's presentation units: a name, the informational
id of the profile it was copied from, and a sorted list of
`{quantity, unit}` choices. It is root metadata, so it is versioned, committed and
transferred with the network root, and merged **per quantity** (see below). It is a self-contained copy, never a profile reference,
and it never alters a stored value: every measurement stays canonical.

## Network-root field merge

`mergeModelFields(uuid, "hydraulic.network_root", base, left, right, choices)`
merges three network-root metadata images (collections are never part of a
root image; their membership merges separately in DVMDB). Independent changes
combine; only a field changed differently on both branches conflicts, and an
explicit choice for exactly that field name resolves it.

| Part | Conflict granularity (field name) |
|---|---|
| Scalar root fields | each field (`title_line_1`, `duration_s`, `report_statistic`, …) |
| `options_hydraulic`, `options_reaction`, `options_energy`, `options_report`, `map_backdrop` | each field of the group (`options_hydraulic.accuracy`, `map_backdrop.file`, …) |
| `multi_species` | the whole group (its lists have no stable per-field identity) |
| Project units | `presentation_units.name`, `presentation_units.derived_from_profile`, each quantity `presentation_units.units.<quantity>`; adding/removing the whole set while the other branch changed it: `presentation_units` |

A quantity removed on one branch and unchanged on the other is removed;
quantities added on both branches combine. `tools/check_model_codec.py` fails
the build if a root field, or a field of a decomposed group, is missing from
`mergeNetworkRootFields()`, or an entity field from the merge of its entity. A merged root is still revalidated as a whole
network before DVMDB publishes it.
