#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_CORE_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_CORE_H

#include <aowis/model/entity.h>
#include <aowis/model/gis.h>
#include <aowis/model/map/map_annotation.h>

#include <optional>
#include <QByteArray>
#include <QString>
#include <QUuid>

namespace aowis::model
{
// Canonical UUID order: the 16 RFC 4122 bytes compared as unsigned bytes,
// most significant first. For UUIDv7 this is creation-time order. Unlike
// QUuid::operator<, it never depends on the variant field.
bool canonicalUuidLess(const QUuid &first, const QUuid &second);

// Stable, schema-versioned, typed encoding of AOWIS-MODEL values.
// All fields are explicitly listed in the model_codec.cpp of the owning library; a new Model field
// requires an intentional codec update, never silent omission.
template<typename T> struct ModelCodec;
template<> struct ModelCodec<MapAnnotation> final
{
    static QByteArray encode(const MapAnnotation &value);
    static std::optional<MapAnnotation> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<MapAnnotationAnchor> final
{
    static QByteArray encode(const MapAnnotationAnchor &value);
    static std::optional<MapAnnotationAnchor> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<MapAnnotationLayer> final
{
    static QByteArray encode(const MapAnnotationLayer &value);
    static std::optional<MapAnnotationLayer> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<MapAnnotationStyle> final
{
    static QByteArray encode(const MapAnnotationStyle &value);
    static std::optional<MapAnnotationStyle> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<CoordinateWGS84> final
{
    static QByteArray encode(const CoordinateWGS84 &value);
    static std::optional<CoordinateWGS84> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<EntityMetadata> final
{
    static QByteArray encode(const EntityMetadata &value);
    static std::optional<EntityMetadata> decode(const QByteArray &bytes, QString *error = nullptr);
};

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_CORE_H
