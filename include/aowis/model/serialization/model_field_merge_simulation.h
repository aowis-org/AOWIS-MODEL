#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_SIMULATION_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_SIMULATION_H

#include <aowis/model/serialization/model_field_merge_core.h>

#include <optional>
#include <QByteArray>
#include <QMap>
#include <QString>
#include <QUuid>

namespace aowis::model
{
// mergeModelFields() for the "simulation.*" kinds; nullopt for every other kind.
std::optional<ModelFieldMerge> mergeSimulationModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices = {});

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_SIMULATION_H
