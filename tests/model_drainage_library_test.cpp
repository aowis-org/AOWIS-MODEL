// Links AOWIS::ModelDrainage (and through it AOWIS::ModelCore) only.
#include <aowis/model/edit/hydraulic_drainage_root_edit.h>
#include <aowis/model/serialization/model_codec_drainage.h>
#include <aowis/model/serialization/model_field_merge_drainage.h>
#include <aowis/model/serialization/model_validation_drainage.h>
#include <aowis/model/uuid.h>

#include <iostream>

using namespace aowis::model;

namespace
{
bool require(bool condition, const char *message)
{
    if (!condition)
        std::cerr << "FAILED: " << message << '\n';
    return condition;
}

// Exactly one problem, at the field, and traceable to the entity.
bool singleIssue(const ModelValidationReport &report, const QUuid &entity_uuid, const char *field)
{
    return report.issues.size() == 1 && report.issues.first().entity_uuid == entity_uuid &&
           report.issues.first().path.endsWith(QLatin1Char('.') + QLatin1String(field));
}

template<typename T> bool roundTrips(const T &value)
{
    const QByteArray bytes = ModelCodec<T>::encode(value);
    const std::optional<T> decoded = ModelCodec<T>::decode(bytes);
    return !bytes.isEmpty() && decoded && ModelCodec<T>::encode(*decoded) == bytes &&
           !ModelCodec<T>::decode(bytes.left(bytes.size() - 1));
}

// A change on one side is taken, different changes of one field conflict.
template<typename T> bool merges(const T &base, const char *kind)
{
    T left = base;
    left.id = QStringLiteral("left");
    T right = base;
    const QByteArray base_bytes = ModelCodec<T>::encode(base);
    const std::optional<ModelFieldMerge> merged = mergeDrainageModelFields(base.uuid,
        QLatin1String(kind), base_bytes, ModelCodec<T>::encode(left), ModelCodec<T>::encode(right));
    right.id = QStringLiteral("right");
    const std::optional<ModelFieldMerge> conflict = mergeDrainageModelFields(base.uuid,
        QLatin1String(kind), base_bytes, ModelCodec<T>::encode(left), ModelCodec<T>::encode(right));
    return merged && merged->content == ModelCodec<T>::encode(left) &&
           conflict && conflict->conflicting_fields == QStringList{QStringLiteral("id")};
}

// Storage tank -> conduit -> manhole -> conduit -> outfall, with a pump, a weir
// and an orifice from the tank to the manhole.
NetworkHydraulicDrainage sampleNetwork()
{
    NetworkHydraulicDrainage network;
    network.uuid = createUuidV7();
    network.title = QStringLiteral("Sample");

    DrainageCurveStorageArea area_curve;
    area_curve.uuid = createUuidV7();
    area_curve.points = {{0.0, 40.0}, {2.0, 60.0}};
    network.curves_storage_area = {area_curve};
    DrainageCurvePumpHead head_curve;
    head_curve.uuid = createUuidV7();
    head_curve.points = {{0.0, 12.0}, {90.0, 8.0}, {180.0, 0.0}};
    network.curves_pump_head = {head_curve};
    DrainageCurvePumpDepth depth_curve;
    depth_curve.uuid = createUuidV7();
    depth_curve.points = {{0.5, 36.0}, {1.5, 72.0}};
    network.curves_pump_depth = {depth_curve};

    DrainageNodeManhole manhole;
    manhole.uuid = createUuidV7();
    manhole.coordinate_wgs84 = {10.0, 50.0, std::nullopt};
    manhole.invert_elevation_m = -1.5;
    manhole.structure_depth_m = 3.0;
    manhole.ponded_area_m2 = 25.0;
    network.nodes_manholes = {manhole};
    DrainageNodeOutfall outfall;
    outfall.uuid = createUuidV7();
    outfall.boundary_type = DrainageNodeOutfallBoundaryType::FixedHead;
    outfall.boundary_hydraulic_head_m = -2.0;
    outfall.has_flap_gate = true;
    network.nodes_outfalls = {outfall};
    DrainageNodeStorage storage;
    storage.uuid = createUuidV7();
    storage.structure_depth_m = 2.0;
    storage.geometry_input_type = DrainageNodeStorageGeometryInputType::AreaCurve;
    storage.area_curve_uuid = area_curve.uuid;
    network.nodes_storages = {storage};

    DrainageLinkConduit upper;
    upper.uuid = createUuidV7();
    upper.node_uuid_from = storage.uuid;
    upper.node_uuid_to = manhole.uuid;
    upper.vertices = {{10.0, 50.1, 3.5}};
    upper.length_measured_m = 48.2;
    upper.diameter_mm = 300.0;
    DrainageLinkConduit lower;
    lower.uuid = createUuidV7();
    lower.node_uuid_from = manhole.uuid;
    lower.node_uuid_to = outfall.uuid;
    lower.shape = DrainageLinkConduitShape::Egg;
    lower.cross_section_height_m = 1.2;
    network.links_conduits = {upper, lower};
    DrainageLinkPump pump;
    pump.uuid = createUuidV7();
    pump.node_uuid_from = storage.uuid;
    pump.node_uuid_to = manhole.uuid;
    pump.head_curve_uuid = head_curve.uuid;
    pump.depth_curve_uuid = depth_curve.uuid;
    pump.startup_water_depth_m = 1.0;
    pump.shutoff_water_depth_m = 0.2;
    network.links_pumps = {pump};
    DrainageLinkWeir weir;
    weir.uuid = createUuidV7();
    weir.node_uuid_from = storage.uuid;
    weir.node_uuid_to = manhole.uuid;
    weir.type = DrainageLinkWeirType::VNotch;
    weir.cross_section_height_m = 0.5;
    weir.cross_section_width_m = 1.0;
    network.links_weirs = {weir};
    DrainageLinkOrifice orifice;
    orifice.uuid = createUuidV7();
    orifice.node_uuid_from = storage.uuid;
    orifice.node_uuid_to = manhole.uuid;
    orifice.shape = DrainageLinkOrificeShape::Rectangular;
    network.links_orifices = {orifice};
    return network;
}
} // namespace

