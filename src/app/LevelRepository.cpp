#include "app/LevelRepository.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

namespace {

QRect rectFrom(const QJsonObject& o)
{
    return QRect(o.value(QStringLiteral("x")).toInt(),
                 o.value(QStringLiteral("y")).toInt(),
                 o.value(QStringLiteral("w")).toInt(),
                 o.value(QStringLiteral("h")).toInt());
}

Element elementFrom(const QJsonValue& v)
{
    return ElementRegistry::fromKey(v.toString());
}

Goal parseGoal(const QJsonObject& o)
{
    Goal g;
    const QString type = o.value(QStringLiteral("type")).toString();
    if (type == QStringLiteral("countAtLeast"))
        g.type = GoalType::CountAtLeast;
    else if (type == QStringLiteral("countAtMost"))
        g.type = GoalType::CountAtMost;
    else if (type == QStringLiteral("zoneAtLeast"))
        g.type = GoalType::ZoneAtLeast;
    else if (type == QStringLiteral("zoneAtMost"))
        g.type = GoalType::ZoneAtMost;
    else if (type == QStringLiteral("reactionAtLeast"))
        g.type = GoalType::ReactionAtLeast;
    else if (type == QStringLiteral("distinctReactions"))
        g.type = GoalType::DistinctReactions;
    g.element = elementFrom(o.value(QStringLiteral("el")));
    g.zone = rectFrom(o);
    g.amount = o.value(QStringLiteral("amount")).toInt();
    g.reactionId = o.value(QStringLiteral("reaction")).toInt(-1);
    g.text = o.value(QStringLiteral("text")).toString();
    return g;
}

} // namespace

QVector<Mission> LevelRepository::loadMissions()
{
    QVector<Mission> result;
    QFile f(QStringLiteral(":/levels.json"));
    if (!f.open(QIODevice::ReadOnly))
        return result;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject())
        return result;

    const QJsonArray arr = doc.object().value(QStringLiteral("missions")).toArray();
    for (const QJsonValue& v : arr) {
        const QJsonObject o = v.toObject();
        Mission m;
        m.id = o.value(QStringLiteral("id")).toString();
        m.title = o.value(QStringLiteral("title")).toString();
        m.subtitle = o.value(QStringLiteral("subtitle")).toString();
        m.description = o.value(QStringLiteral("description")).toString();
        for (const QJsonValue& h : o.value(QStringLiteral("hints")).toArray())
            m.hints.push_back(h.toString());
        for (const QJsonValue& p : o.value(QStringLiteral("palette")).toArray()) {
            const Element e = elementFrom(p);
            if (e != Element::Empty)
                m.palette.push_back(e);
        }
        for (const QJsonValue& sv : o.value(QStringLiteral("setup")).toArray()) {
            const QJsonObject so = sv.toObject();
            SceneOp op;
            op.rect = rectFrom(so);
            op.element = elementFrom(so.value(QStringLiteral("el")));
            m.setup.push_back(op);
        }
        for (const QJsonValue& gv : o.value(QStringLiteral("goals")).toArray())
            m.goals.push_back(parseGoal(gv.toObject()));
        m.par3 = o.value(QStringLiteral("par3")).toInt(20);
        m.par2 = o.value(QStringLiteral("par2")).toInt(45);
        if (!m.id.isEmpty())
            result.push_back(m);
    }
    return result;
}
