#include "ui/GameWidgets.h"

#include "ui/Theme.h"

#include <QEnterEvent>
#include <QHash>
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>
#include <QPainterPath>
#include <QPolygonF>

namespace GameArt {

QPixmap elementIcon(Element e)
{
    static QHash<QString, QPixmap> cache;
    const QString key = (e == Element::Empty) ? QStringLiteral("eraser") : ElementRegistry::info(e).key;
    auto it = cache.constFind(key);
    if (it != cache.constEnd())
        return it.value();
    QPixmap pm(QStringLiteral(":/icons/elements/%1.png").arg(key));
    if (!pm.isNull())
        pm.setDevicePixelRatio(1.0);
    cache.insert(key, pm);
    return pm;
}

namespace {

QPen glyphPen(const QColor& c, qreal w)
{
    return QPen(c, w, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
}

} // namespace

void paintGlyph(QPainter& p, Glyph glyph, const QRectF& r, const QColor& color)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    const QPointF c = r.center();
    const qreal s = qMin(r.width(), r.height());
    p.setPen(glyphPen(color, qMax(1.4, s * 0.105)));
    p.setBrush(Qt::NoBrush);

    switch (glyph) {
    case Glyph::Play: {
        QPolygonF tri;
        tri << QPointF(c.x() - s * 0.26, c.y() - s * 0.34) << QPointF(c.x() + s * 0.36, c.y())
            << QPointF(c.x() - s * 0.26, c.y() + s * 0.34);
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawPolygon(tri);
        break;
    }
    case Glyph::Pause: {
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawRoundedRect(QRectF(c.x() - s * 0.26, c.y() - s * 0.34, s * 0.18, s * 0.68), s * 0.06, s * 0.06);
        p.drawRoundedRect(QRectF(c.x() + s * 0.08, c.y() - s * 0.34, s * 0.18, s * 0.68), s * 0.06, s * 0.06);
        break;
    }
    case Glyph::Undo: {
        QPainterPath arc;
        arc.moveTo(c.x() + s * 0.28, c.y() + s * 0.24);
        arc.cubicTo(c.x() + s * 0.28, c.y() - s * 0.34, c.x() - s * 0.30, c.y() - s * 0.34, c.x() - s * 0.32, c.y() + s * 0.02);
        p.drawPath(arc);
        QPolygonF head;
        head << QPointF(c.x() - s * 0.46, c.y() - s * 0.04) << QPointF(c.x() - s * 0.20, c.y() - s * 0.16)
             << QPointF(c.x() - s * 0.22, c.y() + s * 0.14);
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawPolygon(head);
        break;
    }
    case Glyph::Trash: {
        p.drawLine(QPointF(c.x() - s * 0.34, c.y() - s * 0.20), QPointF(c.x() + s * 0.34, c.y() - s * 0.20));
        p.drawLine(QPointF(c.x() - s * 0.12, c.y() - s * 0.33), QPointF(c.x() + s * 0.12, c.y() - s * 0.33));
        p.drawLine(QPointF(c.x() - s * 0.24, c.y() - s * 0.20), QPointF(c.x() - s * 0.20, c.y() + s * 0.32));
        p.drawLine(QPointF(c.x() + s * 0.24, c.y() - s * 0.20), QPointF(c.x() + s * 0.20, c.y() + s * 0.32));
        p.drawLine(QPointF(c.x() - s * 0.20, c.y() + s * 0.32), QPointF(c.x() + s * 0.20, c.y() + s * 0.32));
        p.drawLine(QPointF(c.x() - s * 0.07, c.y() - s * 0.04), QPointF(c.x() - s * 0.06, c.y() + s * 0.20));
        p.drawLine(QPointF(c.x() + s * 0.07, c.y() - s * 0.04), QPointF(c.x() + s * 0.06, c.y() + s * 0.20));
        break;
    }
    case Glyph::Folder: {
        QPainterPath f;
        f.moveTo(c.x() - s * 0.38, c.y() - s * 0.24);
        f.lineTo(c.x() - s * 0.08, c.y() - s * 0.24);
        f.lineTo(c.x() + s * 0.02, c.y() - s * 0.11);
        f.lineTo(c.x() + s * 0.38, c.y() - s * 0.11);
        f.lineTo(c.x() + s * 0.38, c.y() + s * 0.28);
        f.lineTo(c.x() - s * 0.38, c.y() + s * 0.28);
        f.closeSubpath();
        p.drawPath(f);
        break;
    }
    case Glyph::Save: {
        p.drawLine(QPointF(c.x(), c.y() - s * 0.36), QPointF(c.x(), c.y() + s * 0.10));
        p.drawLine(QPointF(c.x() - s * 0.18, c.y() - s * 0.02), QPointF(c.x(), c.y() + s * 0.12));
        p.drawLine(QPointF(c.x() + s * 0.18, c.y() - s * 0.02), QPointF(c.x(), c.y() + s * 0.12));
        p.drawLine(QPointF(c.x() - s * 0.34, c.y() + s * 0.14), QPointF(c.x() - s * 0.34, c.y() + s * 0.30));
        p.drawLine(QPointF(c.x() + s * 0.34, c.y() + s * 0.14), QPointF(c.x() + s * 0.34, c.y() + s * 0.30));
        p.drawLine(QPointF(c.x() - s * 0.34, c.y() + s * 0.30), QPointF(c.x() + s * 0.34, c.y() + s * 0.30));
        break;
    }
    case Glyph::Image: {
        p.drawRoundedRect(QRectF(c.x() - s * 0.36, c.y() - s * 0.30, s * 0.72, s * 0.60), s * 0.08, s * 0.08);
        QPainterPath m;
        m.moveTo(c.x() - s * 0.26, c.y() + s * 0.22);
        m.lineTo(c.x() - s * 0.06, c.y() - s * 0.02);
        m.lineTo(c.x() + s * 0.08, c.y() + s * 0.12);
        m.lineTo(c.x() + s * 0.18, c.y() + s * 0.02);
        m.lineTo(c.x() + s * 0.28, c.y() + s * 0.22);
        p.drawPath(m);
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawEllipse(QPointF(c.x() + s * 0.18, c.y() - s * 0.16), s * 0.055, s * 0.055);
        break;
    }
    case Glyph::Preset: {
        auto star = [&](const QPointF& cc, qreal rr) {
            QPainterPath sp;
            sp.moveTo(cc.x(), cc.y() - rr);
            sp.quadTo(cc.x() + rr * 0.18, cc.y() - rr * 0.18, cc.x() + rr, cc.y());
            sp.quadTo(cc.x() + rr * 0.18, cc.y() + rr * 0.18, cc.x(), cc.y() + rr);
            sp.quadTo(cc.x() - rr * 0.18, cc.y() + rr * 0.18, cc.x() - rr, cc.y());
            sp.quadTo(cc.x() - rr * 0.18, cc.y() - rr * 0.18, cc.x(), cc.y() - rr);
            sp.closeSubpath();
            p.drawPath(sp);
        };
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        star(QPointF(c.x() - s * 0.06, c.y() + s * 0.02), s * 0.33);
        star(QPointF(c.x() + s * 0.26, c.y() - s * 0.24), s * 0.15);
        break;
    }
    case Glyph::Back: {
        p.drawLine(QPointF(c.x() - s * 0.34, c.y()), QPointF(c.x() + s * 0.34, c.y()));
        p.drawLine(QPointF(c.x() - s * 0.34, c.y()), QPointF(c.x() - s * 0.12, c.y() - s * 0.22));
        p.drawLine(QPointF(c.x() - s * 0.34, c.y()), QPointF(c.x() - s * 0.12, c.y() + s * 0.22));
        break;
    }
    case Glyph::Reset: {
        p.drawArc(QRectF(c.x() - s * 0.30, c.y() - s * 0.30, s * 0.60, s * 0.60), 40 * 16, 290 * 16);
        QPolygonF head;
        head << QPointF(c.x() + s * 0.14, c.y() - s * 0.42) << QPointF(c.x() + s * 0.40, c.y() - s * 0.26)
             << QPointF(c.x() + s * 0.14, c.y() - s * 0.12);
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawPolygon(head);
        break;
    }
    case Glyph::Help: {
        p.setPen(glyphPen(color, qMax(1.4, s * 0.085)));
        p.drawEllipse(c, s * 0.36, s * 0.36);
        p.setFont(Theme::font(int(s * 0.58), true));
        p.setPen(color);
        p.drawText(QRectF(r.left(), r.top() - s * 0.02, r.width(), r.height()), Qt::AlignCenter, QStringLiteral("?"));
        break;
    }
    case Glyph::SpeakerOn:
    case Glyph::SpeakerOff: {
        QPainterPath body;
        body.moveTo(c.x() - s * 0.32, c.y() - s * 0.10);
        body.lineTo(c.x() - s * 0.16, c.y() - s * 0.10);
        body.lineTo(c.x() + s * 0.02, c.y() - s * 0.28);
        body.lineTo(c.x() + s * 0.02, c.y() + s * 0.28);
        body.lineTo(c.x() - s * 0.16, c.y() + s * 0.10);
        body.lineTo(c.x() - s * 0.32, c.y() + s * 0.10);
        body.closeSubpath();
        p.setPen(Qt::NoPen);
        p.setBrush(color);
        p.drawPath(body);
        p.setPen(glyphPen(color, qMax(1.3, s * 0.08)));
        p.setBrush(Qt::NoBrush);
        if (glyph == Glyph::SpeakerOn) {
            p.drawArc(QRectF(c.x() - s * 0.02, c.y() - s * 0.18, s * 0.30, s * 0.36), -50 * 16, 100 * 16);
            p.drawArc(QRectF(c.x() - s * 0.06, c.y() - s * 0.32, s * 0.50, s * 0.64), -45 * 16, 90 * 16);
        } else {
            p.drawLine(QPointF(c.x() + s * 0.14, c.y() - s * 0.13), QPointF(c.x() + s * 0.36, c.y() + s * 0.13));
            p.drawLine(QPointF(c.x() + s * 0.36, c.y() - s * 0.13), QPointF(c.x() + s * 0.14, c.y() + s * 0.13));
        }
        break;
    }
    case Glyph::Flask: {
        QPainterPath f;
        f.moveTo(c.x() - s * 0.15, c.y() - s * 0.34);
        f.lineTo(c.x() + s * 0.15, c.y() - s * 0.34);
        f.lineTo(c.x() + s * 0.15, c.y() - s * 0.08);
        f.lineTo(c.x() + s * 0.33, c.y() + s * 0.29);
        f.lineTo(c.x() - s * 0.33, c.y() + s * 0.29);
        f.lineTo(c.x() - s * 0.15, c.y() - s * 0.08);
        f.closeSubpath();
        p.drawPath(f);
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::alpha(color, 140));
        p.drawEllipse(QPointF(c.x(), c.y() + s * 0.15), s * 0.09, s * 0.09);
        break;
    }
    case Glyph::Scroll: {
        p.drawRoundedRect(QRectF(c.x() - s * 0.25, c.y() - s * 0.33, s * 0.50, s * 0.66), s * 0.07, s * 0.07);
        for (int i = 0; i < 3; ++i)
            p.drawLine(QPointF(c.x() - s * 0.13, c.y() - s * 0.14 + i * s * 0.16),
                       QPointF(c.x() + s * 0.13 - (i == 2 ? s * 0.10 : 0.0), c.y() - s * 0.14 + i * s * 0.16));
        break;
    }
    case Glyph::Book: {
        QPainterPath l;
        l.moveTo(c.x(), c.y() - s * 0.25);
        l.quadTo(c.x() - s * 0.20, c.y() - s * 0.34, c.x() - s * 0.36, c.y() - s * 0.25);
        l.lineTo(c.x() - s * 0.36, c.y() + s * 0.24);
        l.quadTo(c.x() - s * 0.20, c.y() + s * 0.16, c.x(), c.y() + s * 0.26);
        l.quadTo(c.x() + s * 0.20, c.y() + s * 0.16, c.x() + s * 0.36, c.y() + s * 0.24);
        l.lineTo(c.x() + s * 0.36, c.y() - s * 0.25);
        l.quadTo(c.x() + s * 0.20, c.y() - s * 0.34, c.x(), c.y() - s * 0.25);
        l.closeSubpath();
        p.drawPath(l);
        p.drawLine(QPointF(c.x(), c.y() - s * 0.25), QPointF(c.x(), c.y() + s * 0.26));
        break;
    }
    case Glyph::Check: {
        p.drawLine(QPointF(c.x() - s * 0.32, c.y() + s * 0.02), QPointF(c.x() - s * 0.08, c.y() + s * 0.26));
        p.drawLine(QPointF(c.x() - s * 0.08, c.y() + s * 0.26), QPointF(c.x() + s * 0.34, c.y() - s * 0.24));
        break;
    }
    case Glyph::Close: {
        p.drawLine(QPointF(c.x() - s * 0.26, c.y() - s * 0.26), QPointF(c.x() + s * 0.26, c.y() + s * 0.26));
        p.drawLine(QPointF(c.x() + s * 0.26, c.y() - s * 0.26), QPointF(c.x() - s * 0.26, c.y() + s * 0.26));
        break;
    }
    case Glyph::ArrowRight: {
        p.drawLine(QPointF(c.x() - s * 0.24, c.y()), QPointF(c.x() + s * 0.26, c.y()));
        p.drawLine(QPointF(c.x() + s * 0.26, c.y()), QPointF(c.x() + s * 0.06, c.y() - s * 0.20));
        p.drawLine(QPointF(c.x() + s * 0.26, c.y()), QPointF(c.x() + s * 0.06, c.y() + s * 0.20));
        break;
    }
    default:
        break;
    }
    p.restore();
}

