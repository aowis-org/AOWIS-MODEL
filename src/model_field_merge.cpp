// The only code that knows the entity kinds of every MODEL library.
#include "core/model_field_merge_internal.h"

#include <aowis/model/serialization/model_field_merge.h>
#include <aowis/model/serialization/model_field_merge_distribution.h>
#include <aowis/model/serialization/model_field_merge_drainage.h>
#include <aowis/model/serialization/model_field_merge_hydrology.h>
#include <aowis/model/serialization/model_field_merge_simulation.h>

namespace aowis::model
{
std::optional<ModelFieldMerge> mergeModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices)
{
    // Kinds are prefixed with their domain, so exactly one library owns each.
    if (kind.startsWith(QStringLiteral("map.")))
        return mergeCoreModelFields(object_uuid, kind, base, left, right, field_choices);
    if (kind.startsWith(QStringLiteral("hydraulic.")))
        return mergeDistributionModelFields(object_uuid, kind, base, left, right, field_choices);
    if (kind.startsWith(QStringLiteral("drainage.")))
        return mergeDrainageModelFields(object_uuid, kind, base, left, right, field_choices);
    if (kind.startsWith(QStringLiteral("hydrology.")))
        return mergeHydrologyModelFields(object_uuid, kind, base, left, right, field_choices);
    if (kind.startsWith(QStringLiteral("simulation.")))
        return mergeSimulationModelFields(object_uuid, kind, base, left, right, field_choices);
    return std::nullopt;
}

std::optional<QStringList> changedModelFields(const QUuid &object_uuid, const QString &kind,
    const QByteArray &before, const QByteArray &after)
{
    // A field merge of (base = before, left = after, right = before) never
    // conflicts and visits every field; the recorder collects the fields
    // where `after` differs. Same names as mergeModelFields() conflicts.
    QStringList changed;
    QStringList *const previous = detail::exchangeFieldChangeRecorder(&changed);
    const std::optional<ModelFieldMerge> merged =
        mergeModelFields(object_uuid, kind, before, after, before, {});
    detail::exchangeFieldChangeRecorder(previous);
    if (!merged)
        return std::nullopt;
    return changed;
}

} // namespace aowis::model
