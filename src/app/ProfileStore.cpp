#include "app/ProfileStore.h"

#include "core/Element.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>

#include <algorithm>

ProfileStore::ProfileStore()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    m_path = dir + QStringLiteral("/profile.json");
    load();
}

void ProfileStore::load()
{
    QFile f(m_path);
    if (!f.open(QIODevice::ReadOnly))
        return;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject())
        return;
    const QJsonObject o = doc.object();

    for (const QJsonValue& v : o.value(QStringLiteral("reactions")).toArray()) {
        const int id = v.toInt(-1);
        if (v.isDouble() && id >= 0 && id < kReactionCount)
            m_reactions.insert(id);
    }
    const QJsonObject missions = o.value(QStringLiteral("missions")).toObject();
    for (auto it = missions.begin(); it != missions.end(); ++it) {
        const QJsonObject mo = it.value().toObject();
        MissionRecord r;
        r.stars = qBound(0, mo.value(QStringLiteral("stars")).toInt(), 3);
        r.bestTime = qMax(0.0, mo.value(QStringLiteral("best")).toDouble());
        m_missions.insert(it.key(), r);
    }
    m_sound = o.value(QStringLiteral("sound")).toBool(true);
}

bool ProfileStore::save() const
{
    QJsonObject o;
    o.insert(QStringLiteral("version"), 1);
    QJsonArray reactions;
    QList<int> ids = m_reactions.values();
    std::sort(ids.begin(), ids.end());
    for (int id : ids)
        reactions.append(id);
    o.insert(QStringLiteral("reactions"), reactions);

    QJsonObject missions;
    for (auto it = m_missions.begin(); it != m_missions.end(); ++it) {
        QJsonObject mo;
        mo.insert(QStringLiteral("stars"), it.value().stars);
        mo.insert(QStringLiteral("best"), it.value().bestTime);
        missions.insert(it.key(), mo);
    }
    o.insert(QStringLiteral("missions"), missions);
    o.insert(QStringLiteral("sound"), m_sound);

    QFile f(m_path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    f.write(QJsonDocument(o).toJson(QJsonDocument::Indented));
    return true;
}

bool ProfileStore::discoverReaction(int id)
{
    if (m_reactions.contains(id))
        return false;
    m_reactions.insert(id);
    save();
    return true;
}

void ProfileStore::updateMission(const QString& id, int stars, double seconds)
{
    MissionRecord r = m_missions.value(id);
    if (stars > r.stars || (stars == r.stars && (r.bestTime <= 0.0 || seconds < r.bestTime))) {
        r.stars = stars;
        if (r.bestTime <= 0.0 || seconds < r.bestTime)
            r.bestTime = seconds;
        m_missions.insert(id, r);
        save();
    } else if (!m_missions.contains(id)) {
        r.stars = stars;
        r.bestTime = seconds;
        m_missions.insert(id, r);
        save();
    }
}

void ProfileStore::setSoundEnabled(bool on)
{
    if (m_sound == on)
        return;
    m_sound = on;
    save();
}
