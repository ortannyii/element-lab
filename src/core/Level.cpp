#include "core/Level.h"

GoalStatus evaluateGoal(const Goal& goal, const Simulation& sim)
{
    GoalStatus s;
    s.target = goal.amount;
    switch (goal.type) {
    case GoalType::CountAtLeast:
        s.current = sim.count(goal.element);
        s.met = s.current >= goal.amount;
        break;
    case GoalType::CountAtMost:
        s.current = sim.count(goal.element);
        s.met = s.current <= goal.amount;
        break;
    case GoalType::ZoneAtLeast:
        s.current = sim.countRegion(goal.zone.x(), goal.zone.y(),
                                    goal.zone.width(), goal.zone.height(), goal.element);
        s.met = s.current >= goal.amount;
        break;
    case GoalType::ZoneAtMost:
        s.current = sim.countRegion(goal.zone.x(), goal.zone.y(),
                                    goal.zone.width(), goal.zone.height(), goal.element);
        s.met = s.current <= goal.amount;
        break;
    case GoalType::ReactionAtLeast:
        s.current = sim.reactionCount(goal.reactionId);
        s.met = s.current >= goal.amount;
        break;
    case GoalType::DistinctReactions: {
        int n = 0;
        for (int c : sim.reactionCounts()) {
            if (c > 0)
                ++n;
        }
        s.current = n;
        s.met = n >= goal.amount;
        break;
    }
    }
    return s;
}

bool allGoalsMet(const Mission& mission, const Simulation& sim)
{
    for (const Goal& g : mission.goals) {
        if (!evaluateGoal(g, sim).met)
            return false;
    }
    return !mission.goals.isEmpty();
}

void applySetup(Simulation& sim, const Mission& mission)
{
    for (const SceneOp& op : mission.setup) {
        sim.fillRect(op.rect.x(), op.rect.y(), op.rect.width(), op.rect.height(), op.element);
    }
}
