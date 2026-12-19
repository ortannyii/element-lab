#include "ui/MissionPlayPage.h"

#include "app/ProfileStore.h"
#include "app/SoundPlayer.h"
#include "ui/CanvasWidget.h"
#include "ui/ElementBar.h"
#include "ui/GameWidgets.h"
#include "ui/ResultDialog.h"
#include "ui/StarRating.h"
#include "ui/Theme.h"
#include "ui/Toast.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLinearGradient>
#include <QPainter>
#include <QRadialGradient>
#include <QPushButton>
#include <QShortcut>
#include <QTimer>
#include <QVBoxLayout>

GoalRow::GoalRow(const Goal& goal, QWidget* parent)
    : QWidget(parent)
    , m_text(goal.text)
{
    setFixedHeight(46);
}

void GoalRow::setStatus(bool met, int current, int target)
{
    m_met = met;
    m_current = current;
    m_target = target;
    update();
}

void GoalRow::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QPointF c(10.0, 19.0);
    if (m_met) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::Accent2);
        p.drawEllipse(c, 8.0, 8.0);
        p.setPen(QPen(QColor(12, 18, 16), 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPolygonF check;
        check << (c + QPointF(-3.5, 0.5)) << (c + QPointF(-1.0, 3.0)) << (c + QPointF(4.0, -3.5));
        p.drawPolyline(check);
    } else {
        p.setPen(QPen(Theme::TextDim, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(c, 7.5, 7.5);
    }

    const QFont textFont = Theme::font(12, m_met);
    const QFontMetrics fm(textFont);
    const int textW = width() - 34;
    p.setFont(textFont);
    p.setPen(m_met ? Theme::Text : Theme::TextSub);
    p.drawText(QRectF(26, 1, textW, 22), Qt::AlignVCenter | Qt::AlignLeft,
               fm.elidedText(m_text, Qt::ElideRight, textW));

    QString progress;
    if (m_target > 0)
        progress = QStringLiteral("%1 / %2").arg(m_current).arg(m_target);
    else
        progress = QStringLiteral("当前 %1").arg(m_current);
    p.setFont(Theme::mono(10, true));
    p.setPen(m_met ? Theme::Accent2 : Theme::TextDim);
    p.drawText(QRectF(26, 23, textW, 16), Qt::AlignVCenter | Qt::AlignLeft, progress);
}

namespace {

class HintBar : public QWidget {
public:
    explicit HintBar(QWidget* parent = nullptr) : QWidget(parent) { setFixedSize(968, 44); }

protected:
    void paintEvent(QPaintEvent* event) override
    {
        Q_UNUSED(event);
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        GameArt::drawPanel(p, r, 12.0, false);
        p.setFont(Theme::font(11));
        p.setPen(Theme::TextSub);
        p.drawText(QRectF(18, 0, width() - 36, height()), Qt::AlignVCenter | Qt::AlignLeft,
                   QStringLiteral("空格  暂停 / 继续       R  重置实验       左键点按或拖动  放置元素"));
    }
};

} // namespace

MissionPlayPage::MissionPlayPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(16, 8, 16, 12);
    root->setSpacing(8);

    auto* header = new QHBoxLayout();
    header->setSpacing(10);
    m_backBtn = new GameButton(QStringLiteral("返回实验"), ButtonKind::Ghost, Glyph::Back, this);
    m_backBtn->setFixedSize(110, 32);
    connect(m_backBtn, &QAbstractButton::clicked, this, &MissionPlayPage::backToMissions);

    m_chipLabel = new QLabel(this);
    m_chipLabel->setFont(Theme::font(12, true));
    m_chipLabel->setStyleSheet(QStringLiteral("background-color: qlineargradient(x1:0,y1:0,x2:0,y2:1, stop:0 #FFE09A, stop:1 #E29B33); color:#221606; border-radius:12px; padding:5px 12px;"));

    m_titleLabel = new QLabel(this);
    m_titleLabel->setFont(Theme::display(22));
    m_titleLabel->setStyleSheet(QStringLiteral("color:#F7DCA6;"));

    auto* starCaption = new QLabel(QStringLiteral("预计评级"), this);
    starCaption->setFont(Theme::font(11));
    starCaption->setStyleSheet(QStringLiteral("color:#BFA36B;"));

    m_stars = new StarRating(17, this);
    m_stars->setStars(3);

    m_timerLabel = new QLabel(QStringLiteral("00:00.0"), this);
    m_timerLabel->setFont(Theme::mono(20, true));
    m_timerLabel->setStyleSheet(QStringLiteral("color:#FFE0A0;"));
    m_timerLabel->setFixedWidth(104);
    m_timerLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    m_pauseBtn = new GameButton(QStringLiteral("暂停"), ButtonKind::Normal, Glyph::Pause, this);
    m_pauseBtn->setFixedSize(82, 32);
    connect(m_pauseBtn, &QAbstractButton::clicked, this, &MissionPlayPage::togglePause);

    header->addWidget(m_backBtn);
    header->addWidget(m_chipLabel);
    header->addWidget(m_titleLabel);
    header->addStretch(1);
    header->addWidget(starCaption);
    header->addWidget(m_stars);
    header->addSpacing(6);
    header->addWidget(m_timerLabel);
    header->addWidget(m_pauseBtn);
    root->addLayout(header);

    auto* content = new QHBoxLayout();
    content->setSpacing(14);
    m_elementBar = new ElementBar(this);

    m_canvas = new CanvasWidget(this);
    auto* frame = new CanvasFrame(this);
    frame->setFixedSize(968, 608);
    auto* fl = new QVBoxLayout(frame);
    fl->setContentsMargins(4, 4, 4, 4);
    fl->addWidget(m_canvas);

    auto* center = new QVBoxLayout();
    center->setSpacing(10);
    center->addWidget(frame);
    center->addWidget(new HintBar(this));

    auto* panel = new GamePanel(this, true);
    panel->setFixedSize(246, 662);
    auto* side = new QVBoxLayout(panel);
    side->setContentsMargins(16, 16, 16, 14);
    side->setSpacing(0);
    auto makeCaption = [panel](const QString& t) {
        auto* l = new QLabel(t, panel);
        l->setFont(Theme::font(11, false, 0.6));
        l->setStyleSheet(QStringLiteral("color:#BFA36B;"));
        return l;
    };
    side->addWidget(makeCaption(QStringLiteral("实验目标")));
    side->addSpacing(4);
    m_goalLayout = new QVBoxLayout();
    m_goalLayout->setSpacing(0);
    m_goalLayout->setContentsMargins(0, 0, 0, 0);
    side->addLayout(m_goalLayout);
    side->addSpacing(10);
    side->addWidget(makeCaption(QStringLiteral("实验说明")));
    side->addSpacing(4);
    m_descLabel = new QLabel(panel);
    m_descLabel->setWordWrap(true);
    m_descLabel->setFont(Theme::font(12));
    m_descLabel->setStyleSheet(QStringLiteral("color:#9FB3A6;"));
    side->addWidget(m_descLabel);
    side->addSpacing(14);
    side->addWidget(makeCaption(QStringLiteral("提示")));
    side->addSpacing(4);
    m_hintsLabel = new QLabel(panel);
    m_hintsLabel->setWordWrap(true);
    m_hintsLabel->setFont(Theme::font(12));
    m_hintsLabel->setStyleSheet(QStringLiteral("color:#9FB3A6;"));
    side->addWidget(m_hintsLabel);
    side->addStretch(1);
    m_resetBtn = new GameButton(QStringLiteral("重置实验"), ButtonKind::Soft, Glyph::Reset, panel);
    m_resetBtn->setFixedHeight(36);
    connect(m_resetBtn, &QAbstractButton::clicked, this, &MissionPlayPage::resetMission);
    side->addWidget(m_resetBtn);

    content->addWidget(m_elementBar);
    content->addLayout(center);
    content->addWidget(panel);
    root->addLayout(content);

    connect(m_elementBar, &ElementBar::elementSelected, this, [this](Element e) {
        m_canvas->setSelectedElement(e);
        if (m_sound)
            m_sound->playSelect();
    });

    auto* scSpace = new QShortcut(QKeySequence(Qt::Key_Space), this);
    connect(scSpace, &QShortcut::activated, this, &MissionPlayPage::togglePause);
    auto* scR = new QShortcut(QKeySequence(Qt::Key_R), this);
    connect(scR, &QShortcut::activated, this, &MissionPlayPage::resetMission);
    m_shortcuts << scSpace << scR;
    for (int i = 0; i < 9; ++i) {
        auto* sc = new QShortcut(QKeySequence(QString::number(i + 1)), this);
        connect(sc, &QShortcut::activated, this, [this, i]() {
            if (m_index < 0)
                return;
            const QVector<Element> elems = m_mission.palette.isEmpty() ? ElementRegistry::palette() : m_mission.palette;
            if (i < elems.size())
                m_elementBar->selectElement(elems.at(i), true);
        });
        m_shortcuts.append(sc);
    }
    for (QShortcut* sc : m_shortcuts)
        sc->setEnabled(false);

    m_timer = new QTimer(this);
    m_timer->setInterval(16);
    connect(m_timer, &QTimer::timeout, this, &MissionPlayPage::onTick);
}

void MissionPlayPage::setContext(const QVector<Mission>* missions, ProfileStore* profile, SoundPlayer* sound, Toast* toast)
{
    m_missions = missions;
    m_profile = profile;
    m_sound = sound;
    m_toast = toast;
}

void MissionPlayPage::startMission(int index)
{
    if (!m_missions || index < 0 || index >= m_missions->size())
        return;
    m_index = index;
    m_mission = m_missions->at(index);
    m_finished = false;
    m_paused = false;
    m_newFindings = 0;
    m_accumulatedSec = 0.0;

    Simulation& sim = m_canvas->simulation();
    sim.reset();
    applySetup(sim, m_mission);
    m_canvas->setPausedBadge(false);
    m_canvas->refresh();

    QVector<Element> elems = m_mission.palette.isEmpty() ? ElementRegistry::palette() : m_mission.palette;
    m_elementBar->setMissionMode(true);
    m_elementBar->setSubtitle(QStringLiteral("本关可用的元素"));
    m_elementBar->setElements(elems);
    m_canvas->setMissionMode(true);
    const Element first = elems.first();
    m_elementBar->selectElement(first, false);
    m_canvas->setSelectedElement(first);

    m_chipLabel->setText(QStringLiteral("实验 %1").arg(index + 1, 2, 10, QChar('0')));
    m_titleLabel->setText(m_mission.title);
    m_timerLabel->setText(QStringLiteral("00:00.0"));
    m_pauseBtn->setText(QStringLiteral("暂停"));
    m_pauseBtn->setGlyph(Glyph::Pause);
    m_stars->setStars(3);

    m_descLabel->setText(m_mission.description);
    QString hintText;
    for (const QString& h : m_mission.hints)
        hintText += QStringLiteral("· ") + h + QStringLiteral("\n");
    if (hintText.endsWith(QChar('\n')))
        hintText.chop(1);
    m_hintsLabel->setText(hintText);

    for (GoalRow* row : m_goalRows) {
        m_goalLayout->removeWidget(row);
        delete row;
    }
    m_goalRows.clear();
    for (const Goal& g : m_mission.goals) {
        auto* row = new GoalRow(g, this);
        m_goalLayout->addWidget(row);
        m_goalRows.append(row);
    }
    updateGoals();

    m_canvas->setEditable(true);
    setActive(true);
}

void MissionPlayPage::setActive(bool active)
{
    m_active = active;
    if (active) {
        if (!m_paused && !m_finished)
            m_runClock.restart();
        m_timer->start();
    } else {
        if (!m_paused && !m_finished)
            m_accumulatedSec += m_runClock.elapsed() / 1000.0;
        m_timer->stop();
    }
}

double MissionPlayPage::elapsedSeconds() const
{
    return m_accumulatedSec + ((m_paused || m_finished || !m_active) ? 0.0 : m_runClock.elapsed() / 1000.0);
}

void MissionPlayPage::onTick()
{
    if (!m_active || m_paused || m_finished)
        return;
    Simulation& sim = m_canvas->simulation();
    sim.step();
    consumeEvents();
    m_canvas->refresh();
    updateGoals();

    const double sec = elapsedSeconds();
    const int stars = (sec <= m_mission.par3) ? 3 : (sec <= m_mission.par2 ? 2 : 1);
    m_stars->setStars(stars);

    const int minutes = static_cast<int>(sec) / 60;
    const double rest = sec - minutes * 60.0;
    m_timerLabel->setText(QStringLiteral("%1:%2")
                              .arg(minutes, 2, 10, QChar('0'))
                              .arg(rest, 4, 'f', 1, QChar('0')));

    if (allGoalsMet(m_mission, sim))
        finishMission();
}

void MissionPlayPage::consumeEvents()
{
    Simulation& sim = m_canvas->simulation();
    for (const SimEvent& ev : sim.events()) {
        if (ev.type == SimEvent::Reaction) {
            if (m_profile && m_profile->discoverReaction(ev.reactionId)) {
                ++m_newFindings;
                if (m_sound)
                    m_sound->playDiscover();
                if (m_toast)
                    m_toast->showMessage(QStringLiteral("新发现：") + ElementRegistry::reaction(ev.reactionId).name,
                                         Theme::Accent, 2600);
            }
        } else if (ev.type == SimEvent::Explosion) {
            m_canvas->shake(5.0, 260);
            if (m_sound)
                m_sound->playExplosion();
        }
    }
    sim.clearEvents();
}

void MissionPlayPage::updateGoals()
{
    const Simulation& sim = m_canvas->simulation();
    const int n = qMin(m_goalRows.size(), m_mission.goals.size());
    for (int i = 0; i < n; ++i) {
        const GoalStatus st = evaluateGoal(m_mission.goals.at(i), sim);
        m_goalRows.at(i)->setStatus(st.met, st.current, st.target);
    }
}

void MissionPlayPage::finishMission()
{
    if (m_finished)
        return;
    const double sec = elapsedSeconds();
    m_finished = true;
    const int stars = (sec <= m_mission.par3) ? 3 : (sec <= m_mission.par2 ? 2 : 1);
    if (m_profile)
        m_profile->updateMission(m_mission.id, stars, sec);
    const double best = m_profile ? m_profile->missionRecord(m_mission.id).bestTime : sec;
    if (m_sound)
        m_sound->playSuccess();

    const bool hasNext = m_missions && m_index + 1 < m_missions->size();
    ResultDialog dlg(stars, sec, best, m_newFindings, m_mission.title, hasNext, this);
    dlg.exec();
    const ResultDialog::Choice choice = dlg.choice();
    if (choice == ResultDialog::Retry) {
        startMission(m_index);
    } else if (choice == ResultDialog::Next && hasNext) {
        emit nextMissionRequested(m_index + 1);
    } else {
        setActive(false);
        emit backToMissions();
    }
}

void MissionPlayPage::togglePause()
{
    if (m_finished)
        return;
    if (!m_paused) {
        m_accumulatedSec += m_runClock.elapsed() / 1000.0;
        m_paused = true;
        m_pauseBtn->setText(QStringLiteral("继续"));
        m_pauseBtn->setGlyph(Glyph::Play);
        m_canvas->setPausedBadge(true);
    } else {
        m_paused = false;
        m_runClock.restart();
        m_pauseBtn->setText(QStringLiteral("暂停"));
        m_pauseBtn->setGlyph(Glyph::Pause);
        m_canvas->setPausedBadge(false);
    }
}

void MissionPlayPage::resetMission()
{
    if (m_finished)
        return;
    startMission(m_index);
}

void MissionPlayPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    for (QShortcut* sc : m_shortcuts)
        sc->setEnabled(true);
}

void MissionPlayPage::hideEvent(QHideEvent* event)
{
    QWidget::hideEvent(event);
    for (QShortcut* sc : m_shortcuts)
        sc->setEnabled(false);
}
