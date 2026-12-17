# Map annotations — canonical MODEL contract (A1)

**Status:** A1–A3 MODEL architecture complete; native Qt/C++ regression
verification is required for A3. Independent annotation types, canonical
codecs, strict validation, schema manifest and field-aware merges are
implemented. A3 removed the legacy hydraulic label model and collection.
Geodesic calculations and annotation placement actions remain **outside MODEL**.
DVMDB persistence integration remains phase B; geographic calculations are
only necessary for attachment resolution, not for storing free-standing notes.
The corresponding native-storage design is in DVMDB's
`docs/map-annotation-persistence-design.md`.

## Purpose and boundaries

A **map annotation** is user-created, revisioned **project presentation data**,
not a hydraulic or drainage solver entity. A deliberately placed annotation is
not an automatically generated node ID, pipe ID, value label or map backdrop.
Annotations are editable in the relevant domain's Map Editor, rendered
read-only in its Map Monitor and selected through the existing Inspector.

MODEL owns the typed, domain-neutral annotation values, canonical encoding,
validation, field-aware merge and logical edit images. It does not implement
WGS84 geodesics, coordinate transformations, or annotation placement commands. DVMDB owns which project
and revision contains the layer, the record graph, working-copy journal,
revision history, authoritative membership and durability. GUI/Render own map
placement, screen rendering, hit testing, selection and transient previews.
No renderer-only state is authoritative. Do not add a second annotation database
or a separate annotation Commit.

## Proposed types and fields

The A2 implementation adds types under `include/aowis/model/map/`, not under
`hydraulic/`. The following types are implemented in MODEL; names here are canonical.

| Type | Canonical field | Meaning / constraints |
|---|---|---|
| `MapAnnotation` | `uuid: QUuid` | Non-null, immutable object identity; UUIDv7 on new creation |
| | `text: QString` | Plain Unicode text; not HTML/Markdown; well-formed UTF-16 (no unpaired surrogates); no control characters except line feed and tab (clients normalize CR/CRLF to LF); no bidirectional embedding/override/isolate controls (U+202A–U+202E, U+2066–U+2069); at least one visible character (whitespace and format characters such as U+200B do not count); at most 4096 UTF-16 code units |
| | `position_wgs84: CoordinateWGS84` | Geographic world position when free-standing; last explicit position while anchored; valid finite longitude/latitude, optional finite GPS altitude |
| | `anchor: optional<MapAnnotationAnchor>` | Absent = free-standing; present = follow an in-scope spatial entity |
| | `style: MapAnnotationStyle` | Small, versioned, portable presentation settings (see below) |
| `MapAnnotationAnchor` | `entity_uuid: QUuid` | Non-null UUID of the attached entity |
| | `entity_type: QString` | Stable canonical MODEL entity type key; never inferred from UUID or UI text |
| | `offset_east_m: double` | Finite signed horizontal offset from the anchor point, in metres |
| | `offset_north_m: double` | Finite signed vertical-on-map (northing) offset from the anchor point, in metres |
| | `link_fraction: optional<double>` | Required for links, forbidden for point entities; finite fraction of the from-to geographic polyline length in [0,1] |
| `MapAnnotationStyle` | `text_size: MapAnnotationTextSize` | `Small`, `Normal`, `Large`; defaults to `Normal` |
| | `show_background: bool` | Optional contrast panel; defaults to false |
| | `visible: bool` | Existing monitor visibility flag; defaults to true |
| | `show_on_map: bool` | Master visibility on editor and monitor; defaults to true. Hidden annotations remain editable via entity Inspector |
| | `height_above_ground_m: double` | 3D flag height above local terrain in metres; finite [0,10000], defaults to 0; independent of geographic position, attachment and hydraulic elevation |
| `MapAnnotationLayer` | `uuid: QUuid` | Stable UUIDv7 for the independently owned layer |
| | `domain: MapAnnotationDomain` | Initial accepted values `Distribution`, `Drainage`; new domains extend this explicit enum |
| | `owner_network_uuid: optional<QUuid>` | Network ownership when a domain has a persisted engineering network |

