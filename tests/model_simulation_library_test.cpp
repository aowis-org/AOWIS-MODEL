// Links AOWIS::ModelSimulation (and through it AOWIS::ModelCore) only.
#include <aowis/model/serialization/model_codec_simulation.h>
#include <aowis/model/serialization/model_field_merge_simulation.h>
#include <aowis/model/serialization/model_validation_simulation.h>
#include <aowis/model/uuid.h>

#include <iostream>
#include <limits>

using namespace aowis::model;

namespace
{
bool require(bool condition, const char *message)
{
    if (!condition)
        std::cerr << "FAILED: " << message << '\n';
    return condition;
}

bool singleIssue(const ModelValidationReport &report, const QUuid &entity_uuid, const char *field)
{
    return report.issues.size() == 1 && report.issues.first().entity_uuid == entity_uuid &&
           report.issues.first().path.endsWith(QLatin1Char('.') + QLatin1String(field));
}

// One hour, reported every 15 minutes.
DrainageSimulationSetup sampleSetup()
{
    DrainageSimulationSetup setup;
    setup.uuid = createUuidV7();
    setup.catchment_uuid = createUuidV7();
    setup.drainage_network_uuid = createUuidV7();
    setup.start_utc = QDateTime(QDate(2026, 6, 1), QTime(13, 0), Qt::UTC);
    setup.time_zone_iana = QStringLiteral("Africa/Ndjamena");
    setup.duration_s = 3600;
    setup.timestep_report_s = 900;
    return setup;
}

DrainageSimulationResult sampleResult(const DrainageSimulationSetup &setup)
{
    DrainageSimulationResult result;
    result.setup_uuid = setup.uuid;
    result.start_utc = setup.start_utc;
    result.solver_name = QStringLiteral("Test");
    result.calculated_at_utc = QDateTime::currentDateTimeUtc();
    result.outcome = DrainageSimulationOutcome::Completed;
    result.simulated_duration_s = 3600;
    result.times_s = {900, 1800, 2700, 3600};
    DrainageSimulationResultNode manhole;
    manhole.uuid = createUuidV7();
    manhole.water_depth_m = {0.1, 0.4, 0.3, 0.2};
    manhole.maximum_water_depth_m = 0.45;
    result.nodes = {manhole};
    DrainageSimulationResultLink conduit;
    conduit.uuid = createUuidV7();
    conduit.flow_m3_per_h = {10.0, 40.0, -5.0, 0.0};
    result.links = {conduit};
    result.water_balance.network_continuity_error_percent = -0.2;
    return result;
}
} // namespace

