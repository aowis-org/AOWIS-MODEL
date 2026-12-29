#ifndef AOWIS_MODEL_CORE_MODEL_FIELD_MERGE_INTERNAL_H
#define AOWIS_MODEL_CORE_MODEL_FIELD_MERGE_INTERNAL_H

// Private to the MODEL libraries, never installed: the field-wise three-way
// merge shared by the mergeFieldsForType<T>() of every library.
#include "model_codec_internal.h"

#include <aowis/model/serialization/model_field_merge_core.h>

#include <QMap>

namespace aowis::model
{
namespace detail
{
// While changedModelFields() runs, the field merge records the name of every
// field whose left value differs from the base (left = after, base = before).
// One recorder per thread, shared by all MODEL libraries; the merge code
// itself is unchanged otherwise.
// Installs a recorder (nullptr: none) and returns the previous one.
QStringList *exchangeFieldChangeRecorder(QStringList *recorder);
bool recordsChangedFields();
void recordChangedField(const QString &name);

// Rejects a null UUID and absent or oversized images before any decoding.
bool mergeImagesAcceptable(const QUuid &object_uuid, const QByteArray &base,
    const QByteArray &left, const QByteArray &right);

// Field-wise merge comparison uses the same canonical QDataStream serialization
// primitives as ModelCodec. Never compare floats with approximate equality or
// rely on operator== for nested Model structs; compare encoded field bytes.
template<typename T> QByteArray encodedMergeField(const T &field)
{
    QByteArray bytes;
    CodecStream stream(&bytes, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_6_0);
    stream.setByteOrder(QDataStream::BigEndian);
    stream.setFloatingPointPrecision(QDataStream::DoublePrecision);
    writeValue(stream, field);
    return stream.status() == QDataStream::Ok ? bytes : QByteArray();
}

std::optional<QStringList> mergeAppendedMetadataTags(const QStringList &base,
    const QStringList &left, const QStringList &right);

template<typename T, typename Member>
void chooseMergeField(const T &base, const T &left, const T &right, T &merged,
    Member T::*member, const char *name, QStringList &conflicts,
    const QMap<QString, bool> &field_choices)
{
    // EntityMetadata is the only intentionally decomposed nested structure.
    // Its seven codec fields have stable independent meanings. Tags support
    // only disjoint append-only changes; other nested collections are atomic.
    if constexpr (std::is_same_v<Member, EntityMetadata>)
    {
        if (QString::fromLatin1(name) != QStringLiteral("metadata"))
        {
            conflicts.append(QString::fromLatin1(name));
            return;
        }
        const EntityMetadata &base_metadata = base.*member;
        const EntityMetadata &left_metadata = left.*member;
        const EntityMetadata &right_metadata = right.*member;
        EntityMetadata &merged_metadata = merged.*member;
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::enabled, "metadata.enabled", conflicts, field_choices);
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::model_role, "metadata.model_role", conflicts, field_choices);
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::date_added, "metadata.date_added", conflicts, field_choices);
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::date_installed, "metadata.date_installed", conflicts, field_choices);
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::description, "metadata.description", conflicts, field_choices);
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::comment, "metadata.comment", conflicts, field_choices);
        chooseMergeField(base_metadata, left_metadata, right_metadata, merged_metadata,
            &EntityMetadata::tags, "metadata.tags", conflicts, field_choices);
    }
    else
    {
        const QByteArray baseline = encodedMergeField(base.*member);
        const QByteArray left_bytes = encodedMergeField(left.*member);
        const QByteArray right_bytes = encodedMergeField(right.*member);
        if (left_bytes != baseline)
            recordChangedField(QString::fromLatin1(name));
        if (baseline.isEmpty() || left_bytes.isEmpty() || right_bytes.isEmpty())
            conflicts.append(QString::fromLatin1(name));
        else if (left_bytes == right_bytes || right_bytes == baseline)
            merged.*member = left.*member;
        else if (left_bytes == baseline)
            merged.*member = right.*member;
        else
        {
            if constexpr (std::is_same_v<Member, QStringList>)
            {
                if (QString::fromLatin1(name) == QStringLiteral("metadata.tags"))
                {
                    const std::optional<QStringList> appended = mergeAppendedMetadataTags(
                        base.*member, left.*member, right.*member);
                    if (appended)
                    {
                        merged.*member = *appended;
                        return;
                    }
                }
            }
            const QMap<QString, bool>::const_iterator choice = field_choices.constFind(QString::fromLatin1(name));
            if (choice == field_choices.cend())
                conflicts.append(QString::fromLatin1(name));
            else
                merged.*member = choice.value() ? right.*member : left.*member;
        }
    }
}

// Decodes the three images of one entity and merges it field by field. Call
// field() for every field of T, then result().
template<typename T> class EntityFieldMerge final
{
public:
    EntityFieldMerge(const QUuid &object_uuid, const QByteArray &baseline_bytes,
        const QByteArray &left_bytes, const QByteArray &right_bytes,
        const QMap<QString, bool> &field_choices)
        : base_(decodeCanonical(object_uuid, baseline_bytes)),
          left_(decodeCanonical(object_uuid, left_bytes)),
          right_(decodeCanonical(object_uuid, right_bytes)),
          merged_(this->left_), field_choices_(field_choices)
    {
    }

    template<typename Member> void field(Member T::*member, const char *name)
    {
        if (this->base_ && this->left_ && this->right_)
            chooseMergeField(*this->base_, *this->left_, *this->right_, *this->merged_, member, name,
                this->result_.conflicting_fields, this->field_choices_);
    }

    // nullopt if an image was invalid, noncanonical or of another object.
    std::optional<ModelFieldMerge> result() const
    {
        if (!this->base_ || !this->left_ || !this->right_)
            return std::nullopt;
        ModelFieldMerge merge = this->result_;
        if (merge.conflicting_fields.isEmpty())
        {
            merge.content = ModelCodec<T>::encode(*this->merged_);
            if (merge.content.isEmpty())
                return std::nullopt;
        }
        return merge;
    }

private:
    static std::optional<T> decodeCanonical(const QUuid &object_uuid, const QByteArray &bytes)
    {
        std::optional<T> value = ModelCodec<T>::decode(bytes);
        if (!value || value->uuid != object_uuid || ModelCodec<T>::encode(*value) != bytes)
            return std::nullopt;
        return value;
    }

    std::optional<T> base_, left_, right_, merged_;
    const QMap<QString, bool> &field_choices_;
    ModelFieldMerge result_;
};

} // namespace detail

template<typename T>
std::optional<ModelFieldMerge> mergeFieldsForType(const QUuid &object_uuid,
    const QByteArray &baseline_bytes, const QByteArray &left_bytes,
    const QByteArray &right_bytes, const QMap<QString, bool> &field_choices);
} // namespace aowis::model

#endif // AOWIS_MODEL_CORE_MODEL_FIELD_MERGE_INTERNAL_H
