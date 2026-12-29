#include "model_codec_internal.h"
#include "model_field_merge_internal.h"
#include "model_value_rules_internal.h"

#include <aowis/model/serialization/model_validation_core.h>

#include <QSet>

namespace aowis::model
{
namespace detail
{
void writeStruct(CodecStream &stream, const MapAnnotation &value)
{
    writeValue(stream, value.uuid);
    writeValue(stream, value.text);
    writeValue(stream, value.position_wgs84);
    writeValue(stream, value.anchor);
    writeValue(stream, value.style);
}
void readStruct(CodecStream &stream, MapAnnotation &value)
{
    readValue(stream, value.uuid);
    readValue(stream, value.text);
    readValue(stream, value.position_wgs84);
    readValue(stream, value.anchor);
    readValue(stream, value.style);
}
void writeStruct(CodecStream &stream, const MapAnnotationAnchor &value)
{
    writeValue(stream, value.entity_uuid);
    writeValue(stream, value.entity_type);
    writeValue(stream, value.offset_east_m);
    writeValue(stream, value.offset_north_m);
    writeValue(stream, value.link_fraction);
}
void readStruct(CodecStream &stream, MapAnnotationAnchor &value)
{
    readValue(stream, value.entity_uuid);
    readValue(stream, value.entity_type);
    readValue(stream, value.offset_east_m);
    readValue(stream, value.offset_north_m);
    readValue(stream, value.link_fraction);
}
void writeStruct(CodecStream &stream, const MapAnnotationLayer &value)
{
    writeValue(stream, value.uuid);
    writeValue(stream, value.domain);
    writeValue(stream, value.owner_network_uuid);
}
void readStruct(CodecStream &stream, MapAnnotationLayer &value)
{
    readValue(stream, value.uuid);
    readValue(stream, value.domain);
    readValue(stream, value.owner_network_uuid);
}
void writeStruct(CodecStream &stream, const MapAnnotationStyle &value)
{
    writeValue(stream, value.text_size);
    writeValue(stream, value.show_background);
    writeValue(stream, value.visible);
    writeValue(stream, value.show_on_map);
    writeValue(stream, value.height_above_ground_m);
}
void readStruct(CodecStream &stream, MapAnnotationStyle &value)
{
    readValue(stream, value.text_size);
    readValue(stream, value.show_background);
    readValue(stream, value.visible);
    readValue(stream, value.show_on_map);
    readValue(stream, value.height_above_ground_m);
}

void writeTimestamp(CodecStream &stream, const QDateTime &value)
{
    if (!isUtcTimestamp(value))
        stream.setStatus(QDataStream::WriteFailed);
    else
        stream << value.toMSecsSinceEpoch();
}
void readTimestamp(CodecStream &stream, QDateTime &value)
{
    qint64 milliseconds = 0;
    stream >> milliseconds;
    const QDateTime timestamp = QDateTime::fromMSecsSinceEpoch(milliseconds).toUTC();
    if (stream.status() == QDataStream::Ok && !isUtcTimestamp(timestamp))
        stream.setStatus(QDataStream::ReadCorruptData);
    else
        value = timestamp;
}

void writeStruct(CodecStream &stream, const CoordinateWGS84 &value)
{
    writeValue(stream, value.longitude_deg);
    writeValue(stream, value.latitude_deg);
    writeValue(stream, value.altitude_m);
}
void readStruct(CodecStream &stream, CoordinateWGS84 &value)
{
    readValue(stream, value.longitude_deg);
    readValue(stream, value.latitude_deg);
    readValue(stream, value.altitude_m);
}

void writeStruct(CodecStream &stream, const EntityMetadata &value)
{
    writeValue(stream, value.enabled);
    writeValue(stream, value.model_role);
    writeValue(stream, value.date_added);
    writeValue(stream, value.date_installed);
    writeValue(stream, value.description);
    writeValue(stream, value.comment);
    writeValue(stream, value.tags);
}
void readStruct(CodecStream &stream, EntityMetadata &value)
{
    readValue(stream, value.enabled);
    readValue(stream, value.model_role);
    readValue(stream, value.date_added);
    readValue(stream, value.date_installed);
    readValue(stream, value.description);
    readValue(stream, value.comment);
    readValue(stream, value.tags);
}

template<typename T> constexpr bool hasAnnotationExtension =
    std::is_same_v<T, MapAnnotation> || std::is_same_v<T, MapAnnotationAnchor> ||
    std::is_same_v<T, MapAnnotationStyle>;

template<typename T> constexpr bool hasAnnotationHeight =
    std::is_same_v<T, MapAnnotation> || std::is_same_v<T, MapAnnotationStyle>;

bool needsAnnotationHeight(const MapAnnotationStyle &value)
{
    return value.height_above_ground_m != 0.0;
}
bool needsAnnotationHeight(const MapAnnotation &value)
{
    return needsAnnotationHeight(value.style);
}

bool needsAnnotationExtension(const MapAnnotationAnchor &value)
{
    return value.link_fraction.has_value();
}
bool needsAnnotationExtension(const MapAnnotationStyle &value)
{
    return !value.show_on_map;
}
bool needsAnnotationExtension(const MapAnnotation &value)
{
    return needsAnnotationExtension(value.style) ||
           (value.anchor && needsAnnotationExtension(*value.anchor));
}

template<typename T> quint32 annotationFormat(const T &value)
{
    if constexpr (hasAnnotationHeight<T>)
        if (needsAnnotationHeight(value))
            return annotation_height_format;
    return needsAnnotationExtension(value) ? annotation_extended_format : codec_format;
}

// v2 layouts are deliberately frozen. In particular, do not append fields to
// the nested anchor/style in a v2 annotation: those have no nested envelope.
void writeAnnotationV2(CodecStream &stream, const MapAnnotationAnchor &value)
{
    writeValue(stream, value.entity_uuid);
    writeValue(stream, value.entity_type);
    writeValue(stream, value.offset_east_m);
    writeValue(stream, value.offset_north_m);
}
void readAnnotationV2(CodecStream &stream, MapAnnotationAnchor &value)
{
    readValue(stream, value.entity_uuid);
    readValue(stream, value.entity_type);
    readValue(stream, value.offset_east_m);
    readValue(stream, value.offset_north_m);
    value.link_fraction.reset();
}
void writeAnnotationV2(CodecStream &stream, const MapAnnotationStyle &value)
{
    writeValue(stream, value.text_size);
    writeValue(stream, value.show_background);
    writeValue(stream, value.visible);
}
void readAnnotationV2(CodecStream &stream, MapAnnotationStyle &value)
{
    readValue(stream, value.text_size);
    readValue(stream, value.show_background);
    readValue(stream, value.visible);
    value.show_on_map = true;
    value.height_above_ground_m = 0.0;
}
void writeAnnotationV2(CodecStream &stream, const MapAnnotation &value)
{
    writeValue(stream, value.uuid);
    writeValue(stream, value.text);
    writeValue(stream, value.position_wgs84);
    stream << static_cast<quint8>(value.anchor.has_value());
    if (value.anchor)
        writeAnnotationV2(stream, *value.anchor);
    writeAnnotationV2(stream, value.style);
}
void readAnnotationV2(CodecStream &stream, MapAnnotation &value)
{
    readValue(stream, value.uuid);
    readValue(stream, value.text);
    readValue(stream, value.position_wgs84);
    quint8 present = 0;
    stream >> present;
    if (present > 1)
        stream.setStatus(QDataStream::ReadCorruptData);
    else if (present == 1 && stream.status() == QDataStream::Ok)
    {
        MapAnnotationAnchor anchor;
        readAnnotationV2(stream, anchor);
        if (stream.status() == QDataStream::Ok)
            value.anchor = std::move(anchor);
    }
    else
        value.anchor.reset();
    readAnnotationV2(stream, value.style);
}

// v3 nested anchor includes its fraction, but the style is still the
// four-field v3 style. Height never changes previous canonical bytes.
void writeAnnotationV3(CodecStream &stream, const MapAnnotationAnchor &value)
{
    writeStruct(stream, value);
}
void readAnnotationV3(CodecStream &stream, MapAnnotationAnchor &value)
{
    readStruct(stream, value);
}
void writeAnnotationV3(CodecStream &stream, const MapAnnotationStyle &value)
{
    writeAnnotationV2(stream, value);
    writeValue(stream, value.show_on_map);
}
void readAnnotationV3(CodecStream &stream, MapAnnotationStyle &value)
{
    readAnnotationV2(stream, value);
    readValue(stream, value.show_on_map);
}
void writeAnnotationV3(CodecStream &stream, const MapAnnotation &value)
{
    writeValue(stream, value.uuid);
    writeValue(stream, value.text);
    writeValue(stream, value.position_wgs84);
    writeValue(stream, value.anchor);
    writeAnnotationV3(stream, value.style);
}
void readAnnotationV3(CodecStream &stream, MapAnnotation &value)
{
    readValue(stream, value.uuid);
    readValue(stream, value.text);
    readValue(stream, value.position_wgs84);
    readValue(stream, value.anchor);
    readAnnotationV3(stream, value.style);
}

template<typename T> struct AnnotationFormat
{
    static bool supported(quint32 format)
    {
        return format == codec_format || format == annotation_extended_format ||
               (hasAnnotationHeight<T> && format == annotation_height_format);
    }
    static quint32 select(const T &value) { return annotationFormat(value); }
    static void write(CodecStream &stream, const T &value, quint32 format)
    {
        if (format == codec_format)
            writeAnnotationV2(stream, value);
        else if (format == annotation_extended_format)
            writeAnnotationV3(stream, value);
        else
            writeStruct(stream, value);
    }
    static void read(CodecStream &stream, T &value, quint32 format)
    {
        if (format == codec_format)
            readAnnotationV2(stream, value);
        else if (format == annotation_extended_format)
            readAnnotationV3(stream, value);
        else
            readStruct(stream, value);
    }
};
template<> struct StructFormat<MapAnnotation> : AnnotationFormat<MapAnnotation> {};
template<> struct StructFormat<MapAnnotationAnchor> : AnnotationFormat<MapAnnotationAnchor> {};
template<> struct StructFormat<MapAnnotationStyle> : AnnotationFormat<MapAnnotationStyle> {};
} // namespace detail

using namespace detail;

QByteArray ModelCodec<MapAnnotation>::encode(const MapAnnotation &value)
{
    if (!validateMapAnnotation(value).valid())
        return {};
    return encodeTyped(value, QStringLiteral("MapAnnotation"));
}
std::optional<MapAnnotation> ModelCodec<MapAnnotation>::decode(const QByteArray &bytes, QString *error)
{
    const std::optional<MapAnnotation> value = decodeTyped<MapAnnotation>(bytes, QStringLiteral("MapAnnotation"), error);
    if (value && !validateMapAnnotation(*value).valid())
    {
        if (error) *error = validateMapAnnotation(*value).summary();
        return std::nullopt;
    }
    return value;
}
QByteArray ModelCodec<MapAnnotationAnchor>::encode(const MapAnnotationAnchor &value)
{
    if (!validateMapAnnotationAnchor(value).valid())
        return {};
    return encodeTyped(value, QStringLiteral("MapAnnotationAnchor"));
}
std::optional<MapAnnotationAnchor> ModelCodec<MapAnnotationAnchor>::decode(const QByteArray &bytes, QString *error)
{
    const std::optional<MapAnnotationAnchor> value =
        decodeTyped<MapAnnotationAnchor>(bytes, QStringLiteral("MapAnnotationAnchor"), error);
    if (value)
    {
        const ModelValidationReport report = validateMapAnnotationAnchor(*value);
        if (!report.valid())
        {
            if (error) *error = report.summary();
            return std::nullopt;
        }
    }
    return value;
}
QByteArray ModelCodec<MapAnnotationLayer>::encode(const MapAnnotationLayer &value)
{
    if (!validateMapAnnotationLayer(value).valid())
        return {};
    return encodeTyped(value, QStringLiteral("MapAnnotationLayer"));
}
std::optional<MapAnnotationLayer> ModelCodec<MapAnnotationLayer>::decode(const QByteArray &bytes, QString *error)
{
    const std::optional<MapAnnotationLayer> value = decodeTyped<MapAnnotationLayer>(bytes, QStringLiteral("MapAnnotationLayer"), error);
    if (value && !validateMapAnnotationLayer(*value).valid())
    {
        if (error) *error = validateMapAnnotationLayer(*value).summary();
        return std::nullopt;
    }
    return value;
}
QByteArray ModelCodec<MapAnnotationStyle>::encode(const MapAnnotationStyle &value)
{
    if (!validateMapAnnotationStyle(value).valid())
        return {};
    return encodeTyped(value, QStringLiteral("MapAnnotationStyle"));
}
std::optional<MapAnnotationStyle> ModelCodec<MapAnnotationStyle>::decode(const QByteArray &bytes, QString *error)
{
    const std::optional<MapAnnotationStyle> value =
        decodeTyped<MapAnnotationStyle>(bytes, QStringLiteral("MapAnnotationStyle"), error);
    if (value)
    {
        const ModelValidationReport report = validateMapAnnotationStyle(*value);
        if (!report.valid())
        {
            if (error) *error = report.summary();
            return std::nullopt;
        }
    }
    return value;
}
QByteArray ModelCodec<CoordinateWGS84>::encode(const CoordinateWGS84 &value)
{
    return encodeTyped(value, QStringLiteral("CoordinateWGS84"));
}
std::optional<CoordinateWGS84> ModelCodec<CoordinateWGS84>::decode(const QByteArray &bytes, QString *error)
{
    return decodeTyped<CoordinateWGS84>(bytes, QStringLiteral("CoordinateWGS84"), error);
}
QByteArray ModelCodec<EntityMetadata>::encode(const EntityMetadata &value)
{
    return encodeTyped(value, QStringLiteral("EntityMetadata"));
}
std::optional<EntityMetadata> ModelCodec<EntityMetadata>::decode(const QByteArray &bytes, QString *error)
{
    return decodeTyped<EntityMetadata>(bytes, QStringLiteral("EntityMetadata"), error);
}

namespace detail
{
namespace
{
thread_local QStringList *field_change_recorder = nullptr;
} // namespace

QStringList *exchangeFieldChangeRecorder(QStringList *recorder)
{
    QStringList *const previous = field_change_recorder;
    field_change_recorder = recorder;
    return previous;
}

bool recordsChangedFields()
{
    return field_change_recorder != nullptr;
}

void recordChangedField(const QString &name)
{
    if (field_change_recorder != nullptr && !field_change_recorder->contains(name))
        field_change_recorder->append(name);
}

bool mergeImagesAcceptable(const QUuid &object_uuid, const QByteArray &base,
    const QByteArray &left, const QByteArray &right)
{
    // Bound discretionary field parsing in merge preview. Large objects are
    // still mergeable through existing explicit entity-level resolutions.
    constexpr qsizetype field_merge_limit = 4 * 1024 * 1024;
    return !object_uuid.isNull() && !base.isEmpty() && !left.isEmpty() && !right.isEmpty() &&
           base.size() <= field_merge_limit && left.size() <= field_merge_limit &&
           right.size() <= field_merge_limit;
}

// QStringList preserves order; metadata.tags is not an unordered set.
// Combine only unambiguous, disjoint *append-only* changes. Deletions,
// reordering, inserting in the middle, repeated additions and changes to
// existing tags deliberately retain the usual explicit field conflict.
std::optional<QStringList> mergeAppendedMetadataTags(const QStringList &base,
    const QStringList &left, const QStringList &right)
{
    if (left.size() <= base.size() || right.size() <= base.size())
        return std::nullopt;
    for (qsizetype i = 0; i < base.size(); ++i)
    {
        if (left.at(i) != base.at(i) || right.at(i) != base.at(i))
            return std::nullopt;
    }
    QSet<QString> observed;
    for (const QString &tag : base)
        observed.insert(tag);
    QStringList merged = left;
    for (qsizetype i = base.size(); i < left.size(); ++i)
    {
        const QString &tag = left.at(i);
        if (tag.isEmpty() || observed.contains(tag))
            return std::nullopt;
        observed.insert(tag);
    }
    for (qsizetype i = base.size(); i < right.size(); ++i)
    {
        const QString &tag = right.at(i);
        if (tag.isEmpty() || observed.contains(tag))
            return std::nullopt;
        observed.insert(tag);
        merged.append(tag);
    }
    return merged;
}
} // namespace detail

// These field lists match docs/model_codec_fields.json and the ordered
// writeStruct/readStruct declarations above. A configure-time checker ensures
// that a codec or Model schema change cannot silently omit a merge field.
// Domain-neutral annotation images use the same canonical field merge contract
// as hydraulic entities. Placement (anchor target/type/offsets together with
// the last explicit position) is atomic and reported as "placement", while
// text and appearance properties can be edited by two branches independently.
// UUIDs are immutable; an invalid or noncanonical image fails closed.
template<> std::optional<ModelFieldMerge> mergeFieldsForType<MapAnnotation>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    const std::optional<MapAnnotation> baseline = ModelCodec<MapAnnotation>::decode(baseline_bytes);
    const std::optional<MapAnnotation> left = ModelCodec<MapAnnotation>::decode(left_bytes);
    const std::optional<MapAnnotation> right = ModelCodec<MapAnnotation>::decode(right_bytes);
    if (!baseline || !left || !right || baseline->uuid != object_uuid ||
        left->uuid != object_uuid || right->uuid != object_uuid ||
        ModelCodec<MapAnnotation>::encode(*baseline) != baseline_bytes ||
        ModelCodec<MapAnnotation>::encode(*left) != left_bytes ||
        ModelCodec<MapAnnotation>::encode(*right) != right_bytes)
        return std::nullopt;
    MapAnnotation merged = *left;
    ModelFieldMerge result;
    chooseMergeField(*baseline, *left, *right, merged, &MapAnnotation::text,
        "text", result.conflicting_fields, field_choices);
    // `anchor` and `position_wgs84` form ONE merge field, "placement".
    // Attaching keeps the last explicit position and derives the offsets from
    // it, so a concurrent free drag must never be combined with an attach,
    // detach or re-target (and two drags or two anchors simply conflict).
    // Both encodings are self-delimiting, so their concatenation is exact.
    const QByteArray baselinePlacement =
        encodedMergeField(baseline->position_wgs84) + encodedMergeField(baseline->anchor);
    const QByteArray leftPlacement =
        encodedMergeField(left->position_wgs84) + encodedMergeField(left->anchor);
    const QByteArray rightPlacement =
        encodedMergeField(right->position_wgs84) + encodedMergeField(right->anchor);
    const QString placement = QStringLiteral("placement");
    if (leftPlacement != baselinePlacement)
        recordChangedField(placement);
    const bool rightWinsPlacement = [&]() {
        if (leftPlacement == rightPlacement || rightPlacement == baselinePlacement)
            return false;
        if (leftPlacement == baselinePlacement)
            return true;
        const QMap<QString, bool>::const_iterator choice = field_choices.constFind(placement);
        if (choice == field_choices.cend())
        {
            result.conflicting_fields.append(placement);
            return false;
        }
        return choice.value();
    }();
    if (encodedMergeField(baseline->position_wgs84).isEmpty() ||
        encodedMergeField(left->position_wgs84).isEmpty() ||
        encodedMergeField(right->position_wgs84).isEmpty() ||
        encodedMergeField(baseline->anchor).isEmpty() || encodedMergeField(left->anchor).isEmpty() ||
        encodedMergeField(right->anchor).isEmpty())
    {
        if (!result.conflicting_fields.contains(placement))
            result.conflicting_fields.append(placement);
    }
    else if (rightWinsPlacement)
    {
        merged.position_wgs84 = right->position_wgs84;
        merged.anchor = right->anchor;
    }
    chooseMergeField(baseline->style, left->style, right->style, merged.style,
        &MapAnnotationStyle::text_size, "style.text_size", result.conflicting_fields, field_choices);
    chooseMergeField(baseline->style, left->style, right->style, merged.style,
        &MapAnnotationStyle::show_background, "style.show_background", result.conflicting_fields, field_choices);
    chooseMergeField(baseline->style, left->style, right->style, merged.style,
        &MapAnnotationStyle::visible, "style.visible", result.conflicting_fields, field_choices);
    chooseMergeField(baseline->style, left->style, right->style, merged.style,
        &MapAnnotationStyle::show_on_map, "style.show_on_map", result.conflicting_fields, field_choices);
    chooseMergeField(baseline->style, left->style, right->style, merged.style,
        &MapAnnotationStyle::height_above_ground_m, "style.height_above_ground_m",
        result.conflicting_fields, field_choices);
    if (result.conflicting_fields.isEmpty())
    {
        result.content = ModelCodec<MapAnnotation>::encode(merged);
        if (result.content.isEmpty())
            return std::nullopt;
    }
    return result;
}