void drawPanel(QPainter& p, const QRectF& r, qreal radius, bool cornerTicks)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);

    for (int i = 3; i >= 1; --i) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 20));
        p.drawRoundedRect(r.adjusted(-i * 0.6, -i * 0.4 + 1.5, i * 0.6, i * 0.6 + 2.2), radius + i, radius + i);
    }

    QLinearGradient g(r.topLeft(), r.bottomLeft());
    g.setColorAt(0.0, QColor(30, 48, 39));
    g.setColorAt(0.35, QColor(20, 33, 27));
    g.setColorAt(1.0, QColor(12, 21, 17));
    p.setBrush(g);
    p.setPen(QPen(QColor(56, 82, 68), 1.2));
    p.drawRoundedRect(r, radius, radius);

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(255, 255, 255, 16), 1.0));
    p.drawRoundedRect(r.adjusted(2, 2, -2, -2), qMax(2.0, radius - 2), qMax(2.0, radius - 2));

    QLinearGradient top(r.left(), r.top(), r.right(), r.top());
    top.setColorAt(0.0, QColor(255, 232, 180, 0));
    top.setColorAt(0.5, QColor(255, 232, 180, 80));
    top.setColorAt(1.0, QColor(255, 232, 180, 0));
    p.setPen(QPen(QBrush(top), 1.0));
    p.drawLine(QPointF(r.left() + radius, r.top() + 1.2), QPointF(r.right() - radius, r.top() + 1.2));

    if (cornerTicks) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::alpha(Theme::Accent, 130));
        auto diamond = [&](qreal x, qreal y) {
            QPolygonF d;
            d << QPointF(x, y - 2.4) << QPointF(x + 2.4, y) << QPointF(x, y + 2.4) << QPointF(x - 2.4, y);
            p.drawPolygon(d);
        };
        diamond(r.left() + 10, r.top() + 10);
        diamond(r.right() - 10, r.top() + 10);
        diamond(r.left() + 10, r.bottom() - 10);
        diamond(r.right() - 10, r.bottom() - 10);
    }
    p.restore();
}

