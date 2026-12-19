#pragma once

#include "core/Level.h"

#include <QString>
#include <QVector>

struct ScenePreset {
    QString name;
    QVector<SceneOp> ops;
};

QVector<ScenePreset> scenePresets();
