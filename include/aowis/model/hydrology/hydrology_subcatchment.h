#ifndef AOWIS_MODEL_HYDROLOGY_SUBCATCHMENT_H
#define AOWIS_MODEL_HYDROLOGY_SUBCATCHMENT_H

#include <optional>

#include <QList>
#include <QString>
#include <QUuid>
#include <QtGlobal>

#include "../entity.h"
#include "../gis.h"
#include "hydrology_types.h"

// Infiltration on the pervious part of a subcatchment. Only the fields
// applicable to method are used.
struct HydrologyInfiltration
{
    HydrologyInfiltrationMethod method = HydrologyInfiltrationMethod::Horton;

    // Horton and ModifiedHorton
    double maximum_infiltration_rate_mm_per_h = 0.0;
    double minimum_infiltration_rate_mm_per_h = 0.0;
    double infiltration_decay_coefficient_per_h = 0.0;
    // Absent = unlimited.
    std::optional<double> maximum_infiltration_depth_mm;

    // GreenAmpt and ModifiedGreenAmpt
    double soil_suction_head_mm = 0.0;
    double saturated_hydraulic_conductivity_mm_per_h = 0.0;
    // At the start of the simulation.
    double soil_moisture_deficit = 0.0;

    // CurveNumber
    double curve_number = 80.0;

    // Horton, ModifiedHorton and CurveNumber: time a saturated soil needs to
    // dry completely.
    quint64 soil_drying_time_s = 604800;
};

struct HydrologySubcatchment
{
    QString id;
    QUuid uuid;

    // Boundary polygon, not closed: the last vertex connects to the first.
    // Empty if the subcatchment has not been drawn.
    QList<CoordinateWGS84> boundary_vertices;

    // Null = no rain falls on the subcatchment.
    QUuid rain_gauge_uuid;

    // Only the UUID applicable to outlet_type is used.
    HydrologySubcatchmentOutletType outlet_type = HydrologySubcatchmentOutletType::None;
    QUuid outlet_node_uuid;
    QUuid outlet_subcatchment_uuid;

    // Area of the polygon, and the surveyed area that takes precedence.
    double catchment_area_calculated_m2 = 0.0;
    std::optional<double> catchment_area_measured_m2;
    double catchment_width_m = 0.0;
    double surface_slope_percent = 0.0;

    double impervious_area_percent = 0.0;
    double zero_depression_storage_percent = 0.0;

    double overland_flow_roughness_impervious = 0.013;
    double overland_flow_roughness_pervious = 0.1;
    double depression_storage_depth_impervious_mm = 0.0;
    double depression_storage_depth_pervious_mm = 0.0;

    HydrologyInternalRouting internal_routing = HydrologyInternalRouting::None;
    // Share of the runoff that takes the internal_routing way.
    double internally_routed_runoff_percent = 100.0;

    HydrologyInfiltration infiltration;

    EntityMetadata metadata;
};

#endif // AOWIS_MODEL_HYDROLOGY_SUBCATCHMENT_H
