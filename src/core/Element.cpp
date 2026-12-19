#include "core/Element.h"

#include <array>

namespace {

struct ElementEntry {
    ElementInfo info;
    float density = 1000.0f;
};

std::array<ElementEntry, kElementCount> buildEntries()
{
    std::array<ElementEntry, kElementCount> t{};
    auto set = [&t](Element e, const char* key, const char* name, const char* category,
                    const char* summary, QStringList reactions, const char* color,
                    float density, bool emissive = false) {
        ElementInfo& i = t[static_cast<int>(e)].info;
        i.id = e;
        i.key = QString::fromLatin1(key);
        i.name = QString::fromUtf8(name);
        i.category = QString::fromUtf8(category);
        i.summary = QString::fromUtf8(summary);
        i.reactions = std::move(reactions);
        i.color = QColor(QString::fromLatin1(color));
        i.emissive = emissive;
        t[static_cast<int>(e)].density = density;
    };

    set(Element::Empty, "empty", "空", "—", "空白", {}, "#0C1210", 0.0f);
    set(Element::Sand, "sand", "沙", "粉末",
        "松散的颗粒，会沿缝隙向下滑落并在底部堆积，也能沉入水中。遇到熔岩会被烧成玻璃。",
        {"熔岩 + 沙 → 玻璃", "可被酸液腐蚀"}, "#D8B26B", 1.6f);
    set(Element::Soil, "soil", "土", "粉末",
        "厚重的泥土，是最适合播种的基底，会被酸液缓慢溶解。",
        {"可被酸液腐蚀"}, "#8B6B4B", 1.9f);
    set(Element::Ash, "ash", "灰烬", "粉末",
        "燃烧后留下的细灰，会向下飘落、堆积，也能被酸液溶解。",
        {"可被酸液腐蚀"}, "#6E6E6E", 1.2f);
    set(Element::Seed, "seed", "种子", "粉末",
        "植物的种子。落入水中后会萌发，长成一株植物。",
        {"遇水萌发 → 植物", "可被酸液腐蚀"}, "#B08A3E", 1.5f);
    set(Element::Water, "water", "水", "液体",
        "可流动的液体。能扑灭火焰、冷却熔岩、滋润植物，高温下会变成蒸汽。",
        {"水 + 火 → 蒸汽", "水 + 熔岩 → 石头 + 蒸汽", "水 + 种子 → 植物"}, "#3F93DE", 1.0f);
    set(Element::Oil, "oil", "油", "液体",
        "比水轻的液体，总是浮在水面之上；遇火即燃。",
        {"火 + 油 → 燃烧", "熔岩 + 油 → 燃烧"}, "#7A5A3A", 0.7f);
    set(Element::Acid, "acid", "酸", "液体",
        "带有腐蚀性的液体，能溶解大多数固体与粉末，但无法腐蚀玻璃。",
        {"酸 + 可溶物 → 溶解"}, "#9BE24A", 1.15f);
    set(Element::Lava, "lava", "熔岩", "液体",
        "炽热而黏稠的熔岩。能点燃可燃物、融化冰雪，遇水凝固成石头，还能把沙烧成玻璃。",
        {"水 + 熔岩 → 石头 + 蒸汽", "熔岩 + 沙 → 玻璃", "熔岩 + 冰 → 水", "熔岩 + 可燃物 → 燃烧"},
        "#F0622A", 2.4f, true);
    set(Element::Steam, "steam", "蒸汽", "气体",
        "水受热形成的气体，会向上飘升，冷却后重新凝结为水。",
        {"冷却 → 水"}, "#A9C9D6", 0.2f);
    set(Element::Smoke, "smoke", "烟", "气体",
        "燃烧产生的烟尘，向上飘散，并逐渐消失在空气中。",
        {"逐渐消散"}, "#4B5551", 0.15f);
    set(Element::Fire, "fire", "火", "能量",
        "跳动着的火焰，会点燃接触到的可燃物；遇水熄灭，寿命结束后化为烟。",
        {"水 + 火 → 蒸汽", "火 + 可燃物 → 燃烧", "火 + 冰 → 水", "火 + 炸药 → 爆炸"},
        "#FFB23E", 0.25f, true);
    set(Element::Wood, "wood", "木", "固体",
        "干燥的木料，可燃。被点燃后会持续燃烧，烧尽后留下灰烬。",
        {"火 / 熔岩点燃 → 燃烧", "可被酸液腐蚀"}, "#8E5E36", 1000.0f);
    set(Element::Stone, "stone", "石", "固体",
        "坚硬的石块，不怕烈火，但会被酸液慢慢腐蚀。常用来搭建容器与墙体。",
        {"可被酸液腐蚀"}, "#767B7D", 1000.0f);
    set(Element::Ice, "ice", "冰", "固体",
        "固态的水。靠近火焰或熔岩时会融化成水。",
        {"火 + 冰 → 水", "熔岩 + 冰 → 水", "可被酸液腐蚀"}, "#A8E4F0", 1000.0f);
    set(Element::Glass, "glass", "玻璃", "固体",
        "由熔岩与沙烧制而成的玻璃，不会被酸液腐蚀。",
        {"耐酸腐蚀"}, "#8FD9D0", 1000.0f);
    set(Element::Tnt, "tnt", "炸药", "固体",
        "遇火或熔岩会点燃引信，片刻后剧烈爆炸，并引爆附近的炸药。",
        {"火 / 熔岩点燃 → 爆炸"}, "#C94C42", 2.2f);
    set(Element::Plant, "plant", "植物", "生命",
        "有生命的植物。靠近水时会不断向水中蔓延生长，也容易被火点燃。",
        {"邻水生长", "火 / 熔岩点燃 → 燃烧", "可被酸液腐蚀"}, "#4BAE63", 1000.0f);
    return t;
}

const std::array<ElementEntry, kElementCount>& entries()
{
    static const std::array<ElementEntry, kElementCount> t = buildEntries();
    return t;
}

const QVector<Element>& paletteOrder()
{
    static const QVector<Element> order = {
        Element::Sand, Element::Soil, Element::Ash, Element::Seed,
        Element::Water, Element::Oil, Element::Acid, Element::Lava,
        Element::Steam, Element::Smoke,
        Element::Fire,
        Element::Wood, Element::Stone, Element::Ice, Element::Glass, Element::Tnt,
        Element::Plant
    };
    return order;
}

const QVector<ReactionInfo>& reactionTable()
{
    static const QVector<ReactionInfo> table = {
        {0, QString::fromUtf8("水 + 火 → 蒸汽"), QString::fromUtf8("火焰遇到水立刻熄灭，水受热化为蒸汽。")},
        {1, QString::fromUtf8("水 + 熔岩 → 石头 + 蒸汽"), QString::fromUtf8("熔岩遇水迅速凝固成石头，同时激起大量蒸汽。")},
        {2, QString::fromUtf8("火 + 可燃物 → 燃烧"), QString::fromUtf8("火焰点燃木材、油、植物或种子，使其持续燃烧。")},
        {3, QString::fromUtf8("熔岩 + 可燃物 → 燃烧"), QString::fromUtf8("高温熔岩直接点燃接触到的可燃物。")},
        {4, QString::fromUtf8("炸药爆炸"), QString::fromUtf8("引信燃尽后炸药在范围内猛烈爆炸，并引发连锁反应。")},
        {5, QString::fromUtf8("熔岩 + 沙 → 玻璃"), QString::fromUtf8("滚烫的熔岩把沙子烧制成玻璃。")},
        {6, QString::fromUtf8("熔岩 + 冰 → 水"), QString::fromUtf8("冰遇到熔岩瞬间融化，化作一滩水。")},
        {7, QString::fromUtf8("火 + 冰 → 水"), QString::fromUtf8("冰遇到火焰受热融化，化作一滩水。")},
        {8, QString::fromUtf8("酸液腐蚀"), QString::fromUtf8("酸液溶解接触到的沙、土、木、石等物质，自身也会逐渐消耗。")},
        {9, QString::fromUtf8("种子遇水萌发"), QString::fromUtf8("种子遇到水后萌发，长成一株新的植物。")},
        {10, QString::fromUtf8("植物吸水生长"), QString::fromUtf8("植物吸收附近的水分，向周围蔓延生长。")},
        {11, QString::fromUtf8("蒸汽凝结成水"), QString::fromUtf8("蒸汽升到高处逐渐冷却，重新凝结成水滴落下。")}
    };
    return table;
}

} // namespace

