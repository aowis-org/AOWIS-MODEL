#ifndef AOWIS_MODEL_DRAINAGE_NETWORK_HYDRAULIC_DRAINAGE_H
#define AOWIS_MODEL_DRAINAGE_NETWORK_HYDRAULIC_DRAINAGE_H

#include <QList>
#include <QString>
#include <QUuid>

#include "drainage_curves.h"
#include "drainage_links.h"
#include "drainage_nodes.h"

// Gravity and pressurized flow in sewers and storm drains. The catchment
// hydrology refers to the nodes of this network by UUID, never the other way.
struct NetworkHydraulicDrainage
{
    QString id;
    QUuid uuid;

    QString title;

    // The entity collections below are SETS keyed by UUID, as in
    // NetworkHydraulicDistribution: their in-memory order has no meaning.
    QList<DrainageCurveStorageArea> curves_storage_area;
    QList<DrainageCurvePumpHead> curves_pump_head;
    QList<DrainageCurvePumpDepth> curves_pump_depth;

    QList<DrainageNodeManhole> nodes_manholes;
    QList<DrainageNodeOutfall> nodes_outfalls;
    QList<DrainageNodeStorage> nodes_storages;

    QList<DrainageLinkConduit> links_conduits;
    QList<DrainageLinkPump> links_pumps;
    QList<DrainageLinkWeir> links_weirs;
    QList<DrainageLinkOrifice> links_orifices;
};

#endif // AOWIS_MODEL_DRAINAGE_NETWORK_HYDRAULIC_DRAINAGE_H
