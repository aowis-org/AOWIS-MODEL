// Physical value rules of the drainage structs; see docs/model-value-rules.md
// and src/distribution/model_value_validation.cpp for the principle.
#include "../core/model_entity_validation_internal.h"

#include <aowis/model/serialization/model_validation_drainage.h>

namespace aowis::model
{
namespace detail
{
void check(Rules &rules, const QString &path, const DrainageCurveStorageAreaPoint &value)
{
    rules.atLeast(field(path, "water_depth_m"), value.water_depth_m, 0.0);
    rules.atLeast(field(path, "surface_area_m2"), value.surface_area_m2, 0.0);
}

void check(Rules &rules, const QString &path, const DrainageCurveStorageArea &value)
{
    for (qsizetype index = 0; index < value.points.size(); ++index)
        check(rules, item(path, "points", index), value.points[index]);
    increasing<DrainageCurveStorageAreaPoint>(rules, path, value.points,
        [](const DrainageCurveStorageAreaPoint &point) { return point.water_depth_m; });
}

void check(Rules &rules, const QString &path, const DrainageCurvePumpHeadPoint &value)
{
    rules.atLeast(field(path, "flow_m3_per_h"), value.flow_m3_per_h, 0.0);
    rules.atLeast(field(path, "head_gain_m"), value.head_gain_m, 0.0);
}

void check(Rules &rules, const QString &path, const DrainageCurvePumpHead &value)
{
    for (qsizetype index = 0; index < value.points.size(); ++index)
        check(rules, item(path, "points", index), value.points[index]);
    increasing<DrainageCurvePumpHeadPoint>(rules, path, value.points,
        [](const DrainageCurvePumpHeadPoint &point) { return point.flow_m3_per_h; });
}

void check(Rules &rules, const QString &path, const DrainageCurvePumpDepthPoint &value)
{
    rules.atLeast(field(path, "water_depth_m"), value.water_depth_m, 0.0);
    rules.atLeast(field(path, "flow_m3_per_h"), value.flow_m3_per_h, 0.0);
}

void check(Rules &rules, const QString &path, const DrainageCurvePumpDepth &value)
{
    for (qsizetype index = 0; index < value.points.size(); ++index)
        check(rules, item(path, "points", index), value.points[index]);
    increasing<DrainageCurvePumpDepthPoint>(rules, path, value.points,
        [](const DrainageCurvePumpDepthPoint &point) { return point.water_depth_m; });
}

namespace
{
// A structure depth of 0 is not set yet and limits nothing.
void checkInitialDepth(Rules &rules, const QString &path, double initial, double structure, double surcharge)
{
    if (structure > 0.0 && initial > structure + surcharge)
        rules.issue(field(path, "initial_water_depth_m"),
                    QStringLiteral("must not exceed structure depth plus surcharge depth"));
}
} // namespace

void check(Rules &rules, const QString &path, const DrainageNodeManhole &value)
{
    check(rules, field(path, "coordinate_wgs84"), value.coordinate_wgs84);
    rules.finite(field(path, "invert_elevation_m"), value.invert_elevation_m);
    rules.atLeast(field(path, "structure_depth_m"), value.structure_depth_m, 0.0);
    rules.atLeast(field(path, "initial_water_depth_m"), value.initial_water_depth_m, 0.0);
    rules.atLeast(field(path, "surcharge_depth_m"), value.surcharge_depth_m, 0.0);
    rules.atLeast(field(path, "ponded_area_m2"), value.ponded_area_m2, 0.0);
    checkInitialDepth(rules, path, value.initial_water_depth_m, value.structure_depth_m, value.surcharge_depth_m);
}

void check(Rules &rules, const QString &path, const DrainageNodeOutfall &value)
{
    check(rules, field(path, "coordinate_wgs84"), value.coordinate_wgs84);
    rules.finite(field(path, "invert_elevation_m"), value.invert_elevation_m);
    // May lie below the invert: the outfall is then free.
    rules.finite(field(path, "boundary_hydraulic_head_m"), value.boundary_hydraulic_head_m);
}

void check(Rules &rules, const QString &path, const DrainageNodeStorage &value)
{
    check(rules, field(path, "coordinate_wgs84"), value.coordinate_wgs84);
    rules.finite(field(path, "invert_elevation_m"), value.invert_elevation_m);
    rules.atLeast(field(path, "structure_depth_m"), value.structure_depth_m, 0.0);
    rules.atLeast(field(path, "initial_water_depth_m"), value.initial_water_depth_m, 0.0);
    rules.atLeast(field(path, "surcharge_depth_m"), value.surcharge_depth_m, 0.0);
    rules.atLeast(field(path, "surface_area_m2"), value.surface_area_m2, 0.0);
    checkInitialDepth(rules, path, value.initial_water_depth_m, value.structure_depth_m, value.surcharge_depth_m);
}

void check(Rules &rules, const QString &path, const DrainageLinkConduit &value)
{
    for (qsizetype index = 0; index < value.vertices.size(); ++index)
        check(rules, item(path, "vertices", index), value.vertices[index]);
    rules.atLeast(field(path, "length_calculated_m"), value.length_calculated_m, 0.0);
    rules.positive(field(path, "length_measured_m"), value.length_measured_m);
    rules.atLeast(field(path, "diameter_mm"), value.diameter_mm, 0.0);
    rules.atLeast(field(path, "cross_section_height_m"), value.cross_section_height_m, 0.0);
    rules.atLeast(field(path, "cross_section_width_m"), value.cross_section_width_m, 0.0);
    rules.integerAtLeast(field(path, "barrel_count"), value.barrel_count, 1);
    rules.positive(field(path, "roughness_chezy_manning"), value.roughness_chezy_manning);
    // The invert of a node is its lowest point, so no conduit lies below it.
    rules.atLeast(field(path, "invert_offset_from_m"), value.invert_offset_from_m, 0.0);
    rules.atLeast(field(path, "invert_offset_to_m"), value.invert_offset_to_m, 0.0);
    rules.atLeast(field(path, "minor_loss_coefficient_entry"), value.minor_loss_coefficient_entry, 0.0);
    rules.atLeast(field(path, "minor_loss_coefficient_exit"), value.minor_loss_coefficient_exit, 0.0);
    rules.atLeast(field(path, "minor_loss_coefficient_average"), value.minor_loss_coefficient_average, 0.0);
}

void check(Rules &rules, const QString &path, const DrainageLinkPump &value)
{
    for (qsizetype index = 0; index < value.vertices.size(); ++index)
        check(rules, item(path, "vertices", index), value.vertices[index]);
    rules.atLeast(field(path, "startup_water_depth_m"), value.startup_water_depth_m, 0.0);
    rules.atLeast(field(path, "shutoff_water_depth_m"), value.shutoff_water_depth_m, 0.0);
    if (value.startup_water_depth_m && value.shutoff_water_depth_m &&
        *value.startup_water_depth_m <= *value.shutoff_water_depth_m)
        rules.issue(field(path, "startup_water_depth_m"),
                    QStringLiteral("must be greater than the shutoff depth"));
}

void check(Rules &rules, const QString &path, const DrainageLinkWeir &value)
{
    for (qsizetype index = 0; index < value.vertices.size(); ++index)
        check(rules, item(path, "vertices", index), value.vertices[index]);
    rules.atLeast(field(path, "crest_offset_m"), value.crest_offset_m, 0.0);
    rules.atLeast(field(path, "cross_section_height_m"), value.cross_section_height_m, 0.0);
    rules.atLeast(field(path, "cross_section_width_m"), value.cross_section_width_m, 0.0);
    rules.positive(field(path, "weir_discharge_coefficient"), value.weir_discharge_coefficient);
    rules.integerBetween(field(path, "end_contraction_count"), value.end_contraction_count, 0, 2);
}

void check(Rules &rules, const QString &path, const DrainageLinkOrifice &value)
{
    for (qsizetype index = 0; index < value.vertices.size(); ++index)
        check(rules, item(path, "vertices", index), value.vertices[index]);
    rules.atLeast(field(path, "diameter_mm"), value.diameter_mm, 0.0);
    rules.atLeast(field(path, "cross_section_height_m"), value.cross_section_height_m, 0.0);
    rules.atLeast(field(path, "cross_section_width_m"), value.cross_section_width_m, 0.0);
    rules.atLeast(field(path, "crest_offset_m"), value.crest_offset_m, 0.0);
    rules.positive(field(path, "orifice_discharge_coefficient"), value.orifice_discharge_coefficient);
}

void check(Rules &rules, const QString &path, const NetworkHydraulicDrainage &value)
{
    if (value.uuid.isNull())
        rules.issue(field(path, "uuid"), QStringLiteral("Network UUID is required"));
    checkTracedEntities(rules, "curve_storage_area", value.curves_storage_area);
    checkTracedEntities(rules, "curve_pump_head", value.curves_pump_head);
    checkTracedEntities(rules, "curve_pump_depth", value.curves_pump_depth);
    checkTracedEntities(rules, "manhole", value.nodes_manholes);
    checkTracedEntities(rules, "outfall", value.nodes_outfalls);
    checkTracedEntities(rules, "storage", value.nodes_storages);
    checkTracedEntities(rules, "conduit", value.links_conduits);
    checkTracedEntities(rules, "pump", value.links_pumps);
    checkTracedEntities(rules, "weir", value.links_weirs);
    checkTracedEntities(rules, "orifice", value.links_orifices);
}

namespace
{
template<typename T>
void checkEndpoints(ReferenceRules &references, const char *kind, const T &link, const QSet<QUuid> &nodes)
{
    references.reference(kind, link, link.node_uuid_from, "node_uuid_from", nodes);
    references.reference(kind, link, link.node_uuid_to, "node_uuid_to", nodes);
    if (!link.node_uuid_from.isNull() && link.node_uuid_from == link.node_uuid_to)
        references.issue(kind, link, "node_uuid_to", QStringLiteral("must not be the from-node"));
}
} // namespace
} // namespace detail

QSet<QUuid> hydraulicDrainageNodeUuids(const NetworkHydraulicDrainage &network)
{
    QSet<QUuid> nodes;
    for (const DrainageNodeManhole &node : network.nodes_manholes)
        nodes.insert(node.uuid);
    for (const DrainageNodeOutfall &node : network.nodes_outfalls)
        nodes.insert(node.uuid);
    for (const DrainageNodeStorage &node : network.nodes_storages)
        nodes.insert(node.uuid);
    return nodes;
}

ModelValidationReport validateHydraulicDrainageNetwork(const NetworkHydraulicDrainage &network)
{
    ModelValidationReport report;
    detail::Rules rules(report);
    detail::ReferenceRules references(rules);
    const QSet<QUuid> area_curves = references.registerEntities("curve_storage_area", network.curves_storage_area);
    const QSet<QUuid> head_curves = references.registerEntities("curve_pump_head", network.curves_pump_head);
    const QSet<QUuid> depth_curves = references.registerEntities("curve_pump_depth", network.curves_pump_depth);
    references.registerEntities("manhole", network.nodes_manholes);
    references.registerEntities("outfall", network.nodes_outfalls);
    references.registerEntities("storage", network.nodes_storages);
    references.registerEntities("conduit", network.links_conduits);
    references.registerEntities("pump", network.links_pumps);
    references.registerEntities("weir", network.links_weirs);
    references.registerEntities("orifice", network.links_orifices);

    const QSet<QUuid> nodes = hydraulicDrainageNodeUuids(network);
    for (const DrainageNodeStorage &storage : network.nodes_storages)
        references.reference("storage", storage, storage.area_curve_uuid, "area_curve_uuid", area_curves);
    for (const DrainageLinkConduit &conduit : network.links_conduits)
        detail::checkEndpoints(references, "conduit", conduit, nodes);
    for (const DrainageLinkPump &pump : network.links_pumps)
    {
        detail::checkEndpoints(references, "pump", pump, nodes);
        references.reference("pump", pump, pump.head_curve_uuid, "head_curve_uuid", head_curves);
        references.reference("pump", pump, pump.depth_curve_uuid, "depth_curve_uuid", depth_curves);
    }
    for (const DrainageLinkWeir &weir : network.links_weirs)
        detail::checkEndpoints(references, "weir", weir, nodes);
    for (const DrainageLinkOrifice &orifice : network.links_orifices)
        detail::checkEndpoints(references, "orifice", orifice, nodes);

    detail::check(rules, QStringLiteral("network"), network);
    return report;
}

ModelValidationReport validateDrainageEntityValues(const DrainageCurveStorageArea &entity)
{ return detail::tracedEntityReport("curve_storage_area", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageCurvePumpHead &entity)
{ return detail::tracedEntityReport("curve_pump_head", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageCurvePumpDepth &entity)
{ return detail::tracedEntityReport("curve_pump_depth", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageNodeManhole &entity)
{ return detail::tracedEntityReport("manhole", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageNodeOutfall &entity)
{ return detail::tracedEntityReport("outfall", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageNodeStorage &entity)
{ return detail::tracedEntityReport("storage", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageLinkConduit &entity)
{ return detail::tracedEntityReport("conduit", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageLinkPump &entity)
{ return detail::tracedEntityReport("pump", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageLinkWeir &entity)
{ return detail::tracedEntityReport("weir", entity); }
ModelValidationReport validateDrainageEntityValues(const DrainageLinkOrifice &entity)
{ return detail::tracedEntityReport("orifice", entity); }

} // namespace aowis::model
