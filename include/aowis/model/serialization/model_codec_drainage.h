#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_DRAINAGE_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_DRAINAGE_H

#include <aowis/model/drainage/network_hydraulic_drainage.h>
#include <aowis/model/serialization/model_codec_core.h>

#include <optional>
#include <QByteArray>
#include <QString>

namespace aowis::model
{
// Sorts the entity collections into the ascending UUID order in which the
// codec writes them (see canonicalUuidLess).
void sortHydraulicDrainageCollections(NetworkHydraulicDrainage &network);

template<> struct ModelCodec<DrainageCurvePumpDepth> final
{
    static QByteArray encode(const DrainageCurvePumpDepth &value);
    static std::optional<DrainageCurvePumpDepth> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageCurvePumpDepthPoint> final
{
    static QByteArray encode(const DrainageCurvePumpDepthPoint &value);
    static std::optional<DrainageCurvePumpDepthPoint> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageCurvePumpHead> final
{
    static QByteArray encode(const DrainageCurvePumpHead &value);
    static std::optional<DrainageCurvePumpHead> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageCurvePumpHeadPoint> final
{
    static QByteArray encode(const DrainageCurvePumpHeadPoint &value);
    static std::optional<DrainageCurvePumpHeadPoint> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageCurveStorageArea> final
{
    static QByteArray encode(const DrainageCurveStorageArea &value);
    static std::optional<DrainageCurveStorageArea> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageCurveStorageAreaPoint> final
{
    static QByteArray encode(const DrainageCurveStorageAreaPoint &value);
    static std::optional<DrainageCurveStorageAreaPoint> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageLinkConduit> final
{
    static QByteArray encode(const DrainageLinkConduit &value);
    static std::optional<DrainageLinkConduit> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageLinkOrifice> final
{
    static QByteArray encode(const DrainageLinkOrifice &value);
    static std::optional<DrainageLinkOrifice> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageLinkPump> final
{
    static QByteArray encode(const DrainageLinkPump &value);
    static std::optional<DrainageLinkPump> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageLinkWeir> final
{
    static QByteArray encode(const DrainageLinkWeir &value);
    static std::optional<DrainageLinkWeir> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageNodeManhole> final
{
    static QByteArray encode(const DrainageNodeManhole &value);
    static std::optional<DrainageNodeManhole> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageNodeOutfall> final
{
    static QByteArray encode(const DrainageNodeOutfall &value);
    static std::optional<DrainageNodeOutfall> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<DrainageNodeStorage> final
{
    static QByteArray encode(const DrainageNodeStorage &value);
    static std::optional<DrainageNodeStorage> decode(const QByteArray &bytes, QString *error = nullptr);
};
template<> struct ModelCodec<NetworkHydraulicDrainage> final
{
    static QByteArray encode(const NetworkHydraulicDrainage &value);
    static std::optional<NetworkHydraulicDrainage> decode(const QByteArray &bytes, QString *error = nullptr);
};

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_DRAINAGE_H
