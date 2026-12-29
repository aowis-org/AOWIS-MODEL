// Physical value rules of the core structs; see docs/model-value-rules.md and
// src/distribution/model_value_validation.cpp for the principle.
#include "model_value_rules_internal.h"

#include <aowis/model/map/map_annotation.h>

#include <QRegularExpression>

namespace aowis::model
{
QString ModelValidationReport::summary() const
{
    if (this->issues.isEmpty())
        return {};
    return QStringLiteral("%1: %2").arg(this->issues.first().path, this->issues.first().description);
}

namespace detail
{
bool isUtcTimestamp(const QDateTime &timestamp)
{
    return timestamp.isValid() && timestamp.timeSpec() == Qt::UTC &&
           timestamp.date().year() >= 1 && timestamp.date().year() <= 9999;
}

bool isTimeZoneNameForm(const QString &name)
{
    static const QRegularExpression form(QStringLiteral("\\A[A-Za-z][A-Za-z0-9_+-]*(/[A-Za-z0-9_+-]+)*\\z"));
    static const QRegularExpression offset(QStringLiteral("\\A(UTC|GMT)[+-]"));
    return name.size() <= 64 && form.match(name).hasMatch() && !offset.match(name).hasMatch();
}

void check(Rules &rules, const QString &path, const CoordinateWGS84 &value)
{
    rules.between(field(path, "longitude_deg"), value.longitude_deg, -180.0, 180.0);
    rules.between(field(path, "latitude_deg"), value.latitude_deg, -90.0, 90.0);
    rules.finite(field(path, "altitude_m"), value.altitude_m);
}

void check(Rules &rules, const QString &path, const MapAnnotationAnchor &value)
{
    rules.finite(field(path, "offset_east_m"), value.offset_east_m);
    rules.finite(field(path, "offset_north_m"), value.offset_north_m);
    rules.between(field(path, "link_fraction"), value.link_fraction, 0.0, 1.0);
}
void check(Rules &rules, const QString &path, const MapAnnotationStyle &value)
{
    rules.between(field(path, "height_above_ground_m"),
                  value.height_above_ground_m, 0.0, mapAnnotationMaximumHeightM);
}
void check(Rules &rules, const QString &path, const MapAnnotation &value)
{
    check(rules, field(path, "position_wgs84"), value.position_wgs84);
    check(rules, field(path, "style"), value.style);
    if (value.anchor)
        check(rules, field(path, "anchor"), *value.anchor);
}
} // namespace detail
} // namespace aowis::model