void drawGoldText(QPainter& p, const QRectF& r, const QString& text, const QFont& font, int flags)
{
    p.save();
    p.setFont(font);
    p.setPen(QColor(8, 6, 2, 150));
    p.drawText(r.translated(0, 2.0), flags, text);
    QLinearGradient g(0, r.top(), 0, r.bottom());
    g.setColorAt(0.0, QColor(255, 237, 180));
    g.setColorAt(0.42, QColor(248, 197, 106));
    g.setColorAt(1.0, QColor(203, 129, 42));
    p.setPen(QPen(QBrush(g), 1.0));
    p.drawText(r, flags, text);
    p.restore();
}

} // namespace GameArt

GameButton::GameButton(const QString& label, ButtonKind kind, Glyph glyph, QWidget* parent)
    : QAbstractButton(parent)
    , m_kind(kind)
    , m_glyph(glyph)
{
    setText(label);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
    setFont(Theme::font(12, true));
    setAttribute(Qt::WA_Hover, true);
}

void GameButton::setGlyph(Glyph glyph)
{
    m_glyph = glyph;
    update();
}

void GameButton::setKind(ButtonKind kind)
{
    m_kind = kind;
    update();
}

QSize GameButton::sizeHint() const
{
    const QFontMetrics fm(font());
    int w = fm.horizontalAdvance(text()) + 26;
    if (m_glyph != Glyph::None)
        w += 21;
    if (m_popup)
        w += 8;
    return QSize(qMax(40, w), 34);
}

