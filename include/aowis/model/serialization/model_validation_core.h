#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_CORE_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_CORE_H

#include <aowis/model/map/map_annotation.h>

#include <QString>
#include <QUuid>
#include <QVector>

namespace aowis::model
{
struct ModelValidationIssue
{
    QString path;
    QString description;
    // The entity to highlight. Set by the drainage and hydrology validation;
    // null for a problem of the whole network and in the other libraries,
    // which name the entity in the path only.
    QUuid entity_uuid = {};
};

struct ModelValidationReport
{
    QVector<ModelValidationIssue> issues;
    bool valid() const { return issues.isEmpty(); }
    QString summary() const;
};

// Strictly validate a single value before encoding or publishing a logical edit.
// Target existence/network membership require DVMDB candidate-graph validation.
ModelValidationReport validateMapAnnotation(const MapAnnotation &value);
ModelValidationReport validateMapAnnotationAnchor(const MapAnnotationAnchor &value);
ModelValidationReport validateMapAnnotationStyle(const MapAnnotationStyle &value);
ModelValidationReport validateMapAnnotationLayer(const MapAnnotationLayer &value);

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_CORE_H
