#include "app/SceneCodec.h"

#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

bool SceneCodec::save(const Simulation& sim, const QString& path, QString* error)
{
    QJsonObject root;
    root.insert(QStringLiteral("format"), QStringLiteral("elementlab-scene"));
    root.insert(QStringLiteral("version"), 1);
    root.insert(QStringLiteral("width"), sim.width());
    root.insert(QStringLiteral("height"), sim.height());

    QJsonArray runs;
    const std::vector<Cell>& cells = sim.cells();
    uint8_t cur = cells.empty() ? 0 : cells[0].type;
    int count = 0;
    for (const Cell& c : cells) {
        const uint8_t t = c.type;
        if (t == cur && count < 100000000) {
            ++count;
        } else {
            runs.append(static_cast<int>(cur));
            runs.append(count);
            cur = t;
            count = 1;
        }
    }
    if (count > 0) {
        runs.append(static_cast<int>(cur));
        runs.append(count);
    }
    root.insert(QStringLiteral("runs"), runs);

    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        if (error)
            *error = QStringLiteral("无法写入文件");
        return false;
    }
    f.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
    return true;
}

bool SceneCodec::load(Simulation& sim, const QString& path, QString* error)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        if (error)
            *error = QStringLiteral("无法打开文件");
        return false;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isObject()) {
        if (error)
            *error = QStringLiteral("文件内容不是有效的场景");
        return false;
    }
    const QJsonObject root = doc.object();
    if (root.value(QStringLiteral("format")).toString() != QStringLiteral("elementlab-scene")) {
        if (error)
            *error = QStringLiteral("不是元素实验室场景文件");
        return false;
    }
    if (root.value(QStringLiteral("width")).toInt() != sim.width()
        || root.value(QStringLiteral("height")).toInt() != sim.height()) {
        if (error)
            *error = QStringLiteral("场景尺寸与当前画布不一致");
        return false;
    }
    const QJsonArray runs = root.value(QStringLiteral("runs")).toArray();
    if (runs.size() % 2 != 0) {
        if (error)
            *error = QStringLiteral("场景数据已损坏");
        return false;
    }
    const int total = sim.width() * sim.height();
    std::vector<Cell> cells;
    cells.reserve(static_cast<size_t>(total));
    for (int i = 0; i + 1 < runs.size(); i += 2) {
        const int type = runs.at(i).toInt();
        const int count = runs.at(i + 1).toInt();
        if (type < 0 || type >= kElementCount || count < 0 || static_cast<int>(cells.size()) + count > total) {
            if (error)
                *error = QStringLiteral("场景数据已损坏");
            return false;
        }
        Cell c;
        c.type = static_cast<uint8_t>(type);
        if (type == static_cast<int>(Element::Fire))
            c.life = 70;
        else if (type == static_cast<int>(Element::Steam))
            c.life = 160;
        else if (type == static_cast<int>(Element::Smoke))
            c.life = 110;
        cells.insert(cells.end(), static_cast<size_t>(count), c);
    }
    if (static_cast<int>(cells.size()) != total) {
        if (error)
            *error = QStringLiteral("场景数据不完整");
        return false;
    }
    sim.replaceAll(cells);
    return true;
}
