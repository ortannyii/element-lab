#pragma once

#include "core/Level.h"
#include "core/Simulation.h"

#include <QElapsedTimer>
#include <QVector>
#include <QWidget>

class CanvasWidget;
class ElementBar;
class ProfileStore;
class SoundPlayer;
class Toast;
class StarRating;
class QLabel;
class QPushButton;
class GameButton;
class QTimer;
class QVBoxLayout;
class QShortcut;
class QShowEvent;
class QHideEvent;

class GoalRow : public QWidget {
public:
    explicit GoalRow(const Goal& goal, QWidget* parent = nullptr);
    void setStatus(bool met, int current, int target);
    QSize sizeHint() const override { return QSize(214, 46); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_text;
    bool m_met = false;
    int m_current = 0;
    int m_target = 0;
};

class MissionPlayPage : public QWidget {
    Q_OBJECT
public:
    explicit MissionPlayPage(QWidget* parent = nullptr);

    void setContext(const QVector<Mission>* missions, ProfileStore* profile, SoundPlayer* sound, Toast* toast);
    void startMission(int index);
    void setActive(bool active);
    int currentIndex() const { return m_index; }

protected:
    void showEvent(QShowEvent* event) override;
    void hideEvent(QHideEvent* event) override;

signals:
    void backToMissions();
    void nextMissionRequested(int index);

private:
    void onTick();
    void consumeEvents();
    void updateGoals();
    void finishMission();
    void togglePause();
    void resetMission();
    double elapsedSeconds() const;

    const QVector<Mission>* m_missions = nullptr;
    ProfileStore* m_profile = nullptr;
    SoundPlayer* m_sound = nullptr;
    Toast* m_toast = nullptr;

    int m_index = -1;
    Mission m_mission;
    bool m_active = false;
    bool m_paused = false;
    bool m_finished = false;
    double m_accumulatedSec = 0.0;
    QElapsedTimer m_runClock;
    int m_newFindings = 0;

    CanvasWidget* m_canvas = nullptr;
    ElementBar* m_elementBar = nullptr;
    StarRating* m_stars = nullptr;
    QLabel* m_chipLabel = nullptr;
    QLabel* m_titleLabel = nullptr;
    QLabel* m_timerLabel = nullptr;
    QLabel* m_descLabel = nullptr;
    QLabel* m_hintsLabel = nullptr;
    QVBoxLayout* m_goalLayout = nullptr;
    QVector<GoalRow*> m_goalRows;
    GameButton* m_backBtn = nullptr;
    GameButton* m_pauseBtn = nullptr;
    GameButton* m_resetBtn = nullptr;
    QTimer* m_timer = nullptr;
    QVector<QShortcut*> m_shortcuts;
};
