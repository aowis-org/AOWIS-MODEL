#include "../core/model_codec_internal.h"
#include "../core/model_field_merge_internal.h"

#include <aowis/model/edit/hydrology_catchment_root_edit.h>
#include <aowis/model/serialization/model_codec_hydrology.h>
#include <aowis/model/serialization/model_field_merge_hydrology.h>

namespace aowis::model
{
namespace detail
{
// Declared enumerators of the persisted hydrology enums (see
// model_codec_internal.h).
#include "hydrology_enum_values.inc"

// Element types of the HydrologyCatchment entity collections, which are
// sets. These types occur in no other list of the Model.
template<> struct IsCanonicalSetMember<HydrologyRainSeries> : std::true_type {};
template<> struct IsCanonicalSetMember<HydrologyRainGauge> : std::true_type {};
template<> struct IsCanonicalSetMember<HydrologySubcatchment> : std::true_type {};

void writeStruct(CodecStream &stream, const HydrologyCatchment &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.title);
    writeValue(stream, value.drainage_network_uuid);
    writeValue(stream, value.rain_series);
    writeValue(stream, value.rain_gauges);
    writeValue(stream, value.subcatchments);
}
void readStruct(CodecStream &stream, HydrologyCatchment &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.title);
    readValue(stream, value.drainage_network_uuid);
    readValue(stream, value.rain_series);
    readValue(stream, value.rain_gauges);
    readValue(stream, value.subcatchments);
}

void writeStruct(CodecStream &stream, const HydrologyInfiltration &value)
{
    writeValue(stream, value.method);
    writeValue(stream, value.maximum_infiltration_rate_mm_per_h);
    writeValue(stream, value.minimum_infiltration_rate_mm_per_h);
    writeValue(stream, value.infiltration_decay_coefficient_per_h);
    writeValue(stream, value.maximum_infiltration_depth_mm);
    writeValue(stream, value.soil_suction_head_mm);
    writeValue(stream, value.saturated_hydraulic_conductivity_mm_per_h);
    writeValue(stream, value.soil_moisture_deficit);
    writeValue(stream, value.curve_number);
    writeValue(stream, value.soil_drying_time_s);
}
void readStruct(CodecStream &stream, HydrologyInfiltration &value)
{
    readValue(stream, value.method);
    readValue(stream, value.maximum_infiltration_rate_mm_per_h);
    readValue(stream, value.minimum_infiltration_rate_mm_per_h);
    readValue(stream, value.infiltration_decay_coefficient_per_h);
    readValue(stream, value.maximum_infiltration_depth_mm);
    readValue(stream, value.soil_suction_head_mm);
    readValue(stream, value.saturated_hydraulic_conductivity_mm_per_h);
    readValue(stream, value.soil_moisture_deficit);
    readValue(stream, value.curve_number);
    readValue(stream, value.soil_drying_time_s);
}

void writeStruct(CodecStream &stream, const HydrologyRainGauge &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.coordinate_wgs84);
    writeValue(stream, value.rain_series_uuid);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, HydrologyRainGauge &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.coordinate_wgs84);
    readValue(stream, value.rain_series_uuid);
    readValue(stream, value.metadata);
}

void writeStruct(CodecStream &stream, const HydrologyRainSeries &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.value_kind);
    writeValue(stream, value.source_uuid);
    writeValue(stream, value.start_utc);
    writeValue(stream, value.time_zone_iana);
    writeValue(stream, value.recording_interval_s);
    writeValue(stream, value.points);
    writeValue(stream, value.comment);
}
void readStruct(CodecStream &stream, HydrologyRainSeries &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.value_kind);
    readValue(stream, value.source_uuid);
    readValue(stream, value.start_utc);
    readValue(stream, value.time_zone_iana);
    readValue(stream, value.recording_interval_s);
    readValue(stream, value.points);
    readValue(stream, value.comment);
}

void writeStruct(CodecStream &stream, const HydrologyRainSeriesPoint &value)
{
    writeValue(stream, value.start_offset_s);
    writeValue(stream, value.rainfall_intensity_mm_per_h);
}
void readStruct(CodecStream &stream, HydrologyRainSeriesPoint &value)
{
    readValue(stream, value.start_offset_s);
    readValue(stream, value.rainfall_intensity_mm_per_h);
}

