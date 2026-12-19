#include "ui/Toast.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QFontMetrics>
#include <QPainter>
#include <QPropertyAnimation>

Toast::Toast(QWidget* parent)
    : QWidget(parent)
{
    setAttribute(Qt::WA_TransparentForMouseEvents, true);
    hide();
    m_holdTimer.setSingleShot(true);
    connect(&m_holdTimer, &QTimer::timeout, this, [this]() {
        m_anim->stop();
        m_anim->setStartValue(m_fade);
        m_anim->setEndValue(0.0);
        m_anim->setDuration(220);
        m_anim->start();
    });
    m_anim = new QPropertyAnimation(this, "fade", this);
    m_anim->setEasingCurve(QEasingCurve::OutCubic);
}

void Toast::setFade(qreal f)
{
    m_fade = f;
    update();
}

void Toast::showMessage(const QString& text, const QColor& accent, int durationMs)
{
    m_text = text;
    m_accent = accent;
    const QFontMetrics fm(Theme::font(13, true));
    const int textWidth = fm.horizontalAdvance(text);
    const int w = textWidth + 62;
    const int h = 42;
    resize(w, h);
    reposition();
    raise();
    show();
    m_anim->stop();
    m_anim->setStartValue(m_fade);
    m_anim->setEndValue(1.0);
    m_anim->setDuration(160);
    m_anim->start();
    m_holdTimer.start(durationMs);
}

void Toast::reposition()
{
    if (!parentWidget())
        return;
    const QRect pg = parentWidget()->rect();
    move((pg.width() - width()) / 2, 74);
}

void Toast::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setOpacity(m_fade);
    const QRectF r = QRectF(rect()).adjusted(1.0, 1.0, -1.0, -3.0);
    GameArt::drawPanel(p, r, 13.0, false);
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(Theme::alpha(m_accent, 150), 1.3));
    p.drawRoundedRect(r, 13, 13);
    p.setPen(Qt::NoPen);
    p.setBrush(m_accent);
    p.drawEllipse(QPointF(22.0, r.center().y()), 4.2, 4.2);
    p.setPen(Theme::Text);
    p.setFont(Theme::font(13, true));
    p.drawText(QRectF(38, 0, width() - 50, height() - 3), Qt::AlignVCenter | Qt::AlignLeft, m_text);
}
