#ifndef AOWIS_MODEL_MAP_MAP_ANNOTATION_H
#define AOWIS_MODEL_MAP_MAP_ANNOTATION_H

#include <aowis/model/gis.h>

#include <optional>
#include <QString>
#include <QUuid>

// Domain-neutral, revisioned project presentation values. Storage ownership,
// entity existence and anchor closure are validated by the DVMDB adapter.
enum class MapAnnotationDomain
{
    Distribution,
    Drainage
};

enum class MapAnnotationTextSize
{
    Small,
    Normal,
    Large
};

struct MapAnnotationAnchor
{
    QUuid entity_uuid;
    // Stable MODEL type key, not a translated UI label.
    QString entity_type;
    double offset_east_m = 0.0;
    double offset_north_m = 0.0;
    // Required for links: fraction of geographic polyline length from the
    // from-node to the to-node (not the measured hydraulic length).
    std::optional<double> link_fraction;
};

struct MapAnnotationStyle
{
    MapAnnotationTextSize text_size = MapAnnotationTextSize::Normal;
    bool show_background = false;
    // Existing monitor visibility flag. The editor ignores it.
    bool visible = true;
    // Master map visibility: false keeps the note accessible in the inspector.
    bool show_on_map = true;
    // 3D presentation: metres above the terrain at the annotation's own
    // resolved position, not an absolute WGS84 or hydraulic elevation.
    double height_above_ground_m = 0.0;
};

struct MapAnnotation
{
    QUuid uuid;
    QString text;
    // Last explicitly placed position; anchored positions are derived at render time.
    CoordinateWGS84 position_wgs84;
    std::optional<MapAnnotationAnchor> anchor;
    MapAnnotationStyle style;
};

// This is only the canonical layer metadata, NOT an inline member list.
// Ordered annotation membership belongs to DVMDB's native layer chunks.
struct MapAnnotationLayer
{
    QUuid uuid;
    MapAnnotationDomain domain = MapAnnotationDomain::Distribution;
    std::optional<QUuid> owner_network_uuid;
};

// Canonical edit keys. The layer-root event carries a ModelCodec<MapAnnotationLayer>
// image; membership is DVMDB-owned, never embedded in that image.
namespace aowis::model
{
inline constexpr double mapAnnotationMaximumHeightM = 10000.0;
inline constexpr const char *mapAnnotationEditType = "map.annotation";
inline constexpr const char *mapAnnotationLayerRootEditType = "MapAnnotationLayerRoot";

// Returns the owning engineering domain for a supported anchor type.
// An absent result means the type cannot be an annotation target.
// DVMDB must additionally verify target existence and same-network ownership.
std::optional<MapAnnotationDomain> mapAnnotationAnchorTargetDomain(const QString &entityType);
// True for a supported target whose anchor requires a link fraction.
bool mapAnnotationAnchorIsLink(const QString &entityType);
} // namespace aowis::model

#endif // AOWIS_MODEL_MAP_MAP_ANNOTATION_H
