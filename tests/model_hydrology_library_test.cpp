// Links AOWIS::ModelHydrology (and through it AOWIS::ModelCore) only.
#include <aowis/model/edit/hydrology_catchment_root_edit.h>
#include <aowis/model/serialization/model_codec_hydrology.h>
#include <aowis/model/serialization/model_field_merge_hydrology.h>
#include <aowis/model/serialization/model_validation_hydrology.h>
#include <aowis/model/uuid.h>

#include <iostream>

using namespace aowis::model;

namespace
{
bool require(bool condition, const char *message)
{
    if (!condition)
        std::cerr << "FAILED: " << message << '\n';
    return condition;
}

// Exactly one problem, at the field, and traceable to the entity.
bool singleIssue(const ModelValidationReport &report, const QUuid &entity_uuid, const char *field)
{
    return report.issues.size() == 1 && report.issues.first().entity_uuid == entity_uuid &&
           report.issues.first().path.endsWith(QLatin1Char('.') + QLatin1String(field));
}

template<typename T> bool roundTrips(const T &value)
{
    const QByteArray bytes = ModelCodec<T>::encode(value);
    const std::optional<T> decoded = ModelCodec<T>::decode(bytes);
    return !bytes.isEmpty() && decoded && ModelCodec<T>::encode(*decoded) == bytes &&
           !ModelCodec<T>::decode(bytes.left(bytes.size() - 1));
}

template<typename T> bool merges(const T &base, const char *kind)
{
    T left = base;
    left.id = QStringLiteral("left");
    const QByteArray base_bytes = ModelCodec<T>::encode(base);
    const QByteArray left_bytes = ModelCodec<T>::encode(left);
    const std::optional<ModelFieldMerge> merged =
        mergeHydrologyModelFields(base.uuid, QLatin1String(kind), base_bytes, base_bytes, left_bytes);
    return merged && merged->content == left_bytes;
}

// A roof draining to a garden, and the garden draining to a manhole.
HydrologyCatchment sampleCatchment()
{
    HydrologyCatchment catchment;
    catchment.uuid = createUuidV7();
    catchment.drainage_network_uuid = createUuidV7();

    HydrologyRainSeries series;
    series.uuid = createUuidV7();
    series.value_kind = ValueKind::Measured;
    series.source_uuid = createUuidV7();
    series.start_utc = QDateTime(QDate(2026, 6, 1), QTime(13, 0), Qt::UTC);
    series.time_zone_iana = QStringLiteral("Africa/Ndjamena");
    series.points = {{0, 12.0}, {300, 60.0}, {1800, 2.4}};
    catchment.rain_series = {series};
    HydrologyRainGauge gauge;
    gauge.uuid = createUuidV7();
    gauge.rain_series_uuid = series.uuid;
    catchment.rain_gauges = {gauge};

    HydrologySubcatchment garden;
    garden.uuid = createUuidV7();
    garden.boundary_vertices = {{10.0, 50.0, std::nullopt}, {10.1, 50.0, std::nullopt}, {10.0, 50.1, std::nullopt}};
    garden.rain_gauge_uuid = gauge.uuid;
    garden.outlet_type = HydrologySubcatchmentOutletType::DrainageNode;
    garden.outlet_node_uuid = createUuidV7();
    garden.catchment_area_measured_m2 = 800.0;
    garden.infiltration.maximum_infiltration_rate_mm_per_h = 75.0;
    garden.infiltration.minimum_infiltration_rate_mm_per_h = 10.0;
    garden.infiltration.maximum_infiltration_depth_mm = 120.0;
    HydrologySubcatchment roof;
    roof.uuid = createUuidV7();
    roof.rain_gauge_uuid = gauge.uuid;
    roof.outlet_type = HydrologySubcatchmentOutletType::Subcatchment;
    roof.outlet_subcatchment_uuid = garden.uuid;
    roof.catchment_area_calculated_m2 = 150.0;
    roof.impervious_area_percent = 100.0;
    catchment.subcatchments = {garden, roof};
    return catchment;
}
} // namespace

