#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_HYDROLOGY_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_HYDROLOGY_H

#include <aowis/model/hydrology/hydrology_catchment.h>
#include <aowis/model/serialization/model_codec_core.h>

#include <optional>
#include <QByteArray>
#include <QString>

namespace aowis::model
{
// Sorts the entity collections into the ascending UUID order in which the
// codec writes them (see canonicalUuidLess).
void sortHydrologyCatchmentCollections(HydrologyCatchment &catchment);

template<> struct ModelCodec<HydrologyCatchment> final
{
    static QByteArray encode(const HydrologyCatchment &value);
    static std::optional<HydrologyCatchment> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<HydrologyInfiltration> final
{
    static QByteArray encode(const HydrologyInfiltration &value);
    static std::optional<HydrologyInfiltration> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<HydrologyRainGauge> final
{
    static QByteArray encode(const HydrologyRainGauge &value);
    static std::optional<HydrologyRainGauge> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<HydrologyRainSeries> final
{
    static QByteArray encode(const HydrologyRainSeries &value);
    static std::optional<HydrologyRainSeries> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<HydrologyRainSeriesPoint> final
{
    static QByteArray encode(const HydrologyRainSeriesPoint &value);
    static std::optional<HydrologyRainSeriesPoint> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<HydrologySubcatchment> final
{
    static QByteArray encode(const HydrologySubcatchment &value);
    static std::optional<HydrologySubcatchment> decode(const QByteArray &bytes, QString *error = nullptr);
};

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_HYDROLOGY_H
