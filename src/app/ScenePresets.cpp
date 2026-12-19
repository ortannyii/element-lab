#include "app/ScenePresets.h"

namespace {

SceneOp op(int x, int y, int w, int h, Element e)
{
    SceneOp o;
    o.rect = QRect(x, y, w, h);
    o.element = e;
    return o;
}

QVector<SceneOp> volcanoOps()
{
    QVector<SceneOp> ops;
    ops << op(0, 282, 480, 18, Element::Stone);
    for (int i = 0; i < 10; ++i) {
        ops << op(240 - (i + 1) * 17, 282 - (i + 1) * 13, (i + 1) * 34, 14, Element::Stone);
    }
    ops << op(232, 138, 16, 12, Element::Lava);
    ops << op(238, 150, 4, 18, Element::Lava);
    ops << op(20, 262, 110, 20, Element::Water);
    ops << op(10, 252, 130, 10, Element::Stone);
    ops << op(66, 232, 8, 22, Element::Wood);
    ops << op(52, 214, 36, 22, Element::Plant);
    ops << op(132, 244, 8, 24, Element::Wood);
    ops << op(120, 224, 32, 22, Element::Plant);
    ops << op(370, 246, 8, 30, Element::Wood);
    ops << op(356, 222, 36, 24, Element::Wood);
    ops << op(344, 240, 10, 26, Element::Wood);
    ops << op(60, 246, 10, 4, Element::Seed);
    ops << op(150, 248, 10, 4, Element::Seed);
    return ops;
}

QVector<SceneOp> waterfallOps()
{
    QVector<SceneOp> ops;
    ops << op(0, 286, 480, 14, Element::Stone);
    ops << op(24, 210, 14, 76, Element::Stone);
    ops << op(442, 210, 14, 76, Element::Stone);
    ops << op(90, 60, 150, 14, Element::Stone);
    ops << op(226, 64, 28, 14, Element::Stone);
    ops << op(240, 74, 14, 120, Element::Stone);
    ops << op(254, 194, 174, 14, Element::Stone);
    ops << op(254, 208, 16, 78, Element::Stone);
    ops << op(98, 30, 96, 30, Element::Water);
    ops << op(62, 270, 8, 16, Element::Wood);
    ops << op(50, 254, 30, 16, Element::Plant);
    ops << op(390, 176, 30, 18, Element::Plant);
    ops << op(300, 246, 10, 4, Element::Seed);
    return ops;
}

QVector<SceneOp> iceLakeOps()
{
    QVector<SceneOp> ops;
    ops << op(0, 284, 480, 16, Element::Stone);
    ops << op(24, 120, 14, 164, Element::Stone);
    ops << op(442, 120, 14, 164, Element::Stone);
    ops << op(38, 196, 404, 88, Element::Water);
    ops << op(38, 188, 404, 8, Element::Ice);
    ops << op(60, 150, 24, 38, Element::Ice);
    ops << op(70, 128, 14, 22, Element::Ice);
    ops << op(376, 156, 20, 32, Element::Ice);
    ops << op(386, 140, 12, 16, Element::Ice);
    ops << op(410, 262, 26, 22, Element::Stone);
    ops << op(418, 244, 8, 18, Element::Wood);
    ops << op(410, 226, 24, 18, Element::Fire);
    ops << op(90, 268, 8, 4, Element::Seed);
    return ops;
}

QVector<SceneOp> forestOps()
{
    QVector<SceneOp> ops;
    ops << op(0, 246, 480, 54, Element::Soil);
    ops << op(352, 252, 104, 40, Element::Water);
    ops << op(344, 246, 10, 46, Element::Stone);
    ops << op(454, 246, 10, 46, Element::Stone);
    ops << op(70, 200, 8, 46, Element::Wood);
    ops << op(48, 172, 48, 30, Element::Plant);
    ops << op(136, 182, 8, 64, Element::Wood);
    ops << op(112, 150, 56, 34, Element::Plant);
    ops << op(214, 196, 8, 50, Element::Wood);
    ops << op(190, 166, 56, 32, Element::Plant);
    ops << op(296, 190, 8, 56, Element::Wood);
    ops << op(274, 162, 52, 30, Element::Plant);
    ops << op(128, 240, 8, 4, Element::Seed);
    ops << op(250, 240, 8, 4, Element::Seed);
    ops << op(320, 240, 8, 4, Element::Seed);
    ops << op(420, 236, 26, 20, Element::Plant);
    return ops;
}

} // namespace

QVector<ScenePreset> scenePresets()
{
    return {
        {QStringLiteral("火山喷发"), volcanoOps()},
        {QStringLiteral("山间瀑布"), waterfallOps()},
        {QStringLiteral("冰湖"), iceLakeOps()},
        {QStringLiteral("森林"), forestOps()}
    };
}
