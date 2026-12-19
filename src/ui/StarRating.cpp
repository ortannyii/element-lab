#include "ui/StarRating.h"

#include "ui/Theme.h"

#include <QRadialGradient>

StarRating::StarRating(int starSize, QWidget* parent)
    : QWidget(parent)
    , m_size(starSize)
{
    setFixedSize(3 * m_size + 2 * m_gap, m_size);
}

void StarRating::setStars(int stars)
{
    m_stars = qBound(0, stars, 3);
    update();
}

void StarRating::setStarSize(int px)
{
    m_size = px;
    setFixedSize(3 * m_size + 2 * m_gap, m_size);
    update();
}

QSize StarRating::sizeHint() const
{
    return QSize(3 * m_size + 2 * m_gap, m_size);
}

void StarRating::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    for (int i = 0; i < 3; ++i) {
        const QRectF r(i * (m_size + m_gap), 0, m_size, m_size);
        if (i < m_stars) {
            QRadialGradient g(r.center(), m_size * 0.49);
            g.setColorAt(0.0, QColor(255, 202, 96, 110));
            g.setColorAt(1.0, QColor(255, 202, 96, 0));
            p.setPen(Qt::NoPen);
            p.setBrush(g);
            p.drawEllipse(r.center(), m_size * 0.49, m_size * 0.49);
        }
        Theme::drawStar(p, r, i < m_stars, QColor(255, 206, 108), QColor(96, 112, 102));
    }
}
