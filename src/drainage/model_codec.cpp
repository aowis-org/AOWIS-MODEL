#include "../core/model_codec_internal.h"
#include "../core/model_field_merge_internal.h"

#include <aowis/model/edit/hydraulic_drainage_root_edit.h>
#include <aowis/model/serialization/model_codec_drainage.h>
#include <aowis/model/serialization/model_field_merge_drainage.h>

namespace aowis::model
{
namespace detail
{
// Declared enumerators of the persisted drainage enums (see
// model_codec_internal.h).
#include "drainage_enum_values.inc"

// Element types of the NetworkHydraulicDrainage entity collections, which are
// sets. These types occur in no other list of the Model.
template<> struct IsCanonicalSetMember<DrainageCurveStorageArea> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageCurvePumpHead> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageCurvePumpDepth> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageNodeManhole> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageNodeOutfall> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageNodeStorage> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageLinkConduit> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageLinkPump> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageLinkWeir> : std::true_type {};
template<> struct IsCanonicalSetMember<DrainageLinkOrifice> : std::true_type {};

void writeStruct(CodecStream &stream, const DrainageCurvePumpDepth &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.points);
    writeValue(stream, value.comment);
}
void readStruct(CodecStream &stream, DrainageCurvePumpDepth &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.points);
    readValue(stream, value.comment);
}

void writeStruct(CodecStream &stream, const DrainageCurvePumpDepthPoint &value)
{
    writeValue(stream, value.water_depth_m);
    writeValue(stream, value.flow_m3_per_h);
}
void readStruct(CodecStream &stream, DrainageCurvePumpDepthPoint &value)
{
    readValue(stream, value.water_depth_m);
    readValue(stream, value.flow_m3_per_h);
}

void writeStruct(CodecStream &stream, const DrainageCurvePumpHead &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.points);
    writeValue(stream, value.comment);
}
void readStruct(CodecStream &stream, DrainageCurvePumpHead &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.points);
    readValue(stream, value.comment);
}

void writeStruct(CodecStream &stream, const DrainageCurvePumpHeadPoint &value)
{
    writeValue(stream, value.flow_m3_per_h);
    writeValue(stream, value.head_gain_m);
}
void readStruct(CodecStream &stream, DrainageCurvePumpHeadPoint &value)
{
    readValue(stream, value.flow_m3_per_h);
    readValue(stream, value.head_gain_m);
}

void writeStruct(CodecStream &stream, const DrainageCurveStorageArea &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.points);
    writeValue(stream, value.comment);
}
void readStruct(CodecStream &stream, DrainageCurveStorageArea &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.points);
    readValue(stream, value.comment);
}

void writeStruct(CodecStream &stream, const DrainageCurveStorageAreaPoint &value)
{
    writeValue(stream, value.water_depth_m);
    writeValue(stream, value.surface_area_m2);
}
void readStruct(CodecStream &stream, DrainageCurveStorageAreaPoint &value)
{
    readValue(stream, value.water_depth_m);
    readValue(stream, value.surface_area_m2);
}