void GameButton::enterEvent(QEnterEvent* event)
{
    QAbstractButton::enterEvent(event);
    update();
}

void GameButton::leaveEvent(QEvent* event)
{
    QAbstractButton::leaveEvent(event);
    update();
}

void GameButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF r = QRectF(rect()).adjusted(1.5, 1.0, -1.5, -2.8);
    const bool on = isCheckable() && isChecked();
    const ButtonKind kind = on ? ButtonKind::Primary : m_kind;
    const bool enabled = isEnabled();
    const bool hover = underMouse() && enabled;
    const bool down = isDown() && enabled;
    const qreal rad = qMin(r.height() / 2.0, 10.0);

    QColor top, bottom, border, textColor, glyphColor;
    switch (kind) {
    case ButtonKind::Primary:
        top = QColor(255, 219, 138);
        bottom = QColor(222, 152, 43);
        border = QColor(255, 233, 178);
        textColor = QColor(33, 22, 6);
        glyphColor = QColor(58, 40, 8);
        if (hover) {
            top = QColor(255, 230, 165);
            bottom = QColor(236, 170, 58);
        }
        if (down) {
            top = QColor(226, 172, 74);
            bottom = QColor(196, 132, 34);
        }
        break;
    case ButtonKind::Danger:
        top = QColor(86, 47, 41);
        bottom = QColor(46, 22, 19);
        border = QColor(130, 68, 60);
        textColor = QColor(245, 207, 201);
        glyphColor = QColor(233, 168, 160);
        if (hover) {
            top = QColor(104, 57, 50);
            border = QColor(168, 88, 78);
        }
        if (down) {
            top = QColor(58, 31, 27);
            bottom = QColor(34, 16, 14);
        }
        break;
    case ButtonKind::Ghost:
        top = QColor(255, 255, 255, hover ? 20 : 0);
        bottom = QColor(255, 255, 255, hover ? 10 : 0);
        border = QColor(255, 255, 255, hover ? 36 : 0);
        textColor = hover ? Theme::Text : Theme::TextSub;
        glyphColor = textColor;
        break;
    case ButtonKind::Soft:
        top = QColor(30, 48, 39);
        bottom = QColor(17, 29, 23);
        border = QColor(47, 68, 56);
        textColor = QColor(207, 221, 211);
        glyphColor = QColor(159, 179, 166);
        if (hover) {
            top = QColor(38, 60, 49);
            bottom = QColor(22, 37, 30);
            border = QColor(70, 100, 84);
            textColor = Theme::Text;
            glyphColor = Theme::Text;
        }
        if (down) {
            top = QColor(16, 26, 21);
            bottom = QColor(11, 19, 15);
        }
        break;
    default:
        top = QColor(43, 67, 54);
        bottom = QColor(22, 38, 31);
        border = QColor(72, 105, 87);
        textColor = QColor(228, 238, 231);
        glyphColor = QColor(191, 212, 198);
        if (hover) {
            top = QColor(53, 82, 66);
            bottom = QColor(27, 46, 37);
            border = QColor(112, 152, 128);
        }
        if (down) {
            top = QColor(24, 40, 32);
            bottom = QColor(15, 26, 21);
        }
        break;
    }

    if (!enabled) {
        top = QColor(24, 34, 29);
        bottom = QColor(17, 25, 21);
        border = QColor(37, 51, 44);
        textColor = QColor(92, 110, 99);
        glyphColor = textColor;
    }

    if (enabled) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 95));
        p.drawRoundedRect(r.translated(0, 2.0), rad, rad);
    }
    if (enabled && kind != ButtonKind::Ghost && (kind == ButtonKind::Primary || hover)) {
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(kind == ButtonKind::Primary ? QColor(255, 210, 120, 80) : QColor(240, 178, 74, 45), 3.0));
        p.drawRoundedRect(r.adjusted(-1.0, -1.0, 1.0, 1.0), rad + 1, rad + 1);
    }

    const qreal shift = down ? 1.0 : 0.0;
    const QRectF rf = r.translated(0, shift);
    QLinearGradient g(rf.topLeft(), rf.bottomLeft());
    g.setColorAt(0.0, top);
    g.setColorAt(0.55, Theme::mix(top, bottom, 0.55));
    g.setColorAt(1.0, bottom);
    p.setBrush(g);
    p.setPen(QPen(border, 1.25));
    p.drawRoundedRect(rf, rad, rad);

    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(255, 255, 255, kind == ButtonKind::Primary ? 70 : 26), 1.0));
    p.drawRoundedRect(rf.adjusted(1.6, 1.3, -1.6, -1.6), qMax(2.0, rad - 1.6), qMax(2.0, rad - 1.6));

    const QFontMetrics fm(font());
    const qreal iconSize = 15.0;
    const qreal iconW = m_glyph != Glyph::None ? iconSize : 0.0;
    const qreal gap = (m_glyph != Glyph::None && !text().isEmpty()) ? 6.0 : 0.0;
    const qreal textW = text().isEmpty() ? 0.0 : fm.horizontalAdvance(text());
    const qreal popupW = m_popup ? 8.0 : 0.0;
    const qreal total = iconW + gap + textW + popupW;
    qreal x = rf.center().x() - total / 2.0;
    const qreal cy = rf.center().y();

    if (m_glyph != Glyph::None) {
        GameArt::paintGlyph(p, m_glyph, QRectF(x, cy - iconSize / 2.0, iconSize, iconSize), glyphColor);
        x += iconW + gap;
    }
    if (!text().isEmpty()) {
        p.setFont(font());
        p.setPen(textColor);
        p.drawText(QRectF(x, rf.top(), textW + 2, rf.height()), Qt::AlignVCenter | Qt::AlignLeft, text());
        x += textW;
    }
    if (m_popup) {
        p.setPen(QPen(glyphColor, 1.7, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        const qreal cx = x + 5.0;
        p.drawLine(QPointF(cx - 3.5, cy - 1.8), QPointF(cx, cy + 2.0));
        p.drawLine(QPointF(cx, cy + 2.0), QPointF(cx + 3.5, cy - 1.8));
    }
}

GamePanel::GamePanel(QWidget* parent, bool cornerTicks)
    : QFrame(parent)
    , m_ticks(cornerTicks)
{
    setFrameShape(QFrame::NoFrame);
}

void GamePanel::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    GameArt::drawPanel(p, QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 14.0, m_ticks);
}

