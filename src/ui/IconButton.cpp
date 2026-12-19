#include "ui/IconButton.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QEnterEvent>
#include <QLinearGradient>
#include <QPainter>

IconButton::IconButton(Icon icon, QWidget* parent)
    : QAbstractButton(parent)
    , m_icon(icon)
{
    setFixedSize(38, 38);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
}

void IconButton::setIconType(Icon icon)
{
    m_icon = icon;
    update();
}

void IconButton::enterEvent(QEnterEvent* event)
{
    QAbstractButton::enterEvent(event);
    update();
}

void IconButton::leaveEvent(QEvent* event)
{
    QAbstractButton::leaveEvent(event);
    update();
}

void IconButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(1.5, 1.2, -1.5, -2.4);
    const bool hover = underMouse() && isEnabled();
    const bool down = isDown() && isEnabled();

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 90));
    p.drawEllipse(r.translated(0, 1.7));
    if (hover || down) {
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(240, 178, 74, 70), 3.0));
        p.drawEllipse(r.adjusted(-1.0, -1.0, 1.0, 1.0));
    }
    QLinearGradient g(r.topLeft(), r.bottomLeft());
    g.setColorAt(0.0, hover ? QColor(50, 78, 62) : QColor(33, 52, 42));
    g.setColorAt(1.0, hover ? QColor(24, 41, 32) : QColor(15, 27, 21));
    p.setPen(QPen(hover ? QColor(122, 160, 136) : QColor(63, 92, 76), 1.2));
    p.setBrush(g);
    p.drawEllipse(r);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(255, 255, 255, 26), 1.0));
    p.drawEllipse(r.adjusted(1.6, 1.5, -1.6, -1.7));

    const QColor ink = hover ? Theme::Text : QColor(201, 218, 207);
    const Glyph gl = m_icon == Help ? Glyph::Help : (m_icon == SpeakerOn ? Glyph::SpeakerOn : Glyph::SpeakerOff);
    GameArt::paintGlyph(p, gl, QRectF(r.center().x() - 10.0, r.center().y() - 10.0, 20.0, 20.0), ink);
}
