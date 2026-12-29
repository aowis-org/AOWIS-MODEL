// Links AOWIS::ModelCore only.
#include <aowis/model/edit/model_edit_history.h>
#include <aowis/model/serialization/model_codec_core.h>
#include <aowis/model/serialization/model_field_merge_core.h>
#include <aowis/model/serialization/model_validation_core.h>
#include <aowis/model/uuid.h>

#include <iostream>

namespace
{
bool require(bool condition, const char *message)
{
    if (!condition)
        std::cerr << "FAILED: " << message << '\n';
    return condition;
}
} // namespace

int main()
{
    using namespace aowis::model;
    bool passed = true;

    MapAnnotation annotation;
    annotation.uuid = createUuidV7();
    annotation.text = QStringLiteral("Note");
    const QByteArray before = ModelCodec<MapAnnotation>::encode(annotation);
    passed &= require(ModelCodec<MapAnnotation>::decode(before).has_value(), "annotation round trip");

    annotation.text = QStringLiteral("Changed");
    const QByteArray after = ModelCodec<MapAnnotation>::encode(annotation);
    const std::optional<ModelFieldMerge> merged = mergeCoreModelFields(
        annotation.uuid, QStringLiteral("map.annotation"), before, after, before);
    passed &= require(merged && merged->content == after, "annotation field merge");
    passed &= require(!mergeCoreModelFields(annotation.uuid, QStringLiteral("hydraulic.pipe"),
                                            before, after, before),
                      "core merges no distribution kind");

    EntityMetadata metadata;
    metadata.tags = QStringList{QStringLiteral("a")};
    const std::optional<EntityMetadata> decoded =
        ModelCodec<EntityMetadata>::decode(ModelCodec<EntityMetadata>::encode(metadata));
    passed &= require(decoded && decoded->tags == metadata.tags, "metadata round trip");

    annotation.style.height_above_ground_m = -1.0;
    passed &= require(!validateMapAnnotation(annotation).valid(), "annotation validation");
    return passed ? 0 : 1;
}
