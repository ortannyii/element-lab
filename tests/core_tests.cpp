#include "app/LevelRepository.h"
#include "app/SceneCodec.h"
#include "core/Level.h"
#include "core/Simulation.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <array>
#include <cstdio>
#include <functional>
#include <utility>
#include <vector>

static int g_failures = 0;
static int g_checks = 0;

static void check(bool ok, const char* msg)
{
    ++g_checks;
    if (ok) {
        std::printf("  ok   %s\n", msg);
    } else {
        ++g_failures;
        std::printf("  FAIL %s\n", msg);
    }
}

static void steps(Simulation& sim, int n)
{
    for (int i = 0; i < n; ++i)
        sim.step();
}

static const Mission* missionById(const QVector<Mission>& all, const QString& id)
{
    for (const Mission& m : all) {
        if (m.id == id)
            return &m;
    }
    return nullptr;
}

static void testRules()
{
    {
        Simulation sim;
        sim.setCell(10, 10, Element::Sand);
        sim.step();
        check(sim.elementAt(10, 11) == Element::Sand, "sand falls down");
    }
    {
        Simulation sim;
        sim.setCell(10, 20, Element::Lava);
        sim.setCell(10, 19, Element::Water);
        steps(sim, 10);
        check(sim.reactionCount(1) > 0, "water + lava reaction fires");
        check(sim.count(Element::Stone) > 0, "water + lava produces stone");
    }
    {
        Simulation sim;
        sim.setCell(10, 20, Element::Fire);
        sim.setCell(10, 19, Element::Water);
        steps(sim, 5);
        check(sim.reactionCount(0) > 0, "water + fire reaction fires");
        check(sim.count(Element::Steam) > 0, "water + fire makes steam");
    }
    {
        Simulation sim;
        for (int x = 0; x < 20; ++x)
            for (int y = 20; y < 25; ++y)
                sim.setCell(x, y, Element::Wood);
        sim.setCell(10, 22, Element::Fire);
        steps(sim, 2500);
        check(sim.count(Element::Ash) > 0, "burning wood leaves ash");
    }
    {
        Simulation sim;
        for (int x = 0; x < 40; ++x)
            sim.setCell(x, 20, Element::Lava);
        sim.setCell(10, 19, Element::Sand);
        for (int i = 0; i < 400; ++i)
            sim.step();
        check(sim.count(Element::Glass) > 0, "lava + sand makes glass");
    }
    {
        Simulation sim;
        for (int x = 0; x < 10; ++x)
            for (int y = 20; y < 24; ++y)
                sim.setCell(x, y, Element::Stone);
        sim.setCell(10, 21, Element::Acid);
        steps(sim, 60);
        check(sim.count(Element::Stone) < 40, "acid dissolves stone");
    }
    {
        Simulation sim;
        for (int x = 5; x <= 15; ++x)
            for (int y = 15; y <= 25; ++y)
                sim.setCell(x, y, Element::Stone);
        for (int x = 6; x <= 14; ++x)
            for (int y = 16; y <= 24; ++y)
                sim.setCell(x, y, Element::Water);
        sim.setCell(10, 17, Element::Seed);
        steps(sim, 600);
        check(sim.count(Element::Plant) > 0, "seed in water sprouts");
    }
    {
        Simulation sim;
        for (int x = 0; x < 12; ++x)
            for (int y = 20; y < 22; ++y)
                sim.setCell(x, y, Element::Stone);
        sim.setCell(6, 19, Element::Tnt);
        sim.cell(6, 19).life = 3;
        steps(sim, 20);
        check(sim.count(Element::Stone) < 24, "tnt explosion destroys stone");
    }
    {
        Simulation sim;
        sim.setCell(10, 20, Element::Fire);
        sim.setCell(10, 21, Element::Ice);
        steps(sim, 5);
        check(sim.reactionCount(7) > 0, "fire melts ice");
    }
}

static bool play01(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int k = 0; k < 40; ++k) {
        sim.paintBrush(188 + (k * 17) % 104, 205, 6, Element::Water, true);
        steps(sim, 3);
    }
    steps(sim, 200);
    const GoalStatus s = evaluateGoal(m.goals.at(0), sim);
    std::printf("  [m01] zone water=%d/%d\n", s.current, s.target);
    return allGoalsMet(m, sim);
}

static bool play02(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 6; ++round) {
        for (int k = 0; k < 12; ++k)
            sim.paintBrush(204 + k * 6, 238, 3, Element::Water, true);
        steps(sim, 8);
    }
    steps(sim, 500);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    const GoalStatus b = evaluateGoal(m.goals.at(1), sim);
    std::printf("  [m02] reaction0=%d fire=%d wood=%d\n", a.current, b.current, sim.count(Element::Wood));
    return allGoalsMet(m, sim);
}