int main()
{
    bool passed = true;
    const HydrologyCatchment catchment = sampleCatchment();
    const HydrologyRainSeries series = catchment.rain_series.first();
    const HydrologyRainGauge gauge = catchment.rain_gauges.first();
    const HydrologySubcatchment garden = catchment.subcatchments.first();
    const HydrologySubcatchment roof = catchment.subcatchments.last();

    passed &= require(validateHydrologyCatchment(catchment).valid(), "sample catchment is valid");

    // Codec
    passed &= require(roundTrips(catchment) && roundTrips(series) && roundTrips(gauge) &&
                      roundTrips(garden) && roundTrips(garden.infiltration), "round trips");
    HydrologyCatchment reversed = catchment;
    reversed.subcatchments = {roof, garden};
    passed &= require(ModelCodec<HydrologyCatchment>::encode(reversed) ==
                      ModelCodec<HydrologyCatchment>::encode(catchment), "collections are sets");
    sortHydrologyCatchmentCollections(reversed);
    passed &= require(canonicalUuidLess(reversed.subcatchments.first().uuid, reversed.subcatchments.last().uuid),
                      "canonical order");

    // Timestamps
    HydrologyRainSeries timed = series;
    const std::optional<HydrologyRainSeries> decoded =
        ModelCodec<HydrologyRainSeries>::decode(ModelCodec<HydrologyRainSeries>::encode(series));
    passed &= require(decoded && decoded->start_utc == series.start_utc &&
                      decoded->start_utc->timeSpec() == Qt::UTC, "a timestamp stays in UTC");
    timed.start_utc = series.start_utc->toOffsetFromUtc(3600);
    passed &= require(singleIssue(validateHydrologyEntityValues(timed), series.uuid, "start_utc") &&
                      ModelCodec<HydrologyRainSeries>::encode(timed).isEmpty(), "local time is rejected");
    timed.start_utc = QDateTime();
    passed &= require(singleIssue(validateHydrologyEntityValues(timed), series.uuid, "start_utc") &&
                      ModelCodec<HydrologyRainSeries>::encode(timed).isEmpty(), "invalid time is rejected");
    timed = series;
    for (const char *name : {"UTC", "Etc/GMT+1", "America/Argentina/Buenos_Aires", ""})
    {
        timed.time_zone_iana = QLatin1String(name);
        passed &= require(validateHydrologyEntityValues(timed).valid(), name);
    }
    for (const char *name : {"+01:00", "UTC+1", "UTC+01:00", "Europe/", "Europe/Berlin "})
    {
        timed.time_zone_iana = QLatin1String(name);
        passed &= require(singleIssue(validateHydrologyEntityValues(timed), series.uuid, "time_zone_iana"), name);
    }
    timed = series;
    timed.value_kind = ValueKind::Commanded;
    passed &= require(singleIssue(validateHydrologyEntityValues(timed), series.uuid, "value_kind"),
                      "rain can't be commanded");

    // Merge
    passed &= require(merges(series, "hydrology.rain_series") && merges(gauge, "hydrology.rain_gauge") &&
                      merges(garden, "hydrology.subcatchment"), "entity field merges");
    const QByteArray root = hydrologyCatchmentRootImage(catchment);
    HydrologyCatchment renamed = catchment;
    renamed.title = QStringLiteral("Renamed");
    const std::optional<ModelFieldMerge> root_merge = mergeHydrologyModelFields(catchment.uuid,
        QStringLiteral("hydrology.catchment_root"), root, root, hydrologyCatchmentRootImage(renamed));
    const std::optional<HydrologyCatchment> root_result =
        root_merge ? decodeHydrologyCatchmentRootImage(root_merge->content) : std::nullopt;
    HydrologyCatchment applied = catchment;
    passed &= require(root_result && applyHydrologyCatchmentRootMetadata(applied, *root_result) &&
                      applied.title == QStringLiteral("Renamed") && applied.subcatchments.size() == 2,
                      "root merge keeps the entities");
    passed &= require(!mergeHydrologyModelFields(catchment.uuid, QStringLiteral("drainage.network_root"),
                                                 root, root, root), "hydrology merges no drainage kind");

    // References
    const QSet<QUuid> nodes{garden.outlet_node_uuid};
    passed &= require(validateHydrologyOutletNodes(catchment, catchment.drainage_network_uuid, nodes).valid(),
                      "outlet node exists");
    passed &= require(singleIssue(validateHydrologyOutletNodes(catchment, catchment.drainage_network_uuid, {}),
                                  garden.uuid, "outlet_node_uuid"), "missing outlet node");
    passed &= require(singleIssue(validateHydrologyOutletNodes(catchment, createUuidV7(), nodes), QUuid(),
                                  "drainage_network_uuid"), "other drainage network");
    HydrologyCatchment broken = catchment;
    broken.subcatchments[1].outlet_subcatchment_uuid = gauge.uuid;
    passed &= require(singleIssue(validateHydrologyCatchment(broken), roof.uuid, "outlet_subcatchment_uuid"),
                      "outlet of the wrong type");
    broken.subcatchments[1].outlet_subcatchment_uuid = roof.uuid;
    passed &= require(singleIssue(validateHydrologyCatchment(broken), roof.uuid, "outlet_subcatchment_uuid"),
                      "subcatchment draining to itself");
    broken = catchment;
    broken.rain_gauges[0].rain_series_uuid = createUuidV7();
    passed &= require(singleIssue(validateHydrologyCatchment(broken), gauge.uuid, "rain_series_uuid"),
                      "missing rain series");

    // Value rules
    passed &= require(validateHydrologyEntityValues(HydrologyRainSeries{}).valid() &&
                      validateHydrologyEntityValues(HydrologyRainGauge{}).valid() &&
                      validateHydrologyEntityValues(HydrologySubcatchment{}).valid(), "new drafts are valid");
    HydrologyRainSeries rain = series;
    rain.points[1].start_offset_s = 299;
    passed &= require(singleIssue(validateHydrologyEntityValues(rain), series.uuid, "points[1]"),
                      "overlapping recording intervals");
    rain = series;
    rain.points[2].rainfall_intensity_mm_per_h = -1.0;
    passed &= require(singleIssue(validateHydrologyEntityValues(rain), series.uuid,
                                  "rainfall_intensity_mm_per_h"), "negative rain");
    HydrologySubcatchment area = garden;
    area.impervious_area_percent = 101.0;
    passed &= require(singleIssue(validateHydrologyEntityValues(area), garden.uuid, "impervious_area_percent"),
                      "more than 100 % impervious");
    area = garden;
    area.infiltration.minimum_infiltration_rate_mm_per_h = 80.0;
    passed &= require(singleIssue(validateHydrologyEntityValues(area), garden.uuid,
                                  "infiltration.minimum_infiltration_rate_mm_per_h"), "inverted infiltration rates");
    area = garden;
    area.boundary_vertices.removeLast();
    passed &= require(singleIssue(validateHydrologyEntityValues(area), garden.uuid, "boundary_vertices"),
                      "polygon with two vertices");
    return passed ? 0 : 1;
}
