# Drainage and hydrology model

Two independent libraries describe a sewer system and the rain it carries. Neither
contains anything specific to a solver. Simulation settings and results are in a third one,
see [drainage-simulation.md](drainage-simulation.md).

| Library | Root | Entities |
|---|---|---|
| `AOWIS::ModelDrainage` | `NetworkHydraulicDrainage` | Manholes, outfalls, storage units, conduits, pumps, weirs, orifices, and three kinds of curves |
| `AOWIS::ModelHydrology` | `HydrologyCatchment` | Rain series, rain gauges, subcatchments |

A subcatchment names its outlet node by UUID (`outlet_node_uuid`). The drainage
network knows nothing about hydrology.

## Validation

- `validateHydraulicDrainageNetwork()` and `validateHydrologyCatchment()` check
  everything inside their own root.
- `validateHydrologyOutletNodes()` checks the outlets against a drainage network. Pass
  it the result of `hydraulicDrainageNodeUuids()`.

Every issue holds the UUID of the affected entity in
`ModelValidationIssue::entity_uuid`, so that a user interface can highlight it. It is
null when the problem concerns the whole network or catchment.

Drafts may be incomplete. Whether a model is complete enough to simulate is checked
when it is exported to a solver.

## Conventions

- Depths start at the invert, the lowest inside point of a structure. Offsets of links
  are heights above the invert of the node.
- Circular conduits and orifices use `diameter_mm`. All other shapes use metres.
- The weir coefficient is the dimensionless Cd. SWMM's coefficient contains
  sqrt(2 g): for metric input, multiply Cd by 2.952 (transverse) or 2.362 (V-notch).
- Rain is stored as intensity. A series without `start_utc` starts with the simulation.
- `value_kind` tells measured rain from a design storm, and `source_uuid` names the storm
  or sensor it was copied from. How storms and terrain outlines become rain series and
  subcatchments: [boundaries.md](../standard/boundaries.md#links-between-areas).
- `HydrologySubcatchmentOutletType::None` means that the runoff leaves the model. In
  SWMM, that is a subcatchment whose outlet is itself.

## Quantities

These fields use draft quantities of the [measurement standard](../standard/README.md).
Their names or units may still change when the drafts are reviewed. All other
measured fields use published quantities.

The last column names the open questions in
[review_questions.yaml](../standard/review_questions.yaml). Each has a provisional
choice, and some would change a field once they are decided.

| Field | Quantity | Open question |
|---|---|---|
| `structure_depth_m` | `structure_depth` | |
| `surcharge_depth_m` | `surcharge_depth` | RQ-016 |
| `initial_water_depth_m`, `startup_water_depth_m`, `shutoff_water_depth_m`, `water_depth_m` | `water_depth` | RQ-002 |
| `cross_section_height_m`, `cross_section_width_m` | `cross_section_height`, `cross_section_width` | RQ-003 |
| `weir_discharge_coefficient`, `orifice_discharge_coefficient` | same name | RQ-005 |
| `rainfall_intensity_mm_per_h` | `rainfall_intensity` | RQ-006 |
| `catchment_area_calculated_m2`, `catchment_area_measured_m2` | `catchment_area` | |
| `catchment_width_m` | `catchment_width` | |
| `surface_slope_percent` | `surface_slope` | |
| `impervious_area_percent` | `impervious_area_percentage` | |
| `zero_depression_storage_percent` | `zero_depression_storage_percentage` | |
| `internally_routed_runoff_percent` | `internally_routed_runoff_percentage` | |
| `overland_flow_roughness_impervious`, `overland_flow_roughness_pervious` | `overland_flow_roughness_coefficient` | |
| `depression_storage_depth_impervious_mm`, `depression_storage_depth_pervious_mm` | `depression_storage_depth` | |
| `maximum_infiltration_rate_mm_per_h`, `minimum_infiltration_rate_mm_per_h` | `infiltration_rate` | |
| `maximum_infiltration_depth_mm` | `infiltration_depth` | |
| `infiltration_decay_coefficient_per_h` | `infiltration_decay_coefficient` | |
| `soil_suction_head_mm` | `soil_suction_head` | |
| `saturated_hydraulic_conductivity_mm_per_h` | `saturated_hydraulic_conductivity` | |
| `soil_moisture_deficit`, `curve_number` | same name | |

These fields of a [simulation](drainage-simulation.md) use draft quantities, too:

| Field | Quantity | Open question |
|---|---|---|
| `water_depth_m`, `maximum_water_depth_m` | `water_depth` | RQ-002 |
| `rainfall_intensity_mm_per_h` | `rainfall_intensity` | RQ-006 |
| `total_rainfall_depth_mm` | `rainfall_depth` | RQ-006 |
| `infiltration_rate_mm_per_h` | `infiltration_rate` | |
| `total_infiltration_depth_mm` | `infiltration_depth` | |
| `total_runoff_depth_mm` | `runoff_depth` | |
| `maximum_courant_number` | `courant_number` | |
| `runoff_continuity_error_percent`, `network_continuity_error_percent` | `continuity_error_percentage` | |

Some published quantities used here have open questions, too:

| Field | Quantity | Open question |
|---|---|---|
| `diameter_mm` | `link_diameter` | RQ-001 |
| `invert_elevation_m` | `elevation` | RQ-015 |

The draft quantities are not in `unit_profile.h` yet, so there are no display units for
them.

## Not included yet

- Dry-weather flow and other direct inflows, and evaporation and seepage.
- Trapezoidal and other open channels, force mains with their own friction formula.
- Side-flow and roadway weirs. Their coefficients need a decision in the measurement
  standard first (RQ-005).
- Controls, tidal and time-varying outfall levels, snow, groundwater, low impact
  development, and water quality.
- Map annotations attached to drainage entities, and storage in DVMDB.