void writeStruct(CodecStream &stream, const DrainageLinkConduit &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.node_uuid_from);
    writeValue(stream, value.node_uuid_to);
    writeValue(stream, value.vertices);
    writeValue(stream, value.length_calculated_m);
    writeValue(stream, value.length_measured_m);
    writeValue(stream, value.shape);
    writeValue(stream, value.diameter_mm);
    writeValue(stream, value.cross_section_height_m);
    writeValue(stream, value.cross_section_width_m);
    writeValue(stream, value.barrel_count);
    writeValue(stream, value.roughness_chezy_manning);
    writeValue(stream, value.invert_offset_from_m);
    writeValue(stream, value.invert_offset_to_m);
    writeValue(stream, value.minor_loss_coefficient_entry);
    writeValue(stream, value.minor_loss_coefficient_exit);
    writeValue(stream, value.minor_loss_coefficient_average);
    writeValue(stream, value.has_flap_gate);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageLinkConduit &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.node_uuid_from);
    readValue(stream, value.node_uuid_to);
    readValue(stream, value.vertices);
    readValue(stream, value.length_calculated_m);
    readValue(stream, value.length_measured_m);
    readValue(stream, value.shape);
    readValue(stream, value.diameter_mm);
    readValue(stream, value.cross_section_height_m);
    readValue(stream, value.cross_section_width_m);
    readValue(stream, value.barrel_count);
    readValue(stream, value.roughness_chezy_manning);
    readValue(stream, value.invert_offset_from_m);
    readValue(stream, value.invert_offset_to_m);
    readValue(stream, value.minor_loss_coefficient_entry);
    readValue(stream, value.minor_loss_coefficient_exit);
    readValue(stream, value.minor_loss_coefficient_average);
    readValue(stream, value.has_flap_gate);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const DrainageLinkOrifice &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.node_uuid_from);
    writeValue(stream, value.node_uuid_to);
    writeValue(stream, value.vertices);
    writeValue(stream, value.position);
    writeValue(stream, value.shape);
    writeValue(stream, value.diameter_mm);
    writeValue(stream, value.cross_section_height_m);
    writeValue(stream, value.cross_section_width_m);
    writeValue(stream, value.crest_offset_m);
    writeValue(stream, value.orifice_discharge_coefficient);
    writeValue(stream, value.has_flap_gate);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageLinkOrifice &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.node_uuid_from);
    readValue(stream, value.node_uuid_to);
    readValue(stream, value.vertices);
    readValue(stream, value.position);
    readValue(stream, value.shape);
    readValue(stream, value.diameter_mm);
    readValue(stream, value.cross_section_height_m);
    readValue(stream, value.cross_section_width_m);
    readValue(stream, value.crest_offset_m);
    readValue(stream, value.orifice_discharge_coefficient);
    readValue(stream, value.has_flap_gate);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const DrainageLinkPump &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.node_uuid_from);
    writeValue(stream, value.node_uuid_to);
    writeValue(stream, value.vertices);
    writeValue(stream, value.definition_type);
    writeValue(stream, value.head_curve_uuid);
    writeValue(stream, value.depth_curve_uuid);
    writeValue(stream, value.initial_status);
    writeValue(stream, value.startup_water_depth_m);
    writeValue(stream, value.shutoff_water_depth_m);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageLinkPump &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.node_uuid_from);
    readValue(stream, value.node_uuid_to);
    readValue(stream, value.vertices);
    readValue(stream, value.definition_type);
    readValue(stream, value.head_curve_uuid);
    readValue(stream, value.depth_curve_uuid);
    readValue(stream, value.initial_status);
    readValue(stream, value.startup_water_depth_m);
    readValue(stream, value.shutoff_water_depth_m);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const DrainageLinkWeir &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.node_uuid_from);
    writeValue(stream, value.node_uuid_to);
    writeValue(stream, value.vertices);
    writeValue(stream, value.type);
    writeValue(stream, value.crest_offset_m);
    writeValue(stream, value.cross_section_height_m);
    writeValue(stream, value.cross_section_width_m);
    writeValue(stream, value.weir_discharge_coefficient);
    writeValue(stream, value.end_contraction_count);
    writeValue(stream, value.can_surcharge);
    writeValue(stream, value.has_flap_gate);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageLinkWeir &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.node_uuid_from);
    readValue(stream, value.node_uuid_to);
    readValue(stream, value.vertices);
    readValue(stream, value.type);
    readValue(stream, value.crest_offset_m);
    readValue(stream, value.cross_section_height_m);
    readValue(stream, value.cross_section_width_m);
    readValue(stream, value.weir_discharge_coefficient);
    readValue(stream, value.end_contraction_count);
    readValue(stream, value.can_surcharge);
    readValue(stream, value.has_flap_gate);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const DrainageNodeManhole &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.coordinate_wgs84);
    writeValue(stream, value.invert_elevation_m);
    writeValue(stream, value.structure_depth_m);
    writeValue(stream, value.initial_water_depth_m);
    writeValue(stream, value.surcharge_depth_m);
    writeValue(stream, value.ponded_area_m2);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageNodeManhole &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.coordinate_wgs84);
    readValue(stream, value.invert_elevation_m);
    readValue(stream, value.structure_depth_m);
    readValue(stream, value.initial_water_depth_m);
    readValue(stream, value.surcharge_depth_m);
    readValue(stream, value.ponded_area_m2);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const DrainageNodeOutfall &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.coordinate_wgs84);
    writeValue(stream, value.invert_elevation_m);
    writeValue(stream, value.boundary_type);
    writeValue(stream, value.boundary_hydraulic_head_m);
    writeValue(stream, value.has_flap_gate);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageNodeOutfall &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.coordinate_wgs84);
    readValue(stream, value.invert_elevation_m);
    readValue(stream, value.boundary_type);
    readValue(stream, value.boundary_hydraulic_head_m);
    readValue(stream, value.has_flap_gate);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const DrainageNodeStorage &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.coordinate_wgs84);
    writeValue(stream, value.invert_elevation_m);
    writeValue(stream, value.structure_depth_m);
    writeValue(stream, value.initial_water_depth_m);
    writeValue(stream, value.surcharge_depth_m);
    writeValue(stream, value.geometry_input_type);
    writeValue(stream, value.surface_area_m2);
    writeValue(stream, value.area_curve_uuid);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, DrainageNodeStorage &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.coordinate_wgs84);
    readValue(stream, value.invert_elevation_m);
    readValue(stream, value.structure_depth_m);
    readValue(stream, value.initial_water_depth_m);
    readValue(stream, value.surcharge_depth_m);
    readValue(stream, value.geometry_input_type);
    readValue(stream, value.surface_area_m2);
    readValue(stream, value.area_curve_uuid);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const NetworkHydraulicDrainage &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.title);
    writeValue(stream, value.curves_storage_area);
    writeValue(stream, value.curves_pump_head);
    writeValue(stream, value.curves_pump_depth);
    writeValue(stream, value.nodes_manholes);
    writeValue(stream, value.nodes_outfalls);
    writeValue(stream, value.nodes_storages);
    writeValue(stream, value.links_conduits);
    writeValue(stream, value.links_pumps);
    writeValue(stream, value.links_weirs);
    writeValue(stream, value.links_orifices);
}
void readStruct(CodecStream &stream, NetworkHydraulicDrainage &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.title);
    readValue(stream, value.curves_storage_area);
    readValue(stream, value.curves_pump_head);
    readValue(stream, value.curves_pump_depth);
    readValue(stream, value.nodes_manholes);
    readValue(stream, value.nodes_outfalls);
    readValue(stream, value.nodes_storages);
    readValue(stream, value.links_conduits);
    readValue(stream, value.links_pumps);
    readValue(stream, value.links_weirs);
    readValue(stream, value.links_orifices);
}

} // namespace detail

