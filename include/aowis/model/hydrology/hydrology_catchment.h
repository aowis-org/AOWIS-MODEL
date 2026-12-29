#ifndef AOWIS_MODEL_HYDROLOGY_CATCHMENT_H
#define AOWIS_MODEL_HYDROLOGY_CATCHMENT_H

#include <QList>
#include <QString>
#include <QUuid>

#include "hydrology_rain.h"
#include "hydrology_subcatchment.h"

// Rain and runoff: where the water of a drainage network comes from.
struct HydrologyCatchment
{
    QString id;
    QUuid uuid;

    QString title;

    // The network containing every outlet_node_uuid. Null if there is none.
    QUuid drainage_network_uuid;

    // The entity collections below are SETS keyed by UUID, as in
    // NetworkHydraulicDistribution: their in-memory order has no meaning.
    QList<HydrologyRainSeries> rain_series;
    QList<HydrologyRainGauge> rain_gauges;
    QList<HydrologySubcatchment> subcatchments;
};

#endif // AOWIS_MODEL_HYDROLOGY_CATCHMENT_H