int main()
{
    bool passed = true;
    const NetworkHydraulicDrainage network = sampleNetwork();
    const DrainageNodeManhole manhole = network.nodes_manholes.first();
    const DrainageLinkConduit conduit = network.links_conduits.first();
    const DrainageLinkPump pump = network.links_pumps.first();
    const DrainageLinkWeir weir = network.links_weirs.first();

    passed &= require(validateHydraulicDrainageNetwork(network).valid(), "sample network is valid");
    passed &= require(hydraulicDrainageNodeUuids(network).size() == 3, "node UUIDs");

    // Codec
    passed &= require(roundTrips(network), "network round trip");
    passed &= require(roundTrips(manhole) && roundTrips(network.nodes_outfalls.first()) &&
                      roundTrips(network.nodes_storages.first()) && roundTrips(conduit) && roundTrips(pump) &&
                      roundTrips(weir) && roundTrips(network.links_orifices.first()) &&
                      roundTrips(network.curves_storage_area.first()) && roundTrips(network.curves_pump_head.first()) &&
                      roundTrips(network.curves_pump_depth.first()), "entity round trips");
    NetworkHydraulicDrainage reversed = network;
    reversed.links_conduits = {network.links_conduits.last(), network.links_conduits.first()};
    passed &= require(ModelCodec<NetworkHydraulicDrainage>::encode(reversed) ==
                      ModelCodec<NetworkHydraulicDrainage>::encode(network), "collections are sets");
    sortHydraulicDrainageCollections(reversed);
    passed &= require(canonicalUuidLess(reversed.links_conduits.first().uuid, reversed.links_conduits.last().uuid),
                      "canonical order");
    DrainageLinkConduit undeclared = conduit;
    undeclared.shape = static_cast<DrainageLinkConduitShape>(99);
    passed &= require(ModelCodec<DrainageLinkConduit>::encode(undeclared).isEmpty(), "undeclared shape");

    // Merge
    passed &= require(merges(network.curves_storage_area.first(), "drainage.curve_storage_area") &&
                      merges(network.curves_pump_head.first(), "drainage.curve_pump_head") &&
                      merges(network.curves_pump_depth.first(), "drainage.curve_pump_depth") &&
                      merges(manhole, "drainage.manhole") &&
                      merges(network.nodes_outfalls.first(), "drainage.outfall") &&
                      merges(network.nodes_storages.first(), "drainage.storage") &&
                      merges(conduit, "drainage.conduit") && merges(pump, "drainage.pump") &&
                      merges(weir, "drainage.weir") &&
                      merges(network.links_orifices.first(), "drainage.orifice"), "entity field merges");
    DrainageNodeManhole left = manhole;
    left.structure_depth_m = 3.5;
    DrainageNodeManhole right = manhole;
    right.metadata.comment = QStringLiteral("cracked");
    const std::optional<ModelFieldMerge> merged = mergeDrainageModelFields(manhole.uuid,
        QStringLiteral("drainage.manhole"), ModelCodec<DrainageNodeManhole>::encode(manhole),
        ModelCodec<DrainageNodeManhole>::encode(left), ModelCodec<DrainageNodeManhole>::encode(right));
    const std::optional<DrainageNodeManhole> both =
        merged ? ModelCodec<DrainageNodeManhole>::decode(merged->content) : std::nullopt;
    passed &= require(both && both->structure_depth_m == 3.5 &&
                      both->metadata.comment == QStringLiteral("cracked"), "changes of both sides combine");

    const QByteArray root = hydraulicDrainageRootImage(network);
    NetworkHydraulicDrainage renamed = network;
    renamed.title = QStringLiteral("Renamed");
    const std::optional<ModelFieldMerge> root_merge = mergeDrainageModelFields(network.uuid,
        QStringLiteral("drainage.network_root"), root, root, hydraulicDrainageRootImage(renamed));
    const std::optional<NetworkHydraulicDrainage> root_result =
        root_merge ? decodeHydraulicDrainageRootImage(root_merge->content) : std::nullopt;
    NetworkHydraulicDrainage applied = network;
    passed &= require(root_result && applyHydraulicDrainageRootMetadata(applied, *root_result) &&
                      applied.title == QStringLiteral("Renamed") && applied.links_conduits.size() == 2,
                      "root merge keeps the entities");
    const QByteArray complete = ModelCodec<NetworkHydraulicDrainage>::encode(network);
    passed &= require(!mergeDrainageModelFields(network.uuid, QStringLiteral("drainage.network_root"),
                                                complete, complete, complete), "no merge of a complete network");
    passed &= require(!mergeDrainageModelFields(network.uuid, QStringLiteral("hydraulic.network_root"),
                                                root, root, root), "drainage merges no distribution kind");

    // Validation names the entity.
    NetworkHydraulicDrainage broken = network;
    broken.links_conduits[1].node_uuid_to = pump.uuid;
    passed &= require(singleIssue(validateHydraulicDrainageNetwork(broken), broken.links_conduits[1].uuid,
                                  "node_uuid_to"), "conduit ending at a pump");
    broken = network;
    broken.links_weirs[0].node_uuid_to = weir.node_uuid_from;
    passed &= require(singleIssue(validateHydraulicDrainageNetwork(broken), weir.uuid, "node_uuid_to"),
                      "link connecting a node to itself");
    broken = network;
    broken.links_pumps[0].head_curve_uuid = pump.depth_curve_uuid;
    passed &= require(singleIssue(validateHydraulicDrainageNetwork(broken), pump.uuid, "head_curve_uuid"),
                      "curve of the wrong type");
    broken = network;
    broken.nodes_outfalls[0].uuid = conduit.uuid;
    bool duplicate = false;
    for (const ModelValidationIssue &found : validateHydraulicDrainageNetwork(broken).issues)
        duplicate |= found.entity_uuid == conduit.uuid && found.description == QStringLiteral("Duplicate UUID");
    passed &= require(duplicate, "UUID shared by an outfall and a conduit");
    broken = network;
    broken.nodes_manholes[0].coordinate_wgs84.latitude_deg = 91.0;
    passed &= require(singleIssue(validateHydraulicDrainageNetwork(broken), manhole.uuid,
                                  "coordinate_wgs84.latitude_deg"), "value rules are part of the network validation");
    broken = network;
    broken.uuid = QUuid();
    passed &= require(singleIssue(validateHydraulicDrainageNetwork(broken), QUuid(), "uuid"), "network UUID");

    // Value rules
    passed &= require(validateDrainageEntityValues(DrainageNodeManhole{}).valid() &&
                      validateDrainageEntityValues(DrainageNodeStorage{}).valid() &&
                      validateDrainageEntityValues(DrainageLinkConduit{}).valid() &&
                      validateDrainageEntityValues(DrainageLinkPump{}).valid() &&
                      validateDrainageEntityValues(DrainageLinkWeir{}).valid() &&
                      validateDrainageEntityValues(DrainageLinkOrifice{}).valid(), "new drafts are valid");
    DrainageNodeManhole deep = manhole;
    deep.surcharge_depth_m = 1.0;
    deep.initial_water_depth_m = 4.0;
    passed &= require(validateDrainageEntityValues(deep).valid(), "surcharged at the start");
    deep.initial_water_depth_m = 4.1;
    passed &= require(singleIssue(validateDrainageEntityValues(deep), manhole.uuid, "initial_water_depth_m"),
                      "initial depth above the surcharge depth");
    DrainageLinkPump inverted = pump;
    inverted.shutoff_water_depth_m = 1.0;
    passed &= require(singleIssue(validateDrainageEntityValues(inverted), pump.uuid, "startup_water_depth_m"),
                      "pump starting and stopping at the same depth");
    DrainageLinkConduit invalid = conduit;
    invalid.barrel_count = 0;
    passed &= require(singleIssue(validateDrainageEntityValues(invalid), conduit.uuid, "barrel_count"), "no barrel");
    invalid = conduit;
    invalid.invert_offset_to_m = -0.1;
    passed &= require(singleIssue(validateDrainageEntityValues(invalid), conduit.uuid, "invert_offset_to_m"),
                      "conduit below the node");
    DrainageLinkWeir contracted = weir;
    contracted.end_contraction_count = 3;
    passed &= require(singleIssue(validateDrainageEntityValues(contracted), weir.uuid, "end_contraction_count"),
                      "three end contractions");
    DrainageLinkOrifice closed = network.links_orifices.first();
    closed.orifice_discharge_coefficient = 0.0;
    passed &= require(singleIssue(validateDrainageEntityValues(closed), closed.uuid,
                                  "orifice_discharge_coefficient"), "orifice coefficient 0");
    DrainageCurveStorageArea unordered = network.curves_storage_area.first();
    unordered.points[1].water_depth_m = 0.0;
    passed &= require(singleIssue(validateDrainageEntityValues(unordered), unordered.uuid, "points[1]"),
                      "unordered curve");
    return passed ? 0 : 1;
}
