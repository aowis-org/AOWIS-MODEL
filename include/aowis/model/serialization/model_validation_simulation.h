#ifndef AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_SIMULATION_H
#define AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_SIMULATION_H

#include <aowis/model/serialization/model_validation_core.h>
#include <aowis/model/simulation/drainage_simulation_result.h>
#include <aowis/model/simulation/drainage_simulation_setup.h>

#include <QList>
#include <QtGlobal>

namespace aowis::model
{
// The value rules (docs/model-value-rules.md). A setup without a duration is
// valid but can't be simulated yet.
ModelValidationReport validateDrainageSimulationSetup(const DrainageSimulationSetup &setup);

// The times at which every solver reports results: the multiples of
// timestep_report_s from start_report_s to duration_s, without time 0. Empty
// for an invalid setup.
QList<quint64> drainageSimulationReportTimes(const DrainageSimulationSetup &setup);

// Whether a solver's result keeps the rules that make results of the same
// setup comparable: times, lengths of the series, finite numbers, each entity
// once. Every adapter should pass it. Every issue names its entity.
ModelValidationReport validateDrainageSimulationResult(const DrainageSimulationResult &result,
    const DrainageSimulationSetup &setup);

} // namespace aowis::model

#endif // AOWIS_MODEL_SERIALIZATION_MODEL_VALIDATION_SIMULATION_H
