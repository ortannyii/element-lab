#pragma once

#include "core/Element.h"
#include "app/ScenePresets.h"
#include "core/Simulation.h"

#include <QElapsedTimer>
#include <QWidget>
#include <vector>

class CanvasWidget;
class ElementBar;
class InfoPanel;
class ControlBar;
class ProfileStore;
class SoundPlayer;
class Toast;
class QTimer;
class QShortcut;
class QShowEvent;
class QHideEvent;

class SandboxPage : public QWidget {
    Q_OBJECT
public:
    explicit SandboxPage(QWidget* parent = nullptr);

    void setContext(ProfileStore* profile, SoundPlayer* sound, Toast* toast);
    void setActive(bool active);
    CanvasWidget* canvas() const { return m_canvas; }

protected:
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

private:
    void onTick();
    void consumeEvents();
    void pushUndo();
    void pushSnapshot(std::vector<Cell> snapshot);
    void undo();
    void clearCanvas();
    void openScene();
    void saveScene();
    void exportPng();
    void applyPreset(int index);
    void updateStats();
    void togglePause();
    void selectByShortcut(int index);

    ProfileStore* m_profile = nullptr;
    SoundPlayer* m_sound = nullptr;
    Toast* m_toast = nullptr;

    CanvasWidget* m_canvas = nullptr;
    ElementBar* m_elementBar = nullptr;
    InfoPanel* m_info = nullptr;
    ControlBar* m_controls = nullptr;
    QTimer* m_timer = nullptr;
    QVector<ScenePreset> m_presets;

    bool m_active = false;
    bool m_paused = false;
    double m_speed = 1.0;
    double m_accum = 0.0;
    QElapsedTimer m_fpsClock;
    int m_tickCount = 0;
    int m_fps = 0;
    std::vector<std::vector<Cell>> m_undoStack;
    QVector<QShortcut*> m_shortcuts;
};
