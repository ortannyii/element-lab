#include "ui/MissionsPage.h"

#include "app/ProfileStore.h"
#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QEnterEvent>
#include <QFontMetrics>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLinearGradient>
#include <QPainter>
#include <QRadialGradient>
#include <QScrollArea>
#include <QVBoxLayout>

MissionCard::MissionCard(int index, const Mission& mission, QWidget* parent)
    : QAbstractButton(parent)
    , m_index(index)
    , m_title(mission.title)
    , m_subtitle(mission.subtitle)
    , m_goalCount(mission.goals.size())
{
    setFixedSize(474, 136);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
}

void MissionCard::setRecord(int stars, double bestTime)
{
    m_stars = qBound(0, stars, 3);
    m_best = bestTime;
    update();
}

void MissionCard::enterEvent(QEnterEvent* event)
{
    QAbstractButton::enterEvent(event);
    m_hover = true;
    update();
}

void MissionCard::leaveEvent(QEvent* event)
{
    QAbstractButton::leaveEvent(event);
    m_hover = false;
    update();
}

void MissionCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    GameArt::drawPanel(p, r, 15.0, true);
    if (m_hover) {
        p.setBrush(QColor(255, 255, 255, 10));
        p.setPen(QPen(QColor(255, 214, 130), 1.6));
        p.drawRoundedRect(r, 15, 15);
    }

    const QRectF badge(20, 20, 48, 48);
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(0, 0, 0, 90));
    p.drawRoundedRect(badge.translated(0, 2.0), 12, 12);
    QLinearGradient bg(badge.topLeft(), badge.bottomLeft());
    bg.setColorAt(0.0, QColor(255, 216, 132));
    bg.setColorAt(0.5, QColor(214, 155, 58));
    bg.setColorAt(1.0, QColor(146, 99, 30));
    p.setBrush(bg);
    p.setPen(QPen(QColor(255, 234, 180), 1.2));
    p.drawRoundedRect(badge, 12, 12);
    p.setPen(QColor(34, 23, 6));
    p.setFont(Theme::mono(16, true));
    p.drawText(badge, Qt::AlignCenter, QString::number(m_index + 1).rightJustified(2, QLatin1Char('0')));

    p.setPen(Theme::Text);
    p.setFont(Theme::display(20));
    p.drawText(QRectF(82, 16, width() - 112, 26), Qt::AlignVCenter | Qt::AlignLeft, m_title);

    const QFontMetrics fm(Theme::font(12));
    p.setPen(Theme::TextSub);
    p.setFont(Theme::font(12));
    p.drawText(QRectF(82, 44, width() - 110, 20), Qt::AlignVCenter | Qt::AlignLeft,
               fm.elidedText(m_subtitle, Qt::ElideRight, width() - 110));

    p.setPen(Theme::TextDim);
    p.setFont(Theme::font(11));
    p.drawText(QRectF(82, 94, 220, 18), Qt::AlignVCenter | Qt::AlignLeft,
               QStringLiteral("目标 %1 项  ·  三星评级").arg(m_goalCount));

    const qreal starY = 96.0;
    const qreal starSize = 16.0;
    const qreal gap = 4.0;
    const qreal starsX = width() - 22.0 - (3 * starSize + 2 * gap);
    for (int i = 0; i < 3; ++i) {
        const QRectF sr(starsX + i * (starSize + gap), starY, starSize, starSize);
        if (i < m_stars) {
            QRadialGradient glow(sr.center(), starSize * 0.85);
            glow.setColorAt(0.0, QColor(255, 196, 84, 90));
            glow.setColorAt(1.0, QColor(255, 196, 84, 0));
            p.setPen(Qt::NoPen);
            p.setBrush(glow);
            p.drawEllipse(sr.center(), starSize * 0.85, starSize * 0.85);
        }
        Theme::drawStar(p, sr, i < m_stars, QColor(255, 204, 104), QColor(98, 115, 104));
    }
    QString bestText = QStringLiteral("尚未完成");
    if (m_best > 0.0)
        bestText = QStringLiteral("最佳 %1 秒").arg(m_best, 0, 'f', 1);
    p.setPen(m_stars > 0 ? Theme::TextSub : Theme::TextDim);
    p.setFont(Theme::mono(11, false));
    p.drawText(QRectF(240, 94, starsX - 250, 18), Qt::AlignVCenter | Qt::AlignRight, bestText);

    if (m_hover)
        GameArt::paintGlyph(p, Glyph::ArrowRight, QRectF(width() - 44, 58, 18, 18), Theme::Accent);
}

MissionsPage::MissionsPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(30, 20, 30, 16);
    root->setSpacing(0);

    auto* header = new QHBoxLayout();
    auto* titles = new QVBoxLayout();
    titles->setSpacing(2);
    auto* title = new QLabel(QStringLiteral("实验任务"), this);
    title->setFont(Theme::display(30));
    title->setStyleSheet(QStringLiteral("color:#F7DCA6;"));
    auto* sub = new QLabel(QStringLiteral("完成实验目标，收集每一条反应发现"), this);
    sub->setFont(Theme::font(13));
    sub->setStyleSheet(QStringLiteral("color:#9FB3A6;"));
    titles->addWidget(title);
    titles->addWidget(sub);
    header->addLayout(titles);
    header->addStretch(1);
    m_summary = new QLabel(QStringLiteral("已点亮 0 / 0 项实验"), this);
    m_summary->setFont(Theme::font(12, true));
    m_summary->setStyleSheet(QStringLiteral("color:#FFDFA0; background-color:#251F12; border:1px solid #5C4A26; border-radius:13px; padding:5px 14px;"));
    header->addWidget(m_summary, 0, Qt::AlignVCenter);
    root->addLayout(header);
    root->addSpacing(16);

    auto* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setStyleSheet(QStringLiteral("QScrollArea { background: transparent; } QScrollArea > QWidget > QWidget { background: transparent; }"));
    auto* host = new QWidget(scroll);
    m_grid = new QGridLayout(host);
    m_grid->setContentsMargins(0, 0, 0, 4);
    m_grid->setHorizontalSpacing(16);
    m_grid->setVerticalSpacing(16);
    m_grid->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    scroll->setWidget(host);
    root->addWidget(scroll, 1);
}

void MissionsPage::setContext(const QVector<Mission>* missions, ProfileStore* profile)
{
    m_missions = missions;
    m_profile = profile;
    for (MissionCard* c : m_cards) {
        m_grid->removeWidget(c);
        delete c;
    }
    m_cards.clear();
    if (m_missions) {
        for (int i = 0; i < m_missions->size(); ++i) {
            auto* card = new MissionCard(i, m_missions->at(i), this);
            connect(card, &QAbstractButton::clicked, this, [this, i]() { emit missionChosen(i); });
            m_grid->addWidget(card, i / 3, i % 3, Qt::AlignLeft | Qt::AlignTop);
            m_cards.append(card);
        }
    }
    refresh();
}

void MissionsPage::refresh()
{
    int lit = 0;
    const int total = m_missions ? m_missions->size() : 0;
    for (int i = 0; i < m_cards.size(); ++i) {
        MissionRecord rec;
        if (m_profile && m_missions)
            rec = m_profile->missionRecord(m_missions->at(i).id);
        m_cards.at(i)->setRecord(rec.stars, rec.bestTime);
        if (rec.stars > 0)
            ++lit;
    }
    m_summary->setText(QStringLiteral("已点亮 %1 / %2 项实验").arg(lit).arg(total));
}