static bool play03(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 5; ++round) {
        for (int k = 0; k < 32; ++k)
            sim.paintBrush(166 + k * 5, 230, 4, Element::Water, true);
        steps(sim, 16);
    }
    steps(sim, 200);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    const GoalStatus b = evaluateGoal(m.goals.at(1), sim);
    std::printf("  [m03] reaction1=%d zoneStone=%d/%d\n", a.current, b.current, b.target);
    return allGoalsMet(m, sim);
}

static bool play04(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 5; ++round) {
        for (int k = 0; k < 30; ++k)
            sim.paintBrush(180 + k * 4, 214, 4, Element::Sand, true);
        steps(sim, 20);
    }
    steps(sim, 400);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    std::printf("  [m04] glass=%d/%d\n", a.current, a.target);
    return allGoalsMet(m, sim);
}

static bool play05(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 40; ++round) {
        if (evaluateGoal(m.goals.at(0), sim).met)
            break;
        for (int k = 0; k < 8; ++k)
            sim.paintBrush(238 + k * 5, 204, 4, Element::Acid, true);
        steps(sim, 6);
    }
    steps(sim, 200);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    std::printf("  [m05] zoneStone=%d\n", a.current);
    return allGoalsMet(m, sim);
}

static bool play06(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int k = 0; k < 26; ++k) {
        sim.paintBrush(175 + k * 5, 222, 3, Element::Seed, true);
        steps(sim, 2);
    }
    steps(sim, 1800);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    std::printf("  [m06] plant=%d/%d water=%d\n", a.current, a.target, sim.count(Element::Water));
    return allGoalsMet(m, sim);
}

static bool igniteSomeTnt(Simulation& sim)
{
    for (int y = 1; y < Simulation::kHeight; ++y) {
        for (int x = 0; x < Simulation::kWidth; ++x) {
            if (sim.elementAt(x, y) == Element::Tnt && sim.elementAt(x, y - 1) == Element::Empty) {
                sim.paintBrush(x, y - 1, 1, Element::Fire, true);
                return true;
            }
        }
    }
    return false;
}

static bool play07(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 2; ++round) {
        for (int k = 0; k < 13; ++k)
            sim.paintBrush(194 + k * 7, 198, 5, Element::Tnt, true);
        steps(sim, 40);
    }
    igniteSomeTnt(sim);
    steps(sim, 800);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    std::printf("  [m07] zoneStone=%d (limit %d), tntLeft=%d\n", a.current, a.target, sim.count(Element::Tnt));
    return allGoalsMet(m, sim);
}

static bool play08(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 40; ++round) {
        if (sim.count(Element::Ice) == 0)
            break;
        std::vector<std::pair<int, int>> spots;
        for (int y = 1; y < 299; ++y) {
            for (int x = 1; x < 479; ++x) {
                if (sim.elementAt(x, y) != Element::Empty)
                    continue;
                if (sim.elementAt(x - 1, y) == Element::Ice || sim.elementAt(x + 1, y) == Element::Ice
                    || sim.elementAt(x, y - 1) == Element::Ice || sim.elementAt(x, y + 1) == Element::Ice)
                    spots.emplace_back(x, y);
            }
        }
        for (const auto& s : spots)
            sim.paintBrush(s.first, s.second, 0, Element::Fire, true);
        steps(sim, 8);
    }
    steps(sim, 800);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    const GoalStatus b = evaluateGoal(m.goals.at(1), sim);
    std::printf("  [m08] ice=%d water=%d/%d steam=%d\n", a.current, b.current, b.target, sim.count(Element::Steam));
    return allGoalsMet(m, sim);
}

static bool play09(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 4; ++round) {
        for (int k = 0; k < 28; ++k)
            sim.paintBrush(160 + k * 5, 236, 4, Element::Fire, true);
        steps(sim, 10);
    }
    steps(sim, 700);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    const GoalStatus b = evaluateGoal(m.goals.at(1), sim);
    std::printf("  [m09] reaction0=%d/%d condense=%d/%d\n", a.current, a.target, b.current, b.target);
    return allGoalsMet(m, sim);
}

static bool play10(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int k = 0; k < 10; ++k) {
        sim.paintBrush(196 + k * 9, 262, 5, Element::Water, true);
        steps(sim, 3);
    }
    for (int k = 0; k < 10; ++k) {
        sim.paintBrush(196 + k * 9, 250, 4, Element::Oil, true);
        steps(sim, 3);
    }
    steps(sim, 400);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    const GoalStatus b = evaluateGoal(m.goals.at(1), sim);
    std::printf("  [m10] topOil=%d/%d bottomWater=%d/%d\n", a.current, a.target, b.current, b.target);
    return allGoalsMet(m, sim);
}

