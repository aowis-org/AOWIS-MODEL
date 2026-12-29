#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_CORE_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_CORE_H

#include <optional>
#include <QByteArray>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QUuid>

namespace aowis::model
{
// Result of a field merge; see mergeModelFields() in model_field_merge.h.
struct ModelFieldMerge
{
    QByteArray content; // Nonempty only when conflicting_fields is empty.
    QStringList conflicting_fields;
};

// mergeModelFields() for the core kinds "map.annotation" and
// "map.annotation_layer"; nullopt for every other kind.
std::optional<ModelFieldMerge> mergeCoreModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices = {});

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_CORE_H