`MapAnnotationLayer` is **metadata**, not an inline list of annotations.
An independently materialized layer snapshot is `(layer metadata, ordered
annotation members)`. The storage adapter owns native membership chunks;
MODEL must not include their UUIDs in canonical payloads. In-memory aggregate
helpers may expose members but must not create a second serialized source of
truth. For each layer, member order is revisioned and deterministic.

No free-form annotation ID/title separate from text is required in v1: the
stable UUID is identity, while lists show a text excerpt. No rich text, images,
shapes, arrows, font files, external links, or attachment blobs are in scope.
Styles are explicit and limited so that rendering remains portable in desktop
and WebAssembly. Units in stored offsets are always canonical metres.

## Domain and ownership

1. An annotation belongs to **exactly one** `MapAnnotationLayer` in exactly
   one DVMDB project's revision snapshot. A member UUID cannot simultaneously
   appear in other layers or hydraulic collections in that project snapshot.
2. Distribution: exactly one layer per `NetworkHydraulicDistribution` UUID.
   `domain = Distribution` and `owner_network_uuid` **must** identify that
   network's persisted root in the *same project revision*. Distinct networks
   get distinct layers. The owning network's removal removes its layer and
   annotations atomically; annotations do not silently become project-global.
3. Drainage before a persisted drainage network exists: allow at most **one**
   project-domain layer (`domain = Drainage`, `owner_network_uuid = null`) per
   project snapshot. This is a real revisioned layer, **not** an invented
   hydraulic network or unversioned GUI cache. No Drainage annotation may be
   stored in the Distribution layer. When a drainage network becomes available,
   assigning/repartitioning the existing domain layer into network-owned
   layers is an explicit versioned operation, not an implicit schema fallback.
4. A layer cannot change domain. Re-parenting/repartitioning changes ownership
   only through validated, atomic MODEL edits and native membership changes;
   no silent cross-domain moves.
5. A project may contain several distribution networks and future drainage
   networks. The currently selected domain/view is not a persistence key.

The project UUID is implicit in DVMDB's **per-project repository**; neither
MODEL annotation nor layer needs a redundant project UUID field. Revision
UUIDs and branch IDs are also not embedded in annotation values: identical
model records can be shared by immutable snapshots and branches.

## Anchoring, positioning and lifecycle

**Supported attachment types in MODEL:** `HydraulicNodeJunction`,
`HydraulicNodeReservoir`, `HydraulicNodeTank`, `HydraulicDemandPoint`,
`HydraulicLinkPipe`, `HydraulicLinkPump`, `HydraulicLinkValve`. The canonical
`mapAnnotationAnchorTargetDomain()` and `mapAnnotationAnchorIsLink()` registry
identifies the domain and whether `link_fraction` is required. The server
must verify target existence, type and same-network ownership. GUI and
server integration for link targets must be completed before creating them.
For links, the anchor is the point at the stored fraction of cumulative WGS84
geographic polyline length, using endpoints and intermediate vertices in
from-to order. Zero-length geometry resolves to the from-node; reversing a
link maps f to 1-f; splitting remaps to the appropriate child and fraction
in the same transaction. The text offset is independent of the anchor point.
The map connector is derived from both resolved positions, not persisted as
separate geometry. The master visibility flag hides the note on both maps,
without removing the note or changing its attachment. Monitor visibility is
an additional filter.
- A free annotation renders at `position_wgs84`.
- An attached annotation renders at the target's current WGS84 position plus
  its signed east/north metre offsets. For attached annotations,
  `position_wgs84` is a **last explicit/free position**, not a second
  authoritative computed position. It must never be continuously rewritten
  merely because the target moves. Position resolution uses an AOWIS-wide
  geospatial service: a WGS84 geodesic direct operation for an initial
  east/north metre offset and the corresponding inverse operation when
  attaching or dragging. It is not a UTM projection or a DEM/hydraulic
  elevation calculation. Use a robust maintained implementation (GeographicLib
  already exists in the GUI toolchain); do not embed a second Vincenty
  implementation in MODEL or introduce a dependency from DVMDB on the GUI or
  renderer. Both GUI/Render and server-side atomic edits must call the same
  independently buildable geographic core.
