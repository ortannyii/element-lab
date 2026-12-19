#include "ui/SandboxPage.h"

#include "app/ProfileStore.h"
#include "app/SceneCodec.h"
#include "app/SoundPlayer.h"
#include "ui/CanvasWidget.h"
#include "ui/GameWidgets.h"
#include "ui/ControlBar.h"
#include "ui/ElementBar.h"
#include "ui/InfoPanel.h"
#include "ui/Theme.h"
#include "ui/Toast.h"

#include <QDir>
#include <QFileDialog>
#include <QFrame>
#include <QHBoxLayout>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QShortcut>
#include <QStandardPaths>
#include <QTimer>
#include <QVBoxLayout>

SandboxPage::SandboxPage(QWidget* parent)
    : QWidget(parent)
{
    m_presets = scenePresets();
    m_canvas = new CanvasWidget(this);
    m_elementBar = new ElementBar(this);
    m_info = new InfoPanel(this);
    m_controls = new ControlBar(this);

    QVector<Element> elems = ElementRegistry::palette();
    elems.push_back(Element::Empty);
    m_elementBar->setElements(elems);

    auto* frame = new CanvasFrame(this);
    frame->setFixedSize(968, 608);
    auto* frameLayout = new QVBoxLayout(frame);
    frameLayout->setContentsMargins(4, 4, 4, 4);
    frameLayout->addWidget(m_canvas);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(16, 0, 16, 0);
    root->addStretch(1);
    auto* row = new QHBoxLayout;
    row->setSpacing(14);
    row->addWidget(m_elementBar);
    auto* center = new QVBoxLayout;
    center->setSpacing(10);
    center->addWidget(frame);
    center->addWidget(m_controls);
    row->addLayout(center);
    row->addWidget(m_info);
    root->addLayout(row);
    root->addStretch(1);

    connect(m_elementBar, &ElementBar::elementSelected, this, [this](Element e) {
        m_canvas->setSelectedElement(e);
        m_info->setElement(e);
        if (m_sound)
            m_sound->playSelect();
    });
    m_canvas->setSelectedElement(m_elementBar->selectedElement());
    m_info->setElement(m_elementBar->selectedElement());

    connect(m_canvas, &CanvasWidget::cellHovered, this, [this](int, int, Element e) {
        m_info->setHoverElement(e, true);
    });
    connect(m_canvas, &CanvasWidget::mouseLeft, this, [this]() {
        m_info->setHoverElement(Element::Empty, false);
    });
    connect(m_canvas, &CanvasWidget::strokeStarted, this, [this]() { pushUndo(); });
    connect(m_canvas, &CanvasWidget::brushRadiusChanged, this, [this](int r) { m_controls->setBrushRadius(r); });

    connect(m_controls, &ControlBar::pauseToggled, this, [this](bool p) {
        m_paused = p;
        m_canvas->setPausedBadge(p);
    });
    connect(m_controls, &ControlBar::speedChanged, this, [this](double s) { m_speed = s; });
    connect(m_controls, &ControlBar::brushChanged, this, [this](int r) { m_canvas->setBrushRadius(r); });
    connect(m_controls, &ControlBar::undoRequested, this, &SandboxPage::undo);
    connect(m_controls, &ControlBar::clearRequested, this, &SandboxPage::clearCanvas);
    connect(m_controls, &ControlBar::openRequested, this, &SandboxPage::openScene);
    connect(m_controls, &ControlBar::saveRequested, this, &SandboxPage::saveScene);
    connect(m_controls, &ControlBar::exportRequested, this, &SandboxPage::exportPng);

    auto* menu = new QMenu(this);
    for (int i = 0; i < m_presets.size(); ++i) {
        QAction* act = menu->addAction(m_presets.at(i).name);
        connect(act, &QAction::triggered, this, [this, i]() { applyPreset(i); });
    }
    connect(m_controls->presetButton(), &QAbstractButton::clicked, this, [this, menu]() {
        GameButton* b = m_controls->presetButton();
        menu->popup(b->mapToGlobal(QPoint(0, b->height() + 2)));
    });

    auto* scSpace = new QShortcut(QKeySequence(Qt::Key_Space), this);
    connect(scSpace, &QShortcut::activated, this, &SandboxPage::togglePause);
    auto* scUndo = new QShortcut(QKeySequence::Undo, this);
    connect(scUndo, &QShortcut::activated, this, &SandboxPage::undo);
    auto* scSave = new QShortcut(QKeySequence::Save, this);
    connect(scSave, &QShortcut::activated, this, &SandboxPage::saveScene);
    auto* scOpen = new QShortcut(QKeySequence::Open, this);
    connect(scOpen, &QShortcut::activated, this, &SandboxPage::openScene);
    m_shortcuts << scSpace << scUndo << scSave << scOpen;
    for (int i = 0; i < 9; ++i) {
        auto* sc = new QShortcut(QKeySequence(QString::number(i + 1)), this);
        connect(sc, &QShortcut::activated, this, [this, i]() { selectByShortcut(i); });
        m_shortcuts.append(sc);
    }
    for (QShortcut* sc : m_shortcuts)
        sc->setEnabled(false);

    m_timer = new QTimer(this);
    m_timer->setInterval(16);
    connect(m_timer, &QTimer::timeout, this, &SandboxPage::onTick);
    m_fpsClock.start();
}