int main()
{
    bool passed = true;
    const DrainageSimulationSetup setup = sampleSetup();

    // Setup
    passed &= require(validateDrainageSimulationSetup(setup).valid(), "sample setup is valid");
    DrainageSimulationSetup changed;
    changed.uuid = createUuidV7();
    passed &= require(validateDrainageSimulationSetup(changed).valid(), "a new draft is valid");
    passed &= require(drainageSimulationReportTimes(changed).isEmpty(), "no duration, no times");
    const QByteArray bytes = ModelCodec<DrainageSimulationSetup>::encode(setup);
    const std::optional<DrainageSimulationSetup> decoded = ModelCodec<DrainageSimulationSetup>::decode(bytes);
    passed &= require(!bytes.isEmpty() && decoded && decoded->start_utc == setup.start_utc &&
                      ModelCodec<DrainageSimulationSetup>::encode(*decoded) == bytes &&
                      !ModelCodec<DrainageSimulationSetup>::decode(bytes.left(bytes.size() - 1)), "round trip");
    DrainageSimulationSetup left = setup;
    left.duration_s = 7200;
    DrainageSimulationSetup right = setup;
    right.maximum_courant_number.reset();
    const std::optional<ModelFieldMerge> merged = mergeSimulationModelFields(setup.uuid,
        QStringLiteral("simulation.drainage_setup"), bytes, ModelCodec<DrainageSimulationSetup>::encode(left),
        ModelCodec<DrainageSimulationSetup>::encode(right));
    const std::optional<DrainageSimulationSetup> both =
        merged ? ModelCodec<DrainageSimulationSetup>::decode(merged->content) : std::nullopt;
    passed &= require(both && both->duration_s == 7200 && !both->maximum_courant_number, "field merge");

    changed = setup;
    changed.timestep_routing_s = 1000.0;
    passed &= require(singleIssue(validateDrainageSimulationSetup(changed), setup.uuid, "timestep_routing_s"),
                      "routing step above the reporting step");
    changed = setup;
    changed.timestep_routing_minimum_s = 30.0;
    passed &= require(singleIssue(validateDrainageSimulationSetup(changed), setup.uuid, "timestep_routing_minimum_s"),
                      "minimum step above the routing step");
    changed = setup;
    changed.timestep_runoff_dry_s = 60;
    passed &= require(singleIssue(validateDrainageSimulationSetup(changed), setup.uuid, "timestep_runoff_dry_s"),
                      "dry step below the wet step");
    changed = setup;
    changed.start_report_s = 3600;
    passed &= require(singleIssue(validateDrainageSimulationSetup(changed), setup.uuid, "start_report_s"),
                      "report starts at the end");
    changed = setup;
    changed.timestep_report_s = 3601;
    passed &= require(singleIssue(validateDrainageSimulationSetup(changed), setup.uuid, "timestep_report_s"),
                      "reporting step above the duration");
    changed = setup;
    changed.duration_s = std::numeric_limits<quint64>::max();
    passed &= require(singleIssue(validateDrainageSimulationSetup(changed), setup.uuid, "timestep_report_s") &&
                      drainageSimulationReportTimes(changed).isEmpty(), "too many reported times");

    // Reporting times
    passed &= require(drainageSimulationReportTimes(setup) == QList<quint64>({900, 1800, 2700, 3600}), "report times");
    changed = setup;
    changed.start_report_s = 1000;
    changed.duration_s = 3500;
    passed &= require(drainageSimulationReportTimes(changed) == QList<quint64>({1800, 2700}),
                      "report times stay multiples of the step");
    changed.start_report_s = 1800;
    passed &= require(drainageSimulationReportTimes(changed) == QList<quint64>({1800, 2700}),
                      "the report start itself is reported");

    // Results
    const DrainageSimulationResult result = sampleResult(setup);
    const QUuid manhole = result.nodes.first().uuid;
    passed &= require(validateDrainageSimulationResult(result, setup).valid(), "sample result is valid");
    DrainageSimulationResult broken = result;
    broken.nodes[0].water_depth_m.removeLast();
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), manhole, "water_depth_m"),
                      "series too short");
    broken = result;
    broken.nodes[0].water_depth_m[1] = std::numeric_limits<double>::quiet_NaN();
    broken.nodes[0].water_depth_m[2] = std::numeric_limits<double>::infinity();
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), manhole, "water_depth_m"),
                      "one issue for a series with unusable numbers");
    broken = result;
    broken.nodes[0].maximum_water_depth_m = -1.0;
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), manhole, "maximum_water_depth_m"),
                      "negative maximum");
    broken = result;
    broken.links[0].uuid = manhole;
    passed &= require(validateDrainageSimulationResult(broken, setup).issues.size() == 1, "entity reported twice");
    broken = result;
    broken.setup_uuid = createUuidV7();
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), QUuid(), "setup_uuid"),
                      "result of another setup");
    broken = result;
    broken.times_s = {0, 900, 1800, 2700};
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), QUuid(), "times_s"),
                      "other times");

    // Stopped runs
    broken = result;
    broken.outcome = DrainageSimulationOutcome::Failed;
    broken.simulated_duration_s = 2000;
    broken.times_s = {900, 1800};
    broken.nodes[0].water_depth_m = {0.1, 0.4};
    broken.links.clear();
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), QUuid(), "problems"),
                      "a failure needs a reason");
    SimulationProblem problem;
    problem.severity = SimulationProblemSeverity::Error;
    problem.type = SimulationProblemType::NotConverged;
    problem.entity_uuid = manhole;
    broken.problems = {problem};
    passed &= require(validateDrainageSimulationResult(broken, setup).valid(), "results up to the failure");
    broken.simulated_duration_s = 1000;
    passed &= require(singleIssue(validateDrainageSimulationResult(broken, setup), QUuid(), "times_s"),
                      "values after the failure");
    broken = DrainageSimulationResult();
    broken.setup_uuid = setup.uuid;
    broken.solver_name = QStringLiteral("Test");
    broken.calculated_at_utc = QDateTime::currentDateTimeUtc();
    broken.problems = {problem};
    changed = setup;
    changed.start_utc.reset();
    changed.maximum_trials = 0;
    passed &= require(validateDrainageSimulationResult(broken, changed).valid(), "an invalid setup is refused");
    return passed ? 0 : 1;
}
