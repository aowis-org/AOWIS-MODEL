# Simulation of rain, runoff and sewers

The library `AOWIS::ModelSimulation` describes what a simulation is asked to do and what it
returns. It contains no solver, and nothing specific to one. EPA SWMM and our own engine
are meant to use the same types, so that their results can be compared.

| Header | Content | Versioned |
|---|---|---|
| `simulation/drainage_simulation_setup.h` | Period, time steps and calculation method | Yes |
| `simulation/drainage_simulation_result.h` | Results for each entity, water balance | No |
| `simulation/simulation_problem.h` | Problems, each with the UUID of the entity | No |

It belongs to neither hydrology nor drainage, because one simulation covers both. The setup
refers to a catchment and a drainage network. If one of them is missing, that part is not
simulated.

## Comparing two solvers

A setup doesn't name a solver. To compare, run the same setup with each of them on the same
version of the model. The results can then be compared value by value, because:

- **Same times.** `drainageSimulationReportTimes()` gives the reported times: the multiples
  of `timestep_report_s` from `start_report_s` to the end, without time 0. SWMM does the
  same.
- **Same meaning.** Values between two calculation steps are interpolated linearly. Maxima
  and totals come from every calculation step, because a peak often falls between two
  reported times.
- **Same entities.** Entities are matched by UUID, not by name or order.
- **Same check.** Every adapter passes its result to `validateDrainageSimulationResult()`.
  This finds wrong times, series that are too short, numbers that are not finite, entities
  listed twice, and a failure without a reason.

Missing values are allowed and visible: an empty series, or an absent total. An adapter
never fills in zero for something the solver doesn't provide.

## Definitions

| Term | Meaning |
|---|---|
| Hydraulic head of a node | `invert_elevation_m` + `water_depth_m`. Not stored twice |
| Flooding | Water leaves through the rim. It is lost, or stands on the ponded area |
| Flooded duration | Time with flooding, or with water on the ponded area |
| Surcharged duration | Time in which the water reaches the top of the highest connected conduit |
| Flow and velocity of a link | Positive from `node_uuid_from` to `node_uuid_to`. The maxima have no sign |
| Continuity error | 100 % × (inflow − outflow − increase in storage) / inflow. Positive if water is missing |

`simulated_duration_s` says up to which time the values are valid. After a failure, the
results before it can still be shown.

## Problems

Each problem names one entity by UUID, so that the map can highlight it. `field` names the
value to correct, if it is known. `type` is the same for all solvers, so the user interface
can translate it. The solver's own number and text are kept in `backend_error_code` and
`message_backend`.

There are deliberately no steps such as "add pipe" or "open file". They describe an adapter
and don't help anybody to correct a model.

## Settings and SWMM

| Field | SWMM `[OPTIONS]` |
|---|---|
| `start_utc`, `time_zone_iana` | `START_DATE`, `START_TIME`, in local time with the UTC offset at the start |
| `duration_s` | `END_DATE`, `END_TIME` |
| `start_report_s`, `timestep_report_s` | `REPORT_START_DATE`, `REPORT_START_TIME`, `REPORT_STEP` |
| `timestep_runoff_wet_s`, `timestep_runoff_dry_s` | `WET_STEP`, `DRY_STEP` |
| `routing_method` | `FLOW_ROUTING`: `STEADY`, `KINWAVE`, `DYNWAVE` |
| `timestep_routing_s`, `timestep_routing_minimum_s` | `ROUTING_STEP`, `MINIMUM_STEP` |
| `maximum_courant_number` | `VARIABLE_STEP`, 0 if absent |
| `maximum_trials`, `maximum_head_error_m` | `MAX_TRIALS`, `HEAD_TOLERANCE` |
| `minimum_node_surface_area_m2` | `MIN_SURFAREA` |
| `surcharge_method` | `SURCHARGE_METHOD`: `EXTRAN`, `SLOT` |
| `inertial_damping` | `INERTIAL_DAMPING` |
| `normal_flow_limit` | `NORMAL_FLOW_LIMITED`: `NONE`, `SLOPE`, `FROUDE`, `BOTH` |

The defaults are those of SWMM 5.2.4, except the reporting step (300 s instead of 900 s).
Its defaults in feet are rounded.

Not settings here, because the model decides them: ponding (`ponded_area_m2` of each
manhole, so an adapter always sets `ALLOW_PONDING YES`), the infiltration method (each
subcatchment), and offsets (always heights above the invert). Left out: lengthening of
conduits and a minimum slope, which change the network behind the user's back, and the
number of threads, which must not change results.

### For the SWMM adapter

Checked with EPA SWMM 5.2.4 on a small network with a flooded manhole, a storage unit and a
pump. Its saved depths and flows matched values collected this way to about 1e-7, and the
maxima, flooded hours and volumes matched its report.

- Call `swmm_step()` and read the values after every step with `swmm_getValue()`. The text
  report has only a few decimals.
- In the binary output, flooding is not interpolated, unlike the other values.
- `swmm_getValue()` returns the velocity without a sign.
- `swmm_getValue()` has no surcharged hours and no pump energy.
- An outfall may have only one conduit (error 141). A network that breaks this can be
  stored, so it has to be checked before the run.
- Rain series with a date need a setup with `start_utc`.

## Not included yet

Evaporation, dry-weather flow, controls, water quality, and starting from the end state of
another simulation. DVMDB doesn't store setups yet.