void SandboxPage::setContext(ProfileStore* profile, SoundPlayer* sound, Toast* toast)
{
    m_profile = profile;
    m_sound = sound;
    m_toast = toast;
    updateStats();
}

void SandboxPage::setActive(bool active)
{
    m_active = active;
    if (active) {
        m_fpsClock.restart();
        m_tickCount = 0;
        m_timer->start();
    } else {
        m_timer->stop();
    }
}

void SandboxPage::onTick()
{
    if (!m_active)
        return;
    if (!m_paused) {
        m_accum += m_speed;
        int steps = 0;
        while (m_accum >= 1.0 && steps < 4) {
            m_canvas->simulation().step();
            consumeEvents();
            m_accum -= 1.0;
            ++steps;
        }
        if (steps > 0)
            m_canvas->refresh();
    }
    ++m_tickCount;
    if (m_fpsClock.elapsed() >= 500) {
        m_fps = static_cast<int>(m_tickCount * 1000.0 / m_fpsClock.elapsed());
        m_tickCount = 0;
        m_fpsClock.restart();
        updateStats();
    }
}

void SandboxPage::consumeEvents()
{
    Simulation& sim = m_canvas->simulation();
    for (const SimEvent& ev : sim.events()) {
        if (ev.type == SimEvent::Reaction) {
            if (m_profile && m_profile->discoverReaction(ev.reactionId)) {
                if (m_sound)
                    m_sound->playDiscover();
                if (m_toast)
                    m_toast->showMessage(QStringLiteral("新发现：") + ElementRegistry::reaction(ev.reactionId).name,
                                         Theme::Accent, 2600);
                updateStats();
            }
        } else if (ev.type == SimEvent::Explosion) {
            m_canvas->shake(5.0, 260);
            if (m_sound)
                m_sound->playExplosion();
        }
    }
    sim.clearEvents();
}

void SandboxPage::pushUndo()
{
    pushSnapshot(m_canvas->simulation().cells());
}

void SandboxPage::pushSnapshot(std::vector<Cell> snapshot)
{
    if (m_undoStack.size() >= 20)
        m_undoStack.erase(m_undoStack.begin());
    m_undoStack.push_back(std::move(snapshot));
    m_controls->setUndoEnabled(true);
}

void SandboxPage::undo()
{
    if (m_undoStack.empty())
        return;
    std::vector<Cell> snapshot = std::move(m_undoStack.back());
    m_undoStack.pop_back();
    m_canvas->simulation().replaceAll(snapshot);
    m_canvas->refresh();
    m_controls->setUndoEnabled(!m_undoStack.empty());
    updateStats();
}

void SandboxPage::updateStats()
{
    if (!m_info)
        return;
    m_info->setStats(m_fps,
                     m_canvas->simulation().totalParticles(),
                     m_profile ? m_profile->discoveredReactions() : 0,
                     kReactionCount);
}

