#include "../core/model_entity_validation_internal.h"

#include <aowis/model/serialization/model_validation_simulation.h>

#include <algorithm>

namespace aowis::model
{
namespace
{
using detail::Rules;

struct NamedSeries
{
    const char *name;
    const QList<double> &values;
};
struct NamedTotal
{
    const char *name;
    const std::optional<double> &value;
};

class ResultRules final
{
public:
    ResultRules(Rules &rules, qsizetype times) : rules_(rules), times_(times) {}

    void entity(const char *kind, const QUuid &uuid, const QList<NamedSeries> &series,
                const QList<NamedTotal> &totals)
    {
        this->rules_.setEntity(uuid);
        const QString path = detail::tracedEntityPath(kind, uuid);
        if (uuid.isNull())
            this->rules_.issue(path, QStringLiteral("Entity UUID must not be null"));
        else if (this->uuids_.contains(uuid))
            this->rules_.issue(path, QStringLiteral("Duplicate UUID"));
        this->uuids_.insert(uuid);
        for (const NamedSeries &entry : series)
        {
            const QString name = detail::field(path, entry.name);
            if (!entry.values.isEmpty() && entry.values.size() != this->times_)
                this->rules_.issue(name, QStringLiteral("must have one value for each reported time"));
            // One issue per series: a failed simulation can have thousands.
            if (!std::all_of(entry.values.cbegin(), entry.values.cend(),
                             [](double value) { return std::isfinite(value); }))
                this->rules_.issue(name, QStringLiteral("must contain finite numbers only"));
        }
        for (const NamedTotal &entry : totals)
            this->rules_.atLeast(detail::field(path, entry.name), entry.value, 0.0);
        this->rules_.setEntity(QUuid());
    }

private:
    Rules &rules_;
    qsizetype times_;
    QSet<QUuid> uuids_;
};

void checkEntities(Rules &rules, const DrainageSimulationResult &result)
{
    ResultRules entities(rules, result.times_s.size());
    for (const DrainageSimulationResultSubcatchment &item : result.subcatchments)
        entities.entity("subcatchment", item.uuid,
            {{"rainfall_intensity_mm_per_h", item.rainfall_intensity_mm_per_h},
             {"infiltration_rate_mm_per_h", item.infiltration_rate_mm_per_h},
             {"runoff_flow_m3_per_h", item.runoff_flow_m3_per_h}},
            {{"total_rainfall_depth_mm", item.total_rainfall_depth_mm},
             {"total_infiltration_depth_mm", item.total_infiltration_depth_mm},
             {"total_runoff_depth_mm", item.total_runoff_depth_mm},
             {"maximum_runoff_flow_m3_per_h", item.maximum_runoff_flow_m3_per_h}});
    for (const DrainageSimulationResultNode &item : result.nodes)
        entities.entity("node", item.uuid,
            {{"water_depth_m", item.water_depth_m},
             {"lateral_inflow_m3_per_h", item.lateral_inflow_m3_per_h},
             {"total_inflow_m3_per_h", item.total_inflow_m3_per_h},
             {"flooding_flow_m3_per_h", item.flooding_flow_m3_per_h},
             {"volume_m3", item.volume_m3}},
            {{"maximum_water_depth_m", item.maximum_water_depth_m},
             {"time_maximum_water_depth_s", item.time_maximum_water_depth_s},
             {"maximum_flooding_flow_m3_per_h", item.maximum_flooding_flow_m3_per_h},
             {"total_flooding_volume_m3", item.total_flooding_volume_m3},
             {"flooded_duration_s", item.flooded_duration_s},
             {"surcharged_duration_s", item.surcharged_duration_s}});
    for (const DrainageSimulationResultLink &item : result.links)
        entities.entity("link", item.uuid,
            {{"flow_m3_per_h", item.flow_m3_per_h},
             {"velocity_m_per_s", item.velocity_m_per_s},
             {"water_depth_m", item.water_depth_m}},
            {{"maximum_flow_m3_per_h", item.maximum_flow_m3_per_h},
             {"time_maximum_flow_s", item.time_maximum_flow_s},
             {"maximum_velocity_m_per_s", item.maximum_velocity_m_per_s},
             {"maximum_water_depth_m", item.maximum_water_depth_m},
             {"running_duration_s", item.running_duration_s},
             {"total_energy_kw_h", item.total_energy_kw_h}});
}

void checkWaterBalance(Rules &rules, const DrainageSimulationResultWaterBalance &balance)
{
    const QString path = QStringLiteral("result.water_balance");
    rules.atLeast(detail::field(path, "rainfall_volume_m3"), balance.rainfall_volume_m3, 0.0);
    rules.atLeast(detail::field(path, "infiltration_volume_m3"), balance.infiltration_volume_m3, 0.0);
    rules.atLeast(detail::field(path, "runoff_volume_m3"), balance.runoff_volume_m3, 0.0);
    rules.finite(detail::field(path, "surface_storage_increase_m3"), balance.surface_storage_increase_m3);
    rules.finite(detail::field(path, "runoff_continuity_error_percent"), balance.runoff_continuity_error_percent);
    // Water can flow back into the network at an outfall.
    rules.finite(detail::field(path, "network_inflow_volume_m3"), balance.network_inflow_volume_m3);
    rules.finite(detail::field(path, "outfall_volume_m3"), balance.outfall_volume_m3);
    rules.atLeast(detail::field(path, "flooding_volume_m3"), balance.flooding_volume_m3, 0.0);
    rules.finite(detail::field(path, "network_storage_increase_m3"), balance.network_storage_increase_m3);
    rules.finite(detail::field(path, "network_continuity_error_percent"), balance.network_continuity_error_percent);
}

void checkRun(Rules &rules, const DrainageSimulationResult &result, const DrainageSimulationSetup &setup)
{
    if (result.setup_uuid.isNull() || result.setup_uuid != setup.uuid)
        rules.issue(QStringLiteral("result.setup_uuid"), QStringLiteral("must be the UUID of the setup"));
    if (result.start_utc != setup.start_utc)
        rules.issue(QStringLiteral("result.start_utc"), QStringLiteral("must be the start of the setup"));
    if (result.solver_name.isEmpty())
        rules.issue(QStringLiteral("result.solver_name"), QStringLiteral("must name the solver"));
    rules.timestampUtc(QStringLiteral("result.calculated_at_utc"), std::optional<QDateTime>(result.calculated_at_utc));

    const bool completed = result.outcome == DrainageSimulationOutcome::Completed;
    const bool not_started = result.outcome == DrainageSimulationOutcome::NotStarted;
    if (completed ? result.simulated_duration_s != setup.duration_s
                  : result.simulated_duration_s > (not_started ? 0 : setup.duration_s))
        rules.issue(QStringLiteral("result.simulated_duration_s"), QStringLiteral("does not match the outcome"));

    const QList<quint64> expected = drainageSimulationReportTimes(setup);
    const bool first_times = result.times_s.size() <= expected.size() &&
        std::equal(result.times_s.cbegin(), result.times_s.cend(), expected.cbegin());
    if (!first_times || (completed && result.times_s.size() != expected.size()))
        rules.issue(QStringLiteral("result.times_s"), QStringLiteral("must be the reporting times of the setup"));
    else if (!result.times_s.isEmpty() && result.times_s.last() > result.simulated_duration_s)
        rules.issue(QStringLiteral("result.times_s"), QStringLiteral("must end within the simulated duration"));

    // A user must always learn why there are no complete results.
    if ((not_started || result.outcome == DrainageSimulationOutcome::Failed) &&
        std::none_of(result.problems.cbegin(), result.problems.cend(), [](const SimulationProblem &problem)
                     { return problem.severity == SimulationProblemSeverity::Error; }))
        rules.issue(QStringLiteral("result.problems"), QStringLiteral("must contain the error that stopped the simulation"));
}
} // namespace

QList<quint64> drainageSimulationReportTimes(const DrainageSimulationSetup &setup)
{
    QList<quint64> times;
    if (!validateDrainageSimulationSetup(setup).valid())
        return times;
    const quint64 step = setup.timestep_report_s;
    const quint64 first = std::max<quint64>(1, setup.start_report_s / step + (setup.start_report_s % step != 0 ? 1 : 0));
    for (quint64 index = first; index <= setup.duration_s / step; ++index)
        times.append(index * step);
    return times;
}

ModelValidationReport validateDrainageSimulationResult(const DrainageSimulationResult &result,
    const DrainageSimulationSetup &setup)
{
    ModelValidationReport report = validateDrainageSimulationSetup(setup);
    if (!report.valid() && result.outcome != DrainageSimulationOutcome::NotStarted)
        return report;
    report.issues.clear();
    Rules rules(report);
    checkRun(rules, result, setup);
    checkEntities(rules, result);
    checkWaterBalance(rules, result.water_balance);
    return report;
}

} // namespace aowis::model
