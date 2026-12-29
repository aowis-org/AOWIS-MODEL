#ifndef AOWIS_MODEL_DRAINAGE_LINKS_H
#define AOWIS_MODEL_DRAINAGE_LINKS_H

#include <optional>

#include <QList>
#include <QString>
#include <QUuid>

#include "../entity.h"
#include "../gis.h"
#include "drainage_types.h"

// Flow is positive from node_uuid_from to node_uuid_to. All offsets are
// heights above the invert of the node they refer to.

struct DrainageLinkConduit
{
    QString id;
    QUuid uuid;

    QUuid node_uuid_from;
    QUuid node_uuid_to;
    // Bends between the two nodes, without the nodes themselves.
    QList<CoordinateWGS84> vertices;

    double length_calculated_m = 0.0;
    std::optional<double> length_measured_m;

    // Circular uses diameter_mm. Egg and Horseshoe use the height only.
    // The rectangular shapes use height and width.
    DrainageLinkConduitShape shape = DrainageLinkConduitShape::Circular;
    double diameter_mm = 0.0;
    double cross_section_height_m = 0.0;
    double cross_section_width_m = 0.0;
    // Identical parallel conduits represented by this one.
    int barrel_count = 1;

    double roughness_chezy_manning = 0.013;

    double invert_offset_from_m = 0.0;
    double invert_offset_to_m = 0.0;

    double minor_loss_coefficient_entry = 0.0;
    double minor_loss_coefficient_exit = 0.0;
    // Bends and other losses along the conduit.
    double minor_loss_coefficient_average = 0.0;

    bool has_flap_gate = false;

    EntityMetadata metadata;
};

struct DrainageLinkPump
{
    QString id;
    QUuid uuid;

    QUuid node_uuid_from;
    QUuid node_uuid_to;
    QList<CoordinateWGS84> vertices;

    // Only the curve applicable to definition_type is used.
    DrainageLinkPumpDefinitionType definition_type = DrainageLinkPumpDefinitionType::HeadCurve;
    QUuid head_curve_uuid;
    QUuid depth_curve_uuid;

    DrainageLinkPumpInitialStatus initial_status = DrainageLinkPumpInitialStatus::On;

    // Water depths at the from-node. Absent = the pump is not switched by depth.
    std::optional<double> startup_water_depth_m;
    std::optional<double> shutoff_water_depth_m;

    EntityMetadata metadata;
};

struct DrainageLinkWeir
{
    QString id;
    QUuid uuid;

    QUuid node_uuid_from;
    QUuid node_uuid_to;
    QList<CoordinateWGS84> vertices;

    DrainageLinkWeirType type = DrainageLinkWeirType::Transverse;

    // Height of the crest (of the notch for VNotch) above the from-node invert.
    double crest_offset_m = 0.0;
    double cross_section_height_m = 0.0;
    // Transverse: crest length. VNotch: width at the top, so that the side
    // slope ratio is cross_section_width_m / (2 * cross_section_height_m).
    double cross_section_width_m = 0.0;

    // Dimensionless Cd, with s = side slope ratio:
    //   Transverse: Q = (2/3)  * Cd * b * sqrt(2 g) * h^(3/2)
    //   VNotch:     Q = (8/15) * Cd * s * sqrt(2 g) * h^(5/2)
    // Backends whose coefficient includes sqrt(2 g) convert it.
    double weir_discharge_coefficient = 0.62;

    // Sides at which the jet contracts. Only for Transverse.
    int end_contraction_count = 0;

    // Behaves like an orifice when the water rises above the opening.
    bool can_surcharge = true;
    bool has_flap_gate = false;

    EntityMetadata metadata;
};

struct DrainageLinkOrifice
{
    QString id;
    QUuid uuid;

    QUuid node_uuid_from;
    QUuid node_uuid_to;
    QList<CoordinateWGS84> vertices;

    DrainageLinkOrificePosition position = DrainageLinkOrificePosition::Side;

    // Circular uses diameter_mm, Rectangular uses height and width.
    DrainageLinkOrificeShape shape = DrainageLinkOrificeShape::Circular;
    double diameter_mm = 0.0;
    double cross_section_height_m = 0.0;
    double cross_section_width_m = 0.0;

    // Height of the lowest point of the opening above the from-node invert.
    double crest_offset_m = 0.0;

    // Cd in Q = Cd * A * sqrt(2 g h).
    double orifice_discharge_coefficient = 0.65;

    bool has_flap_gate = false;

    EntityMetadata metadata;
};

#endif // AOWIS_MODEL_DRAINAGE_LINKS_H
