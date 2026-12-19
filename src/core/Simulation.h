#pragma once

#include "core/Element.h"

#include <array>
#include <cstdint>
#include <memory>
#include <vector>

struct Cell {
    uint8_t type = 0;
    uint8_t life = 0;
    uint8_t aux = 0;
    uint8_t pad = 0;
};

struct SimEvent {
    enum Type : uint8_t { Explosion, Reaction };
    Type type = Reaction;
    int reactionId = -1;
    int x = 0;
    int y = 0;
    int radius = 0;
};

class Behavior;

class Simulation {
public:
    static constexpr int kWidth = 480;
    static constexpr int kHeight = 300;

    Simulation();
    ~Simulation();
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;

    void clear();
    void reset();

    int width() const { return kWidth; }
    int height() const { return kHeight; }

    bool inside(int x, int y) const { return x >= 0 && x < kWidth && y >= 0 && y < kHeight; }
    Cell& cell(int x, int y) { return m_cells[static_cast<size_t>(y) * kWidth + x]; }
    const Cell& cell(int x, int y) const { return m_cells[static_cast<size_t>(y) * kWidth + x]; }
    Element elementAt(int x, int y) const;

    void step();

    void setCell(int x, int y, Element e, uint8_t life = 0);
    void paintBrush(int cx, int cy, int radius, Element e, bool onlyEmpty = false);
    void fillRect(int x, int y, int w, int h, Element e);

    int count(Element e) const;
    int countRegion(int x, int y, int w, int h, Element e) const;
    int totalParticles() const;
    int reactionCount(int id) const;
    const std::array<int, kReactionCount>& reactionCounts() const { return m_reactionCounts; }

    const std::vector<SimEvent>& events() const { return m_events; }
    void clearEvents() { m_events.clear(); }

    uint16_t frameId() const { return m_frameId; }
    uint32_t rng() {
        uint32_t x = m_rngState;
        x ^= x << 13;
        x ^= x >> 17;
        x ^= x << 5;
        m_rngState = x;
        return x;
    }
    int randInt(int n) { return n <= 0 ? 0 : static_cast<int>(rng() % static_cast<uint32_t>(n)); }
    float rand01() { return static_cast<float>(rng() >> 8) * (1.0f / 16777216.0f); }

    float density(Element e) const { return ElementRegistry::density(e); }
    bool isMovable(Element e) const { return ElementRegistry::isMovable(e); }

    void mark(int x, int y) { m_stamp[static_cast<size_t>(y) * kWidth + x] = m_frameId; }
    bool isMarked(int x, int y) const { return m_stamp[static_cast<size_t>(y) * kWidth + x] == m_frameId; }

    void swapCells(int x1, int y1, int x2, int y2);
    void noteReaction(int reactionId, int x = -1, int y = -1);
    void explode(int x, int y, int radius);

    const std::vector<Cell>& cells() const { return m_cells; }
    void replaceAll(const std::vector<Cell>& cells, uint16_t frameReset = 0);

private:
    std::vector<Cell> m_cells;
    std::vector<uint16_t> m_stamp;
    std::array<std::unique_ptr<Behavior>, kElementCount> m_behaviors;
    std::vector<SimEvent> m_events;
    std::array<int, kReactionCount> m_reactionCounts{};
    std::array<bool, kReactionCount> m_reactionSeen{};
    uint16_t m_frameId = 0;
    uint32_t m_rngState = 0xA341316Cu;
};
