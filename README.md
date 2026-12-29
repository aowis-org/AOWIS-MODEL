# AOWIS Model

Shared C++ domain model for [AOWIS](https://aowis.org) applications, services, and infrastructure components.

This repository provides common data structures and enums for representing AOWIS domain data. It currently covers projects, revisions, GIS coordinates, water distribution networks with their simulation configuration and results, drainage networks, the hydrology of catchments, and the simulation setup and results of both. Electrical model structures are planned under the existing `electric` directory.

The repository does not implement the AOWIS server, persistence, REST APIs, user interfaces, or a hydraulic simulation engine. Simulation engines and file-format adapters consume and translate the shared model defined here.

## Specification and Model

The AOWIS measurement standard is maintained in [`standard/`](standard/README.md): its numbered requirements, quantities and canonical units. The AOWIS wiki publishes them, and `canonical_registry.h` is generated from the same source. Change them in `standard/` first, never only on the wiki.

For all other domain rules and terminology, the AOWIS wiki is normative, and this repository defines the corresponding C++ representation.

A conflict between the standard, the wiki and the C++ model is a defect and must be resolved explicitly.

Published measurement pages and the unit code they use:

- [Measurement: Units](https://aowis.org/index.php/Measurement:Units)
- [Measurement: Canonical Units](https://aowis.org/index.php/Measurement:Canonical_Units)
- [Unified Code for Units of Measure (UCUM)](https://ucum.org)

## Measurement and Unit Policy

AOWIS uses canonical SI-based engineering units.

- Each measurement quantity is assigned exactly one canonical unit.
- Each canonical unit is identified by its UCUM unit identifier.
- The measurement quantity identifier defines what is measured; the unit identifier defines the unit in which it is expressed.
- Fixed-unit C++ fields should include the unit in the field name where this improves clarity, for example `diameter_mm`, `flow_m3_per_h`, or `pressure_head_m`.
- Alternative input, output, display, report, and solver units must be converted at the applicable system boundary.
- Multiple authoritative representations of the same quantity in different units must not be stored in the model.
- Dynamically represented or serialized unit identifiers must conform to UCUM.

The canonical units and quantity identifiers are defined in [`standard/`](standard/README.md) and must remain consistent with the fields in this repository. `tools/generate_standard.py` generates `canonical_registry.h`, the wiki tables and JSON files from there.

## Repository Structure

```text
include/aowis/model/
├── edit/              Logical reversible model-edit transactions
├── drainage/          Sewer and storm drain networks
├── electric/          Reserved for electrical domain models
├── hydraulic/        Water distribution network and simulation-domain models
├── hydrology/        Rain gauges, rain series and subcatchments
├── measurement/      Measurement-device models
├── simulation/        Setup, results and problems of rain, runoff and sewer simulations
├── gis.h              Geographic and projected coordinate structures
├── project.h          Project metadata and lifecycle state
├── revision.h         Project revision metadata and lifecycle state
└── value_kind.h       Specified, measured, simulated, forecast or commanded
```

`standard/` holds the source of the AOWIS measurement standard, and the draft of the
[model boundaries](standard/boundaries.md): which areas there are, what belongs to each, and
the rules for kinds of values, time, shared objects and live data.

The public headers under `include/aowis/model` form the consumable model API.

### Libraries

MODEL is split into one library per engineering domain. Dependencies point only
towards the core.

| Target | Sources | Contents |
| --- | --- | --- |
| `AOWIS::ModelCore` | `src/core` | UUIDs, entity metadata, coordinates, units, project and revision data, map annotations, and the serialization, validation, merge and editing basics |
| `AOWIS::ModelDistribution` | `src/distribution` | The pressurized water distribution network, its simulation options and results, and water meters |
| `AOWIS::ModelDrainage` | `src/drainage` | The drainage network: manholes, outfalls, storage units, conduits, pumps, weirs and orifices |
| `AOWIS::ModelHydrology` | `src/hydrology` | Rain gauges, rain series and subcatchments with infiltration |
| `AOWIS::ModelSimulation` | `src/simulation` | Setup, results and problems of a simulation of rain, runoff and sewers |
| `AOWIS::Model` | `src/model_field_merge.cpp` | Everything above, plus `mergeModelFields()` and `changedModelFields()`, which handle the entity kinds of every library |

`serialization/model_codec.h`, `model_validation.h` and `model_field_merge.h`
cover the complete model. Each library has its own part, for example
`serialization/model_codec_core.h` and `model_codec_distribution.h`.

Hydrology and drainage are described in
[docs/drainage-and-hydrology.md](docs/drainage-and-hydrology.md), their simulation in
[docs/drainage-simulation.md](docs/drainage-simulation.md).

A new library gets its own `src/<library>` folder, is linked by `AOWIS::Model`,
and is registered in `tools/check_model_codec.py`,
`tests/library_boundaries_test.py` and, for its entity kinds,
`src/model_field_merge.cpp`. The boundaries test fails when a file belongs to no
library or includes a library it must not depend on.

## Map annotations (MODEL available; DVMDB integration pending)

The [map annotation MODEL contract](docs/map-annotations-contract.md) defines
revisioned domain-neutral annotation layers for Distribution and Drainage.
MODEL implements `MapAnnotation`/`MapAnnotationLayer`, canonical codecs,
validation and field-aware merge for `map.annotation` and
`map.annotation_layer` records. Geographic transformations and annotation
placement/attachment operations deliberately do **not** live in MODEL: their
implementation belongs to shared AOWIS geospatial services (see the
contract's geodesy integration gate).
The obsolete hydraulic map-label collection was removed in A3. Annotations
are standalone MODEL records and do not belong inside the hydraulic network.
Independent DVMDB layer persistence remains phase B.

## Offline-first editing transactions

`include/aowis/model/edit/model_edit_transaction.h` defines atomic, reversible
model-edit events with a compact deterministic binary envelope and SHA-256
integrity check. See [docs/edit-transactions.md](docs/edit-transactions.md) for
format and offline queue semantics. The envelope carries entity images already
encoded by MODEL's typed entity codec and does not duplicate entity encoding. See
[Canonical serialization and offline editing](#canonical-serialization-and-offline-editing).

## Solver-Neutral Boundary

The public model uses hydraulic-domain terminology rather than the name of any specific simulation engine.

- Network entities use names such as `HydraulicNodeJunction`, `HydraulicLinkPipe`, and `HydraulicCurvePumpHead`.
- Solver configuration uses names such as `HydraulicSolverOptions`, `WaterQualitySolverOptions`, and `HydraulicSimulationReportOptions`.
- Results and diagnostics use `HydraulicSimulationResult*` and `HydraulicSimulationStatus*`.
- Backend-specific operation names, error codes, messages, and report commands are isolated in neutral `backend_*` fields.
- Adapters are responsible for mapping backend constants, numeric status values, API calls, units, and syntax to the shared model.

This allows the same AOWIS model to be consumed by the current simulation backend, a future in-house solver, or another compatible engine without propagating the backend name through the rest of AOWIS.

## Requirements

- CMake 3.21 or newer
- C++20
- Qt 6 Core

## CMake Integration

Add the repository to the consuming project, for example as a Git submodule:

```bash
git submodule add https://github.com/aowis-org/AOWIS-MODEL.git external/AOWIS-MODEL
git submodule update --init --recursive
```

Add the model from the consuming `CMakeLists.txt`:

```cmake
add_subdirectory(external/AOWIS-MODEL)

target_link_libraries(your-target PRIVATE AOWIS::Model)
```

The former names `AOWIS::ServerModel` and `aowis-server-model` still work as
aliases of `AOWIS::Model`. Use `AOWIS::Model` in new code, or a
single [library](#libraries) if that is all the target needs.

Headers can then be included directly:

```cpp
#include <aowis/model/project.h>
#include <aowis/model/gis.h>
#include <aowis/model/hydraulic/network_hydraulic_distribution.h>
#include <aowis/model/hydraulic/hydraulic_simulation_results.h>
```

## Installation

The model headers and exported CMake targets can also be installed:

```bash
cmake -S . -B build
cmake --build build
cmake --install build --prefix /desired/install/prefix
```

## Design Principles

- Define shared domain concepts once.
- Keep the model independent of user interfaces, databases, transport protocols, file formats, and simulation-engine wrappers.
- Use explicit field names and types whose semantics do not depend on undocumented context.
- Use one authoritative representation for each value.
- Keep external-system-specific conversion and adaptation at system boundaries.
- Prefer domain terminology over implementation-specific terminology where the two differ.
- Do not encode backend numeric constants as values of shared domain enums.

## Naming Convention

Names are ordered from the broad shared group to the specific concept so related identifiers remain adjacent in autocomplete results.

- Hydraulic topology types use the `HydraulicNode*`, `HydraulicLink*`, and `HydraulicCurve*` groups.
- Drainage topology types use the `DrainageNode*`, `DrainageLink*`, and `DrainageCurve*` groups, hydrology types the `Hydrology*` group.
- Hydraulic controls use the `HydraulicControl*` group.
- Simulation results and statuses of the distribution network use the `HydraulicSimulationResult*` and `HydraulicSimulationStatus*` groups. Those of rain, runoff and sewers use `DrainageSimulation*`, and problems of any simulation `SimulationProblem*`.
- Configuration types use their actual domain responsibility, for example `HydraulicSolverOptions`, `WaterQualityReactionOptions`, and `PumpEnergyOptions`.
- Related member names use a shared snake_case prefix followed by the more specific concept.
- Collection members keep the shared group prefix and use a plural specific name.
- External identifiers whose spelling is defined by an external API or serialization format remain isolated inside adapters or explicit `backend_*` diagnostic fields.

For example:

```cpp
HydraulicSolverOptions options_hydraulic;
QList<HydraulicNodeJunction> nodes_junctions;
QList<HydraulicLinkPipe> links_pipes;
QList<HydraulicCurvePumpHead> curves_pump_head;
```

`WaterQualitySolverOptions` describes one requested quality analysis rather than persistent network state. Solver execution requests carry those options alongside a `NetworkHydraulicDistribution`; the network itself stores quality inputs, sources, mixing, reactions, and shared simulation timing.

## Contributing

Changes to measurement quantities, canonical units, unit-bearing field names, or serialization semantics must be reviewed against the AOWIS measurement standard in [`standard/`](standard/README.md).

A model change that introduces or modifies a measured quantity should identify:

- the measurement quantity;
- its canonical SI-based engineering unit;
- its canonical UCUM unit identifier;
- the corresponding C++ field name and type;
- any required conversion at external-system boundaries;
- the corresponding change in `standard/`.

Change measurement requirements and quantities in the YAML files, run `./tools/generate_standard.py`, and commit the generated files with them. Then copy the changed pages to the wiki. [standard/README.md](standard/README.md) describes the steps.

Open questions about quantities, with the provisional choices the model builds on, are in [`standard/review_questions.yaml`](standard/review_questions.yaml). Water engineers can answer them in the [questionnaire](standard/generated/questionnaire.docx).

Changes to other domain rules on the wiki that affect the concrete data model should be accompanied by the corresponding model update, or by a clearly documented follow-up task.

## License

Licensed under the Apache License 2.0. See [LICENSE](LICENSE). The requirement texts in `standard/` are licensed under CC BY 4.0. See [standard/LICENSE.md](standard/LICENSE.md).

## Source ZIPs and development patches

From the root of `AOWIS-MODEL`, create a complete source snapshot for
sharing and review (by default written next to the repository as `model.zip`):

```bash
./tools/zip_model.sh
```

Apply a patch ZIP and automatically refresh that source snapshot:

```bash
./tools/apply_patch.sh ~/Downloads/aowis-model-<description>.zip
```

Only patch filenames beginning with `aowis-model-` are accepted. Patch
entries must be rooted at `AOWIS-MODEL/`; patches contain only changed
or added files. Optional `.aowis-patch-delete.txt` lists obsolete relative paths
to remove, one per line. The patch script refreshes modified-file timestamps so
incremental CMake/Ninja builds see the changes. A source snapshot includes
tracked and non-ignored new files, but excludes Git metadata and ignored build
outputs. MODEL can use the same scripts when checked out as a Git submodule.

## Canonical serialization and offline editing

The canonical typed binary entity codec, validation and model-level merge logic live
in MODEL, alongside [reversible editing transactions](docs/edit-transactions.md).
See [serialization ownership and pre-release format policy](docs/model-serialization.md).

### Hydraulic network specialization

`NetworkHydraulicDistribution` represents the pressurized water distribution network and `NetworkHydraulicDrainage` the [drainage network](docs/drainage-and-hydrology.md). There is no generic `NetworkHydraulic` base class.
