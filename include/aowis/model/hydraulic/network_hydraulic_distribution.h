#ifndef AOWIS_MODEL_HYDRAULIC_NETWORK_HYDRAULIC_DISTRIBUTION_H
#define AOWIS_MODEL_HYDRAULIC_NETWORK_HYDRAULIC_DISTRIBUTION_H

#include <QList>
#include <QString>
#include <QUuid>
#include <QtGlobal>

#include <optional>

#include "hydraulic_controls.h"
#include "hydraulic_curves.h"
#include "hydraulic_demand_point.h"
#include "hydraulic_links.h"
#include "hydraulic_map.h"
#include "hydraulic_pipe_materials.h"
#include "hydraulic_nodes.h"
#include "multi_species.h"
#include "network_presentation_units.h"
#include "hydraulic_simulation_options.h"
#include "hydraulic_types.h"

struct NetworkHydraulicDistribution
{
    QString id;
    QUuid uuid;

    QString title_line_1;
    QString title_line_2;
    QString title_line_3;

    // Measurement quantities are stored in the canonical units encoded by their field names.
    // Conversion to other units belongs only at import, export, and presentation boundaries.
    quint64 duration_s = 0;
    quint64 timestep_hydraulic_s = 3600;
    quint64 timestep_quality_s = 300;
    quint64 timestep_pattern_s = 3600;
    quint64 start_pattern_s = 0;
    quint64 timestep_report_s = 3600;
    quint64 start_report_s = 0;
    quint64 timestep_rule_s = 360;
    quint64 start_time_of_day_s = 0;
    HydraulicSimulationReportStatistic report_statistic = HydraulicSimulationReportStatistic::Series;

    HydraulicSolverOptions options_hydraulic;
    WaterQualityReactionOptions options_reaction;
    PumpEnergyOptions options_energy;
    HydraulicSimulationReportOptions options_report;

    // An empty multi_species.species list means no multi-species reaction
    // model is defined for this network.
    NetworkMultiSpecies multi_species;

    // The 17 entity collections below are SETS keyed by UUID. Their in-memory
    // order carries no model meaning (an editor may keep any order); the
    // canonical encoding (ModelCodec) always writes them in ascending UUID
    // order, see canonicalUuidLess(). Order-dependent meaning lives inside an
    // entity (pattern multipliers, curve points, rule premises), never in
    // the position of an entity within its collection.
    QList<HydraulicPipeMaterial> pipe_materials;

    QList<HydraulicPatternTime> patterns_time;

    QList<HydraulicCurveTankVolume> curves_tank_volume;
    QList<HydraulicCurvePumpHead> curves_pump_head;
    QList<HydraulicCurvePumpEfficiency> curves_pump_efficiency;
    QList<HydraulicCurveValveHeadloss> curves_valve_headloss;
    QList<HydraulicCurveValveCharacteristic> curves_valve_characteristic;
    QList<HydraulicCurveGeneric> curves_generic;

    QList<HydraulicNodeReservoir> nodes_reservoirs;
    QList<HydraulicNodeJunction> nodes_junctions;
    QList<HydraulicNodeTank> nodes_tanks;

    QList<HydraulicDemandPoint> demand_points;

    QList<HydraulicLinkPipe> links_pipes;
    QList<HydraulicLinkPump> links_pumps;
    QList<HydraulicLinkValve> links_valves;

    QList<HydraulicControlSimple> controls_simple;
    QList<HydraulicControlRule> controls_rules;

    HydraulicMapBackdrop map_backdrop;

    // Project units: the presentation units stored with this network. Empty
    // when the network stores none (viewers use their local unit profile).
    // Root metadata: versioned, committed and merged with the network root.
    std::optional<NetworkPresentationUnits> presentation_units;

};

#endif // AOWIS_MODEL_HYDRAULIC_NETWORK_HYDRAULIC_DISTRIBUTION_H
