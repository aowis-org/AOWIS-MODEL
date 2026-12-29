#ifndef AOWIS_MODEL_VALUE_KIND_H
#define AOWIS_MODEL_VALUE_KIND_H

// Where a value comes from (standard/boundaries.md, rule B1). Values of
// different kinds are never mixed in one series.
enum class ValueKind
{
    // Entered or assumed for planning, such as a design storm.
    Specified,
    // Observed by a sensor or a person.
    Measured,
    // Calculated by a model for its own scenario.
    Simulated,
    // Predicted for a future time. Meaningless without the time of issue.
    Forecast,
    // Requested from a device. Says nothing about whether it happened.
    Commanded
};

#endif // AOWIS_MODEL_VALUE_KIND_H
