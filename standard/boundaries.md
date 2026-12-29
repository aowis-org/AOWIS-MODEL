# Boundaries of the AOWIS model

**Status: draft, written with AI.** The rules become part of the standard only when the
project owner accepts them. Until then, new model code follows them provisionally.

This document says which areas the model has, what belongs to each, and how they connect.
It doesn't define the types of areas that aren't being built yet. **Borders are decided
now, details when an area is built.**

## Areas

| Area | Contains | Does not contain | In the model |
|---|---|---|---|
| **Core** | Identity, places, units, time, kinds of values, map annotations, editing and storage format | Anything only one area needs | Yes |
| **Distribution** | Pressurized drinking water: pipes, pumps, valves, tanks, demands | Sewers, live readings | Yes |
| **Hydrology** | Rain, subcatchments, runoff | Pipes, terrain rasters | Yes |
| **Drainage** | Sewers and storm drains: manholes, conduits, storage, pumps, weirs, outfalls | Rain and runoff | Yes |
| **Simulation** | Settings of a calculation, its results and problems | The solver itself, and the network it calculates | Sewers with rain and runoff. Distribution still has its own |
| **Measurement** | Sensors and meters, what they measure and where, what a reading means | The stored readings | Only the water meter |
| **Control** | Commands, setpoints, schedules for real devices, who may do what | Control rules assumed in a simulation, which stay with their network | No |
| **Electric** | Supply points, generators, solar, batteries, cables, tariffs | The pump itself | Reserved |