template<> std::optional<ModelFieldMerge> mergeFieldsForType<MapAnnotationLayer>(
    const QUuid &object_uuid, const QByteArray &baseline_bytes,
    const QByteArray &left_bytes, const QByteArray &right_bytes,
    const QMap<QString, bool> &field_choices)
{
    const std::optional<MapAnnotationLayer> baseline = ModelCodec<MapAnnotationLayer>::decode(baseline_bytes);
    const std::optional<MapAnnotationLayer> left = ModelCodec<MapAnnotationLayer>::decode(left_bytes);
    const std::optional<MapAnnotationLayer> right = ModelCodec<MapAnnotationLayer>::decode(right_bytes);
    if (!baseline || !left || !right || baseline->uuid != object_uuid ||
        left->uuid != object_uuid || right->uuid != object_uuid ||
        baseline->domain != left->domain || baseline->domain != right->domain ||
        ModelCodec<MapAnnotationLayer>::encode(*baseline) != baseline_bytes ||
        ModelCodec<MapAnnotationLayer>::encode(*left) != left_bytes ||
        ModelCodec<MapAnnotationLayer>::encode(*right) != right_bytes)
        return std::nullopt;
    MapAnnotationLayer merged = *left;
    ModelFieldMerge result;
    chooseMergeField(*baseline, *left, *right, merged,
        &MapAnnotationLayer::owner_network_uuid, "owner_network_uuid",
        result.conflicting_fields, field_choices);
    if (result.conflicting_fields.isEmpty())
    {
        result.content = ModelCodec<MapAnnotationLayer>::encode(merged);
        if (result.content.isEmpty())
            return std::nullopt;
    }
    return result;
}

std::optional<ModelFieldMerge> mergeCoreModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices)
{
    if (!mergeImagesAcceptable(object_uuid, base, left, right))
        return std::nullopt;
    if (kind == QStringLiteral("map.annotation"))
        return mergeFieldsForType<MapAnnotation>(object_uuid, base, left, right, field_choices);
    if (kind == QStringLiteral("map.annotation_layer"))
        return mergeFieldsForType<MapAnnotationLayer>(object_uuid, base, left, right, field_choices);
    return std::nullopt;
}

bool canonicalUuidLess(const QUuid &first, const QUuid &second)
{
    // QUuid stores the RFC 4122 fields in host order; comparing them in
    // field order equals comparing the 16 big-endian bytes.
    if (first.data1 != second.data1) return first.data1 < second.data1;
    if (first.data2 != second.data2) return first.data2 < second.data2;
    if (first.data3 != second.data3) return first.data3 < second.data3;
    for (int index = 0; index < 8; ++index)
        if (first.data4[index] != second.data4[index])
            return first.data4[index] < second.data4[index];
    return false;
}

} // namespace aowis::model
