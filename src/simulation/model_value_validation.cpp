// Value rules of the persisted simulation structs; see docs/model-value-rules.md
// and src/distribution/model_value_validation.cpp for the principle.
#include "../core/model_entity_validation_internal.h"

#include <aowis/model/serialization/model_validation_simulation.h>

namespace aowis::model
{
namespace detail
{
namespace
{
// The codec stores no longer list, and nobody can look at more.
constexpr quint64 maximumReportTimes = 1000000;
}

void check(Rules &rules, const QString &path, const DrainageSimulationSetup &value)
{
    rules.timestampUtc(field(path, "start_utc"), value.start_utc);
    rules.timeZoneName(field(path, "time_zone_iana"), value.time_zone_iana);

    rules.unbounded(field(path, "duration_s"), value.duration_s);
    rules.unbounded(field(path, "start_report_s"), value.start_report_s);
    rules.positiveDuration(field(path, "timestep_report_s"), value.timestep_report_s);
    // Zero = the duration is not set yet.
    if (value.duration_s > 0)
    {
        if (value.start_report_s >= value.duration_s)
            rules.issue(field(path, "start_report_s"), QStringLiteral("must be before the end of the simulation"));
        if (value.timestep_report_s > value.duration_s)
            rules.issue(field(path, "timestep_report_s"), QStringLiteral("must not exceed the duration"));
        else if (value.timestep_report_s > 0 && value.duration_s / value.timestep_report_s > maximumReportTimes)
            rules.issue(field(path, "timestep_report_s"),
                        QStringLiteral("gives more than %1 reported times").arg(maximumReportTimes));
    }

    rules.positiveDuration(field(path, "timestep_runoff_wet_s"), value.timestep_runoff_wet_s);
    rules.positiveDuration(field(path, "timestep_runoff_dry_s"), value.timestep_runoff_dry_s);
    if (value.timestep_runoff_dry_s < value.timestep_runoff_wet_s)
        rules.issue(field(path, "timestep_runoff_dry_s"), QStringLiteral("must not be below the wet weather time step"));

    rules.positive(field(path, "timestep_routing_s"), value.timestep_routing_s);
    if (value.timestep_routing_s > static_cast<double>(value.timestep_report_s))
        rules.issue(field(path, "timestep_routing_s"), QStringLiteral("must not exceed the reporting time step"));
    rules.positive(field(path, "timestep_routing_minimum_s"), value.timestep_routing_minimum_s);
    if (value.timestep_routing_minimum_s > value.timestep_routing_s)
        rules.issue(field(path, "timestep_routing_minimum_s"), QStringLiteral("must not exceed the routing time step"));
    rules.positive(field(path, "maximum_courant_number"), value.maximum_courant_number);
    rules.integerAtLeast(field(path, "maximum_trials"), value.maximum_trials, 1);
    rules.positive(field(path, "maximum_head_error_m"), value.maximum_head_error_m);
    rules.positive(field(path, "minimum_node_surface_area_m2"), value.minimum_node_surface_area_m2);
}
} // namespace detail

ModelValidationReport validateDrainageSimulationSetup(const DrainageSimulationSetup &setup)
{
    ModelValidationReport report = detail::tracedEntityReport("drainage_setup", setup);
    if (setup.uuid.isNull())
        report.issues.append({QStringLiteral("drainage_setup.uuid"), QStringLiteral("Setup UUID is required"), QUuid()});
    return report;
}

} // namespace aowis::model
