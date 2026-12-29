#include "../core/model_codec_internal.h"
#include "../core/model_field_merge_internal.h"

#include <aowis/model/serialization/model_codec_simulation.h>
#include <aowis/model/serialization/model_field_merge_simulation.h>

namespace aowis::model
{
namespace detail
{
// Declared enumerators of the persisted simulation enums (see
// model_codec_internal.h).
#include "simulation_enum_values.inc"

void writeStruct(CodecStream &stream, const DrainageSimulationSetup &value)
{
    writeValue(stream, value.id);
    writeValue(stream, value.uuid);
    writeValue(stream, value.catchment_uuid);
    writeValue(stream, value.drainage_network_uuid);
    writeValue(stream, value.start_utc);
    writeValue(stream, value.time_zone_iana);
    writeValue(stream, value.duration_s);
    writeValue(stream, value.timestep_report_s);
    writeValue(stream, value.start_report_s);
    writeValue(stream, value.timestep_runoff_wet_s);
    writeValue(stream, value.timestep_runoff_dry_s);
    writeValue(stream, value.routing_method);
    writeValue(stream, value.timestep_routing_s);
    writeValue(stream, value.maximum_courant_number);
    writeValue(stream, value.timestep_routing_minimum_s);
    writeValue(stream, value.maximum_trials);
    writeValue(stream, value.maximum_head_error_m);
    writeValue(stream, value.minimum_node_surface_area_m2);
    writeValue(stream, value.surcharge_method);
    writeValue(stream, value.inertial_damping);
    writeValue(stream, value.normal_flow_limit);
    writeValue(stream, value.comment);
}
void readStruct(CodecStream &stream, DrainageSimulationSetup &value)
{
    readValue(stream, value.id);
    readValue(stream, value.uuid);
    readValue(stream, value.catchment_uuid);
    readValue(stream, value.drainage_network_uuid);
    readValue(stream, value.start_utc);
    readValue(stream, value.time_zone_iana);
    readValue(stream, value.duration_s);
    readValue(stream, value.timestep_report_s);
    readValue(stream, value.start_report_s);
    readValue(stream, value.timestep_runoff_wet_s);
    readValue(stream, value.timestep_runoff_dry_s);
    readValue(stream, value.routing_method);
    readValue(stream, value.timestep_routing_s);
    readValue(stream, value.maximum_courant_number);
    readValue(stream, value.timestep_routing_minimum_s);
    readValue(stream, value.maximum_trials);
    readValue(stream, value.maximum_head_error_m);
    readValue(stream, value.minimum_node_surface_area_m2);
    readValue(stream, value.surcharge_method);
    readValue(stream, value.inertial_damping);
    readValue(stream, value.normal_flow_limit);
    readValue(stream, value.comment);
}
} // namespace detail

QByteArray ModelCodec<DrainageSimulationSetup>::encode(const DrainageSimulationSetup &value)
{
    return detail::encodeTyped(value, QStringLiteral("DrainageSimulationSetup"));
}
std::optional<DrainageSimulationSetup> ModelCodec<DrainageSimulationSetup>::decode(const QByteArray &bytes, QString *error)
{
    return detail::decodeTyped<DrainageSimulationSetup>(bytes, QStringLiteral("DrainageSimulationSetup"), error);
}

// tools/check_model_codec.py verifies that every field is listed.
template<> std::optional<ModelFieldMerge> mergeFieldsForType<DrainageSimulationSetup>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    detail::EntityFieldMerge<DrainageSimulationSetup> merge(object_uuid, baseline_bytes, left_bytes, right_bytes, field_choices);
    merge.field(&DrainageSimulationSetup::id, "id");
    merge.field(&DrainageSimulationSetup::uuid, "uuid");
    merge.field(&DrainageSimulationSetup::catchment_uuid, "catchment_uuid");
    merge.field(&DrainageSimulationSetup::drainage_network_uuid, "drainage_network_uuid");
    merge.field(&DrainageSimulationSetup::start_utc, "start_utc");
    merge.field(&DrainageSimulationSetup::time_zone_iana, "time_zone_iana");
    merge.field(&DrainageSimulationSetup::duration_s, "duration_s");
    merge.field(&DrainageSimulationSetup::timestep_report_s, "timestep_report_s");
    merge.field(&DrainageSimulationSetup::start_report_s, "start_report_s");
    merge.field(&DrainageSimulationSetup::timestep_runoff_wet_s, "timestep_runoff_wet_s");
    merge.field(&DrainageSimulationSetup::timestep_runoff_dry_s, "timestep_runoff_dry_s");
    merge.field(&DrainageSimulationSetup::routing_method, "routing_method");
    merge.field(&DrainageSimulationSetup::timestep_routing_s, "timestep_routing_s");
    merge.field(&DrainageSimulationSetup::maximum_courant_number, "maximum_courant_number");
    merge.field(&DrainageSimulationSetup::timestep_routing_minimum_s, "timestep_routing_minimum_s");
    merge.field(&DrainageSimulationSetup::maximum_trials, "maximum_trials");
    merge.field(&DrainageSimulationSetup::maximum_head_error_m, "maximum_head_error_m");
    merge.field(&DrainageSimulationSetup::minimum_node_surface_area_m2, "minimum_node_surface_area_m2");
    merge.field(&DrainageSimulationSetup::surcharge_method, "surcharge_method");
    merge.field(&DrainageSimulationSetup::inertial_damping, "inertial_damping");
    merge.field(&DrainageSimulationSetup::normal_flow_limit, "normal_flow_limit");
    merge.field(&DrainageSimulationSetup::comment, "comment");
    return merge.result();
}

std::optional<ModelFieldMerge> mergeSimulationModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices)
{
    if (!detail::mergeImagesAcceptable(object_uuid, base, left, right))
        return std::nullopt;
    if (kind == QStringLiteral("simulation.drainage_setup"))
        return mergeFieldsForType<DrainageSimulationSetup>(object_uuid, base, left, right, field_choices);
    return std::nullopt;
}

} // namespace aowis::model
