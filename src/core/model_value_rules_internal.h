#ifndef AOWIS_MODEL_CORE_MODEL_VALUE_RULES_INTERNAL_H
#define AOWIS_MODEL_CORE_MODEL_VALUE_RULES_INTERNAL_H

// Private to the MODEL libraries, never installed: building blocks of the
// physical value rules (docs/model-value-rules.md). Each library checks the
// structs of its own headers in its model_value_validation.cpp.
#include <aowis/model/gis.h>
#include <aowis/model/serialization/model_validation_core.h>

#include <QDateTime>
#include <QList>
#include <QString>
#include <QUuid>

#include <cmath>
#include <cstdint>
#include <functional>
#include <optional>

namespace aowis::model::detail
{
inline constexpr std::uint64_t secondsPerDay = 86400;

// A UTC timestamp the codec can store.
bool isUtcTimestamp(const QDateTime &timestamp);
// "Europe/Berlin", "Etc/GMT+1" or "UTC", but not "+01:00" or "UTC+1".
bool isTimeZoneNameForm(const QString &name);

class Rules final
{
public:
    explicit Rules(ModelValidationReport &report) : report_(report) {}

    // Following issues belong to this entity; a null UUID ends that.
    void setEntity(const QUuid &uuid) { this->entity_uuid_ = uuid; }

    void issue(const QString &path, const QString &message)
    {
        this->report_.issues.append({path, message, this->entity_uuid_});
    }
    void finite(const QString &path, double value)
    {
        if (!std::isfinite(value))
            issue(path, QStringLiteral("must be a finite number"));
    }
    void atLeast(const QString &path, double value, double minimum)
    {
        if (!std::isfinite(value) || value < minimum)
            issue(path, QStringLiteral("must be a finite number >= %1").arg(minimum));
    }
    void positive(const QString &path, double value)
    {
        if (!std::isfinite(value) || value <= 0.0)
            issue(path, QStringLiteral("must be a finite number > 0"));
    }
    void between(const QString &path, double value, double minimum, double maximum)
    {
        if (!std::isfinite(value) || value < minimum || value > maximum)
            issue(path, QStringLiteral("must be between %1 and %2").arg(minimum).arg(maximum));
    }
    // 0 < value <= maximum, e.g. efficiencies in percent.
    void positiveAtMost(const QString &path, double value, double maximum)
    {
        if (!std::isfinite(value) || value <= 0.0 || value > maximum)
            issue(path, QStringLiteral("must be greater than 0 and at most %1").arg(maximum));
    }
    void finite(const QString &path, const std::optional<double> &value)
    {
        if (value) finite(path, *value);
    }
    void atLeast(const QString &path, const std::optional<double> &value, double minimum)
    {
        if (value) atLeast(path, *value, minimum);
    }
    void positive(const QString &path, const std::optional<double> &value)
    {
        if (value) positive(path, *value);
    }
    void between(const QString &path, const std::optional<double> &value, double minimum, double maximum)
    {
        if (value) between(path, *value, minimum, maximum);
    }
    void integerAtLeast(const QString &path, long long value, long long minimum)
    {
        if (value < minimum)
            issue(path, QStringLiteral("must be an integer >= %1").arg(minimum));
    }
    void integerBetween(const QString &path, long long value, long long minimum, long long maximum)
    {
        if (value < minimum || value > maximum)
            issue(path, QStringLiteral("must be an integer between %1 and %2").arg(minimum).arg(maximum));
    }
    void timeOfDay(const QString &path, std::uint64_t seconds)
    {
        if (seconds >= secondsPerDay)
            issue(path, QStringLiteral("must be a time of day below 86400 s"));
    }
    void timeOfDay(const QString &path, const std::optional<quint64> &seconds)
    {
        if (seconds) timeOfDay(path, *seconds);
    }
    void positiveDuration(const QString &path, std::uint64_t seconds)
    {
        if (seconds == 0)
            issue(path, QStringLiteral("must be greater than 0 s"));
    }
    void timestampUtc(const QString &path, const std::optional<QDateTime> &timestamp)
    {
        if (timestamp && !isUtcTimestamp(*timestamp))
            issue(path, QStringLiteral("must be a valid time in UTC between the years 1 and 9999"));
    }
    // Checks the form only: whether a zone is known depends on the time zone
    // database of each machine, and a model must be valid on all of them.
    void timeZoneName(const QString &path, const QString &name)
    {
        if (!name.isEmpty() && !isTimeZoneNameForm(name))
            issue(path, QStringLiteral("must be an IANA time zone name such as Europe/Berlin, not an offset"));
    }
    // Explicitly decided: every value of the type is valid.
    template<typename T> void unbounded(const QString &, const T &) {}

private:
    ModelValidationReport &report_;
    QUuid entity_uuid_;
};

inline QString item(const QString &path, const char *field, qsizetype index)
{
    return path + QLatin1Char('.') + QLatin1String(field) + QLatin1Char('[') +
           QString::number(index) + QLatin1Char(']');
}

inline QString field(const QString &path, const char *name)
{
    return path + QLatin1Char('.') + QLatin1String(name);
}

// Curves are functions of x: abscissas must strictly increase.
template<typename Point>
void increasing(Rules &rules, const QString &path, const QList<Point> &points,
                const std::function<double(const Point &)> &abscissa)
{
    for (qsizetype index = 1; index < points.size(); ++index)
    {
        const double previous = abscissa(points[index - 1]);
        const double current = abscissa(points[index]);
        if (std::isfinite(previous) && std::isfinite(current) && !(current > previous))
            rules.issue(item(path, "points", index), QStringLiteral("curve x values must strictly increase"));
    }
}

void check(Rules &rules, const QString &path, const CoordinateWGS84 &value);
} // namespace aowis::model::detail

#endif // AOWIS_MODEL_CORE_MODEL_VALUE_RULES_INTERNAL_H
