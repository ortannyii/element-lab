#include "ui/MainWindow.h"

#include "app/LevelRepository.h"
#include "app/ProfileStore.h"
#include "app/SoundPlayer.h"
#include "ui/CodexPage.h"
#include "ui/GameWidgets.h"
#include "ui/IconButton.h"
#include "ui/MissionPlayPage.h"
#include "ui/MissionsPage.h"
#include "ui/NavTabs.h"
#include "ui/SandboxPage.h"
#include "ui/ShortcutsDialog.h"
#include "ui/Theme.h"
#include "ui/Toast.h"

#include <QGuiApplication>
#include <QLinearGradient>
#include <QPainter>
#include <QRadialGradient>
#include <QScreen>
#include <QStackedWidget>

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(1520, 800);
    setWindowTitle(QStringLiteral("元素实验室"));
    if (QScreen* s = QGuiApplication::primaryScreen()) {
        const QRect avail = s->availableGeometry();
        move(avail.center() - QPoint(width() / 2, height() / 2));
    }
    setWindowIcon(Theme::appIcon());

    m_profile = new ProfileStore();
    m_sound = new SoundPlayer(this);
    m_sound->setEnabled(m_profile->soundEnabled());
    m_missions = LevelRepository::loadMissions();

    m_stack = new QStackedWidget(this);
    m_stack->setGeometry(0, 64, width(), height() - 64);
    m_stack->setStyleSheet(QStringLiteral("QStackedWidget { background: transparent; }"));

    m_sandbox = new SandboxPage(this);
    m_missionsPage = new MissionsPage(this);
    m_missionPlay = new MissionPlayPage(this);
    m_codex = new CodexPage(this);
    m_stack->addWidget(m_sandbox);
    m_stack->addWidget(m_missionsPage);
    m_stack->addWidget(m_missionPlay);
    m_stack->addWidget(m_codex);

    m_tabs = new NavTabs({QStringLiteral("沙盒"), QStringLiteral("实验"), QStringLiteral("图鉴")}, this);
    m_tabs->setGeometry((width() - m_tabs->width()) / 2, (64 - m_tabs->height()) / 2, m_tabs->width(), m_tabs->height());

    m_soundBtn = new IconButton(m_profile->soundEnabled() ? IconButton::SpeakerOn : IconButton::SpeakerOff, this);
    m_soundBtn->setGeometry(width() - 16 - 38 - 46, (64 - 38) / 2, 38, 38);
    m_soundBtn->setToolTip(QStringLiteral("开启 / 关闭音效"));
    m_helpBtn = new IconButton(IconButton::Help, this);
    m_helpBtn->setGeometry(width() - 16 - 38, (64 - 38) / 2, 38, 38);
    m_helpBtn->setToolTip(QStringLiteral("操作与快捷键"));

    m_toast = new Toast(this);

    m_sandbox->setContext(m_profile, m_sound, m_toast);
    m_missionsPage->setContext(&m_missions, m_profile);
    m_missionPlay->setContext(&m_missions, m_profile, m_sound, m_toast);
    m_codex->setContext(m_profile);

    connect(m_tabs, &NavTabs::currentChanged, this, &MainWindow::onTabChanged);
    connect(m_tabs, &NavTabs::tabClicked, this, &MainWindow::onTabClicked);
    connect(m_missionsPage, &MissionsPage::missionChosen, this, &MainWindow::openMission);
    connect(m_missionPlay, &MissionPlayPage::backToMissions, this, &MainWindow::backToMissions);
    connect(m_missionPlay, &MissionPlayPage::nextMissionRequested, this, &MainWindow::nextMission);
    connect(m_soundBtn, &QAbstractButton::clicked, this, &MainWindow::toggleSound);
    connect(m_helpBtn, &QAbstractButton::clicked, this, &MainWindow::openHelp);

    m_stack->setCurrentIndex(0);
    m_sandbox->setActive(true);
}

MainWindow::~MainWindow()
{
    delete m_profile;
}

