#include "core/Simulation.h"

#include "core/Behaviors.h"

#include <algorithm>

Simulation::Simulation()
    : m_cells(static_cast<size_t>(kWidth) * kHeight)
    , m_stamp(static_cast<size_t>(kWidth) * kHeight, 0)
{
    m_behaviors[static_cast<int>(Element::Sand)] = std::make_unique<PowderBehavior>();
    m_behaviors[static_cast<int>(Element::Soil)] = std::make_unique<PowderBehavior>();
    m_behaviors[static_cast<int>(Element::Ash)] = std::make_unique<PowderBehavior>();
    m_behaviors[static_cast<int>(Element::Seed)] = std::make_unique<SeedBehavior>();
    m_behaviors[static_cast<int>(Element::Water)] = std::make_unique<LiquidBehavior>();
    m_behaviors[static_cast<int>(Element::Oil)] = std::make_unique<LiquidBehavior>();
    m_behaviors[static_cast<int>(Element::Acid)] = std::make_unique<AcidBehavior>();
    m_behaviors[static_cast<int>(Element::Lava)] = std::make_unique<LavaBehavior>();
    m_behaviors[static_cast<int>(Element::Fire)] = std::make_unique<FireBehavior>();
    m_behaviors[static_cast<int>(Element::Smoke)] = std::make_unique<GasBehavior>();
    m_behaviors[static_cast<int>(Element::Steam)] = std::make_unique<GasBehavior>();
    m_behaviors[static_cast<int>(Element::Ice)] = std::make_unique<StaticBehavior>();
    m_behaviors[static_cast<int>(Element::Wood)] = std::make_unique<StaticBehavior>();
    m_behaviors[static_cast<int>(Element::Stone)] = std::make_unique<StaticBehavior>();
    m_behaviors[static_cast<int>(Element::Glass)] = std::make_unique<StaticBehavior>();
    m_behaviors[static_cast<int>(Element::Tnt)] = std::make_unique<TntBehavior>();
    m_behaviors[static_cast<int>(Element::Plant)] = std::make_unique<PlantBehavior>();
}

Simulation::~Simulation() = default;

void Simulation::clear()
{
    std::fill(m_cells.begin(), m_cells.end(), Cell{});
}

void Simulation::reset()
{
    clear();
    std::fill(m_stamp.begin(), m_stamp.end(), 0);
    m_frameId = 0;
    m_reactionCounts.fill(0);
    m_reactionSeen.fill(false);
    m_events.clear();
    m_rngState = 0xA341316Cu;
}

Element Simulation::elementAt(int x, int y) const
{
    if (!inside(x, y))
        return Element::Empty;
    return static_cast<Element>(cell(x, y).type);
}

void Simulation::step()
{
    m_events.clear();

    ++m_frameId;
    if (m_frameId == 0) {
        std::fill(m_stamp.begin(), m_stamp.end(), 0);
        m_frameId = 1;
    }

    for (int y = kHeight - 1; y >= 0; --y) {
        const bool ltr = ((y + m_frameId) & 1) == 0;
        for (int i = 0; i < kWidth; ++i) {
            const int x = ltr ? i : (kWidth - 1 - i);
            Cell& c = cell(x, y);
            if (c.type == 0 || isMarked(x, y))
                continue;
            const Element e = static_cast<Element>(c.type);
            if (e == Element::Fire || e == Element::Smoke || e == Element::Steam)
                continue;
            if (Behavior* b = m_behaviors[static_cast<int>(e)].get())
                b->update(*this, x, y, c);
        }
    }

    for (int y = 0; y < kHeight; ++y) {
        const bool ltr = ((y + m_frameId) & 1) == 0;
        for (int i = 0; i < kWidth; ++i) {
            const int x = ltr ? i : (kWidth - 1 - i);
            Cell& c = cell(x, y);
            if (c.type == 0 || isMarked(x, y))
                continue;
            const Element e = static_cast<Element>(c.type);
            if (e != Element::Fire && e != Element::Smoke && e != Element::Steam)
                continue;
            if (Behavior* b = m_behaviors[static_cast<int>(e)].get())
                b->update(*this, x, y, c);
        }
    }
}

void Simulation::setCell(int x, int y, Element e, uint8_t life)
{
    if (!inside(x, y))
        return;
    Cell& c = cell(x, y);
    c.type = static_cast<uint8_t>(e);
    c.aux = 0;
    c.pad = 0;
    switch (e) {
    case Element::Fire:
        c.life = life ? life : static_cast<uint8_t>(45 + randInt(55));
        break;
    case Element::Steam:
        c.life = life ? life : static_cast<uint8_t>(120 + randInt(70));
        break;
    case Element::Smoke:
        c.life = life ? life : static_cast<uint8_t>(80 + randInt(70));
        break;
    default:
        c.life = life;
        break;
    }
}

