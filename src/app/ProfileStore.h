#pragma once

#include <QMap>
#include <QSet>
#include <QString>

struct MissionRecord {
    int stars = 0;
    double bestTime = 0.0;
};

class ProfileStore {
public:
    ProfileStore();

    void load();
    bool save() const;

    bool isReactionDiscovered(int id) const { return m_reactions.contains(id); }
    bool discoverReaction(int id);
    int discoveredReactions() const { return m_reactions.size(); }

    MissionRecord missionRecord(const QString& id) const { return m_missions.value(id); }
    void updateMission(const QString& id, int stars, double seconds);

    bool soundEnabled() const { return m_sound; }
    void setSoundEnabled(bool on);

private:
    QSet<int> m_reactions;
    QMap<QString, MissionRecord> m_missions;
    bool m_sound = true;
    QString m_path;
};
