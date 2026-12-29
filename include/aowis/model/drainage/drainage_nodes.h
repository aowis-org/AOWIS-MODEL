#ifndef AOWIS_MODEL_DRAINAGE_NODES_H
#define AOWIS_MODEL_DRAINAGE_NODES_H

#include <QString>
#include <QUuid>

#include "../entity.h"
#include "../gis.h"
#include "drainage_types.h"

// Depths are measured upwards from the invert, the lowest inside point of the
// structure. Rim elevation = invert_elevation_m + structure_depth_m.

struct DrainageNodeManhole
{
    QString id;
    QUuid uuid;

    CoordinateWGS84 coordinate_wgs84;

    double invert_elevation_m = 0.0;
    double structure_depth_m = 0.0;
    double initial_water_depth_m = 0.0;

    // Head above the rim held back before the manhole floods, for example by
    // a bolted cover.
    double surcharge_depth_m = 0.0;

    // Surface area on which flood water stands until it can flow back.
    // 0 = flood water leaves the network.
    double ponded_area_m2 = 0.0;

    EntityMetadata metadata;
};

struct DrainageNodeOutfall
{
    QString id;
    QUuid uuid;

    CoordinateWGS84 coordinate_wgs84;

    double invert_elevation_m = 0.0;

    DrainageNodeOutfallBoundaryType boundary_type = DrainageNodeOutfallBoundaryType::FreeOutfall;
    // Only for FixedHead: elevation of the receiving water surface.
    double boundary_hydraulic_head_m = 0.0;

    // Keeps receiving water from flowing back into the network.
    bool has_flap_gate = false;

    EntityMetadata metadata;
};

struct DrainageNodeStorage
{
    QString id;
    QUuid uuid;

    CoordinateWGS84 coordinate_wgs84;

    double invert_elevation_m = 0.0;
    double structure_depth_m = 0.0;
    double initial_water_depth_m = 0.0;
    double surcharge_depth_m = 0.0;

    // Only the field applicable to geometry_input_type is used.
    DrainageNodeStorageGeometryInputType geometry_input_type = DrainageNodeStorageGeometryInputType::UniformArea;
    double surface_area_m2 = 0.0;
    QUuid area_curve_uuid;

    EntityMetadata metadata;
};

#endif // AOWIS_MODEL_DRAINAGE_NODES_H
