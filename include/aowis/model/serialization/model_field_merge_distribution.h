#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_DISTRIBUTION_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_DISTRIBUTION_H

#include <aowis/model/serialization/model_field_merge_core.h>

#include <optional>
#include <QByteArray>
#include <QMap>
#include <QString>
#include <QUuid>

namespace aowis::model
{
// mergeModelFields() for the "hydraulic.*" kinds of the distribution network;
// nullopt for every other kind.
std::optional<ModelFieldMerge> mergeDistributionModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices = {});

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_DISTRIBUTION_H