- Dragging an attached annotation updates its offsets and last explicit WGS84
  coordinates in **one** logical edit, without moving the attachment point;
  dragging a free annotation updates `position_wgs84` in one logical edit.
  Attaching computes the offset that preserves its displayed position;
  explicitly detaching sets `position_wgs84` to the current resolved position.
- If an anchor moves, the annotation follows in the same materialized
  revision; no extra annotation edit or duplicated coordinate state is needed.
- If an anchored target is deleted, the *same atomic logical transaction*
  detaches every referencing annotation, resolves and stores its last displayed
  position using the **pre-deletion** target geometry, then deletes the target.
  Deleting the target without this cleanup must fail referential validation.
- Deleting an annotation never modifies its target. Deleting a whole network
  atomically removes its annotation layer and members.
- No cross-domain, cross-network or dangling anchors. When no target types
  exist yet in Drainage, its annotations remain free-standing.
- WGS84 optional altitude is **GPS/geographic**, not hydraulic elevation;
  no datum conversion or DEM height is silently persisted. Renderer terrain
  placement is presentation logic unless the user explicitly enters altitude.

A newly clicked empty preview is not a persisted annotation. The first durable
creation requires valid non-blank text; inspector edits thereafter autosave
through the same fenced MODEL/DVMDB journal as all other network edits.

## Validation and merge contract

MODEL must validate (before publishing any in-memory mutation or DVMDB write):
non-null identity, supported domain/type/enum, finite coordinates and offsets,
valid geographic ranges, non-blank bounded plain text (see the `text` row
above), and canonical serialization.
DVMDB must additionally check layer ownership, target kind, same-network
membership, outgoing reference index, uniqueness and correct deletion cleanup
in the complete candidate snapshot. A native record's UUID and type cannot
change in an update. Failed edits leave candidate, journal and HEAD unchanged.

Canonical `mergeModelFields` for kind `map.annotation` handles independent
annotation field changes separately:
`text`, `placement` and each `style` field. `placement` is `anchor` together
with `position_wgs84`, merged and reported as ONE field: attaching keeps the
last explicit position and derives the offsets from it, so a free drag on one
branch never combines with an attach, detach or re-target on the other. One
changed placement combines with text/style edits of the other branch (attach
+ text edit merge); two different placements conflict as `placement`, and a
field choice `placement` selects one side's whole placement. The annotation's UUID and layer domain/identity are immutable. Different
edits to the same field conflict; deletion vs modification conflicts;
independent inserts may combine deterministically. Concurrent conflicting
layer membership/ownership operations must not silently choose a winner.
`map.annotation_layer` is the MODEL field-merge kind; it merges
`owner_network_uuid` only. It is distinct from the logical edit type
`MapAnnotationLayerRoot` (whose images contain `MapAnnotationLayer` metadata).
UUID and domain are immutable. Changing domain fails closed even if field choices are given.
After a merge, re-run complete cross-layer referential and ownership validation.
If a target moved on one branch while its anchored annotation text changed on
another, both changes can combine: its position is derived from the merged
target snapshot.

## Logical edits and history

The canonical transaction envelope for annotation actions includes an
**immutable `ownerLayerId` on each `map.annotation` entity edit**. This UUID is
part of the authenticated and action-order-chained bytes, not a request-only
parameter or a human-readable operation/description. A create-and-delete pair
thus retains provable ownership even if the member exists at neither
immutable revision endpoint. Every non-annotation edit must omit ownerLayerId;
missing/null owners are rejected. The edit transaction frame version is **2**;
old pre-production version-1 frames are intentionally unsupported. DVMDB must
validate the claimed layer against the current draft and existing member
ownership before publishing any edit. This does not encode native chunk IDs.

