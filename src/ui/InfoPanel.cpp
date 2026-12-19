#include "ui/InfoPanel.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QFontMetrics>
#include <QLinearGradient>
#include <QLocale>
#include <QPainter>
#include <QPainterPath>

namespace {

void paintSwatch(QPainter& p, const QRectF& r, Element e)
{
    const QPixmap icon = GameArt::elementIcon(e);
    if (!icon.isNull()) {
        p.save();
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawPixmap(r.toRect(), icon);
        p.restore();
        return;
    }
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    if (e == Element::Empty) {
        QPainterPath clip;
        clip.addRoundedRect(r, 8, 8);
        p.setClipPath(clip);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(62, 82, 71));
        p.drawRect(r);
        p.setBrush(QColor(36, 52, 44));
        const qreal cell = r.width() / 4.0;
        for (int y = 0; y < 4; ++y) {
            for (int x = 0; x < 4; ++x) {
                if ((x + y) % 2 == 0)
                    p.drawRect(QRectF(r.left() + x * cell, r.top() + y * cell, cell, cell));
            }
        }
        p.setClipping(false);
        p.setPen(QPen(QColor(228, 98, 90), 2.4, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(r.left() + r.width() * 0.28, r.top() + r.height() * 0.28),
                   QPointF(r.right() - r.width() * 0.28, r.bottom() - r.height() * 0.28));
        p.restore();
        return;
    }
    const QColor base = ElementRegistry::info(e).color;
    const qreal cell = r.width() / 4.0;
    QPainterPath clip;
    clip.addRoundedRect(r, 8, 8);
    p.setClipPath(clip);
    for (int y = 0; y < 4; ++y) {
        for (int x = 0; x < 4; ++x) {
            const int seed = (x * 7 + y * 13 + x * y) % 4;
            QColor c = base;
            if (seed == 1) c = base.darker(115);
            else if (seed == 2) c = base.lighter(112);
            else if (seed == 3) c = base.darker(106);
            p.fillRect(QRectF(r.left() + x * cell, r.top() + y * cell, cell + 0.4, cell + 0.4), c);
        }
    }
    p.setClipping(false);
    p.setPen(QPen(Theme::alpha(base.lighter(130), 110), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r.adjusted(0.5, 0.5, -0.5, -0.5), 8, 8);
    p.restore();
}

} // namespace

InfoPanel::InfoPanel(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(246, 662);
}

void InfoPanel::setElement(Element e)
{
    m_element = e;
    update();
}

void InfoPanel::setStats(int fps, int particles, int discovered, int total)
{
    m_fps = fps;
    m_particles = particles;
    m_discovered = discovered;
    m_total = total;
    update();
}

void InfoPanel::setHoverElement(Element e, bool has)
{
    m_hover = e;
    m_hasHover = has;
    update();
}

void InfoPanel::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    GameArt::drawPanel(p, QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 16.0, true);

    const bool eraser = (m_element == Element::Empty);
    const ElementInfo& info = eraser ? ElementRegistry::info(Element::Empty) : ElementRegistry::info(m_element);
    const QString name = eraser ? QStringLiteral("橡皮") : info.name;
    const QString category = eraser ? QStringLiteral("工具") : info.category;
    const QString summary = eraser ? QStringLiteral("擦除画布上的任意元素。") : info.summary;
    const QStringList reactions = eraser ? QStringList() : info.reactions;