void writeStruct(CodecStream &stream, const HydrologySubcatchment &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.boundary_vertices);
    writeValue(stream, value.rain_gauge_uuid);
    writeValue(stream, value.outlet_type);
    writeValue(stream, value.outlet_node_uuid);
    writeValue(stream, value.outlet_subcatchment_uuid);
    writeValue(stream, value.catchment_area_calculated_m2);
    writeValue(stream, value.catchment_area_measured_m2);
    writeValue(stream, value.catchment_width_m);
    writeValue(stream, value.surface_slope_percent);
    writeValue(stream, value.impervious_area_percent);
    writeValue(stream, value.zero_depression_storage_percent);
    writeValue(stream, value.overland_flow_roughness_impervious);
    writeValue(stream, value.overland_flow_roughness_pervious);
    writeValue(stream, value.depression_storage_depth_impervious_mm);
    writeValue(stream, value.depression_storage_depth_pervious_mm);
    writeValue(stream, value.internal_routing);
    writeValue(stream, value.internally_routed_runoff_percent);
    writeValue(stream, value.infiltration);
    writeValue(stream, value.metadata);
}
void readStruct(CodecStream &stream, HydrologySubcatchment &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.boundary_vertices);
    readValue(stream, value.rain_gauge_uuid);
    readValue(stream, value.outlet_type);
    readValue(stream, value.outlet_node_uuid);
    readValue(stream, value.outlet_subcatchment_uuid);
    readValue(stream, value.catchment_area_calculated_m2);
    readValue(stream, value.catchment_area_measured_m2);
    readValue(stream, value.catchment_width_m);
    readValue(stream, value.surface_slope_percent);
    readValue(stream, value.impervious_area_percent);
    readValue(stream, value.zero_depression_storage_percent);
    readValue(stream, value.overland_flow_roughness_impervious);
    readValue(stream, value.overland_flow_roughness_pervious);
    readValue(stream, value.depression_storage_depth_impervious_mm);
    readValue(stream, value.depression_storage_depth_pervious_mm);
    readValue(stream, value.internal_routing);
    readValue(stream, value.internally_routed_runoff_percent);
    readValue(stream, value.infiltration);
    readValue(stream, value.metadata);
}

} // namespace detail

QByteArray ModelCodec<HydrologyCatchment>::encode(const HydrologyCatchment &value)
{
    return detail::encodeTyped(value, QStringLiteral("HydrologyCatchment"));
}
std::optional<HydrologyCatchment> ModelCodec<HydrologyCatchment>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<HydrologyCatchment>(bytes, QStringLiteral("HydrologyCatchment"), error);
}
QByteArray ModelCodec<HydrologyInfiltration>::encode(const HydrologyInfiltration &value)
{
    return detail::encodeTyped(value, QStringLiteral("HydrologyInfiltration"));
}
std::optional<HydrologyInfiltration> ModelCodec<HydrologyInfiltration>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<HydrologyInfiltration>(bytes, QStringLiteral("HydrologyInfiltration"), error);
}
QByteArray ModelCodec<HydrologyRainGauge>::encode(const HydrologyRainGauge &value)
{
    return detail::encodeTyped(value, QStringLiteral("HydrologyRainGauge"));
}
std::optional<HydrologyRainGauge> ModelCodec<HydrologyRainGauge>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<HydrologyRainGauge>(bytes, QStringLiteral("HydrologyRainGauge"), error);
}
QByteArray ModelCodec<HydrologyRainSeries>::encode(const HydrologyRainSeries &value)
{
    return detail::encodeTyped(value, QStringLiteral("HydrologyRainSeries"));
}
std::optional<HydrologyRainSeries> ModelCodec<HydrologyRainSeries>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<HydrologyRainSeries>(bytes, QStringLiteral("HydrologyRainSeries"), error);
}
QByteArray ModelCodec<HydrologyRainSeriesPoint>::encode(const HydrologyRainSeriesPoint &value)
{
    return detail::encodeTyped(value, QStringLiteral("HydrologyRainSeriesPoint"));
}
std::optional<HydrologyRainSeriesPoint> ModelCodec<HydrologyRainSeriesPoint>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<HydrologyRainSeriesPoint>(bytes, QStringLiteral("HydrologyRainSeriesPoint"), error);
}
QByteArray ModelCodec<HydrologySubcatchment>::encode(const HydrologySubcatchment &value)
{
    return detail::encodeTyped(value, QStringLiteral("HydrologySubcatchment"));
}
std::optional<HydrologySubcatchment> ModelCodec<HydrologySubcatchment>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<HydrologySubcatchment>(bytes, QStringLiteral("HydrologySubcatchment"), error);
}