An annotation create/update/delete is an ordinary canonical `ModelEditTransaction`
entity image (`MapAnnotation`, edit type `map.annotation`). Layer metadata
creation, update or deletion uses the special edit type `MapAnnotationLayerRoot`
with a `ModelCodec<MapAnnotationLayer>` metadata image and the layer UUID as
its entity ID (not a separate C++ `MapAnnotationLayerRoot` structure).
The only authoritative membership list is the DVMDB-owned native membership
chunks referenced by that layer's native revision root; MODEL metadata and
root edit images **never** contain member UUIDs or chunk identifiers.
The native root is atomically materialized by DVMDB from the canonical
metadata edit plus validated membership intents. Root creation begins with
empty membership; root deletion must remove its remaining members in the
same fenced Save, whether expressed as validated removals or a network-delete
cascade. Updates preserve all native members, and no operation may leave an
annotation orphaned or multiply owned in the final candidate. The layer's
UUID and domain cannot change in an update. Cross-domain moves are never
implicit. A distribution layer requires its network root in the same project
snapshot; the pre-network drainage layer is unique per project.
The shared annotation-edit service must treat placement/anchoring as an
all-or-nothing candidate edit; geometry operations never commit on their own; the caller publishes a before/after image through
`ModelEditTransactionCodec`. The MODEL transaction frame does not encode DVMDB chunk bytes. The existing
before/after SHA-256, retry-ID and Undo/Redo rules apply; a drag is one event,
not one event per intermediate mouse movement. A mixed operation (e.g. delete
junction + detach attached notes) must be indivisible at event and native
candidate boundaries.

Read-only revisions and monitors never emit mutations. Whole history,
reconstruction, merging and branch transfer must preserve annotations exactly
at each revision, including unborn HEAD candidates and cross-Commit history.
Do not declare a DVMDB integration complete until its hydraulic-only history
assumptions have been generalized or safely extended for annotation records.

## Clean break and implementation gates

- A2: add MODEL types, canonical codecs, validators and merge/transaction
  tests; do not add geographic mathematics to MODEL.
- A2 geospatial integration gate (before B3): use the existing GeographicLib
  and RenderGeo groundwork to establish an independently reusable AOWIS geo
  foundation for GUI/Render and DVMDB. Move annotation placement/anchor
  transformation and its geodesic tests to the appropriate shared service.
  The native MODEL build must not link a renderer to perform geo calculations.
- A3 (complete): deleted the hydraulic `HydraulicMapLabel` collection and all
  related MODEL codec, validation, merge, root-image and history references.
  The typed MODEL codec envelope advances from format 1 to format 2 to reject
  obsolete pre-release payloads. Hydraulic map backdrops and automatically
  generated entity labels are **not** annotations and are unaffected.
- B1–B4: introduce the separate native layer, adapt draft/HTTP/history/merge,
  test immutable snapshots, deletion and reference closure, fail-closed unknown
  record kinds, crash/power loss and deterministic replay.
- C/D: Inspector and map interaction, shared Render, read-only Monitor,
  drainage scoped layer. No duplicated per-domain annotation UI code.

No migration reader or compatibility shim for unpublished `HydraulicMapLabel`
records is provided. The MODEL typed codec rejects all format-1 payloads;
developers must recreate incompatible test repositories. Dependent GUI and
DVMDB builds using the removed hydraulic label API must be updated before
integration; the standalone layer storage is implemented in phase B.

## Geographic separation correction (after A2)

The initial A2 prototype incorrectly placed a new Vincenty direct/inverse
implementation and annotation placement mutators into MODEL. These were
removed before DVMDB integration. GeographicLib and `AOWIS::RenderGeo` already
exist in the GUI architecture, but coupling server persistence to a renderer
would be equally incorrect. Shared geodesy should be a small, independently
buildable core available to every AOWIS component (desktop, mobile, WASM,
DVMDB, Map) without bgfx, Qt Widgets, or map-view dependencies. The existing
MODEL `CoordinateWGS84` struct remains the persisted data contract, not the
source of coordinate mathematics.

Until the shared geodesy service is integrated, attaching/detaching annotations
is a **planned capability, not implemented MODEL functionality**. The
canonical annotation codec, validation, field merge, and edit frames are
already implemented and covered by MODEL tests.