void Simulation::paintBrush(int cx, int cy, int radius, Element e, bool onlyEmpty)
{
    if (radius < 0)
        radius = 0;
    const int r2 = radius * radius;
    for (int dy = -radius; dy <= radius; ++dy) {
        for (int dx = -radius; dx <= radius; ++dx) {
            if (dx * dx + dy * dy > r2)
                continue;
            const int x = cx + dx;
            const int y = cy + dy;
            if (!inside(x, y))
                continue;
            if (e == Element::Empty)
                cell(x, y) = Cell{};
            else if (!onlyEmpty || cell(x, y).type == 0)
                setCell(x, y, e);
        }
    }
}

void Simulation::fillRect(int x, int y, int w, int h, Element e)
{
    for (int j = std::max(0, y); j < std::min(kHeight, y + h); ++j) {
        for (int i = std::max(0, x); i < std::min(kWidth, x + w); ++i) {
            if (e == Element::Empty)
                cell(i, j) = Cell{};
            else
                setCell(i, j, e);
        }
    }
}

int Simulation::count(Element e) const
{
    int n = 0;
    const uint8_t t = static_cast<uint8_t>(e);
    for (const Cell& c : m_cells) {
        if (c.type == t)
            ++n;
    }
    return n;
}

int Simulation::countRegion(int x, int y, int w, int h, Element e) const
{
    int n = 0;
    const int x0 = std::max(0, x);
    const int y0 = std::max(0, y);
    const int x1 = std::min(kWidth, x + w);
    const int y1 = std::min(kHeight, y + h);
    const uint8_t t = static_cast<uint8_t>(e);
    for (int j = y0; j < y1; ++j) {
        const Cell* row = &m_cells[static_cast<size_t>(j) * kWidth];
        for (int i = x0; i < x1; ++i) {
            if (row[i].type == t)
                ++n;
        }
    }
    return n;
}

int Simulation::totalParticles() const
{
    int n = 0;
    for (const Cell& c : m_cells) {
        if (c.type != 0)
            ++n;
    }
    return n;
}

int Simulation::reactionCount(int id) const
{
    if (id < 0 || id >= kReactionCount)
        return 0;
    return m_reactionCounts[static_cast<size_t>(id)];
}

void Simulation::swapCells(int x1, int y1, int x2, int y2)
{
    if (!inside(x1, y1) || !inside(x2, y2) || (x1 == x2 && y1 == y2))
        return;
    std::swap(cell(x1, y1), cell(x2, y2));
    mark(x1, y1);
    mark(x2, y2);
}

void Simulation::noteReaction(int reactionId, int x, int y)
{
    if (reactionId < 0 || reactionId >= kReactionCount)
        return;
    ++m_reactionCounts[static_cast<size_t>(reactionId)];
    if (!m_reactionSeen[static_cast<size_t>(reactionId)]) {
        m_reactionSeen[static_cast<size_t>(reactionId)] = true;
        SimEvent ev;
        ev.type = SimEvent::Reaction;
        ev.reactionId = reactionId;
        ev.x = x;
        ev.y = y;
        m_events.push_back(ev);
    }
}

void Simulation::explode(int cx, int cy, int radius)
{
    noteReaction(static_cast<int>(ReactionId::Explosion), cx, cy);
    SimEvent ev;
    ev.type = SimEvent::Explosion;
    ev.reactionId = static_cast<int>(ReactionId::Explosion);
    ev.x = cx;
    ev.y = cy;
    ev.radius = radius;
    m_events.push_back(ev);

    const int r2 = radius * radius;
    for (int dy = -radius; dy <= radius; ++dy) {
        for (int dx = -radius; dx <= radius; ++dx) {
            if (dx * dx + dy * dy > r2)
                continue;
            const int x = cx + dx;
            const int y = cy + dy;
            if (!inside(x, y))
                continue;
            Cell& c = cell(x, y);
            if (c.type == 0)
                continue;
            const Element e = static_cast<Element>(c.type);
            if (e == Element::Tnt) {
                if (c.life == 0)
                    c.life = static_cast<uint8_t>(2 + randInt(8));
                continue;
            }
            if (e == Element::Stone || e == Element::Glass) {
                if (randInt(100) < 40)
                    c = Cell{};
                continue;
            }
            const int r = randInt(100);
            if (r < 55) {
                c = Cell{};
            } else if (r < 82) {
                c = Cell{};
                c.type = static_cast<uint8_t>(Element::Fire);
                c.life = static_cast<uint8_t>(25 + randInt(30));
            } else if (r < 94) {
                c = Cell{};
                c.type = static_cast<uint8_t>(Element::Smoke);
                c.life = static_cast<uint8_t>(70 + randInt(50));
            } else {
                c = Cell{};
                c.type = static_cast<uint8_t>(Element::Steam);
                c.life = static_cast<uint8_t>(80 + randInt(40));
            }
            mark(x, y);
        }
    }
}

void Simulation::replaceAll(const std::vector<Cell>& cells, uint16_t frameReset)
{
    if (cells.size() == m_cells.size())
        m_cells = cells;
    std::fill(m_stamp.begin(), m_stamp.end(), 0);
    m_frameId = frameReset;
    m_reactionCounts.fill(0);
    m_reactionSeen.fill(false);
    m_events.clear();
    m_rngState = 0xA341316Cu;
}
