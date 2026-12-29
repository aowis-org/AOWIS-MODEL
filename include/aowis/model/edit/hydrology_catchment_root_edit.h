#ifndef AOWIS_MODEL_HYDROLOGY_CATCHMENT_ROOT_EDIT_H
#define AOWIS_MODEL_HYDROLOGY_CATCHMENT_ROOT_EDIT_H

#include <aowis/model/hydrology/hydrology_catchment.h>
#include <aowis/model/serialization/model_codec_hydrology.h>

#include <optional>
#include <utility>

// The root edit of a catchment carries its metadata only, never its entity
// collections; see hydraulic_distribution_root_edit.h.
namespace aowis::model
{
inline constexpr const char *hydrologyCatchmentRootEditType = "HydrologyCatchmentRoot";

inline void clearHydrologyCatchmentRootCollections(HydrologyCatchment &catchment)
{
    catchment.rain_series.clear();
    catchment.rain_gauges.clear();
    catchment.subcatchments.clear();
}

inline HydrologyCatchment hydrologyCatchmentRootMetadata(const HydrologyCatchment &catchment)
{
    HydrologyCatchment metadata = catchment;
    clearHydrologyCatchmentRootCollections(metadata);
    return metadata;
}

inline QByteArray hydrologyCatchmentRootImage(const HydrologyCatchment &catchment)
{
    return ModelCodec<HydrologyCatchment>::encode(hydrologyCatchmentRootMetadata(catchment));
}

inline std::optional<HydrologyCatchment> decodeHydrologyCatchmentRootImage(
    const QByteArray &image, QString *error = nullptr)
{
    const std::optional<HydrologyCatchment> result = ModelCodec<HydrologyCatchment>::decode(image, error);
    if (!result.has_value() || result->uuid.isNull() || hydrologyCatchmentRootImage(*result) != image)
    {
        if (error) *error = QStringLiteral("Invalid or noncanonical catchment-root metadata image");
        return std::nullopt;
    }
    return result;
}

inline bool applyHydrologyCatchmentRootMetadata(HydrologyCatchment &catchment, const HydrologyCatchment &metadata)
{
    if (metadata.uuid != catchment.uuid)
        return false;
    HydrologyCatchment updated = metadata;
    updated.rain_series = catchment.rain_series;
    updated.rain_gauges = catchment.rain_gauges;
    updated.subcatchments = catchment.subcatchments;
    catchment = std::move(updated);
    return true;
}
} // namespace aowis::model

#endif // AOWIS_MODEL_HYDROLOGY_CATCHMENT_ROOT_EDIT_H