QByteArray ModelCodec<DrainageCurvePumpDepth>::encode(const DrainageCurvePumpDepth &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageCurvePumpDepth"));
}
std::optional<DrainageCurvePumpDepth> ModelCodec<DrainageCurvePumpDepth>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageCurvePumpDepth>(bytes, QStringLiteral("DrainageCurvePumpDepth"), error);
}
QByteArray ModelCodec<DrainageCurvePumpDepthPoint>::encode(const DrainageCurvePumpDepthPoint &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageCurvePumpDepthPoint"));
}
std::optional<DrainageCurvePumpDepthPoint> ModelCodec<DrainageCurvePumpDepthPoint>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageCurvePumpDepthPoint>(bytes, QStringLiteral("DrainageCurvePumpDepthPoint"), error);
}
QByteArray ModelCodec<DrainageCurvePumpHead>::encode(const DrainageCurvePumpHead &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageCurvePumpHead"));
}
std::optional<DrainageCurvePumpHead> ModelCodec<DrainageCurvePumpHead>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageCurvePumpHead>(bytes, QStringLiteral("DrainageCurvePumpHead"), error);
}
QByteArray ModelCodec<DrainageCurvePumpHeadPoint>::encode(const DrainageCurvePumpHeadPoint &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageCurvePumpHeadPoint"));
}
std::optional<DrainageCurvePumpHeadPoint> ModelCodec<DrainageCurvePumpHeadPoint>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageCurvePumpHeadPoint>(bytes, QStringLiteral("DrainageCurvePumpHeadPoint"), error);
}
QByteArray ModelCodec<DrainageCurveStorageArea>::encode(const DrainageCurveStorageArea &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageCurveStorageArea"));
}
std::optional<DrainageCurveStorageArea> ModelCodec<DrainageCurveStorageArea>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageCurveStorageArea>(bytes, QStringLiteral("DrainageCurveStorageArea"), error);
}
QByteArray ModelCodec<DrainageCurveStorageAreaPoint>::encode(const DrainageCurveStorageAreaPoint &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageCurveStorageAreaPoint"));
}
std::optional<DrainageCurveStorageAreaPoint> ModelCodec<DrainageCurveStorageAreaPoint>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageCurveStorageAreaPoint>(bytes, QStringLiteral("DrainageCurveStorageAreaPoint"), error);
}
QByteArray ModelCodec<DrainageLinkConduit>::encode(const DrainageLinkConduit &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageLinkConduit"));
}
std::optional<DrainageLinkConduit> ModelCodec<DrainageLinkConduit>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageLinkConduit>(bytes, QStringLiteral("DrainageLinkConduit"), error);
}
QByteArray ModelCodec<DrainageLinkOrifice>::encode(const DrainageLinkOrifice &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageLinkOrifice"));
}
std::optional<DrainageLinkOrifice> ModelCodec<DrainageLinkOrifice>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageLinkOrifice>(bytes, QStringLiteral("DrainageLinkOrifice"), error);
}
QByteArray ModelCodec<DrainageLinkPump>::encode(const DrainageLinkPump &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageLinkPump"));
}
std::optional<DrainageLinkPump> ModelCodec<DrainageLinkPump>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageLinkPump>(bytes, QStringLiteral("DrainageLinkPump"), error);
}
QByteArray ModelCodec<DrainageLinkWeir>::encode(const DrainageLinkWeir &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageLinkWeir"));
}
std::optional<DrainageLinkWeir> ModelCodec<DrainageLinkWeir>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageLinkWeir>(bytes, QStringLiteral("DrainageLinkWeir"), error);
}
QByteArray ModelCodec<DrainageNodeManhole>::encode(const DrainageNodeManhole &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageNodeManhole"));
}
std::optional<DrainageNodeManhole> ModelCodec<DrainageNodeManhole>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageNodeManhole>(bytes, QStringLiteral("DrainageNodeManhole"), error);
}
QByteArray ModelCodec<DrainageNodeOutfall>::encode(const DrainageNodeOutfall &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageNodeOutfall"));
}
std::optional<DrainageNodeOutfall> ModelCodec<DrainageNodeOutfall>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageNodeOutfall>(bytes, QStringLiteral("DrainageNodeOutfall"), error);
}
QByteArray ModelCodec<DrainageNodeStorage>::encode(const DrainageNodeStorage &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageNodeStorage"));
}
std::optional<DrainageNodeStorage> ModelCodec<DrainageNodeStorage>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageNodeStorage>(bytes, QStringLiteral("DrainageNodeStorage"), error);
}
QByteArray ModelCodec<NetworkHydraulicDrainage>::encode(const NetworkHydraulicDrainage &value)
{
    return detail::encodeTyped(value, QStringLiteral("NetworkHydraulicDrainage"));
}
std::optional<NetworkHydraulicDrainage> ModelCodec<NetworkHydraulicDrainage>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<NetworkHydraulicDrainage>(bytes, QStringLiteral("NetworkHydraulicDrainage"), error);
}