**Later areas.** The [scope of the standard](https://aowis.org/index.php/Standard:Main_Page)
also names the following. They get no types now, but nothing may block them:

- **Groundwater:** aquifers, wells and boreholes as water sources. A well's pump and
  pipes belong to distribution.
- **Irrigation:** fields, crops and irrigation schedules. Its pipes belong to distribution.
- **Treatment:** the processes inside water, desalination and wastewater plants. Until
  then, a plant is a source or an outfall.
- **Maintenance:** work orders, inspections and spare parts.

**Outside the model:** billing, customer accounts, and user accounts with their passwords.

## Rules

### B1: Kinds of values

Every value is exactly one of these kinds (`ValueKind`):

| Kind | Meaning | Example |
|---|---|---|
| Specified | Entered or assumed for planning | Design storm, estimated demand |
| Measured | Observed by a sensor or a person | Level reading, meter reading |
| Simulated | Calculated by a model for its scenario | Flow in a sewer at 14:05 |
| Forecast | Predicted for a future time | Tomorrow's rain |
| Commanded | Requested from a device | "Set the pump to 80 %" |

- A series holds one kind only. Gaps in measurements are not filled with simulated values.
- A command says nothing about what happened. The real state is a measured value.
- A forecast always states when it was issued, because newer ones replace it.
- A simulated value always states which solver and which version of the model it comes from.
- Settings that describe the network, such as a pipe's diameter, are Specified and need no
  label. A label is needed wherever another kind could stand in the same place.

### B2: Time

- **Something that happened, or will happen once,** is stored in UTC. Field names end in
  `_utc`.
- **Its original time zone** is stored next to it as an IANA name such as
  `Africa/Ndjamena`, in a field ending in `time_zone_iana`. An offset such as `+01:00` is
  not enough, because it changes between summer and winter.
- The zone is stored once per series, sensor or site, not with every reading.
- **Something that repeats** is stored as local time plus zone. "Every day at 06:00" stays
  06:00 after the clocks change.
- **A calendar date,** such as the year a pipe was laid, has no zone.
- **Time in a simulation** is counted in seconds from its start, so every simulated day has
  24 hours. The start is a UTC time. When a calculation was run is a different fact and
  gets its own field.

### B3: One object, many references

- A real thing exists once, in the area whose network it is part of. Other areas refer to
  it by UUID. A pump in a water network is a distribution object. Electric, measurement
  and control point to it, and none of them copies it.
- The pointing area is always the one that needs the other. The pump doesn't list its
  sensors.
- A reference never changes its target. If the target is deleted, the reference is
  reported as a problem and not silently removed.
- An `id` is a name for people and may change. Only the `uuid` identifies.

### B4: Live data stays outside version control

- The versioned model holds plans: networks, sensors, settings. Readings, alarms, executed
  commands and forecasts go to the live data module (planned on PostgreSQL). It refers to
  the model by UUID.
- Simulation results are not versioned either. They can be calculated again, and refer to
  the version of the model they were calculated from.
- **Exception:** a short excerpt of measurements used as input of a simulation, such as one
  measured storm, is copied into the model. The simulation then stays repeatable. The copy
  keeps its kind, its zone and the UUID of its source.

### B5: Places and heights

- Positions are WGS84 longitude and latitude.
- All elevations in a project refer to one height reference (vertical datum), which the
  project names. Heights from another reference are converted on import. GPS altitude is
  not an elevation.

### B6: Problems name their object

Every problem found by validation, a solver or an adapter names the UUID of the affected
object, so that the map can highlight it. The UUID is null only if the problem concerns the
whole network. A problem of several objects is reported once for each.

### B7: No solver in the model

Names, units and structure come from the engineering domain. What only one solver knows,
such as an error number, goes into fields starting with `backend_`. Steps of an adapter,
such as "add pipe", are not part of the model.

## Links between areas

| From | To | How | State |
|---|---|---|---|
| Subcatchment | Manhole, outfall or storage | `outlet_node_uuid` | Exists |
| Catchment | Drainage network | `drainage_network_uuid` | Exists |
| Storm | Rain series | Copied, `source_uuid` names the storm | Field exists, conversion missing |
| Terrain outline | Subcatchment | Copied once, then edited by hand | Conversion missing |
| Simulation setup | Catchment, drainage network | `catchment_uuid`, `drainage_network_uuid` | Exists |
| Simulation result | Setup | `setup_uuid` | Exists |
| Sensor | Any object it measures | The sensor holds the UUID | With measurement |
| Rain sensor | Rain series | Copied excerpt (B4) | Field exists |
| Demand point | Manhole | Water used becomes wastewater. Drainage holds the UUID of the demand point | With dry-weather flow |
| Supply point | Pump | Electric holds the UUID of the pump | With electric |
| Command | Pump, valve, weir, orifice | Control holds the UUID | With control |

**From a storm to a rain series.** AOWIS-SERVER-HYDROLOGY stores a storm as total depth,
duration, area and runoff fraction. The rain series gets one interval as long as the storm,
with the intensity depth / duration. Two traps:

- The **runoff fraction is not copied.** Subcatchments calculate their own losses, which
  would otherwise be subtracted twice.
- A storm has an **area**, a rain gauge has none. Only subcatchments inside the area get
  the rain. What happens at its edge is decided with the conversion.

**From a terrain outline to a subcatchment.** The outline is a closed ring and may be
simplified. The last vertex, equal to the first, is dropped. The area is taken from
`contributing_area_m2`, not from the polygon. Outlines at the edge of the calculated
terrain (`touches_domain_boundary`) may be incomplete, which the user has to see.

## Where the code differs

Checked on 2026-12-29 against AOWIS-MODEL and AOWIS-SERVER-HYDROLOGY of that day, and
against the versions of the EPANET adapter (2026-12-28), GUI and DVMDB (2026-12-29) that
were available.

### Fixed together with this document

| Rule | Before | Now |
|---|---|---|
| B1 | A rain series didn't say whether it was measured or designed | `value_kind` |
| B2 | Measured rain started at a local time without a zone | `start_utc` and `time_zone_iana` |
| B4 | A rain series didn't say where it came from | `source_uuid` |
| B6 | Validation of the distribution network named the object only inside a text | `entity_uuid` is set, as in drainage and hydrology |

No other repository used the changed fields of the rain series.

### To be decided

| No. | Rule | What differs | Suggested change | Affects |
|---|---|---|---|---|
| D1 | B2 | `simulation_start_utc` of the water network results is the moment the calculation ran. The GUI adds the simulated time to it and shows the sum as UTC, which is no real point in time. | Give the network a start in UTC, and move the moment of calculation to a field of its own | EPANET adapter, GUI, DVMDB |
| D2 | B2, B5 | A project has no time zone and no height reference. Terrain heights are EGM2008, and a network can use something else unnoticed. | Store both once per project | DVMDB, GUI |
| D3 | B3 | A water meter is embedded in its demand point. It can't be moved to another place, or measure anything else. | Make meters objects of their own that point to what they measure | EPANET adapter, GUI, DVMDB |
| D4 | B3 | Energy prices are stored in each pump and in the network options | Move tariffs to the supply point when electric is built | EPANET adapter, GUI, DVMDB |
| D5 | B7 | The status of water network simulations lists EPANET's steps, such as `AddPipe` | Use `SimulationProblem` of the sewer simulation there, too | EPANET adapter, GUI |
| D6 | B3 | Time patterns and display units are needed by several areas, but belong to distribution | Move them to core when drainage first needs them | EPANET adapter |
| D7 | B3 | Map annotations know only distribution and drainage | Add hydrology when the GUI draws subcatchments | GUI, DVMDB |
| D8 | B3 | `project_id` of a storm is free text | Use the project UUID | Hydrology, GUI |

`Project` and `Revision` in this repository are used by none of the other four
repositories. D2 therefore needs a change in DVMDB, not only here.