CanvasFrame::CanvasFrame(QWidget* parent)
    : QFrame(parent)
{
    setFrameShape(QFrame::NoFrame);
}

void CanvasFrame::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 120));
    p.drawRoundedRect(r, 17, 17);

    QLinearGradient g(r.topLeft(), r.bottomRight());
    g.setColorAt(0.0, QColor(238, 190, 108));
    g.setColorAt(0.30, QColor(126, 98, 52));
    g.setColorAt(0.55, QColor(62, 88, 73));
    g.setColorAt(0.80, QColor(122, 96, 52));
    g.setColorAt(1.0, QColor(214, 166, 88));
    p.setPen(QPen(QBrush(g), 2.4));
    p.setBrush(QColor(8, 13, 10));
    p.drawRoundedRect(r, 16, 16);

    p.setPen(QPen(QColor(255, 255, 255, 22), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r.adjusted(2.2, 2.2, -2.2, -2.2), 13.5, 13.5);
}

ConfirmDialog::ConfirmDialog(const QString& title, const QString& message, const QString& confirmText,
                             bool danger, QWidget* parent)
    : QDialog(parent)
{
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground, true);
    setModal(true);
    setFixedSize(420, 244);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(32, 28, 32, 24);
    root->setSpacing(0);

    auto* titleLabel = new QLabel(title, this);
    titleLabel->setFont(Theme::display(22));
    titleLabel->setStyleSheet(QStringLiteral("color:#F7DCA6;"));
    root->addWidget(titleLabel);
    root->addSpacing(14);

    auto* msg = new QLabel(message, this);
    msg->setWordWrap(true);
    msg->setFont(Theme::font(13));
    msg->setStyleSheet(QStringLiteral("color:#C9D8CE;"));
    root->addWidget(msg);
    root->addStretch(1);

    auto* row = new QHBoxLayout();
    row->setSpacing(10);
    row->addStretch(1);
    auto* cancel = new GameButton(QStringLiteral("取消"), ButtonKind::Soft, Glyph::Close, this);
    cancel->setFixedSize(106, 40);
    cancel->setFont(Theme::font(13, true));
    auto* ok = new GameButton(confirmText, danger ? ButtonKind::Danger : ButtonKind::Primary,
                              danger ? Glyph::Trash : Glyph::Check, this);
    ok->setFixedSize(118, 40);
    ok->setFont(Theme::font(13, true));
    row->addWidget(cancel);
    row->addWidget(ok);
    root->addLayout(row);

    connect(cancel, &QAbstractButton::clicked, this, &QDialog::reject);
    connect(ok, &QAbstractButton::clicked, this, [this]() {
        m_confirmed = true;
        accept();
    });
}

void ConfirmDialog::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(4.0, 4.0, -4.0, -4.0);

    for (int i = 3; i >= 1; --i) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(0, 0, 0, 26));
        p.drawRoundedRect(r.adjusted(-i * 0.8, -i * 0.5 + 1.5, i * 0.8, i * 0.8 + 2.2), 19 + i, 19 + i);
    }
    QPainterPath path;
    path.addRoundedRect(r, 19, 19);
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
    p.drawRoundedRect(r.adjusted(4, 4, -4, -4), 15, 15);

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
