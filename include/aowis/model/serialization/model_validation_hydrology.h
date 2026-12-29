#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_HYDROLOGY_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_HYDROLOGY_H

#include <aowis/model/hydrology/hydrology_catchment.h>
#include <aowis/model/serialization/model_validation_core.h>

#include <QSet>
#include <QUuid>

namespace aowis::model
{
// UUIDs, references within the catchment and the value rules
// (docs/model-value-rules.md). Null references and values not set yet are
// valid. Every issue names its entity in entity_uuid.
ModelValidationReport validateHydrologyCatchment(const HydrologyCatchment &catchment);

// The references into the drainage network, which this library doesn't know:
// pass the network's UUID and hydraulicDrainageNodeUuids().
ModelValidationReport validateHydrologyOutletNodes(const HydrologyCatchment &catchment,
    const QUuid &drainage_network_uuid, const QSet<QUuid> &drainage_node_uuids);

// The value rules of a single entity.
ModelValidationReport validateHydrologyEntityValues(const HydrologyRainSeries &entity);
ModelValidationReport validateHydrologyEntityValues(const HydrologyRainGauge &entity);
ModelValidationReport validateHydrologyEntityValues(const HydrologySubcatchment &entity);

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_HYDROLOGY_H