// tools/check_model_codec.py verifies that every entity field and every root
// field is listed in its field merge.
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageCurveStorageArea>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageCurveStorageArea> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageCurveStorageArea::id, "id");
    merge.field(&DrainageCurveStorageArea::uuid, "uuid");
    merge.field(&DrainageCurveStorageArea::points, "points");
    merge.field(&DrainageCurveStorageArea::comment, "comment");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageCurvePumpHead>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageCurvePumpHead> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageCurvePumpHead::id, "id");
    merge.field(&DrainageCurvePumpHead::uuid, "uuid");
    merge.field(&DrainageCurvePumpHead::points, "points");
    merge.field(&DrainageCurvePumpHead::comment, "comment");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageCurvePumpDepth>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageCurvePumpDepth> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageCurvePumpDepth::id, "id");
    merge.field(&DrainageCurvePumpDepth::uuid, "uuid");
    merge.field(&DrainageCurvePumpDepth::points, "points");
    merge.field(&DrainageCurvePumpDepth::comment, "comment");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageNodeManhole>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageNodeManhole> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageNodeManhole::id, "id");
    merge.field(&DrainageNodeManhole::uuid, "uuid");
    merge.field(&DrainageNodeManhole::coordinate_wgs84, "coordinate_wgs84");
    merge.field(&DrainageNodeManhole::invert_elevation_m, "invert_elevation_m");
    merge.field(&DrainageNodeManhole::structure_depth_m, "structure_depth_m");
    merge.field(&DrainageNodeManhole::initial_water_depth_m, "initial_water_depth_m");
    merge.field(&DrainageNodeManhole::surcharge_depth_m, "surcharge_depth_m");
    merge.field(&DrainageNodeManhole::ponded_area_m2, "ponded_area_m2");
    merge.field(&DrainageNodeManhole::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageNodeOutfall>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageNodeOutfall> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageNodeOutfall::id, "id");
    merge.field(&DrainageNodeOutfall::uuid, "uuid");
    merge.field(&DrainageNodeOutfall::coordinate_wgs84, "coordinate_wgs84");
    merge.field(&DrainageNodeOutfall::invert_elevation_m, "invert_elevation_m");
    merge.field(&DrainageNodeOutfall::boundary_type, "boundary_type");
    merge.field(&DrainageNodeOutfall::boundary_hydraulic_head_m, "boundary_hydraulic_head_m");
    merge.field(&DrainageNodeOutfall::has_flap_gate, "has_flap_gate");
    merge.field(&DrainageNodeOutfall::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageNodeStorage>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageNodeStorage> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageNodeStorage::id, "id");
    merge.field(&DrainageNodeStorage::uuid, "uuid");
    merge.field(&DrainageNodeStorage::coordinate_wgs84, "coordinate_wgs84");
    merge.field(&DrainageNodeStorage::invert_elevation_m, "invert_elevation_m");
    merge.field(&DrainageNodeStorage::structure_depth_m, "structure_depth_m");
    merge.field(&DrainageNodeStorage::initial_water_depth_m, "initial_water_depth_m");
    merge.field(&DrainageNodeStorage::surcharge_depth_m, "surcharge_depth_m");
    merge.field(&DrainageNodeStorage::geometry_input_type, "geometry_input_type");
    merge.field(&DrainageNodeStorage::surface_area_m2, "surface_area_m2");
    merge.field(&DrainageNodeStorage::area_curve_uuid, "area_curve_uuid");
    merge.field(&DrainageNodeStorage::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageLinkConduit>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageLinkConduit> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageLinkConduit::id, "id");
    merge.field(&DrainageLinkConduit::uuid, "uuid");
    merge.field(&DrainageLinkConduit::node_uuid_from, "node_uuid_from");
    merge.field(&DrainageLinkConduit::node_uuid_to, "node_uuid_to");
    merge.field(&DrainageLinkConduit::vertices, "vertices");
    merge.field(&DrainageLinkConduit::length_calculated_m, "length_calculated_m");
    merge.field(&DrainageLinkConduit::length_measured_m, "length_measured_m");
    merge.field(&DrainageLinkConduit::shape, "shape");
    merge.field(&DrainageLinkConduit::diameter_mm, "diameter_mm");
    merge.field(&DrainageLinkConduit::cross_section_height_m, "cross_section_height_m");
    merge.field(&DrainageLinkConduit::cross_section_width_m, "cross_section_width_m");
    merge.field(&DrainageLinkConduit::barrel_count, "barrel_count");
    merge.field(&DrainageLinkConduit::roughness_chezy_manning, "roughness_chezy_manning");
    merge.field(&DrainageLinkConduit::invert_offset_from_m, "invert_offset_from_m");
    merge.field(&DrainageLinkConduit::invert_offset_to_m, "invert_offset_to_m");
    merge.field(&DrainageLinkConduit::minor_loss_coefficient_entry, "minor_loss_coefficient_entry");
    merge.field(&DrainageLinkConduit::minor_loss_coefficient_exit, "minor_loss_coefficient_exit");
    merge.field(&DrainageLinkConduit::minor_loss_coefficient_average, "minor_loss_coefficient_average");
    merge.field(&DrainageLinkConduit::has_flap_gate, "has_flap_gate");
    merge.field(&DrainageLinkConduit::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageLinkPump>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageLinkPump> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageLinkPump::id, "id");
    merge.field(&DrainageLinkPump::uuid, "uuid");
    merge.field(&DrainageLinkPump::node_uuid_from, "node_uuid_from");
    merge.field(&DrainageLinkPump::node_uuid_to, "node_uuid_to");
    merge.field(&DrainageLinkPump::vertices, "vertices");
    merge.field(&DrainageLinkPump::definition_type, "definition_type");
    merge.field(&DrainageLinkPump::head_curve_uuid, "head_curve_uuid");
    merge.field(&DrainageLinkPump::depth_curve_uuid, "depth_curve_uuid");
    merge.field(&DrainageLinkPump::initial_status, "initial_status");
    merge.field(&DrainageLinkPump::startup_water_depth_m, "startup_water_depth_m");
    merge.field(&DrainageLinkPump::shutoff_water_depth_m, "shutoff_water_depth_m");
    merge.field(&DrainageLinkPump::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageLinkWeir>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageLinkWeir> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageLinkWeir::id, "id");
    merge.field(&DrainageLinkWeir::uuid, "uuid");
    merge.field(&DrainageLinkWeir::node_uuid_from, "node_uuid_from");
    merge.field(&DrainageLinkWeir::node_uuid_to, "node_uuid_to");
    merge.field(&DrainageLinkWeir::vertices, "vertices");
    merge.field(&DrainageLinkWeir::type, "type");
    merge.field(&DrainageLinkWeir::crest_offset_m, "crest_offset_m");
    merge.field(&DrainageLinkWeir::cross_section_height_m, "cross_section_height_m");
    merge.field(&DrainageLinkWeir::cross_section_width_m, "cross_section_width_m");
    merge.field(&DrainageLinkWeir::weir_discharge_coefficient, "weir_discharge_coefficient");
    merge.field(&DrainageLinkWeir::end_contraction_count, "end_contraction_count");
    merge.field(&DrainageLinkWeir::can_surcharge, "can_surcharge");
    merge.field(&DrainageLinkWeir::has_flap_gate, "has_flap_gate");
    merge.field(&DrainageLinkWeir::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageLinkOrifice>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageLinkOrifice> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageLinkOrifice::id, "id");
    merge.field(&DrainageLinkOrifice::uuid, "uuid");
    merge.field(&DrainageLinkOrifice::node_uuid_from, "node_uuid_from");
    merge.field(&DrainageLinkOrifice::node_uuid_to, "node_uuid_to");
    merge.field(&DrainageLinkOrifice::vertices, "vertices");
    merge.field(&DrainageLinkOrifice::position, "position");
    merge.field(&DrainageLinkOrifice::shape, "shape");
    merge.field(&DrainageLinkOrifice::diameter_mm, "diameter_mm");
    merge.field(&DrainageLinkOrifice::cross_section_height_m, "cross_section_height_m");
    merge.field(&DrainageLinkOrifice::cross_section_width_m, "cross_section_width_m");
    merge.field(&DrainageLinkOrifice::crest_offset_m, "crest_offset_m");
    merge.field(&DrainageLinkOrifice::orifice_discharge_coefficient, "orifice_discharge_coefficient");
    merge.field(&DrainageLinkOrifice::has_flap_gate, "has_flap_gate");
    merge.field(&DrainageLinkOrifice::metadata, "metadata");
    return merge.result();
}

