#ifndef AOWIS_MODEL_SIMULATION_SIMULATION_PROBLEM_H
#define AOWIS_MODEL_SIMULATION_SIMULATION_PROBLEM_H

#include <optional>

#include <QString>
#include <QUuid>
#include <QtGlobal>

enum class SimulationProblemSeverity
{
    Information,
    // The results are usable, but should be checked.
    Warning,
    // The simulation can't start or go on.
    Error
};

// What is wrong, in terms every solver shares. A user interface translates
// these; the message adds the details.
enum class SimulationProblemType
{
    Other,
    // Needed for the simulation, but not set yet.
    MissingValue,
    InvalidValue,
    // The parts don't fit together, such as an outfall with two conduits.
    InvalidConnection,
    // The solver can't represent this, or ignores the setting.
    Unsupported,
    // The solver changed a value of the model for its calculation.
    ValueAdjusted,
    // The calculation didn't settle within the allowed trials.
    NotConverged,
    // More water appeared or vanished than can be accepted.
    WaterBalance,
    // The solver itself failed, for example for lack of memory.
    SolverFailure
};

// A problem found before, during or after a simulation. One that concerns
// several entities is reported once for each of them.
struct SimulationProblem
{
    SimulationProblemSeverity severity = SimulationProblemSeverity::Information;
    SimulationProblemType type = SimulationProblemType::Other;

    // The entity to highlight. Null = the problem concerns the whole model.
    QUuid entity_uuid;
    // The member of that entity, such as "diameter_mm". Empty = none or unknown.
    QString field;
    // Absent = not tied to a point in the simulated time.
    std::optional<quint64> time_elapsed_s;

    QString message;

    // As reported by the solver. Never needed to find the entity.
    int backend_error_code = 0;
    QString message_backend;
};

#endif // AOWIS_MODEL_SIMULATION_SIMULATION_PROBLEM_H
