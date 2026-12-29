#ifndef AOWIS_MODEL_HYDRAULIC_DRAINAGE_ROOT_EDIT_H
#define AOWIS_MODEL_HYDRAULIC_DRAINAGE_ROOT_EDIT_H

#include <aowis/model/drainage/network_hydraulic_drainage.h>
#include <aowis/model/serialization/model_codec_drainage.h>

#include <optional>
#include <utility>

// The root edit of a network carries its metadata only, never its entity
// collections; see hydraulic_distribution_root_edit.h.
namespace aowis::model
{
inline constexpr const char *hydraulicDrainageRootEditType = "NetworkHydraulicDrainageRoot";

inline void clearHydraulicDrainageRootCollections(NetworkHydraulicDrainage &network)
{
    network.curves_storage_area.clear();
    network.curves_pump_head.clear();
    network.curves_pump_depth.clear();
    network.nodes_manholes.clear();
    network.nodes_outfalls.clear();
    network.nodes_storages.clear();
    network.links_conduits.clear();
    network.links_pumps.clear();
    network.links_weirs.clear();
    network.links_orifices.clear();
}

inline NetworkHydraulicDrainage hydraulicDrainageRootMetadata(const NetworkHydraulicDrainage &network)
{
    NetworkHydraulicDrainage metadata = network;
    clearHydraulicDrainageRootCollections(metadata);
    return metadata;
}

inline QByteArray hydraulicDrainageRootImage(const NetworkHydraulicDrainage &network)
{
    return ModelCodec<NetworkHydraulicDrainage>::encode(hydraulicDrainageRootMetadata(network));
}

inline std::optional<NetworkHydraulicDrainage> decodeHydraulicDrainageRootImage(
    const QByteArray &image, QString *error = nullptr)
{
    const std::optional<NetworkHydraulicDrainage> result = ModelCodec<NetworkHydraulicDrainage>::decode(image, error);
    if (!result.has_value() || result->uuid.isNull() || hydraulicDrainageRootImage(*result) != image)
    {
        if (error) *error = QStringLiteral("Invalid or noncanonical network-root metadata image");
        return std::nullopt;
    }
    return result;
}

inline bool applyHydraulicDrainageRootMetadata(NetworkHydraulicDrainage &network, const NetworkHydraulicDrainage &metadata)
{
    if (metadata.uuid != network.uuid)
        return false;
    NetworkHydraulicDrainage updated = metadata;
    updated.curves_storage_area = network.curves_storage_area;
    updated.curves_pump_head = network.curves_pump_head;
    updated.curves_pump_depth = network.curves_pump_depth;
    updated.nodes_manholes = network.nodes_manholes;
    updated.nodes_outfalls = network.nodes_outfalls;
    updated.nodes_storages = network.nodes_storages;
    updated.links_conduits = network.links_conduits;
    updated.links_pumps = network.links_pumps;
    updated.links_weirs = network.links_weirs;
    updated.links_orifices = network.links_orifices;
    network = std::move(updated);
    return true;
}
} // namespace aowis::model

#endif // AOWIS_MODEL_HYDRAULIC_DRAINAGE_ROOT_EDIT_H
