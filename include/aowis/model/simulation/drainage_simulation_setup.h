#ifndef AOWIS_MODEL_SIMULATION_DRAINAGE_SIMULATION_SETUP_H
#define AOWIS_MODEL_SIMULATION_DRAINAGE_SIMULATION_SETUP_H

#include <optional>

#include <QDateTime>
#include <QString>
#include <QUuid>
#include <QtGlobal>

enum class DrainageRoutingMethod
{
    // Every inflow passes through at once. No storage, no backwater.
    SteadyFlow,
    // Water moves downhill only. No backwater, no surcharge.
    KinematicWave,
    // The full equations of motion. Needed for backwater, surcharge and
    // realistic flooding.
    DynamicWave
};

enum class DrainageSurchargeMethod
{
    // The heads of surcharged nodes are corrected until inflow equals outflow.
    HeadCorrection,
    // Full conduits are treated as if they had a narrow slot in the top.
    PressureSlot
};

// How far the inertial terms are reduced as the flow approaches critical flow.
enum class DrainageInertialDamping
{
    None,
    Partial,
    Full
};

// When the flow of a conduit is limited to its normal flow.
enum class DrainageNormalFlowLimit
{
    Never,
    // The water surface is less steep than the conduit.
    WaterSurfaceSlope,
    // The flow is supercritical at the upstream end.
    FroudeNumber,
    SlopeOrFroude
};

// Everything a simulation of rain, runoff and drainage network needs besides
// the catchment and the network. Versioned with them, so that a simulation can
// be repeated. Contains no choice of solver: comparing solvers means running
// the same setup with each.
//
// A solver that can't follow a setting reports SimulationProblemType::Unsupported.
struct DrainageSimulationSetup
{
    QString id;
    QUuid uuid;

    // Null = no rain and runoff.
    QUuid catchment_uuid;
    // Null = the runoff is not routed through a network.
    QUuid drainage_network_uuid;

    // Absent = the simulation has no date, and rain series that have one can't
    // be used.
    std::optional<QDateTime> start_utc;
    // For display, and for solvers calculating in local time. Its UTC offset at
    // start_utc applies to the whole simulation. An IANA name; empty = UTC.
    QString time_zone_iana;

    // 0 = not set yet.
    quint64 duration_s = 0;

    // See drainageSimulationReportTimes().
    quint64 timestep_report_s = 300;
    // Results and totals begin here, for example after a warm-up.
    quint64 start_report_s = 0;

    // While it rains or water stands on the surface, and otherwise.
    quint64 timestep_runoff_wet_s = 300;
    quint64 timestep_runoff_dry_s = 3600;

    DrainageRoutingMethod routing_method = DrainageRoutingMethod::DynamicWave;
    // The longest step if maximum_courant_number is set, otherwise every step.
    double timestep_routing_s = 20.0;

    // The remaining fields apply to DynamicWave only.

    // Shortens the steps so that no wave gets farther than this share of a
    // conduit. Absent = the step stays constant.
    std::optional<double> maximum_courant_number = 0.75;
    double timestep_routing_minimum_s = 0.5;
    int maximum_trials = 8;
    double maximum_head_error_m = 0.0015;
    // Water surface assumed at nodes that have less, for numerical stability.
    double minimum_node_surface_area_m2 = 1.167;
    DrainageSurchargeMethod surcharge_method = DrainageSurchargeMethod::HeadCorrection;
    DrainageInertialDamping inertial_damping = DrainageInertialDamping::Partial;
    DrainageNormalFlowLimit normal_flow_limit = DrainageNormalFlowLimit::SlopeOrFroude;

    QString comment;
};

#endif // AOWIS_MODEL_SIMULATION_DRAINAGE_SIMULATION_SETUP_H