void MainWindow::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    static const QPixmap background(QStringLiteral(":/images/background.png"));
    if (!background.isNull()) {
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawPixmap(rect(), background);
        p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    } else {
        QLinearGradient bg(0, 0, 0, height());
        bg.setColorAt(0.0, QColor(17, 27, 22));
        bg.setColorAt(0.45, QColor(11, 18, 15));
        bg.setColorAt(1.0, QColor(7, 12, 10));
        p.fillRect(rect(), bg);
    }

    p.fillRect(rect(), QColor(5, 10, 8, 100));

    QRadialGradient vignette(QPointF(width() * 0.5, height() * 0.48), width() * 0.72);
    vignette.setColorAt(0.0, QColor(0, 0, 0, 0));
    vignette.setColorAt(0.62, QColor(0, 0, 0, 16));
    vignette.setColorAt(1.0, QColor(0, 0, 0, 136));
    p.fillRect(rect(), vignette);

    QLinearGradient topShade(0, 0, 0, 120);
    topShade.setColorAt(0.0, QColor(4, 9, 7, 138));
    topShade.setColorAt(0.55, QColor(4, 9, 7, 68));
    topShade.setColorAt(1.0, QColor(4, 9, 7, 0));
    p.fillRect(QRect(0, 0, width(), 120), topShade);

    QLinearGradient bottomShade(0, height() - 96, 0, height());
    bottomShade.setColorAt(0.0, QColor(3, 6, 5, 0));
    bottomShade.setColorAt(1.0, QColor(3, 6, 5, 128));
    p.fillRect(QRect(0, height() - 96, width(), 96), bottomShade);

    QLinearGradient bar(0, 0, 0, 64);
    bar.setColorAt(0.0, QColor(23, 40, 32, 240));
    bar.setColorAt(0.55, QColor(14, 26, 20, 228));
    bar.setColorAt(1.0, QColor(9, 17, 13, 214));
    p.fillRect(QRect(0, 0, width(), 64), bar);

    QLinearGradient trim(0, 0, width(), 0);
    trim.setColorAt(0.0, QColor(240, 178, 74, 0));
    trim.setColorAt(0.18, QColor(240, 178, 74, 150));
    trim.setColorAt(0.5, QColor(255, 226, 160, 210));
    trim.setColorAt(0.82, QColor(240, 178, 74, 150));
    trim.setColorAt(1.0, QColor(240, 178, 74, 0));
    p.setPen(QPen(QBrush(trim), 2.0));
    p.drawLine(QPointF(0, 63.0), QPointF(width(), 63.0));
    p.setPen(QPen(QColor(0, 0, 0, 130), 4.0));
    p.drawLine(QPointF(0, 66.0), QPointF(width(), 66.0));

    QRadialGradient logoGlow(40, 32, 46);
    logoGlow.setColorAt(0.0, QColor(152, 240, 96, 70));
    logoGlow.setColorAt(1.0, QColor(152, 240, 96, 0));
    p.setPen(Qt::NoPen);
    p.setBrush(logoGlow);
    p.drawEllipse(QPointF(40, 32), 46, 34);

    static const QPixmap logo(QStringLiteral(":/icons/logo.png"));
    if (!logo.isNull()) {
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawPixmap(QRectF(12, 4, 54, 54), logo, QRectF(0, 0, logo.width(), logo.height()));
        p.setRenderHint(QPainter::SmoothPixmapTransform, false);
    } else {
        Theme::drawFlask(p, QRectF(18, 12, 42, 42));
    }

    GameArt::drawGoldText(p, QRectF(72, 5, 300, 34), QStringLiteral("元素实验室"), Theme::display(27), Qt::AlignVCenter | Qt::AlignLeft);
    p.setPen(Theme::alpha(Theme::Accent2, 205));
    p.setFont(Theme::font(10, true, 2.0));
    p.drawText(QRectF(73, 35, 300, 16), Qt::AlignVCenter | Qt::AlignLeft, QStringLiteral("像素粒子沙盒"));
}

void MainWindow::onTabChanged(int tab)
{
    if (m_stack->currentIndex() == 2)
        m_missionPlay->setActive(false);
    if (tab == 0) {
        m_stack->setCurrentIndex(0);
        m_sandbox->setActive(true);
    } else if (tab == 1) {
        m_missionsPage->refresh();
        m_stack->setCurrentIndex(1);
    } else if (tab == 2) {
        m_codex->refresh();
        m_stack->setCurrentIndex(3);
    }
    if (tab != 0)
        m_sandbox->setActive(false);
}

void MainWindow::onTabClicked(int tab)
{
    if (tab == 1 && m_stack->currentIndex() == 2)
        backToMissions();
}

void MainWindow::openMission(int index)
{
    m_sandbox->setActive(false);
    if (m_tabs->currentIndex() != 1)
        m_tabs->setCurrentIndex(1, false);
    m_stack->setCurrentIndex(2);
    m_missionPlay->startMission(index);
}

void MainWindow::backToMissions()
{
    m_missionPlay->setActive(false);
    m_missionsPage->refresh();
    m_stack->setCurrentIndex(1);
    m_tabs->setCurrentIndex(1, false);
}

void MainWindow::nextMission(int index)
{
    m_stack->setCurrentIndex(2);
    m_missionPlay->startMission(index);
}

void MainWindow::toggleSound()
{
    const bool on = !m_profile->soundEnabled();
    m_profile->setSoundEnabled(on);
    m_sound->setEnabled(on);
    m_soundBtn->setIconType(on ? IconButton::SpeakerOn : IconButton::SpeakerOff);
    if (on)
        m_sound->playSelect();
}

void MainWindow::openHelp()
{
    ShortcutsDialog dlg(this);
    dlg.exec();
}
