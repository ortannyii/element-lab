#include "ui/CanvasWidget.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QMouseEvent>
#include <QWheelEvent>
#include <QPainter>
#include <QPainterPath>
#include <QRandomGenerator>

CanvasWidget::CanvasWidget(QWidget* parent)
    : QWidget(parent)
    , m_image(Simulation::kWidth, Simulation::kHeight, QImage::Format_RGB32)
    , m_glow(Simulation::kWidth, Simulation::kHeight, QImage::Format_ARGB32)
{
    setFixedSize(960, 600);
    setMouseTracking(true);
    setCursor(Qt::BlankCursor);
    rebuildPalette();

    m_shade.resize(static_cast<size_t>(Simulation::kWidth) * Simulation::kHeight);
    for (int y = 0; y < Simulation::kHeight; ++y) {
        for (int x = 0; x < Simulation::kWidth; ++x) {
            uint32_t h = static_cast<uint32_t>(x) * 374761393u + static_cast<uint32_t>(y) * 668265263u;
            h = (h ^ (h >> 13)) * 1274126177u;
            m_shade[static_cast<size_t>(y) * Simulation::kWidth + x] = static_cast<uint8_t>((h >> 16) & 3u);
        }
    }

    m_shakeTimer.setInterval(16);
    connect(&m_shakeTimer, &QTimer::timeout, this, [this]() {
        if (--m_shakeTicksLeft <= 0) {
            m_shakeTicksLeft = 0;
            m_shakeOffset = QPointF();
            m_shakeTimer.stop();
            update();
            return;
        }
        const qreal k = static_cast<qreal>(m_shakeTicksLeft) / static_cast<qreal>(m_shakeTotalTicks);
        const qreal a = m_shakeAmp * k;
        m_shakeOffset = QPointF((QRandomGenerator::global()->bounded(2001) - 1000) / 1000.0 * a,
                                (QRandomGenerator::global()->bounded(2001) - 1000) / 1000.0 * a);
        update();
    });
}

void CanvasWidget::rebuildPalette()
{
    m_colors.assign(static_cast<size_t>(kElementCount) * 4, 0);
    for (int i = 0; i < kElementCount; ++i) {
        QColor base = ElementRegistry::info(static_cast<Element>(i)).color;
        if (i == static_cast<int>(Element::Empty))
            base = QColor(11, 17, 14);
        const qreal factors[4] = {1.0, 0.90, 1.08, 0.82};
        for (int s = 0; s < 4; ++s) {
            const QColor c(qBound(0, int(base.red() * factors[s]), 255),
                           qBound(0, int(base.green() * factors[s]), 255),
                           qBound(0, int(base.blue() * factors[s]), 255));
            m_colors[static_cast<size_t>(i) * 4 + s] = qRgb(c.red(), c.green(), c.blue());
        }
    }
}

void CanvasWidget::setSelectedElement(Element e)
{
    m_selected = e;
    update();
}

void CanvasWidget::setBrushRadius(int r)
{
    m_brush = qBound(1, r, 12);
    update();
}

void CanvasWidget::setEditable(bool editable)
{
    m_editable = editable;
    setCursor(editable ? Qt::BlankCursor : Qt::ArrowCursor);
    if (!editable)
        m_hoverInside = false;
    update();
}

void CanvasWidget::setMissionMode(bool on)
{
    m_missionMode = on;
}

void CanvasWidget::setPausedBadge(bool paused)
{
    m_pausedBadge = paused;
    update();
}

void CanvasWidget::shake(qreal amplitude, int durationMs)
{
    m_shakeAmp = amplitude;
    m_shakeTotalTicks = qMax(1, durationMs / 16);
    m_shakeTicksLeft = m_shakeTotalTicks;
    if (!m_shakeTimer.isActive())
        m_shakeTimer.start();
}

QPoint CanvasWidget::cellAt(const QPointF& pos) const
{
    const int x = static_cast<int>(pos.x() * Simulation::kWidth / width());
    const int y = static_cast<int>(pos.y() * Simulation::kHeight / height());
    return QPoint(qBound(0, x, Simulation::kWidth - 1), qBound(0, y, Simulation::kHeight - 1));
}

void CanvasWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    QPainterPath clip;
    clip.addRoundedRect(QRectF(rect()), 10, 10);
    p.setClipPath(clip);
    p.fillRect(rect(), QColor(9, 14, 12));

    const int W = Simulation::kWidth;
    const int H = Simulation::kHeight;
    const std::vector<Cell>& cells = m_sim.cells();
    QRgb* bits = reinterpret_cast<QRgb*>(m_image.bits());
    QRgb* gbits = reinterpret_cast<QRgb*>(m_glow.bits());
    int particles = 0;
    for (int i = 0; i < W * H; ++i) {
        const int t = cells[i].type;
        if (t != 0)
            ++particles;
        bits[i] = m_colors[static_cast<size_t>(t) * 4 + m_shade[static_cast<size_t>(i)]];
        QRgb g = 0;
        if (t == static_cast<int>(Element::Fire))
            g = qRgba(255, 150, 55, 135);
        else if (t == static_cast<int>(Element::Lava))
            g = qRgba(255, 95, 35, 105);
        else if (t == static_cast<int>(Element::Acid))
            g = qRgba(150, 230, 70, 24);
        else if (t == static_cast<int>(Element::Tnt) && cells[i].life > 0)
            g = qRgba(255, 70, 55, 120);
        gbits[i] = g;
    }

    p.save();
    p.translate(m_shakeOffset);
    const QRectF target(0, 0, width(), height());
    p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    p.drawImage(target, m_image);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    p.setCompositionMode(QPainter::CompositionMode_Plus);
    p.drawImage(target, m_glow);
    p.restore();

    p.setRenderHint(QPainter::Antialiasing, true);
    if (particles == 0 && !m_missionMode) {
        GameArt::paintGlyph(p, Glyph::Flask, QRectF(width() / 2.0 - 24, height() / 2.0 - 92, 48, 48),
                            Theme::alpha(Theme::Accent, 85));
        p.setPen(Theme::alpha(Theme::TextSub, 135));
        p.setFont(Theme::display(22));
        p.drawText(QRectF(0, height() / 2.0 - 34, width(), 32), Qt::AlignCenter,
                   QStringLiteral("从左侧选择元素，在画布上作画"));
        p.setPen(Theme::alpha(Theme::TextDim, 175));
        p.setFont(Theme::font(12));
        p.drawText(QRectF(0, height() / 2.0 + 6, width(), 20), Qt::AlignCenter,
                   QStringLiteral("左键放置  ·  右键擦除  ·  滚轮调整笔刷"));
    }
    if (m_editable && m_hoverInside && m_hoverCell.x() >= 0) {
        const qreal sx = static_cast<qreal>(width()) / W;
        const qreal sy = static_cast<qreal>(height()) / H;
        const QPointF c((m_hoverCell.x() + 0.5) * sx, (m_hoverCell.y() + 0.5) * sy);
        const qreal rad = (m_brush + 0.5) * sx;
        const QColor ring = (m_selected == Element::Empty) ? QColor(228, 98, 90, 200) : QColor(255, 255, 255, 180);
        p.setPen(QPen(ring, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(c, rad, rad);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 255, 255, 170));
        p.drawEllipse(c, 1.4, 1.4);
    }

    if (m_pausedBadge) {
        const QRectF pill((width() - 132) / 2.0, 16.0, 132.0, 32.0);
        p.setPen(QPen(Theme::Line, 1.0));
        p.setBrush(QColor(14, 21, 18, 225));
        p.drawRoundedRect(pill, 16, 16);
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::Accent);
        p.drawRoundedRect(QRectF(pill.left() + 18, pill.top() + 9, 4.0, 14.0), 1.5, 1.5);
        p.drawRoundedRect(QRectF(pill.left() + 25, pill.top() + 9, 4.0, 14.0), 1.5, 1.5);
        p.setPen(Theme::Text);
        p.setFont(Theme::font(12, true));
        p.drawText(pill.adjusted(44, 0, -10, 0), Qt::AlignVCenter | Qt::AlignLeft, QStringLiteral("已暂停"));
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent* event)
{
    if (!m_editable)
        return;
    if (event->button() != Qt::LeftButton && event->button() != Qt::RightButton)
        return;
    if (m_missionMode && event->button() != Qt::LeftButton)
        return;
    const QPoint c = cellAt(event->position());
    m_stroking = true;
    m_strokeButton = (event->button() == Qt::LeftButton) ? 1 : 2;
    m_hoverCell = c;
    m_hoverInside = true;
    emit strokeStarted();
    const Element e = (m_strokeButton == 1) ? m_selected : Element::Empty;
    m_sim.paintBrush(c.x(), c.y(), m_brush, e, m_missionMode);
    m_lastCell = c;
    emit cellHovered(c.x(), c.y(), m_sim.elementAt(c.x(), c.y()));
    update();
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* event)
{
    const QPoint c = cellAt(event->position());
    m_hoverCell = c;
    m_hoverInside = true;
    emit cellHovered(c.x(), c.y(), m_sim.elementAt(c.x(), c.y()));
    if (m_stroking && m_editable && c != m_lastCell) {
        const Element e = (m_strokeButton == 1) ? m_selected : Element::Empty;
        paintLine(m_lastCell, c, e);
        m_lastCell = c;
    }
    update();
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* event)
{
    Q_UNUSED(event);
    if (m_stroking) {
        m_stroking = false;
        m_strokeButton = 0;
        emit strokeFinished();
    }
}

void CanvasWidget::leaveEvent(QEvent* event)
{
    Q_UNUSED(event);
    m_hoverInside = false;
    update();
    emit mouseLeft();
}

void CanvasWidget::paintLine(const QPoint& a, const QPoint& b, Element e)
{
    const int dx = b.x() - a.x();
    const int dy = b.y() - a.y();
    const int steps = qMax(qAbs(dx), qAbs(dy));
    if (steps == 0) {
        m_sim.paintBrush(b.x(), b.y(), m_brush, e, m_missionMode);
        return;
    }
    for (int i = 1; i <= steps; ++i)
        m_sim.paintBrush(a.x() + dx * i / steps, a.y() + dy * i / steps, m_brush, e, m_missionMode);
}

QImage CanvasWidget::snapshotImage() const
{
    const int W = Simulation::kWidth;
    const int H = Simulation::kHeight;
    QImage img(W, H, QImage::Format_RGB32);
    QRgb* bits = reinterpret_cast<QRgb*>(img.bits());
    const std::vector<Cell>& cells = m_sim.cells();
    for (int i = 0; i < W * H; ++i) {
        const int t = cells[i].type;
        bits[i] = m_colors[static_cast<size_t>(t) * 4 + m_shade[static_cast<size_t>(i)]];
    }
    return img.scaled(960, 600, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

void CanvasWidget::wheelEvent(QWheelEvent* event)
{
    if (!m_editable) {
        event->ignore();
        return;
    }
    const int delta = event->angleDelta().y();
    if (delta == 0) {
        event->ignore();
        return;
    }
    const int steps = qMax(1, qAbs(delta) / 120);
    const int next = qBound(1, m_brush + (delta > 0 ? steps : -steps), 12);
    if (next != m_brush) {
        m_brush = next;
        update();
        emit brushRadiusChanged(m_brush);
    }
    event->accept();
}
