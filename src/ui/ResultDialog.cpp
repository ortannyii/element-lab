#include "ui/ResultDialog.h"

#include "ui/GameWidgets.h"
#include "ui/StarRating.h"
#include "ui/Theme.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <QVBoxLayout>
#include <QtMath>

ResultDialog::ResultDialog(int stars, double seconds, double bestTime, int newFindings,
                           const QString& missionTitle, bool hasNext, QWidget* parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(520, 420);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(44, 32, 44, 28);
    root->setSpacing(0);

    auto* starRow = new QHBoxLayout();
    auto* starWidget = new StarRating(48, this);
    starWidget->setStars(stars);
    starRow->addStretch(1);
    starRow->addWidget(starWidget);
    starRow->addStretch(1);
    root->addLayout(starRow);
    root->addSpacing(14);

    auto* title = new QLabel(QStringLiteral("实验完成"), this);
    title->setAlignment(Qt::AlignCenter);
    title->setFont(Theme::display(28));
    title->setStyleSheet(QStringLiteral("color:#F8DFA9;"));
    root->addWidget(title);
    root->addSpacing(4);

    auto* sub = new QLabel(missionTitle, this);
    sub->setAlignment(Qt::AlignCenter);
    sub->setFont(Theme::font(13));
    sub->setStyleSheet(QStringLiteral("color:#A9BFB1;"));
    root->addWidget(sub);
    root->addSpacing(16);

    auto* stat = new QLabel(QStringLiteral("用时 %1 秒   ·   最佳 %2 秒").arg(seconds, 0, 'f', 1).arg(bestTime, 0, 'f', 1), this);
    stat->setAlignment(Qt::AlignCenter);
    stat->setFont(Theme::mono(13));
    stat->setStyleSheet(QStringLiteral("color:#DCE8DF;"));
    root->addWidget(stat);

    if (newFindings > 0) {
        root->addSpacing(8);
        auto* found = new QLabel(QStringLiteral("本次新发现 %1 条反应").arg(newFindings), this);
        found->setAlignment(Qt::AlignCenter);
        found->setFont(Theme::font(12, true));
        found->setStyleSheet(QStringLiteral("color:#FFD289;"));
        root->addWidget(found);
    }
    root->addStretch(1);

    auto* buttons = new QHBoxLayout();
    buttons->setSpacing(10);
    auto* back = new GameButton(QStringLiteral("返回实验列表"), ButtonKind::Soft, Glyph::Back, this);
    back->setFixedSize(158, 42);
    back->setFont(Theme::font(13, true));
    auto* retry = new GameButton(QStringLiteral("再试一次"), ButtonKind::Soft, Glyph::Reset, this);
    retry->setFixedSize(122, 42);
    retry->setFont(Theme::font(13, true));
    GameButton* next = nullptr;
    if (hasNext) {
        next = new GameButton(QStringLiteral("下一关"), ButtonKind::Primary, Glyph::ArrowRight, this);
        next->setFixedSize(122, 42);
        next->setFont(Theme::font(13, true));
    }
    buttons->addStretch(1);
    buttons->addWidget(back);
    buttons->addWidget(retry);
    if (next)
        buttons->addWidget(next);
    buttons->addStretch(1);
    root->addLayout(buttons);

    connect(back, &QAbstractButton::clicked, this, [this]() { m_choice = Back; accept(); });
    connect(retry, &QAbstractButton::clicked, this, [this]() { m_choice = Retry; accept(); });
    if (next)
        connect(next, &QAbstractButton::clicked, this, [this]() { m_choice = Next; accept(); });
}

void ResultDialog::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF r = QRectF(rect()).adjusted(4.0, 4.0, -4.0, -4.0);
    for (int i = 3; i >= 1; --i) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 26));
        p.drawRoundedRect(r.adjusted(-i * 0.8, -i * 0.5 + 1.5, i * 0.8, i * 0.8 + 2.2), 22 + i, 22 + i);
    }

    QPainterPath path;
    path.addRoundedRect(r, 22, 22);

    QLinearGradient body(r.topLeft(), r.bottomLeft());
    body.setColorAt(0.0, QColor(33, 54, 44));
    body.setColorAt(0.42, QColor(20, 34, 27));
    body.setColorAt(1.0, QColor(10, 17, 14));
    p.fillPath(path, body);

    p.save();
    p.setClipPath(path);
    const QPointF burstCenter(width() / 2.0, 58.0);
    QRadialGradient halo(burstCenter, 150);
    halo.setColorAt(0.0, QColor(255, 208, 120, 70));
    halo.setColorAt(0.45, QColor(255, 190, 90, 22));
    halo.setColorAt(1.0, QColor(255, 190, 90, 0));
    p.setPen(Qt::NoPen);
    p.setBrush(halo);
    p.drawRect(QRectF(0, 0, width(), 210));
    for (int i = 0; i < 24; ++i) {
        const qreal angle = i * 2.0 * M_PI / 24.0 + 0.13;
        const qreal r1 = 36.0 + (i % 3) * 5.0;
        const qreal r2 = r1 + 20.0 + ((i * 7) % 5) * 8.0;
        p.setPen(QPen(QColor(255, 214, 130, (i % 2 == 0) ? 40 : 24), 2.0, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(burstCenter.x() + qCos(angle) * r1, burstCenter.y() + qSin(angle) * r1),
                   QPointF(burstCenter.x() + qCos(angle) * r2, burstCenter.y() + qSin(angle) * r2));
    }
    p.restore();

    QLinearGradient border(r.topLeft(), r.bottomRight());
    border.setColorAt(0.0, QColor(255, 220, 144));
    border.setColorAt(0.3, QColor(150, 116, 62));
    border.setColorAt(0.6, QColor(74, 102, 86));
    border.setColorAt(1.0, QColor(214, 162, 82));
    p.setPen(QPen(QBrush(border), 2.0));
    p.setBrush(Qt::NoBrush);
    p.drawPath(path);

    p.setPen(QPen(QColor(255, 255, 255, 16), 1.0));
    p.drawRoundedRect(r.adjusted(4, 4, -4, -4), 18, 18);

    p.setPen(Qt::NoPen);
    p.setBrush(Theme::alpha(Theme::Accent, 150));
    auto diamond = [&p](qreal x, qreal y) {
        QPolygonF d;
        d << QPointF(x, y - 3.2) << QPointF(x + 3.2, y) << QPointF(x, y + 3.2) << QPointF(x - 3.2, y);
        p.drawPolygon(d);
    };
    diamond(r.left() + 15, r.top() + 15);
    diamond(r.right() - 15, r.top() + 15);
    diamond(r.left() + 15, r.bottom() - 15);
    diamond(r.right() - 15, r.bottom() - 15);
}