namespace
{
bool isRootImage(const QByteArray &image)
{
    return decodeHydraulicDrainageRootImage(image).has_value();
}

std::optional<ModelFieldMerge> mergeDrainageRootFields(const QUuid &object_uuid,
    const QByteArray &baseline_bytes, const QByteArray &left_bytes,
    const QByteArray &right_bytes, const QMap<QString, bool> &field_choices)
{
    // Collections are never part of a root image.
    if (!isRootImage(baseline_bytes) || !isRootImage(left_bytes) || !isRootImage(right_bytes))
        return std::nullopt;
    detail::EntityFieldMerge<NetworkHydraulicDrainage> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&NetworkHydraulicDrainage::id, "id");
    merge.field(&NetworkHydraulicDrainage::uuid, "uuid");
    merge.field(&NetworkHydraulicDrainage::title, "title");
    return merge.result();
}

template<typename T> void sortCollection(QList<T> &list)
{
    std::stable_sort(list.begin(), list.end(), [](const T &first, const T &second)
                     { return canonicalUuidLess(first.uuid, second.uuid); });
}
} // namespace

std::optional<ModelFieldMerge> mergeDrainageModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices)
{
    if (!detail::mergeImagesAcceptable(object_uuid, base, left, right))
        return std::nullopt;
    if (kind == QStringLiteral("drainage.curve_storage_area"))
        return mergeFieldsForType<DrainageCurveStorageArea>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.curve_pump_head"))
        return mergeFieldsForType<DrainageCurvePumpHead>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.curve_pump_depth"))
        return mergeFieldsForType<DrainageCurvePumpDepth>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.manhole"))
        return mergeFieldsForType<DrainageNodeManhole>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.outfall"))
        return mergeFieldsForType<DrainageNodeOutfall>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.storage"))
        return mergeFieldsForType<DrainageNodeStorage>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.conduit"))
        return mergeFieldsForType<DrainageLinkConduit>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.pump"))
        return mergeFieldsForType<DrainageLinkPump>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.weir"))
        return mergeFieldsForType<DrainageLinkWeir>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.orifice"))
        return mergeFieldsForType<DrainageLinkOrifice>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("drainage.network_root"))
        return mergeDrainageRootFields(object_uuid, base, left, right, field_choices);
    return std::nullopt;
}

void sortHydraulicDrainageCollections(NetworkHydraulicDrainage &network)
{
    sortCollection(network.curves_storage_area);
    sortCollection(network.curves_pump_head);
    sortCollection(network.curves_pump_depth);
    sortCollection(network.nodes_manholes);
    sortCollection(network.nodes_outfalls);
    sortCollection(network.nodes_storages);
    sortCollection(network.links_conduits);
    sortCollection(network.links_pumps);
    sortCollection(network.links_weirs);
    sortCollection(network.links_orifices);
}

} // namespace aowis::model
