#ifndef AOWIS_MODEL_CORE_MODEL_CODEC_INTERNAL_H
#define AOWIS_MODEL_CORE_MODEL_CODEC_INTERNAL_H

// Private to the MODEL libraries, never installed: the canonical encoding
// primitives behind every ModelCodec<T>. Each library implements the structs
// of its own headers with these primitives, in its own model_codec.cpp.
#include <aowis/model/serialization/model_codec_core.h>
#include <aowis/model/value_kind.h>

#include <QDataStream>
#include <QDate>
#include <QDateTime>
#include <QIODevice>
#include <QList>
#include <QStringList>
#include <algorithm>
#include <cmath>
#include <optional>
#include <type_traits>
#include <utility>
#include <vector>

namespace aowis::model::detail
{
constexpr quint32 codec_magic = 0x414d4435; // AMD5
// Pre-release breaking change: old hydraulic map-label records are unsupported.
constexpr quint32 codec_format = 2;
// Only annotation payloads using the new placement/visibility fields need v3.
// Keep all existing v2 canonical images (including their content hashes).
constexpr quint32 annotation_extended_format = 3;
// Only positive flag heights need v4. Keep v2/v3 images and hashes unchanged.
constexpr quint32 annotation_height_format = 4;
constexpr quint32 maximum_list_length = 1000000;

// The stream passed to every writeStruct()/readStruct(). Its namespace lets
// writeValue()/readValue() find the overloads of any MODEL library by
// argument-dependent lookup: define them in aowis::model::detail.
class CodecStream final : public QDataStream
{
public:
    using QDataStream::QDataStream;
};

// Timestamps are stored as milliseconds since 1970 in UTC. Local times are
// rejected, not converted: their zone would be lost without notice.
void writeTimestamp(CodecStream &stream, const QDateTime &value);
void readTimestamp(CodecStream &stream, QDateTime &value);

void writeStruct(CodecStream &stream, const CoordinateWGS84 &value);
void readStruct(CodecStream &stream, CoordinateWGS84 &value);
void writeStruct(CodecStream &stream, const EntityMetadata &value);
void readStruct(CodecStream &stream, EntityMetadata &value);

// Declared enumerators of every persisted enum, generated at configure time
// from the Model headers by tools/check_model_codec.py, one file per library.
// An enum without a generated entry fails to compile here instead of being
// stored unchecked.
template<typename T> struct ModelEnumValues;
#include "core_enum_values.inc"

template<typename T> bool declaredEnumerator(qint32 raw)
{
    for (const T value : ModelEnumValues<T>::values)
        if (static_cast<qint32>(value) == raw)
            return true;
    return false;
}

template<typename T> struct IsOptional : std::false_type {};
template<typename T> struct IsOptional<std::optional<T>> : std::true_type { using Value = T; };
template<typename T> struct IsQList : std::false_type {};
template<typename T> struct IsQList<QList<T>> : std::true_type { using Value = T; };

// Specialized by a library for the element types of its entity collections.
// A QList of these is a set: written in canonical UUID order, read only in
// that order (see canonicalUuidLess in model_codec_core.h).
template<typename T> struct IsCanonicalSetMember : std::false_type {};

template<typename T> bool canonicallyOrdered(const QList<T> &list)
{
    for (qsizetype index = 1; index < list.size(); ++index)
        if (canonicalUuidLess(list.at(index).uuid, list.at(index - 1).uuid))
            return false;
    return true;
}

template<typename T> void writeValue(CodecStream &stream, const T &value)
{
    if constexpr (IsOptional<T>::value)
    {
        stream << static_cast<quint8>(value.has_value() ? 1 : 0);
        if (value.has_value())
            writeValue(stream, *value);
    }
    else if constexpr (std::is_same_v<T, QStringList>)
        stream << value;
    else if constexpr (std::is_same_v<T, QDateTime>)
        writeTimestamp(stream, value);
    else if constexpr (IsQList<T>::value)
    {
        stream << static_cast<quint32>(value.size());
        if constexpr (IsCanonicalSetMember<typename IsQList<T>::Value>::value)
        {
            // A set: canonical bytes never depend on the in-memory order.
            // Already sorted lists (anything decoded or loaded from DVMDB)
            // are written directly; otherwise through a sorted index.
            if (!canonicallyOrdered(value))
            {
                std::vector<const typename IsQList<T>::Value *> ordered;
                ordered.reserve(static_cast<std::size_t>(value.size()));
                for (const typename IsQList<T>::Value &item : value)
                    ordered.push_back(&item);
                std::stable_sort(ordered.begin(), ordered.end(),
                                 [](const typename IsQList<T>::Value *first,
                                    const typename IsQList<T>::Value *second)
                                 { return canonicalUuidLess(first->uuid, second->uuid); });
                for (const typename IsQList<T>::Value *item : ordered)
                    writeValue(stream, *item);
                return;
            }
        }
        for (const typename IsQList<T>::Value &item : value)
            writeValue(stream, item);
    }
    else if constexpr (std::is_enum_v<T>)
    {
        // Never store a value outside the declared enumerators.
        if (!declaredEnumerator<T>(static_cast<qint32>(value)))
            stream.setStatus(QDataStream::WriteFailed);
        else
            stream << static_cast<qint32>(value);
    }
    else if constexpr (std::is_floating_point_v<T>)
    {
        // NaN and infinities are never stored.
        if (!std::isfinite(value))
            stream.setStatus(QDataStream::WriteFailed);
        else
            stream << value;
    }
    else if constexpr (std::is_same_v<T, QString> || std::is_same_v<T, QUuid> ||
                       std::is_same_v<T, QDate> || std::is_arithmetic_v<T>)
        stream << value;
    else
        writeStruct(stream, value);
}

template<typename T> void readValue(CodecStream &stream, T &value)
{
    if (stream.status() != QDataStream::Ok)
        return;
    if constexpr (IsOptional<T>::value)
    {
        quint8 flag = 0;
        stream >> flag;
        if (flag > 1)
            stream.setStatus(QDataStream::ReadCorruptData);
        else if (flag == 0)
            value.reset();
        else
        {
            typename IsOptional<T>::Value item{};
            readValue(stream, item);
            if (stream.status() == QDataStream::Ok)
                value = std::move(item);
        }
    }
    else if constexpr (std::is_same_v<T, QStringList>)
        stream >> value;
    else if constexpr (std::is_same_v<T, QDateTime>)
        readTimestamp(stream, value);
    else if constexpr (IsQList<T>::value)
    {
        quint32 count = 0;
        stream >> count;
        if (count > maximum_list_length)
        {
            stream.setStatus(QDataStream::ReadCorruptData);
            return;
        }
        T result;
        for (quint32 index = 0; index < count && stream.status() == QDataStream::Ok; ++index)
        {
            typename IsQList<T>::Value item{};
            readValue(stream, item);
            if (stream.status() == QDataStream::Ok)
                result.append(std::move(item));
        }
        // A set in any other than the canonical order is not canonical data.
        if constexpr (IsCanonicalSetMember<typename IsQList<T>::Value>::value)
            if (stream.status() == QDataStream::Ok && !canonicallyOrdered(result))
                stream.setStatus(QDataStream::ReadCorruptData);
        if (stream.status() == QDataStream::Ok)
            value = std::move(result);
    }
    else if constexpr (std::is_enum_v<T>)
    {
        qint32 raw = 0;
        stream >> raw;
        if (stream.status() == QDataStream::Ok && !declaredEnumerator<T>(raw))
            stream.setStatus(QDataStream::ReadCorruptData);
        else
            value = static_cast<T>(raw);
    }
    else if constexpr (std::is_floating_point_v<T>)
    {
        stream >> value;
        if (stream.status() == QDataStream::Ok && !std::isfinite(value))
            stream.setStatus(QDataStream::ReadCorruptData);
    }
    else if constexpr (std::is_same_v<T, QString> || std::is_same_v<T, QUuid> ||
                       std::is_same_v<T, QDate> || std::is_arithmetic_v<T>)
        stream >> value;
    else
        readStruct(stream, value);
}

// Envelope formats of a struct. The primary template covers every struct with
// a single layout; the core codec specializes it for map annotations.
template<typename T> struct StructFormat
{
    static bool supported(quint32 format) { return format == codec_format; }
    static quint32 select(const T &) { return codec_format; }
    static void write(CodecStream &stream, const T &value, quint32) { writeStruct(stream, value); }
    static void read(CodecStream &stream, T &value, quint32) { readStruct(stream, value); }
};

template<typename T> QByteArray encodeTyped(const T &value, const QString &type_name)
{
    QByteArray bytes;
    CodecStream stream(&bytes, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_6_0);
    stream.setByteOrder(QDataStream::BigEndian);
    stream.setFloatingPointPrecision(QDataStream::DoublePrecision);
    const quint32 format = StructFormat<T>::select(value);
    stream << codec_magic << format << type_name;
    StructFormat<T>::write(stream, value, format);
    return stream.status() == QDataStream::Ok ? bytes : QByteArray();
}

template<typename T> std::optional<T> decodeTyped(const QByteArray &bytes,
                                                   const QString &type_name, QString *error)
{
    // QDataStream protects against truncated values. Cap external payloads
    // before allocating containers; reject trailing bytes and mismatched tags.
    if (bytes.size() > 256 * 1024 * 1024)
    {
        if (error) *error = QStringLiteral("Model payload exceeds 256 MiB limit");
        return std::nullopt;
    }
    CodecStream stream(bytes);
    stream.setVersion(QDataStream::Qt_6_0);
    stream.setByteOrder(QDataStream::BigEndian);
    stream.setFloatingPointPrecision(QDataStream::DoublePrecision);
    quint32 magic = 0;
    quint32 format = 0;
    QString stored_type;
    stream >> magic >> format >> stored_type;
    if (stream.status() != QDataStream::Ok || magic != codec_magic ||
        !StructFormat<T>::supported(format) || stored_type != type_name)
    {
        if (error) *error = QStringLiteral("Invalid model type or unsupported codec format");
        return std::nullopt;
    }
    T value{};
    StructFormat<T>::read(stream, value, format);
    // Exactly one canonical format per value.
    if (stream.status() == QDataStream::Ok && StructFormat<T>::select(value) != format)
        stream.setStatus(QDataStream::ReadCorruptData);
    if (stream.status() != QDataStream::Ok || !stream.atEnd())
    {
        if (error) *error = QStringLiteral("Truncated, corrupted or extended model data, a non-finite number, an undeclared enumerator or an entity collection not in ascending UUID order");
        return std::nullopt;
    }
    return value;
}

} // namespace aowis::model::detail

#endif // AOWIS_MODEL_CORE_MODEL_CODEC_INTERNAL_H
