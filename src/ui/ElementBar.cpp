#include "ui/ElementBar.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QEnterEvent>
#include <QGridLayout>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>

ElementButton::ElementButton(Element e, QWidget* parent)
    : QAbstractButton(parent)
    , m_element(e)
{
    setCheckable(true);
    setFixedSize(68, 62);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
    const ElementInfo& info = ElementRegistry::info(e);
    if (e == Element::Empty)
        setToolTip(QStringLiteral("橡皮\n擦除画布上的任意元素"));
    else
        setToolTip(info.name + QStringLiteral(" · ") + info.category + QStringLiteral("\n") + info.summary);
}

void ElementButton::enterEvent(QEnterEvent* event)
{
    QAbstractButton::enterEvent(event);
    m_hover = true;
    update();
}

void ElementButton::leaveEvent(QEvent* event)
{
    QAbstractButton::leaveEvent(event);
    m_hover = false;
    update();
}

void ElementButton::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(1.0, 1.0, -1.0, -2.6);
    const bool on = isChecked();
    const bool hover = m_hover && !on;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 85));
    p.drawRoundedRect(r.translated(0, 1.7), 11, 11);

    if (on) {
        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor(240, 178, 74, 80), 3.0));
        p.drawRoundedRect(r.adjusted(-0.5, -0.5, 0.5, 0.5), 11.5, 11.5);
    }
    QLinearGradient g(r.topLeft(), r.bottomLeft());
    if (on) {
        g.setColorAt(0.0, QColor(76, 62, 33));
        g.setColorAt(0.45, QColor(45, 40, 25));
        g.setColorAt(1.0, QColor(25, 24, 17));
    } else if (hover) {
        g.setColorAt(0.0, QColor(45, 70, 56));
        g.setColorAt(1.0, QColor(20, 34, 27));
    } else {
        g.setColorAt(0.0, QColor(30, 48, 39));
        g.setColorAt(1.0, QColor(16, 27, 22));
    }
    p.setBrush(g);
    p.setPen(QPen(on ? QColor(255, 214, 130) : (hover ? QColor(112, 152, 128) : QColor(52, 76, 63)), on ? 1.6 : 1.1));
    p.drawRoundedRect(r, 11, 11);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(255, 255, 255, on ? 40 : 18), 1.0));
    p.drawRoundedRect(r.adjusted(1.6, 1.4, -1.6, -1.6), 9.4, 9.4);

    const QRectF sw(16.0, 4.0, 36.0, 36.0);
    const QPixmap icon = GameArt::elementIcon(m_element);
    if (!icon.isNull()) {
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawPixmap(sw.toRect(), icon);
        p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    } else if (m_element == Element::Empty) {
        p.save();
        QPainterPath clip;
        clip.addRoundedRect(sw, 7, 7);
        p.setClipPath(clip);
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(62, 82, 71));
        p.drawRect(sw);
        p.setBrush(QColor(34, 50, 42));
        const qreal cell = sw.width() / 4.0;
        for (int yy = 0; yy < 4; ++yy) {
            for (int xx = 0; xx < 4; ++xx) {
                if ((xx + yy) % 2 == 0)
                    p.drawRect(QRectF(sw.left() + xx * cell, sw.top() + yy * cell, cell, cell));
            }
        }
        p.restore();
        p.setPen(QPen(QColor(236, 112, 102), 2.2, Qt::SolidLine, Qt::RoundCap));
        p.drawLine(QPointF(sw.center().x() - 5.5, sw.center().y() - 5.5),
                   QPointF(sw.center().x() + 5.5, sw.center().y() + 5.5));
    } else {
        const QColor base = ElementRegistry::info(m_element).color;
        p.save();
        QPainterPath clip;
        clip.addRoundedRect(sw, 7, 7);
        p.setClipPath(clip);
        const qreal cell = sw.width() / 4.0;
        for (int yy = 0; yy < 4; ++yy) {
            for (int xx = 0; xx < 4; ++xx) {
                const int seed = (xx * 7 + yy * 13 + xx * yy) % 4;
                QColor cc = base;
                if (seed == 1) cc = base.darker(116);
                else if (seed == 2) cc = base.lighter(114);
                else if (seed == 3) cc = base.darker(107);
                p.fillRect(QRectF(sw.left() + xx * cell, sw.top() + yy * cell, cell + 0.3, cell + 0.3), cc);
            }
        }
        p.restore();
        p.setPen(QPen(Theme::alpha(base.lighter(140), 130), 1.1));
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(sw.adjusted(0.5, 0.5, -0.5, -0.5), 7, 7);
    }

    p.setFont(Theme::font(12, on));
    p.setPen(on ? QColor(255, 233, 186) : (hover ? Theme::Text : Theme::TextSub));
    const QString name = (m_element == Element::Empty) ? QStringLiteral("橡皮") : ElementRegistry::info(m_element).name;
    p.drawText(QRectF(0, 41, width(), 18), Qt::AlignHCenter | Qt::AlignVCenter, name);

    if (on) {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(255, 222, 146));
        const QPointF d(59.0, 10.5);
        QPolygonF dd;
        dd << QPointF(d.x(), d.y() - 3.0) << QPointF(d.x() + 3.0, d.y()) << QPointF(d.x(), d.y() + 3.0)
           << QPointF(d.x() - 3.0, d.y());
        p.drawPolygon(dd);
    }
}

