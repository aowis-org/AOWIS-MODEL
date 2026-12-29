#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_DRAINAGE_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_DRAINAGE_H

#include <aowis/model/drainage/network_hydraulic_drainage.h>
#include <aowis/model/serialization/model_validation_core.h>

#include <QSet>
#include <QUuid>

namespace aowis::model
{
// Every manhole, outfall and storage: the valid targets of a runoff outlet.
QSet<QUuid> hydraulicDrainageNodeUuids(const NetworkHydraulicDrainage &network);

// UUIDs, references and the value rules (docs/model-value-rules.md). Null
// references and values not set yet are valid. Whether the network is complete
// enough to simulate is checked on export to a solver. Every issue names its
// entity in entity_uuid.
ModelValidationReport validateHydraulicDrainageNetwork(const NetworkHydraulicDrainage &network);

// The value rules of a single entity.
ModelValidationReport validateDrainageEntityValues(const DrainageCurveStorageArea &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageCurvePumpHead &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageCurvePumpDepth &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageNodeManhole &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageNodeOutfall &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageNodeStorage &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageLinkConduit &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageLinkPump &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageLinkWeir &entity);
ModelValidationReport validateDrainageEntityValues(const DrainageLinkOrifice &entity);

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_DRAINAGE_H
