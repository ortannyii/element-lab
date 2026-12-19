#pragma once

#include "core/Simulation.h"

class Behavior {
public:
    virtual ~Behavior() = default;
    virtual void update(Simulation& sim, int x, int y, Cell& cell) = 0;
};

class PowderBehavior : public Behavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class SeedBehavior : public PowderBehavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class LiquidBehavior : public Behavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class AcidBehavior : public LiquidBehavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class LavaBehavior : public LiquidBehavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class GasBehavior : public Behavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class FireBehavior : public Behavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class StaticBehavior : public Behavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class PlantBehavior : public Behavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};

class TntBehavior : public PowderBehavior {
public:
    void update(Simulation& sim, int x, int y, Cell& cell) override;
};