// tools/check_model_codec.py verifies that every entity field and every root
// field is listed in its field merge.
template<> std::optional<ModelFieldMerge> mergeFieldsForType<HydrologyRainSeries>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<HydrologyRainSeries> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&HydrologyRainSeries::id, "id");
    merge.field(&HydrologyRainSeries::uuid, "uuid");
    merge.field(&HydrologyRainSeries::value_kind, "value_kind");
    merge.field(&HydrologyRainSeries::source_uuid, "source_uuid");
    merge.field(&HydrologyRainSeries::start_utc, "start_utc");
    merge.field(&HydrologyRainSeries::time_zone_iana, "time_zone_iana");
    merge.field(&HydrologyRainSeries::recording_interval_s, "recording_interval_s");
    merge.field(&HydrologyRainSeries::points, "points");
    merge.field(&HydrologyRainSeries::comment, "comment");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<HydrologyRainGauge>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<HydrologyRainGauge> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&HydrologyRainGauge::id, "id");
    merge.field(&HydrologyRainGauge::uuid, "uuid");
    merge.field(&HydrologyRainGauge::coordinate_wgs84, "coordinate_wgs84");
    merge.field(&HydrologyRainGauge::rain_series_uuid, "rain_series_uuid");
    merge.field(&HydrologyRainGauge::metadata, "metadata");
    return merge.result();
}
template<> std::optional<ModelFieldMerge> mergeFieldsForType<HydrologySubcatchment>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<HydrologySubcatchment> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&HydrologySubcatchment::id, "id");
    merge.field(&HydrologySubcatchment::uuid, "uuid");
    merge.field(&HydrologySubcatchment::boundary_vertices, "boundary_vertices");
    merge.field(&HydrologySubcatchment::rain_gauge_uuid, "rain_gauge_uuid");
    merge.field(&HydrologySubcatchment::outlet_type, "outlet_type");
    merge.field(&HydrologySubcatchment::outlet_node_uuid, "outlet_node_uuid");
    merge.field(&HydrologySubcatchment::outlet_subcatchment_uuid, "outlet_subcatchment_uuid");
    merge.field(&HydrologySubcatchment::catchment_area_calculated_m2, "catchment_area_calculated_m2");
    merge.field(&HydrologySubcatchment::catchment_area_measured_m2, "catchment_area_measured_m2");
    merge.field(&HydrologySubcatchment::catchment_width_m, "catchment_width_m");
    merge.field(&HydrologySubcatchment::surface_slope_percent, "surface_slope_percent");
    merge.field(&HydrologySubcatchment::impervious_area_percent, "impervious_area_percent");
    merge.field(&HydrologySubcatchment::zero_depression_storage_percent, "zero_depression_storage_percent");
    merge.field(&HydrologySubcatchment::overland_flow_roughness_impervious, "overland_flow_roughness_impervious");
    merge.field(&HydrologySubcatchment::overland_flow_roughness_pervious, "overland_flow_roughness_pervious");
    merge.field(&HydrologySubcatchment::depression_storage_depth_impervious_mm, "depression_storage_depth_impervious_mm");
    merge.field(&HydrologySubcatchment::depression_storage_depth_pervious_mm, "depression_storage_depth_pervious_mm");
    merge.field(&HydrologySubcatchment::internal_routing, "internal_routing");
    merge.field(&HydrologySubcatchment::internally_routed_runoff_percent, "internally_routed_runoff_percent");
    merge.field(&HydrologySubcatchment::infiltration, "infiltration");
    merge.field(&HydrologySubcatchment::metadata, "metadata");
    return merge.result();
}

namespace
{
bool isRootImage(const QByteArray &image)
{
    return decodeHydrologyCatchmentRootImage(image).has_value();
}

std::optional<ModelFieldMerge> mergeHydrologyRootFields(const QUuid &object_uuid,
    const QByteArray &baseline_bytes, const QByteArray &left_bytes,
    const QByteArray &right_bytes, const QMap<QString, bool> &field_choices)
{
    // Collections are never part of a root image.
    if (!isRootImage(baseline_bytes) || !isRootImage(left_bytes) || !isRootImage(right_bytes))
        return std::nullopt;
    detail::EntityFieldMerge<HydrologyCatchment> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&HydrologyCatchment::id, "id");
    merge.field(&HydrologyCatchment::uuid, "uuid");
    merge.field(&HydrologyCatchment::title, "title");
    merge.field(&HydrologyCatchment::drainage_network_uuid, "drainage_network_uuid");
    return merge.result();
}

template<typename T> void sortCollection(QList<T> &list)
{
    std::stable_sort(list.begin(), list.end(), [](const T &first, const T &second)
                     { return canonicalUuidLess(first.uuid, second.uuid); });
}
} // namespace

std::optional<ModelFieldMerge> mergeHydrologyModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices)
{
    if (!detail::mergeImagesAcceptable(object_uuid, base, left, right))
        return std::nullopt;
    if (kind == QStringLiteral("hydrology.rain_series"))
        return mergeFieldsForType<HydrologyRainSeries>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("hydrology.rain_gauge"))
        return mergeFieldsForType<HydrologyRainGauge>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("hydrology.subcatchment"))
        return mergeFieldsForType<HydrologySubcatchment>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("hydrology.catchment_root"))
        return mergeHydrologyRootFields(object_uuid, base, left, right, field_choices);
    return std::nullopt;
}

void sortHydrologyCatchmentCollections(HydrologyCatchment &catchment)
{
    sortCollection(catchment.rain_series);
    sortCollection(catchment.rain_gauges);
    sortCollection(catchment.subcatchments);
}

} // namespace aowis::model