ElementBar::ElementBar(QWidget* parent)
    : QWidget(parent)
    , m_subtitle(QStringLiteral("选择后在画布上作画"))
{
    setFixedSize(246, 662);
    m_grid = new QGridLayout(this);
    m_grid->setContentsMargins(14, 62, 14, 96);
    m_grid->setHorizontalSpacing(6);
    m_grid->setVerticalSpacing(6);
    m_grid->setAlignment(Qt::AlignTop);
}

void ElementBar::setElements(const QVector<Element>& elements)
{
    m_elements = elements;
    if (!m_elements.contains(m_selected) && !m_elements.isEmpty())
        m_selected = m_elements.first();
    rebuild();
}

void ElementBar::setMissionMode(bool on)
{
    m_missionMode = on;
    update();
}

void ElementBar::setSubtitle(const QString& text)
{
    m_subtitle = text;
    update();
}

void ElementBar::selectElement(Element e, bool emitSignal)
{
    if (!m_elements.contains(e))
        return;
    m_selected = e;
    for (ElementButton* b : m_buttons)
        b->setChecked(b->element() == e);
    update();
    if (emitSignal)
        emit elementSelected(e);
}

void ElementBar::rebuild()
{
    m_building = true;
    for (ElementButton* b : m_buttons) {
        m_grid->removeWidget(b);
        delete b;
    }
    m_buttons.clear();

    for (int i = 0; i < m_elements.size(); ++i) {
        auto* b = new ElementButton(m_elements.at(i), this);
        b->setChecked(m_elements.at(i) == m_selected);
        connect(b, &QAbstractButton::clicked, this, [this, b]() {
            if (!m_building)
                selectElement(b->element(), true);
        });
        m_grid->addWidget(b, i / 3, i % 3, Qt::AlignCenter);
        m_buttons.append(b);
    }
    m_building = false;
    update();
}

void ElementBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    GameArt::drawPanel(p, QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 16.0, true);

    GameArt::paintGlyph(p, Glyph::Flask, QRectF(17, 14, 18, 18), Theme::Accent);
    GameArt::drawGoldText(p, QRectF(41, 9, 150, 26), QStringLiteral("元素"), Theme::display(20), Qt::AlignVCenter | Qt::AlignLeft);
    p.setPen(Theme::TextSub);
    p.setFont(Theme::font(11));
    p.drawText(QRectF(17, 35, 210, 18), Qt::AlignVCenter | Qt::AlignLeft, m_subtitle);

    const qreal lineY = height() - 88;
    p.setPen(QPen(Theme::LineSoft, 1.0));
    p.drawLine(QPointF(16, lineY), QPointF(width() - 16, lineY));

    const QStringList tips = m_missionMode
        ? QStringList{QStringLiteral("左键在画布上作画"), QStringLiteral("滚轮调整笔刷大小"), QStringLiteral("数字键 1–9 快速选择")}
        : QStringList{QStringLiteral("左键放置  ·  右键擦除"), QStringLiteral("滚轮调整笔刷大小"), QStringLiteral("数字键 1–9 快速选择")};
    p.setFont(Theme::font(11));
    for (int i = 0; i < tips.size(); ++i) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::alpha(Theme::Accent, 150));
        p.drawEllipse(QPointF(20, lineY + 19 + i * 20), 1.8, 1.8);
        p.setPen(Theme::TextDim);
        p.drawText(QRectF(28, lineY + 10 + i * 20, width() - 40, 18), Qt::AlignVCenter | Qt::AlignLeft, tips.at(i));
    }
}
