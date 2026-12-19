#include "core/Behaviors.h"

#include <utility>

namespace {

const int kDir4[4][2] = {{0, 1}, {0, -1}, {-1, 0}, {1, 0}};
const int kDir8[8][2] = {{0, 1}, {0, -1}, {-1, 0}, {1, 0},
                         {-1, 1}, {1, 1}, {-1, -1}, {1, -1}};

bool canSinkInto(Simulation& sim, int x, int y, Element me)
{
    if (!sim.inside(x, y))
        return false;
    const Cell& t = sim.cell(x, y);
    if (t.type == 0)
        return true;
    const Element te = static_cast<Element>(t.type);
    if (te == Element::Fire)
        return false;
    return sim.isMovable(te) && sim.density(te) < sim.density(me);
}

bool canRiseInto(Simulation& sim, int x, int y, Element me)
{
    if (!sim.inside(x, y))
        return false;
    const Cell& t = sim.cell(x, y);
    if (t.type == 0)
        return true;
    const Element te = static_cast<Element>(t.type);
    return sim.isMovable(te) && sim.density(te) > sim.density(me);
}

void movePowder(Simulation& sim, int x, int y)
{
    const Element me = static_cast<Element>(sim.cell(x, y).type);
    if (canSinkInto(sim, x, y + 1, me)) {
        sim.swapCells(x, y, x, y + 1);
        return;
    }
    const int dx = (sim.rng() & 1u) ? -1 : 1;
    if (canSinkInto(sim, x + dx, y + 1, me)) {
        sim.swapCells(x, y, x + dx, y + 1);
        return;
    }
    if (canSinkInto(sim, x - dx, y + 1, me)) {
        sim.swapCells(x, y, x - dx, y + 1);
        return;
    }
}

void moveLiquid(Simulation& sim, int x, int y)
{
    const Element me = static_cast<Element>(sim.cell(x, y).type);
    if (canSinkInto(sim, x, y + 1, me)) {
        sim.swapCells(x, y, x, y + 1);
        return;
    }
    const int dx = (sim.rng() & 1u) ? -1 : 1;
    if (canSinkInto(sim, x + dx, y + 1, me)) {
        sim.swapCells(x, y, x + dx, y + 1);
        return;
    }
    if (canSinkInto(sim, x - dx, y + 1, me)) {
        sim.swapCells(x, y, x - dx, y + 1);
        return;
    }
    if (canSinkInto(sim, x + dx, y, me)) {
        sim.swapCells(x, y, x + dx, y);
        return;
    }
    if (canSinkInto(sim, x - dx, y, me)) {
        sim.swapCells(x, y, x - dx, y);
    }
}

bool isAcidTarget(Element e)
{
    switch (e) {
    case Element::Sand:
    case Element::Soil:
    case Element::Ash:
    case Element::Wood:
    case Element::Plant:
    case Element::Seed:
    case Element::Ice:
    case Element::Stone:
        return true;
    default:
        return false;
    }
}

uint8_t igniteLife(Element e, Simulation& sim)
{
    switch (e) {
    case Element::Wood:
        return static_cast<uint8_t>(60 + sim.randInt(40));
    case Element::Oil:
        return static_cast<uint8_t>(30 + sim.randInt(25));
    case Element::Plant:
        return static_cast<uint8_t>(45 + sim.randInt(30));
    default:
        return static_cast<uint8_t>(25 + sim.randInt(20));
    }
}

} // namespace

void PowderBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    Q_UNUSED(cell);
    movePowder(sim, x, y);
}

void SeedBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    Q_UNUSED(cell);
    movePowder(sim, x, y);
    if (sim.cell(x, y).type != static_cast<uint8_t>(Element::Seed))
        return;
    for (int i = 0; i < 4; ++i) {
        const int nx = x + kDir4[i][0];
        const int ny = y + kDir4[i][1];
        if (sim.inside(nx, ny) && sim.cell(nx, ny).type == static_cast<uint8_t>(Element::Water)) {
            if (sim.rand01() < 0.035f) {
                sim.setCell(x, y, Element::Plant);
                sim.noteReaction(static_cast<int>(ReactionId::SeedSprout), x, y);
            }
            return;
        }
    }
}

void LiquidBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    Q_UNUSED(cell);
    moveLiquid(sim, x, y);
}

void AcidBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    Q_UNUSED(cell);
    for (int attempt = 0; attempt < 2; ++attempt) {
        const int d = sim.randInt(8);
        const int nx = x + kDir8[d][0];
        const int ny = y + kDir8[d][1];
        if (!sim.inside(nx, ny))
            continue;
        const Element te = static_cast<Element>(sim.cell(nx, ny).type);
        if (!isAcidTarget(te))
            continue;
        if (sim.rand01() > 0.62f)
            continue;
        if (sim.rand01() < 0.22f)
            sim.setCell(nx, ny, Element::Smoke);
        else
            sim.setCell(nx, ny, Element::Empty);
        sim.noteReaction(static_cast<int>(ReactionId::AcidDissolve), nx, ny);
        if (sim.rand01() < 0.36f) {
            sim.setCell(x, y, Element::Empty);
            return;
        }
        break;
    }
    if (sim.cell(x, y).type != static_cast<uint8_t>(Element::Acid))
        return;
    moveLiquid(sim, x, y);
}

void LavaBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    Q_UNUSED(cell);
    if (((sim.frameId() + x * 3 + y * 5) % 3) != 0)
        return;

    for (int i = 0; i < 4; ++i) {
        const int nx = x + kDir4[i][0];
        const int ny = y + kDir4[i][1];
        if (!sim.inside(nx, ny))
            continue;
        const Element te = static_cast<Element>(sim.cell(nx, ny).type);
        switch (te) {
        case Element::Water:
            sim.setCell(nx, ny, Element::Steam, static_cast<uint8_t>(70 + sim.randInt(50)));
            sim.noteReaction(static_cast<int>(ReactionId::WaterLava), nx, ny);
            sim.setCell(x, y, Element::Stone);
            return;
        case Element::Ice:
            sim.setCell(nx, ny, Element::Water);
            sim.noteReaction(static_cast<int>(ReactionId::LavaIce), nx, ny);
            break;
        case Element::Sand:
            if (sim.rand01() < 0.10f) {
                sim.setCell(nx, ny, Element::Glass);
                sim.noteReaction(static_cast<int>(ReactionId::LavaSand), nx, ny);
            }
            break;
        case Element::Wood:
        case Element::Oil:
        case Element::Plant:
        case Element::Seed:
            if (sim.rand01() < 0.20f) {
                sim.setCell(nx, ny, Element::Fire, igniteLife(te, sim));
                sim.noteReaction(static_cast<int>(ReactionId::LavaBurn), nx, ny);
            }
            break;
        case Element::Tnt:
            if (sim.cell(nx, ny).life == 0)
                sim.cell(nx, ny).life = static_cast<uint8_t>(12 + sim.randInt(6));
            break;
        default:
            break;
        }
    }
    if (sim.cell(x, y).type != static_cast<uint8_t>(Element::Lava))
        return;
    moveLiquid(sim, x, y);
}

void GasBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    const Element me = static_cast<Element>(cell.type);
    if (cell.life > 0)
        --cell.life;
    if (cell.life == 0) {
        if (me == Element::Steam) {
            sim.setCell(x, y, Element::Water);
            sim.noteReaction(static_cast<int>(ReactionId::SteamCondense), x, y);
        } else {
            sim.setCell(x, y, Element::Empty);
        }
        return;
    }

    if (canRiseInto(sim, x, y - 1, me)) {
        sim.swapCells(x, y, x, y - 1);
        return;
    }
    const int dx = (sim.rng() & 1u) ? -1 : 1;
    if (canRiseInto(sim, x + dx, y - 1, me)) {
        sim.swapCells(x, y, x + dx, y - 1);
        return;
    }
    if (canRiseInto(sim, x - dx, y - 1, me)) {
        sim.swapCells(x, y, x - dx, y - 1);
        return;
    }
    if (sim.rand01() < 0.35f) {
        if (sim.inside(x + dx, y) && sim.cell(x + dx, y).type == 0) {
            sim.swapCells(x, y, x + dx, y);
            return;
        }
        if (sim.inside(x - dx, y) && sim.cell(x - dx, y).type == 0)
            sim.swapCells(x, y, x - dx, y);
    }
}

void FireBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    Q_UNUSED(cell);
    Cell& c = sim.cell(x, y);
    if (c.type != static_cast<uint8_t>(Element::Fire))
        return;
    for (int i = 0; i < 8; ++i) {
        const int nx = x + kDir8[i][0];
        const int ny = y + kDir8[i][1];
        if (!sim.inside(nx, ny))
            continue;
        if (sim.cell(nx, ny).type == static_cast<uint8_t>(Element::Water)) {
            sim.setCell(nx, ny, Element::Steam, static_cast<uint8_t>(70 + sim.randInt(50)));
            sim.noteReaction(static_cast<int>(ReactionId::WaterFire), x, y);
            sim.setCell(x, y, Element::Empty);
            return;
        }
    }
    if (c.life == 0)
        c.life = static_cast<uint8_t>(40 + sim.randInt(50));
    else
        --c.life;
    if (c.life == 0) {
        const float roll = sim.rand01();
        if (roll < 0.28f)
            sim.setCell(x, y, Element::Ash);
        else if (roll < 0.62f)
            sim.setCell(x, y, Element::Smoke, static_cast<uint8_t>(60 + sim.randInt(50)));
        else
            sim.setCell(x, y, Element::Empty);
        return;
    }

    bool nearFlammable = false;
    for (int i = 0; i < 4; ++i) {
        const int nx = x + kDir4[i][0];
        const int ny = y + kDir4[i][1];
        if (!sim.inside(nx, ny))
            continue;
        const Element te = static_cast<Element>(sim.cell(nx, ny).type);
        if (te == Element::Ice) {
            sim.setCell(nx, ny, Element::Water);
            sim.noteReaction(static_cast<int>(ReactionId::FireIce), nx, ny);
            continue;
        }
        if (te == Element::Tnt) {
            if (sim.cell(nx, ny).life == 0)
                sim.cell(nx, ny).life = static_cast<uint8_t>(12 + sim.randInt(6));
            continue;
        }
        if (te == Element::Wood || te == Element::Oil || te == Element::Plant || te == Element::Seed) {
            nearFlammable = true;
            const float chance = te == Element::Wood ? 0.02f : te == Element::Oil ? 0.15f : te == Element::Plant ? 0.08f : 0.15f;
            if (sim.rand01() < chance) {
                sim.setCell(nx, ny, Element::Fire, igniteLife(te, sim));
                sim.noteReaction(static_cast<int>(ReactionId::FireBurn), nx, ny);
            }
        }
    }

    if (!nearFlammable && sim.rand01() < 0.50f) {
        const Element me = Element::Fire;
        const int dx = (sim.rng() & 1u) ? -1 : 1;
        if (canRiseInto(sim, x, y - 1, me)) {
            sim.swapCells(x, y, x, y - 1);
            return;
        }
        if (canRiseInto(sim, x + dx, y - 1, me)) {
            sim.swapCells(x, y, x + dx, y - 1);
            return;
        }
        if (canRiseInto(sim, x - dx, y - 1, me)) {
            sim.swapCells(x, y, x - dx, y - 1);
            return;
        }
        if (sim.inside(x + dx, y) && sim.cell(x + dx, y).type == 0) {
            sim.swapCells(x, y, x + dx, y);
            return;
        }
        if (sim.inside(x - dx, y) && sim.cell(x - dx, y).type == 0)
            sim.swapCells(x, y, x - dx, y);
    }
}

void StaticBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    if (cell.type != static_cast<uint8_t>(Element::Ice))
        return;
    for (int i = 0; i < 4; ++i) {
        const int nx = x + kDir4[i][0];
        const int ny = y + kDir4[i][1];
        if (!sim.inside(nx, ny))
            continue;
        const Element te = static_cast<Element>(sim.cell(nx, ny).type);
        if (te == Element::Fire) {
            sim.setCell(x, y, Element::Water);
            sim.noteReaction(static_cast<int>(ReactionId::FireIce), x, y);
            return;
        }
        if (te == Element::Lava) {
            sim.setCell(x, y, Element::Water);
            sim.noteReaction(static_cast<int>(ReactionId::LavaIce), x, y);
            return;
        }
    }
}

void PlantBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    if (cell.type != static_cast<uint8_t>(Element::Plant))
        return;
    int wx = -1;
    int wy = -1;
    int count = 0;
    for (int i = 0; i < 4; ++i) {
        const int nx = x + kDir4[i][0];
        const int ny = y + kDir4[i][1];
        if (sim.inside(nx, ny) && sim.cell(nx, ny).type == static_cast<uint8_t>(Element::Water)) {
            ++count;
            if (sim.randInt(count) == 0) {
                wx = nx;
                wy = ny;
            }
        }
    }
    if (wx >= 0 && sim.rand01() < 0.02f) {
        sim.setCell(wx, wy, Element::Plant);
        sim.noteReaction(static_cast<int>(ReactionId::PlantGrow), wx, wy);
    }
}

void TntBehavior::update(Simulation& sim, int x, int y, Cell& cell)
{
    if (cell.type != static_cast<uint8_t>(Element::Tnt))
        return;
    if (cell.life > 0) {
        --cell.life;
        if (cell.life == 0) {
            sim.setCell(x, y, Element::Empty);
            sim.explode(x, y, 9);
        }
        return;
    }
    movePowder(sim, x, y);
}
