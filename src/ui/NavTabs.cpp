#include "ui/NavTabs.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QMouseEvent>
#include <QFontMetricsF>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>

NavTabs::NavTabs(const QStringList& labels, QWidget* parent)
    : QWidget(parent)
    , m_labels(labels)
{
    setMouseTracking(true);
    setFixedSize(m_labels.size() * m_itemWidth + m_pad * 2, m_height);
    setCursor(Qt::PointingHandCursor);
    m_anim = new QPropertyAnimation(this, "slide", this);
    m_anim->setDuration(180);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
}

QSize NavTabs::sizeHint() const
{
    return QSize(m_labels.size() * m_itemWidth + m_pad * 2, m_height);
}

void NavTabs::setSlide(qreal s)
{
    m_slide = s;
    update();
}

void NavTabs::setCurrentIndex(int index, bool animate)
{
    if (index < 0 || index >= m_labels.size())
        return;
    if (!animate) {
        m_anim->stop();
        m_slide = index;
    }
    if (index == m_index) {
        update();
        return;
    }
    m_index = index;
    if (animate) {
        m_anim->stop();
        m_anim->setStartValue(m_slide);
        m_anim->setEndValue(static_cast<qreal>(index));
        m_anim->start();
    }
    update();
    emit currentChanged(index);
}

int NavTabs::indexAt(const QPointF& pos) const
{
    const qreal x = pos.x() - m_pad;
    if (x < 0.0 || x >= m_labels.size() * m_itemWidth || pos.y() < m_pad || pos.y() > m_height - m_pad)
        return -1;
    return static_cast<int>(x / m_itemWidth);
}

void NavTabs::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    const QRectF outer = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 90));
    p.drawRoundedRect(outer.translated(0, 1.6), m_height / 2.0, m_height / 2.0);
    QLinearGradient bg(0, outer.top(), 0, outer.bottom());
    bg.setColorAt(0.0, QColor(10, 17, 14));
    bg.setColorAt(1.0, QColor(22, 35, 28));
    p.setPen(QPen(QColor(50, 73, 60), 1.1));
    p.setBrush(bg);
    p.drawRoundedRect(outer, m_height / 2.0, m_height / 2.0);
    p.setPen(QPen(QColor(255, 255, 255, 14), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(outer.adjusted(2, 2, -2, -2), m_height / 2.0 - 2, m_height / 2.0 - 2);

    const QRectF pill(m_pad + m_slide * m_itemWidth + 2.0, m_pad + 1.5,
                      m_itemWidth - 4.0, m_height - 2 * m_pad - 3.0);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 95));
    p.drawRoundedRect(pill.translated(0, 1.8), pill.height() / 2.0, pill.height() / 2.0);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(QColor(255, 208, 120, 70), 3.0));
    p.drawRoundedRect(pill.adjusted(-1, -1, 1, 1), pill.height() / 2.0 + 1, pill.height() / 2.0 + 1);
    QLinearGradient pg(pill.topLeft(), pill.bottomLeft());
    pg.setColorAt(0.0, QColor(255, 227, 158));
    pg.setColorAt(0.5, QColor(244, 187, 90));
    pg.setColorAt(1.0, QColor(206, 136, 43));
    p.setPen(QPen(QColor(255, 236, 185), 1.2));
    p.setBrush(pg);
    p.drawRoundedRect(pill, pill.height() / 2.0, pill.height() / 2.0);
    p.setPen(QPen(QColor(255, 255, 255, 80), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(pill.adjusted(1.5, 1.3, -1.5, -1.6), pill.height() / 2.0 - 1.5, pill.height() / 2.0 - 1.5);

    const Glyph icons[3] = {Glyph::Flask, Glyph::Scroll, Glyph::Book};
    for (int i = 0; i < m_labels.size(); ++i) {
        const QRectF r(m_pad + i * m_itemWidth, 0, m_itemWidth, m_height);
        if (i == m_hover && i != m_index) {
            p.setPen(Qt::NoPen);
            p.setBrush(QColor(233, 241, 235, 14));
            p.drawRoundedRect(r.adjusted(6, m_pad + 2, -6, -(m_pad + 2)), 14, 14);
        }
        const bool active = (i == m_index);
        const QFont f = Theme::font(14, true);
        const QFontMetricsF fm(f);
        const QString& label = m_labels.at(i);
        const qreal textW = fm.horizontalAdvance(label);
        const qreal contentW = 15.0 + 6.0 + textW;
        qreal x = r.center().x() - contentW / 2.0;
        const QColor ink = active ? QColor(31, 22, 6) : (i == m_hover ? Theme::Text : Theme::TextSub);
        if (i < 3)
            GameArt::paintGlyph(p, icons[i], QRectF(x, r.center().y() - 7.5, 15, 15), ink);
        x += 21.0;
        p.setFont(f);
        p.setPen(ink);
        p.drawText(QRectF(x, 0, textW + 2, m_height), Qt::AlignVCenter | Qt::AlignLeft, label);
    }
}

void NavTabs::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        const int idx = indexAt(event->position());
        if (idx >= 0) {
            if (idx != m_index)
                setCurrentIndex(idx);
            emit tabClicked(idx);
        }
    }
}

void NavTabs::mouseMoveEvent(QMouseEvent* event)
{
    const int idx = indexAt(event->position());
    if (idx != m_hover) {
        m_hover = idx;
        update();
    }
}

void NavTabs::leaveEvent(QEvent* event)
{
    Q_UNUSED(event);
    m_hover = -1;
    update();
}
