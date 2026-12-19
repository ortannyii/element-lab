#pragma once

#include "core/Level.h"

#include <QVector>

class LevelRepository {
public:
    static QVector<Mission> loadMissions();
};
