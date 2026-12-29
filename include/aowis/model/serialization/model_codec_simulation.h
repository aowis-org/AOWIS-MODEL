#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_SIMULATION_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_SIMULATION_H

#include <aowis/model/serialization/model_codec_core.h>
#include <aowis/model/simulation/drainage_simulation_setup.h>

#include <optional>
#include <QByteArray>
#include <QString>

namespace aowis::model
{
template<> struct ModelCodec<DrainageSimulationSetup> final
{
    static QByteArray encode(const DrainageSimulationSetup &value);
    static std::optional<DrainageSimulationSetup> decode(const QByteArray &bytes, QString *error = nullptr);
};

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_CODEC_SIMULATION_H