void SandboxPage::togglePause()
{
    m_paused = !m_paused;
    m_controls->setPaused(m_paused);
    m_canvas->setPausedBadge(m_paused);
}

void SandboxPage::selectByShortcut(int index)
{
    const QVector<Element>& pal = ElementRegistry::palette();
    if (index < 0 || index >= pal.size())
        return;
    m_elementBar->selectElement(pal.at(index), true);
}

void SandboxPage::clearCanvas()
{
    ConfirmDialog dlg(QStringLiteral("清空画布"), QStringLiteral("确定要清空整个画布吗？"), QStringLiteral("清空"), true, this);
    if (dlg.exec() != QDialog::Accepted || !dlg.confirmed())
        return;
    pushUndo();
    m_canvas->simulation().clear();
    m_canvas->simulation().clearEvents();
    m_canvas->refresh();
    updateStats();
    if (m_toast)
        m_toast->showMessage(QStringLiteral("画布已清空"));
}

void SandboxPage::openScene()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    const QString path = QFileDialog::getOpenFileName(this, QStringLiteral("打开场景"), dir,
                                                      QStringLiteral("元素实验室场景 (*.elab)"));
    if (path.isEmpty())
        return;
    std::vector<Cell> backup = m_canvas->simulation().cells();
    QString error;
    if (SceneCodec::load(m_canvas->simulation(), path, &error)) {
        pushSnapshot(std::move(backup));
        m_canvas->refresh();
        updateStats();
        if (m_toast)
            m_toast->showMessage(QStringLiteral("已打开场景"));
    } else {
        if (m_sound)
            m_sound->playWarn();
        QMessageBox::warning(this, QStringLiteral("打开失败"), error);
    }
}

void SandboxPage::saveScene()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString path = QFileDialog::getSaveFileName(this, QStringLiteral("保存场景"), dir + QStringLiteral("/我的实验.elab"),
                                                QStringLiteral("元素实验室场景 (*.elab)"));
    if (path.isEmpty())
        return;
    if (!path.endsWith(QStringLiteral(".elab"), Qt::CaseInsensitive))
        path += QStringLiteral(".elab");
    QString error;
    if (SceneCodec::save(m_canvas->simulation(), path, &error)) {
        if (m_toast)
            m_toast->showMessage(QStringLiteral("场景已保存"));
    } else {
        if (m_sound)
            m_sound->playWarn();
        QMessageBox::warning(this, QStringLiteral("保存失败"), error);
    }
}

void SandboxPage::exportPng()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString path = QFileDialog::getSaveFileName(this, QStringLiteral("导出图片"), dir + QStringLiteral("/元素实验室画面.png"),
                                                QStringLiteral("PNG 图片 (*.png)"));
    if (path.isEmpty())
        return;
    if (!path.endsWith(QStringLiteral(".png"), Qt::CaseInsensitive))
        path += QStringLiteral(".png");
    const QImage image = m_canvas->snapshotImage();
    if (image.save(path, "PNG")) {
        if (m_toast)
            m_toast->showMessage(QStringLiteral("图片已导出"));
    } else {
        if (m_sound)
            m_sound->playWarn();
        QMessageBox::warning(this, QStringLiteral("导出失败"), QStringLiteral("无法写入图片文件。"));
    }
}

void SandboxPage::applyPreset(int index)
{
    if (index < 0 || index >= m_presets.size())
        return;
    pushUndo();
    Simulation& sim = m_canvas->simulation();
    sim.reset();
    for (const SceneOp& op : m_presets.at(index).ops)
        sim.fillRect(op.rect.x(), op.rect.y(), op.rect.width(), op.rect.height(), op.element);
    m_canvas->refresh();
    updateStats();
    if (m_sound)
        m_sound->playSelect();
    if (m_toast)
        m_toast->showMessage(QStringLiteral("已载入示例：") + m_presets.at(index).name);
}

void SandboxPage::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);
    for (QShortcut* sc : m_shortcuts)
        sc->setEnabled(true);
}

void SandboxPage::hideEvent(QHideEvent* event)
{
    QWidget::hideEvent(event);
    for (QShortcut* sc : m_shortcuts)
        sc->setEnabled(false);
}