static bool play11(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    for (int round = 0; round < 16; ++round) {
        for (int k = 0; k < 8; ++k)
            sim.paintBrush(302 + k * 10, 232, 3, Element::Fire, true);
        steps(sim, 30);
        if (sim.count(Element::Ash) > 120)
            break;
    }
    steps(sim, 200);
    for (int k = 0; k < 26; ++k) {
        sim.paintBrush(55 + k * 4, 212, 3, Element::Seed, true);
        steps(sim, 2);
    }
    steps(sim, 1600);
    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    const GoalStatus b = evaluateGoal(m.goals.at(1), sim);
    std::printf("  [m11] ash=%d/%d plant=%d/%d\n", a.current, a.target, b.current, b.target);
    return allGoalsMet(m, sim);
}

static bool play12(const Mission& m)
{
    Simulation sim;
    applySetup(sim, m);
    // fire + wood
    for (int k = 0; k < 4; ++k) sim.paintBrush(40 + k * 12, 244, 3, Element::Fire, true);
    steps(sim, 60);
    // water + fire
    for (int k = 0; k < 7; ++k) sim.paintBrush(132 + k * 9, 238, 3, Element::Fire, true);
    steps(sim, 30);
    // lava + water
    sim.paintBrush(245, 286, 4, Element::Water, true);
    steps(sim, 40);
    // lava + sand
    for (int k = 0; k < 3; ++k) sim.paintBrush(235 + k * 8, 270, 3, Element::Sand, true);
    steps(sim, 80);
    // fire + ice
    for (int k = 0; k < 4; ++k) sim.paintBrush(302 + k * 8, 252, 3, Element::Fire, true);
    steps(sim, 20);
    // seed + water
    sim.paintBrush(150, 236, 3, Element::Seed, true);
    steps(sim, 60);
    // tnt + fire
    sim.paintBrush(408, 270, 3, Element::Tnt, true);
    steps(sim, 40);
    igniteSomeTnt(sim);
    steps(sim, 120);

    const GoalStatus a = evaluateGoal(m.goals.at(0), sim);
    std::printf("  [m12] distinct=%d/%d", a.current, a.target);
    for (int i = 0; i < kReactionCount; ++i) {
        if (sim.reactionCount(i) > 0)
            std::printf(" r%d=%d", i, sim.reactionCount(i));
    }
    std::printf("\n");
    return allGoalsMet(m, sim);
}

int main(int argc, char** argv)
{
    QCoreApplication app(argc, argv);
    const QVector<Mission> missions = LevelRepository::loadMissions();
    check(missions.size() == 12, "12 missions loaded");
    testRules();
    {
        Simulation a;
        a.setCell(10, 10, Element::Water);
        a.setCell(11, 10, Element::Sand);
        a.setCell(12, 10, Element::Lava);
        QTemporaryDir dir;
        const QString path = dir.filePath(QStringLiteral("scene.elab"));
        QString err;
        check(SceneCodec::save(a, path, &err), "scene save");
        Simulation b;
        check(SceneCodec::load(b, path, &err), "scene load");
        check(b.elementAt(10, 10) == Element::Water && b.elementAt(11, 10) == Element::Sand
                  && b.elementAt(12, 10) == Element::Lava,
              "scene roundtrip keeps cells");
        check(!SceneCodec::load(b, dir.filePath(QStringLiteral("missing.elab")), &err), "missing scene rejected");
        QFile bad(dir.filePath(QStringLiteral("odd.elab")));
        if (bad.open(QIODevice::WriteOnly)) {
            bad.write("{\"format\":\"elementlab-scene\",\"version\":1,\"width\":480,\"height\":300,\"runs\":[0]}");
            bad.close();
        }
        check(!SceneCodec::load(b, bad.fileName(), &err), "odd run list rejected");
        QFile small(dir.filePath(QStringLiteral("small.elab")));
        if (small.open(QIODevice::WriteOnly)) {
            small.write("{\"format\":\"elementlab-scene\",\"version\":1,\"width\":100,\"height\":100,\"runs\":[0,10000]}");
            small.close();
        }
        check(!SceneCodec::load(b, small.fileName(), &err), "wrong canvas size rejected");
    }

    struct Case { const char* id; bool (*fn)(const Mission&); };
    const Case cases[] = {
        {"m01", play01}, {"m02", play02}, {"m03", play03}, {"m04", play04},
        {"m05", play05}, {"m06", play06}, {"m07", play07}, {"m08", play08},
        {"m09", play09}, {"m10", play10}, {"m11", play11}, {"m12", play12}
    };
    for (const Case& c : cases) {
        const Mission* m = missionById(missions, QString::fromLatin1(c.id));
        if (!m) { check(false, "mission found"); continue; }
        const bool ok = c.fn(*m);
        char buf[64];
        std::snprintf(buf, sizeof(buf), "%s playable", c.id);
        check(ok, buf);
    }
    std::printf("\n%d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
