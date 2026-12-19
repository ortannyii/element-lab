#include "ui/ShortcutsDialog.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QVBoxLayout>

ShortcutsDialog::ShortcutsDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(440, 482);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 24);
    root->setSpacing(0);

    auto* title = new QLabel(QStringLiteral("操作与快捷键"), this);
    title->setFont(Theme::display(22));
    title->setStyleSheet(QStringLiteral("color:#F7DCA6;"));
    root->addWidget(title);
    root->addSpacing(18);

    struct Row { const char* key; const char* desc; };
    const Row rows[] = {
        {"空格", "暂停 / 继续模拟"},
        {"鼠标左键", "放置当前选中的元素"},
        {"鼠标右键", "擦除画布上的元素（沙盒模式）"},
        {"鼠标滚轮", "调整笔刷大小"},
        {"数字键 1–9", "快速选择元素"},
        {"Ctrl + Z", "撤销上一步"},
        {"Ctrl + S", "保存当前场景"},
        {"Ctrl + O", "打开场景文件"}
    };
    for (const Row& row : rows) {
        auto* line = new QHBoxLayout();
        line->setContentsMargins(0, 0, 0, 0);
        line->setSpacing(8);
        auto* desc = new QLabel(QString::fromUtf8(row.desc), this);
        desc->setFont(Theme::font(13));
        desc->setStyleSheet(QStringLiteral("color:#A9BFB1;"));
        auto* key = new QLabel(QString::fromUtf8(row.key), this);
        key->setFont(Theme::font(11, true));
        key->setStyleSheet(QStringLiteral("background-color:#1E3027; border:1px solid #3B5646; border-radius:7px; padding:4px 10px; color:#F0D9A8;"));
        line->addWidget(desc);
        line->addStretch(1);
        line->addWidget(key);
        root->addLayout(line);
        root->addSpacing(10);
    }
    root->addStretch(1);

    auto* close = new GameButton(QStringLiteral("知道了"), ButtonKind::Primary, Glyph::Check, this);
    close->setFixedSize(132, 40);
    close->setFont(Theme::font(13, true));
    auto* btnRow = new QHBoxLayout();
    btnRow->addStretch(1);
    btnRow->addWidget(close);
    btnRow->addStretch(1);
    root->addLayout(btnRow);
    connect(close, &QAbstractButton::clicked, this, &QDialog::accept);
}

void ShortcutsDialog::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(4.0, 4.0, -4.0, -4.0);

    for (int i = 3; i >= 1; --i) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 26));
        p.drawRoundedRect(r.adjusted(-i * 0.8, -i * 0.5 + 1.5, i * 0.8, i * 0.8 + 2.2), 20 + i, 20 + i);
    }
    QPainterPath path;
    path.addRoundedRect(r, 20, 20);
    QLinearGradient body(r.topLeft(), r.bottomLeft());
    body.setColorAt(0.0, QColor(33, 54, 44));
    body.setColorAt(0.42, QColor(20, 34, 27));
    body.setColorAt(1.0, QColor(10, 17, 14));
    p.fillPath(path, body);

    QLinearGradient border(r.topLeft(), r.bottomRight());
    border.setColorAt(0.0, QColor(255, 220, 144));
    border.setColorAt(0.3, QColor(150, 116, 62));
    border.setColorAt(0.6, QColor(74, 102, 86));
    border.setColorAt(1.0, QColor(214, 162, 82));
    p.setPen(QPen(QBrush(border), 2.0));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);
    p.setPen(QPen(QColor(255, 255, 255, 16), 1.0));
    p.drawRoundedRect(r.adjusted(4, 4, -4, -4), 16, 16);

    p.setPen(Qt::NoPen);
    p.setBrush(Theme::alpha(Theme::Accent, 150));
    auto diamond = [&p](qreal x, qreal y) {
        QPolygonF d;
        d << QPointF(x, y - 3.0) << QPointF(x + 3.0, y) << QPointF(x, y + 3.0) << QPointF(x - 3.0, y);
        p.drawPolygon(d);
    };
    diamond(r.left() + 14, r.top() + 14);
    diamond(r.right() - 14, r.top() + 14);
    diamond(r.left() + 14, r.bottom() - 14);
    diamond(r.right() - 14, r.bottom() - 14);
}