const ElementInfo& ElementRegistry::info(Element e)
{
    const int i = static_cast<int>(e);
    if (i < 0 || i >= kElementCount)
        return entries()[0].info;
    return entries()[i].info;
}

const QVector<Element>& ElementRegistry::palette()
{
    return paletteOrder();
}

const QVector<ReactionInfo>& ElementRegistry::reactions()
{
    return reactionTable();
}

const ReactionInfo& ElementRegistry::reaction(int id)
{
    const auto& table = reactionTable();
    if (id < 0 || id >= table.size())
        return table[0];
    return table[id];
}

Element ElementRegistry::fromKey(const QString& key)
{
    for (int i = 1; i < kElementCount; ++i) {
        if (entries()[i].info.key == key)
            return static_cast<Element>(i);
    }
    return Element::Empty;
}

float ElementRegistry::density(Element e)
{
    const int i = static_cast<int>(e);
    if (i < 0 || i >= kElementCount)
        return 0.0f;
    return entries()[i].density;
}

bool ElementRegistry::isMovable(Element e)
{
    switch (e) {
    case Element::Sand:
    case Element::Soil:
    case Element::Ash:
    case Element::Seed:
    case Element::Water:
    case Element::Oil:
    case Element::Acid:
    case Element::Lava:
    case Element::Fire:
    case Element::Smoke:
    case Element::Steam:
    case Element::Tnt:
        return true;
    default:
        return false;
    }
}
