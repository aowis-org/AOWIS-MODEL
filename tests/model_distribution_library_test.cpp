// Links AOWIS::ModelDistribution (and through it AOWIS::ModelCore) only.
#include <aowis/model/edit/hydraulic_distribution_root_edit.h>
#include <aowis/model/serialization/model_field_merge_distribution.h>
#include <aowis/model/serialization/model_validation_distribution.h>
#include <aowis/model/uuid.h>

#include <iostream>

namespace
{
bool require(bool condition, const char *message)
{
    if (!condition)
        std::cerr << "FAILED: " << message << '\n';
    return condition;
}
} // namespace

int main()
{
    using namespace aowis::model;
    bool passed = true;

    NetworkHydraulicDistribution network;
    network.uuid = createUuidV7();
    const QByteArray before = hydraulicDistributionRootImage(network);
    network.title_line_1 = QStringLiteral("Changed");
    const QByteArray after = hydraulicDistributionRootImage(network);
    const QString kind = QStringLiteral("hydraulic.network_root");
    const std::optional<ModelFieldMerge> merged =
        mergeDistributionModelFields(network.uuid, kind, before, after, before);
    passed &= require(merged && merged->content == after, "network root field merge");
    passed &= require(!mergeDistributionModelFields(network.uuid, QStringLiteral("map.annotation"),
                                                    before, after, before),
                      "distribution merges no core kind");

    HydraulicNodeJunction junction;
    junction.uuid = createUuidV7();
    junction.coordinate_wgs84.latitude_deg = 91.0;
    passed &= require(!validateHydraulicEntityValues(junction).valid(),
                      "core coordinate rules apply to distribution entities");
    passed &= require(validateHydraulicEntityValues(junction).issues.first().entity_uuid == junction.uuid,
                      "a value problem names its entity");

    // The problem of an entity names it, a problem of the network names none.
    HydraulicLinkPipe pipe;
    pipe.uuid = createUuidV7();
    pipe.node_uuid_from = createUuidV7();
    network.nodes_junctions = {junction};
    network.links_pipes = {pipe};
    network.options_hydraulic.default_demand_pattern_uuid = createUuidV7();
    network.timestep_report_s = 0;
    const ModelValidationReport report = validateHydraulicDistributionNetwork(network);
    QList<QUuid> named;
    for (const ModelValidationIssue &issue : report.issues)
        named.append(issue.entity_uuid);
    passed &= require(named == QList<QUuid>({pipe.uuid, QUuid(), QUuid(), junction.uuid}),
                      "network problems name their entities");
    return passed ? 0 : 1;
}
