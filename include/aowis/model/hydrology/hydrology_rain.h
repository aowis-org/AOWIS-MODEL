#ifndef AOWIS_MODEL_HYDROLOGY_RAIN_H
#define AOWIS_MODEL_HYDROLOGY_RAIN_H

#include <optional>

#include <QDate>
#include <QList>
#include <QString>
#include <QUuid>
#include <QtGlobal>

#include "../entity.h"
#include "../gis.h"

struct HydrologyRainSeriesPoint
{
    // Start of the recording interval, counted from the start of the series.
    quint64 start_offset_s = 0;
    // Average over the recording interval.
    double rainfall_intensity_mm_per_h = 0.0;
};

// Rain is stored as intensity only. Depths per interval and cumulative depths
// are converted on import. It doesn't rain between the listed intervals.
struct HydrologyRainSeries
{
    QString id;
    QUuid uuid;

    // Measured rain has a date. A series without one, such as a design storm,
    // starts with the simulation.
    std::optional<QDate> start_date;
    // Only with start_date. Standard time of the project, without daylight saving.
    quint64 start_time_of_day_s = 0;

    quint64 recording_interval_s = 300;
    QList<HydrologyRainSeriesPoint> points;

    QString comment;
};

struct HydrologyRainGauge
{
    QString id;
    QUuid uuid;

    CoordinateWGS84 coordinate_wgs84;

    QUuid rain_series_uuid;

    EntityMetadata metadata;
};

#endif // AOWIS_MODEL_HYDROLOGY_RAIN_H
