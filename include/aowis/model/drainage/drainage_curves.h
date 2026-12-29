#ifndef AOWIS_MODEL_DRAINAGE_CURVES_H
#define AOWIS_MODEL_DRAINAGE_CURVES_H

#include <QList>
#include <QString>
#include <QUuid>

struct DrainageCurveStorageAreaPoint
{
    double water_depth_m = 0.0;
    double surface_area_m2 = 0.0;
};

struct DrainageCurveStorageArea
{
    QString id;
    QUuid uuid;
    QList<DrainageCurveStorageAreaPoint> points;
    QString comment;
};

struct DrainageCurvePumpHeadPoint
{
    double flow_m3_per_h = 0.0;
    double head_gain_m = 0.0;
};

struct DrainageCurvePumpHead
{
    QString id;
    QUuid uuid;
    QList<DrainageCurvePumpHeadPoint> points;
    QString comment;
};

struct DrainageCurvePumpDepthPoint
{
    // Water depth at the from-node of the pump.
    double water_depth_m = 0.0;
    double flow_m3_per_h = 0.0;
};

struct DrainageCurvePumpDepth
{
    QString id;
    QUuid uuid;
    QList<DrainageCurvePumpDepthPoint> points;
    QString comment;
};

#endif // AOWIS_MODEL_DRAINAGE_CURVES_H
