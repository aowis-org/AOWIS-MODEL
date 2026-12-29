#ifndef AOWIS_MODEL_CORE_MODEL_ENTITY_VALIDATION_INTERNAL_H
#define AOWIS_MODEL_CORE_MODEL_ENTITY_VALIDATION_INTERNAL_H

// Private to the MODEL libraries, never installed: validation that names the
// affected entity in ModelValidationIssue::entity_uuid.
#include "model_value_rules_internal.h"

#include <QList>
#include <QSet>
#include <QString>
#include <QUuid>

namespace aowis::model::detail
{
inline QString tracedEntityPath(const char *kind, const QUuid &uuid)
{
    return QLatin1String(kind) + QLatin1Char('[') + uuid.toString(QUuid::WithoutBraces) + QLatin1Char(']');
}

// The check() of the entity type must be declared in aowis::model::detail.
template<typename T> void checkTracedEntity(Rules &rules, const char *kind, const T &entity)
{
    rules.setEntity(entity.uuid);
    check(rules, tracedEntityPath(kind, entity.uuid), entity);
    rules.setEntity(QUuid());
}

template<typename T> void checkTracedEntities(Rules &rules, const char *kind, const QList<T> &list)
{
    for (const T &entity : list)
        checkTracedEntity(rules, kind, entity);
}

template<typename T> ModelValidationReport tracedEntityReport(const char *kind, const T &entity)
{
    ModelValidationReport report;
    Rules rules(report);
    checkTracedEntity(rules, kind, entity);
    return report;
}

// UUIDs and the references between the entities of one network or catchment.
class ReferenceRules final
{
public:
    explicit ReferenceRules(Rules &rules) : rules_(rules) {}

    // Checks that every UUID is set and used only once, and returns them.
    template<typename T> QSet<QUuid> registerEntities(const char *kind, const QList<T> &list)
    {
        QSet<QUuid> category;
        for (const T &entity : list)
        {
            this->rules_.setEntity(entity.uuid);
            if (entity.uuid.isNull())
                this->rules_.issue(QLatin1String(kind), QStringLiteral("Entity UUID must not be null"));
            else if (this->all_.contains(entity.uuid))
                this->rules_.issue(tracedEntityPath(kind, entity.uuid), QStringLiteral("Duplicate UUID"));
            this->all_.insert(entity.uuid);
            category.insert(entity.uuid);
        }
        this->rules_.setEntity(QUuid());
        return category;
    }

    // Null references are valid: a draft may be incomplete.
    template<typename T> void reference(const char *kind, const T &entity, const QUuid &target,
                                        const char *field_name, const QSet<QUuid> &valid)
    {
        if (!target.isNull() && !valid.contains(target))
            issue(kind, entity, field_name,
                  QStringLiteral("Dangling or wrong-type reference to %1").arg(target.toString()));
    }

    template<typename T> void issue(const char *kind, const T &entity, const char *field_name,
                                    const QString &message)
    {
        this->rules_.setEntity(entity.uuid);
        this->rules_.issue(field(tracedEntityPath(kind, entity.uuid), field_name), message);
        this->rules_.setEntity(QUuid());
    }

private:
    Rules &rules_;
    QSet<QUuid> all_;
};
} // namespace aowis::model::detail

#endif // AOWIS_MODEL_CORE_MODEL_ENTITY_VALIDATION_INTERNAL_H
