#ifndef AOWIS_MODEL_SIMULATION_DRAINAGE_SIMULATION_RESULT_H
#define AOWIS_MODEL_SIMULATION_DRAINAGE_SIMULATION_RESULT_H

#include <optional>

#include <QDateTime>
#include <QList>
#include <QString>
#include <QUuid>
#include <QtGlobal>

#include "simulation_problem.h"

// Results of rain, runoff and drainage network. Every solver fills them by the
// same definitions (docs/drainage-simulation.md), so that two results of one
// setup can be compared value by value.
//
// Series: one value for each time in DrainageSimulationResult::times_s, or
// empty if the solver doesn't provide it or it doesn't apply. Totals and
// maxima: over all calculation steps from start_report_s on, not only the
// reported times. Absent if not provided.
//
// Not versioned and not part of the canonical encoding.

struct DrainageSimulationResultSubcatchment
{
    QUuid uuid;

    QList<double> rainfall_intensity_mm_per_h;
    QList<double> infiltration_rate_mm_per_h;
    // Leaving the subcatchment towards its outlet.
    QList<double> runoff_flow_m3_per_h;

    std::optional<double> total_rainfall_depth_mm;
    std::optional<double> total_infiltration_depth_mm;
    std::optional<double> total_runoff_depth_mm;
    std::optional<double> maximum_runoff_flow_m3_per_h;
};

// Manhole, outfall or storage.
struct DrainageSimulationResultNode
{
    QUuid uuid;

    // Hydraulic head = invert_elevation_m of the node + water depth.
    QList<double> water_depth_m;
    // From outside the network, such as runoff.
    QList<double> lateral_inflow_m3_per_h;
    // Lateral inflow and the inflow from links.
    QList<double> total_inflow_m3_per_h;
    // Leaving through the rim, lost or onto the ponded area.
    QList<double> flooding_flow_m3_per_h;
    // Storage: the water in it. Manhole: only the water on its ponded area.
    QList<double> volume_m3;

    std::optional<double> maximum_water_depth_m;
    std::optional<double> time_maximum_water_depth_s;
    std::optional<double> maximum_flooding_flow_m3_per_h;
    std::optional<double> total_flooding_volume_m3;
    // Water flows out at the rim or stands on the ponded area.
    std::optional<double> flooded_duration_s;
    // Water reaches the top of the highest connected conduit.
    std::optional<double> surcharged_duration_s;
};

// Conduit, pump, weir or orifice. Positive from node_uuid_from to node_uuid_to.
struct DrainageSimulationResultLink
{
    QUuid uuid;

    // All barrels together.
    QList<double> flow_m3_per_h;
    // Only conduits. Has the sign of the flow.
    QList<double> velocity_m_per_s;
    // Only conduits: at the middle of the length.
    QList<double> water_depth_m;

    // Largest amounts in either direction, never negative.
    std::optional<double> maximum_flow_m3_per_h;
    std::optional<double> time_maximum_flow_s;
    std::optional<double> maximum_velocity_m_per_s;
    std::optional<double> maximum_water_depth_m;

    // Only pumps.
    std::optional<double> running_duration_s;
    std::optional<double> total_energy_kw_h;
};

// Error = 100 % * (inflow - outflow - increase in storage) / inflow, where
// inflow includes the water stored at the start. Volumes cover the whole
// simulation, also the time before start_report_s.
struct DrainageSimulationResultWaterBalance
{
    // Surface of all subcatchments
    std::optional<double> rainfall_volume_m3;
    std::optional<double> infiltration_volume_m3;
    std::optional<double> runoff_volume_m3;
    std::optional<double> surface_storage_increase_m3;
    std::optional<double> runoff_continuity_error_percent;

    // Drainage network
    std::optional<double> network_inflow_volume_m3;
    std::optional<double> outfall_volume_m3;
    std::optional<double> flooding_volume_m3;
    std::optional<double> network_storage_increase_m3;
    std::optional<double> network_continuity_error_percent;
};

enum class DrainageSimulationOutcome
{
    // Refused before the first step; see the problems.
    NotStarted,
    Completed,
    Canceled,
    Failed
};

struct DrainageSimulationResult
{
    // What was calculated
    QUuid setup_uuid;
    // Version of the model, as named by the model database. Empty = unsaved.
    QString model_version;
    std::optional<QDateTime> start_utc;

    // Who calculated it, such as "EPA SWMM" and "5.2.4"
    QString solver_name;
    QString solver_version;
    // When the calculation began. Unrelated to the simulated time.
    QDateTime calculated_at_utc;

    DrainageSimulationOutcome outcome = DrainageSimulationOutcome::NotStarted;
    // Values are valid up to here. The duration of the setup if Completed.
    quint64 simulated_duration_s = 0;
    QList<SimulationProblem> problems;

    // The first of drainageSimulationReportTimes(), all of them if Completed.
    QList<quint64> times_s;

    // Every enabled entity once, in any order.
    QList<DrainageSimulationResultSubcatchment> subcatchments;
    QList<DrainageSimulationResultNode> nodes;
    QList<DrainageSimulationResultLink> links;

    DrainageSimulationResultWaterBalance water_balance;

    // Steps of the routing, and those that didn't converge.
    std::optional<quint64> routing_steps;
    std::optional<quint64> routing_steps_not_converged;
};

#endif // AOWIS_MODEL_SIMULATION_DRAINAGE_SIMULATION_RESULT_H