    auto caption = [&p](const QString& text, qreal y) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::alpha(Theme::Accent, 190));
        p.drawEllipse(QPointF(19, y + 8), 2.2, 2.2);
        p.setPen(Theme::TextDim);
        p.setFont(Theme::font(11, false, 0.6));
        p.drawText(QRectF(27, y, 200, 16), Qt::AlignVCenter | Qt::AlignLeft, text);
    };
    auto divider = [&p, this](qreal y) {
        QLinearGradient line(0, 0, width(), 0);
        line.setColorAt(0.0, QColor(240, 178, 74, 0));
        line.setColorAt(0.25, QColor(240, 178, 74, 90));
        line.setColorAt(0.5, QColor(255, 226, 160, 120));
        line.setColorAt(0.75, QColor(240, 178, 74, 90));
        line.setColorAt(1.0, QColor(240, 178, 74, 0));
        p.setPen(QPen(QBrush(line), 1.0));
        p.drawLine(QPointF(16, y), QPointF(width() - 16, y));
    };

    caption(QStringLiteral("元素详情"), 12);
    paintSwatch(p, QRectF(18, 40, 50, 50), eraser ? Element::Empty : m_element);

    GameArt::drawGoldText(p, QRectF(80, 38, 160, 32), name, Theme::display(24), Qt::AlignVCenter | Qt::AlignLeft);

    const QFontMetrics catFm(Theme::font(11));
    const int chipW = catFm.horizontalAdvance(category) + 18;
    const QRectF chip(80, 72, chipW, 22);
    const QColor accent = eraser ? Theme::TextSub : info.color;
    p.setPen(Qt::NoPen);
    p.setBrush(Theme::alpha(accent, 42));
    p.drawRoundedRect(chip, 11, 11);
    p.setPen(QPen(Theme::alpha(accent, 110), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(chip, 11, 11);
    p.setPen(eraser ? Theme::TextSub : Theme::mix(accent, Theme::Text, 0.50));
    p.setFont(Theme::font(11, true));
    p.drawText(chip, Qt::AlignCenter, category);

    divider(106);
    caption(QStringLiteral("简介"), 116);

    const QFont summaryFont = Theme::font(13);
    const QFontMetrics fm(summaryFont);
    const QRect textRect(16, 136, width() - 32, 400);
    const QRect bound = fm.boundingRect(textRect, Qt::TextWordWrap, summary);
    p.setPen(Theme::TextSub);
    p.setFont(summaryFont);
    p.drawText(QRectF(16, 136, width() - 32, bound.height() + 4), Qt::TextWordWrap | Qt::AlignLeft | Qt::AlignTop, summary);

    qreal y = 136 + bound.height() + 18;
    caption(QStringLiteral("相关反应"), y);
    y += 24;

    if (reactions.isEmpty()) {
        p.setPen(Theme::TextDim);
        p.setFont(Theme::font(12));
        p.drawText(QRectF(16, y, width() - 32, 20), Qt::AlignVCenter | Qt::AlignLeft, QStringLiteral("暂无"));
    } else {
        p.setFont(Theme::font(12));
        for (const QString& line : reactions) {
            p.setPen(Qt::NoPen);
            p.setBrush(Theme::Accent);
            p.drawEllipse(QPointF(21, y + 10), 2.4, 2.4);
            p.setPen(Theme::TextSub);
            p.drawText(QRectF(30, y, width() - 44, 20), Qt::AlignVCenter | Qt::AlignLeft, line);
            y += 23;
        }
    }

    const qreal statsTop = height() - 178;
    divider(statsTop);
    caption(QStringLiteral("实验记录"), statsTop + 8);

    auto drawRow = [&](int row, const QString& label, const QString& value, const QColor& valueColor) {
        const qreal rowY = statsTop + 32 + row * 28;
        p.setPen(Theme::TextSub);
        p.setFont(Theme::font(12));
        p.drawText(QRectF(16, rowY, 120, 20), Qt::AlignVCenter | Qt::AlignLeft, label);
        p.setPen(valueColor);
        p.setFont(Theme::mono(12, true));
        p.drawText(QRectF(90, rowY, width() - 106, 20), Qt::AlignVCenter | Qt::AlignRight, value);
    };
    drawRow(0, QStringLiteral("帧率"), QString::number(m_fps) + QStringLiteral(" FPS"), Theme::Text);
    drawRow(1, QStringLiteral("粒子数"), QLocale(QLocale::English).toString(m_particles), Theme::Text);
    drawRow(2, QStringLiteral("反应发现"), QString::number(m_discovered) + QStringLiteral(" / ") + QString::number(m_total), QColor(255, 214, 138));

    const qreal barY = statsTop + 32 + 2 * 28 + 22;
    const qreal ratio = m_total > 0 ? qBound(0.0, static_cast<qreal>(m_discovered) / m_total, 1.0) : 0.0;
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(26, 42, 34));
    p.drawRoundedRect(QRectF(16, barY, width() - 32, 5), 2.5, 2.5);
    QLinearGradient barGrad(16, 0, width() - 16, 0);
    barGrad.setColorAt(0.0, QColor(240, 178, 74));
    barGrad.setColorAt(1.0, QColor(255, 224, 150));
    p.setBrush(barGrad);
    p.drawRoundedRect(QRectF(16, barY, (width() - 32) * ratio, 5), 2.5, 2.5);

    QString hoverName = QStringLiteral("—");
    if (m_hasHover && m_hover != Element::Empty)
        hoverName = ElementRegistry::info(m_hover).name;
    drawRow(3, QStringLiteral("指针元素"), hoverName, Theme::Text);
}
