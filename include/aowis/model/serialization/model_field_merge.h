#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_H

#include <aowis/model/serialization/model_field_merge_core.h>

#include <optional>
#include <QByteArray>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QUuid>

namespace aowis::model
{
// Both functions dispatch over the kinds of all MODEL libraries and therefore
// need AOWIS::Model, not only one of its libraries.
//
// Internal, schema-aware top-level field merge. A nullopt result means that
// the kind/payload cannot be safely merged and must retain entity-level
// conflict handling. EntityMetadata is merged by its seven subfields; other nested values and collections are atomic fields.
// Kind "hydraulic.network_root" merges network-root metadata images
// (aowis::model::hydraulicDistributionRootImage): every scalar root field separately, the
// option groups and map backdrop by their fields ("options_hydraulic.accuracy"),
// multi_species as one field, and the project units by name, source profile
// and per quantity ("presentation_units.units.<quantity>"); adding/removing
// the whole unit set against a change on the other side is "presentation_units".
// "drainage.network_root" and "hydrology.catchment_root" are the root metadata
// images of NetworkHydraulicDrainage and HydrologyCatchment.
// "simulation.drainage_setup" is a DrainageSimulationSetup.
// field_choices maps an explicitly conflicting field name to whether the
// right side wins. Unknown names are rejected by the commit caller.
std::optional<ModelFieldMerge> mergeModelFields(const QUuid &object_uuid,
    const QString &kind, const QByteArray &base, const QByteArray &left,
    const QByteArray &right, const QMap<QString, bool> &field_choices = {});

// The fields of `after` that differ from `before` (two canonical images of the
// same object of `kind`), in field order and named exactly as
// mergeModelFields() names conflicting fields and accepts field choices:
// "diameter_mm", "metadata.description", "placement",
// "options_hydraulic.headloss_formula", "presentation_units.units.<quantity>".
// A nested list is one field. nullopt for an unknown kind or an invalid or
// noncanonical image. A three-way diff is two calls: base->target, base->source.
std::optional<QStringList> changedModelFields(const QUuid &object_uuid, const QString &kind,
    const QByteArray &before, const QByteArray &after);

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_FIELD_MERGE_H
