#pragma once

#include "core/Simulation.h"

#include <QString>

class SceneCodec {
public:
    static bool save(const Simulation& sim, const QString& path, QString* error = nullptr);
    static bool load(Simulation& sim, const QString& path, QString* error = nullptr);
};
