#pragma once

#include <QColor>
#include <QString>
#include <QStringList>
#include <QVector>

enum class Element : quint8 {
    Empty = 0,
    Sand,
    Soil,
    Ash,
    Seed,
    Water,
    Oil,
    Acid,
    Lava,
    Steam,
    Smoke,
    Fire,
    Wood,
    Stone,
    Ice,
    Glass,
    Tnt,
    Plant,
    Count
};

constexpr int kElementCount = static_cast<int>(Element::Count);
constexpr int kReactionCount = 12;

enum class ReactionId : int {
    WaterFire = 0,
    WaterLava,
    FireBurn,
    LavaBurn,
    Explosion,
    LavaSand,
    LavaIce,
    FireIce,
    AcidDissolve,
    SeedSprout,
    PlantGrow,
    SteamCondense
};

struct ElementInfo {
    Element id = Element::Empty;
    QString key;
    QString name;
    QString category;
    QString summary;
    QStringList reactions;
    QColor color;
    bool emissive = false;
};

struct ReactionInfo {
    int id = -1;
    QString name;
    QString description;
};

class ElementRegistry {
public:
    static const ElementInfo& info(Element e);
    static const QVector<Element>& palette();
    static const QVector<ReactionInfo>& reactions();
    static const ReactionInfo& reaction(int id);
    static Element fromKey(const QString& key);
    static float density(Element e);
    static bool isMovable(Element e);
};
