#ifndef AOWIS_MODEL_HYDROLOGY_RAIN_H
#define AOWIS_MODEL_HYDROLOGY_RAIN_H

#include <optional>

#include <QDateTime>
#include <QList>
#include <QString>
#include <QUuid>
#include <QtGlobal>

#include "../entity.h"
#include "../gis.h"
#include "../value_kind.h"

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

    // Only Specified (such as a design storm) or Measured.
    ValueKind value_kind = ValueKind::Specified;
    // The storm or sensor the values were copied from. It may no longer exist.
    // Null = entered by hand or imported from a file.
    QUuid source_uuid;

    // Absent = the series starts with the simulation. Always in UTC.
    std::optional<QDateTime> start_utc;
    // Time zone the rain was recorded in, for display. An IANA name, such as
    // "Africa/Ndjamena". Empty = unknown.
    QString time_zone_iana;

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
