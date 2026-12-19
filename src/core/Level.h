#pragma once

#include "core/Element.h"
#include "core/Simulation.h"

#include <QRect>
#include <QString>
#include <QStringList>
#include <QVector>

enum class GoalType : quint8 {
    CountAtLeast,
    CountAtMost,
    ZoneAtLeast,
    ZoneAtMost,
    ReactionAtLeast,
    DistinctReactions
};

struct Goal {
    GoalType type = GoalType::CountAtLeast;
    Element element = Element::Empty;
    QRect zone;
    int amount = 0;
    int reactionId = -1;
    QString text;
};

struct SceneOp {
    QRect rect;
    Element element = Element::Empty;
};

struct Mission {
    QString id;
    QString title;
    QString subtitle;
    QString description;
    QStringList hints;
    QVector<Element> palette;
    QVector<SceneOp> setup;
    QVector<Goal> goals;
    int par3 = 20;
    int par2 = 45;
};

struct GoalStatus {
    bool met = false;
    int current = 0;
    int target = 0;
};

GoalStatus evaluateGoal(const Goal& goal, const Simulation& sim);
bool allGoalsMet(const Mission& mission, const Simulation& sim);
void applySetup(Simulation& sim, const Mission& mission);
