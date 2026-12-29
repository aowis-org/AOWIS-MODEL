// Physical value rules of the hydrology structs; see docs/model-value-rules.md
// and src/distribution/model_value_validation.cpp for the principle.
#include "../core/model_entity_validation_internal.h"

#include <aowis/model/serialization/model_validation_hydrology.h>

namespace aowis::model
{
namespace detail
{
void check(Rules &rules, const QString &path, const HydrologyRainSeriesPoint &value)
{
    rules.unbounded(field(path, "start_offset_s"), value.start_offset_s);
    rules.atLeast(field(path, "rainfall_intensity_mm_per_h"), value.rainfall_intensity_mm_per_h, 0.0);
}

void check(Rules &rules, const QString &path, const HydrologyRainSeries &value)
{
    if (value.value_kind != ValueKind::Specified && value.value_kind != ValueKind::Measured)
        rules.issue(field(path, "value_kind"), QStringLiteral("must be specified or measured"));
    rules.timestampUtc(field(path, "start_utc"), value.start_utc);
    rules.timeZoneName(field(path, "time_zone_iana"), value.time_zone_iana);
    rules.positiveDuration(field(path, "recording_interval_s"), value.recording_interval_s);
    for (qsizetype index = 0; index < value.points.size(); ++index)
        check(rules, item(path, "points", index), value.points[index]);
    // Overlapping intervals would count rain twice.
    for (qsizetype index = 1; index < value.points.size(); ++index)
    {
        const quint64 previous = value.points[index - 1].start_offset_s;
        const quint64 current = value.points[index].start_offset_s;
        if (current <= previous || current - previous < value.recording_interval_s)
            rules.issue(item(path, "points", index),
                        QStringLiteral("must start at least one recording interval after the previous point"));
    }
}

void check(Rules &rules, const QString &path, const HydrologyRainGauge &value)
{
    check(rules, field(path, "coordinate_wgs84"), value.coordinate_wgs84);
}

void check(Rules &rules, const QString &path, const HydrologyInfiltration &value)
{
    rules.atLeast(field(path, "maximum_infiltration_rate_mm_per_h"), value.maximum_infiltration_rate_mm_per_h, 0.0);
    rules.atLeast(field(path, "minimum_infiltration_rate_mm_per_h"), value.minimum_infiltration_rate_mm_per_h, 0.0);
    if (value.minimum_infiltration_rate_mm_per_h > value.maximum_infiltration_rate_mm_per_h)
        rules.issue(field(path, "minimum_infiltration_rate_mm_per_h"),
                    QStringLiteral("must not exceed the maximum infiltration rate"));
    rules.atLeast(field(path, "infiltration_decay_coefficient_per_h"), value.infiltration_decay_coefficient_per_h, 0.0);
    rules.atLeast(field(path, "maximum_infiltration_depth_mm"), value.maximum_infiltration_depth_mm, 0.0);
    rules.atLeast(field(path, "soil_suction_head_mm"), value.soil_suction_head_mm, 0.0);
    rules.atLeast(field(path, "saturated_hydraulic_conductivity_mm_per_h"),
                  value.saturated_hydraulic_conductivity_mm_per_h, 0.0);
    rules.between(field(path, "soil_moisture_deficit"), value.soil_moisture_deficit, 0.0, 1.0);
    rules.positiveAtMost(field(path, "curve_number"), value.curve_number, 100.0);
    rules.positiveDuration(field(path, "soil_drying_time_s"), value.soil_drying_time_s);
}

void check(Rules &rules, const QString &path, const HydrologySubcatchment &value)
{
    for (qsizetype index = 0; index < value.boundary_vertices.size(); ++index)
        check(rules, item(path, "boundary_vertices", index), value.boundary_vertices[index]);
    if (!value.boundary_vertices.isEmpty() && value.boundary_vertices.size() < 3)
        rules.issue(field(path, "boundary_vertices"), QStringLiteral("a polygon needs at least 3 vertices"));
    rules.atLeast(field(path, "catchment_area_calculated_m2"), value.catchment_area_calculated_m2, 0.0);
    rules.positive(field(path, "catchment_area_measured_m2"), value.catchment_area_measured_m2);
    rules.atLeast(field(path, "catchment_width_m"), value.catchment_width_m, 0.0);
    rules.atLeast(field(path, "surface_slope_percent"), value.surface_slope_percent, 0.0);
    rules.between(field(path, "impervious_area_percent"), value.impervious_area_percent, 0.0, 100.0);
    rules.between(field(path, "zero_depression_storage_percent"), value.zero_depression_storage_percent, 0.0, 100.0);
    rules.positive(field(path, "overland_flow_roughness_impervious"), value.overland_flow_roughness_impervious);
    rules.positive(field(path, "overland_flow_roughness_pervious"), value.overland_flow_roughness_pervious);
    rules.atLeast(field(path, "depression_storage_depth_impervious_mm"),
                  value.depression_storage_depth_impervious_mm, 0.0);
    rules.atLeast(field(path, "depression_storage_depth_pervious_mm"),
                  value.depression_storage_depth_pervious_mm, 0.0);
    rules.between(field(path, "internally_routed_runoff_percent"), value.internally_routed_runoff_percent, 0.0, 100.0);
    check(rules, field(path, "infiltration"), value.infiltration);
}

void check(Rules &rules, const QString &path, const HydrologyCatchment &value)
{
    if (value.uuid.isNull())
        rules.issue(field(path, "uuid"), QStringLiteral("Catchment UUID is required"));
    checkTracedEntities(rules, "rain_series", value.rain_series);
    checkTracedEntities(rules, "rain_gauge", value.rain_gauges);
    checkTracedEntities(rules, "subcatchment", value.subcatchments);
}
} // namespace detail

ModelValidationReport validateHydrologyCatchment(const HydrologyCatchment &catchment)
{
    ModelValidationReport report;
    detail::Rules rules(report);
    detail::ReferenceRules references(rules);
    const QSet<QUuid> series = references.registerEntities("rain_series", catchment.rain_series);
    const QSet<QUuid> gauges = references.registerEntities("rain_gauge", catchment.rain_gauges);
    const QSet<QUuid> subcatchments = references.registerEntities("subcatchment", catchment.subcatchments);

    for (const HydrologyRainGauge &gauge : catchment.rain_gauges)
        references.reference("rain_gauge", gauge, gauge.rain_series_uuid, "rain_series_uuid", series);
    for (const HydrologySubcatchment &subcatchment : catchment.subcatchments)
    {
        references.reference("subcatchment", subcatchment, subcatchment.rain_gauge_uuid, "rain_gauge_uuid", gauges);
        references.reference("subcatchment", subcatchment, subcatchment.outlet_subcatchment_uuid,
                             "outlet_subcatchment_uuid", subcatchments);
        if (!subcatchment.uuid.isNull() && subcatchment.outlet_subcatchment_uuid == subcatchment.uuid)
            references.issue("subcatchment", subcatchment, "outlet_subcatchment_uuid",
                             QStringLiteral("must not be the subcatchment itself"));
    }

    detail::check(rules, QStringLiteral("catchment"), catchment);
    return report;
}

ModelValidationReport validateHydrologyOutletNodes(const HydrologyCatchment &catchment,
    const QUuid &drainage_network_uuid, const QSet<QUuid> &drainage_node_uuids)
{
    ModelValidationReport report;
    detail::Rules rules(report);
    if (catchment.drainage_network_uuid != drainage_network_uuid)
    {
        rules.issue(QStringLiteral("catchment.drainage_network_uuid"),
                    QStringLiteral("The catchment belongs to another drainage network"));
        return report;
    }
    detail::ReferenceRules references(rules);
    for (const HydrologySubcatchment &subcatchment : catchment.subcatchments)
        references.reference("subcatchment", subcatchment, subcatchment.outlet_node_uuid,
                             "outlet_node_uuid", drainage_node_uuids);
    return report;
}

ModelValidationReport validateHydrologyEntityValues(const HydrologyRainSeries &entity)
{ return detail::tracedEntityReport("rain_series", entity); }
ModelValidationReport validateHydrologyEntityValues(const HydrologyRainGauge &entity)
{ return detail::tracedEntityReport("rain_gauge", entity); }
ModelValidationReport validateHydrologyEntityValues(const HydrologySubcatchment &entity)
{ return detail::tracedEntityReport("subcatchment", entity); }

} // namespace aowis::model
