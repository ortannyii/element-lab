#pragma once

#include "core/Level.h"

#include <QVector>
#include <QWidget>

class SandboxPage;
class MissionsPage;
class MissionPlayPage;
class CodexPage;
class NavTabs;
class IconButton;
class Toast;
class ProfileStore;
class SoundPlayer;
class QStackedWidget;

class MainWindow : public QWidget {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void onTabChanged(int tab);
    void onTabClicked(int tab);
    void openMission(int index);
    void backToMissions();
    void nextMission(int index);
    void toggleSound();
    void openHelp();

    ProfileStore* m_profile = nullptr;
    SoundPlayer* m_sound = nullptr;
    QVector<Mission> m_missions;

    NavTabs* m_tabs = nullptr;
    IconButton* m_soundBtn = nullptr;
    IconButton* m_helpBtn = nullptr;
    QStackedWidget* m_stack = nullptr;
    SandboxPage* m_sandbox = nullptr;
    MissionsPage* m_missionsPage = nullptr;
    MissionPlayPage* m_missionPlay = nullptr;
    CodexPage* m_codex = nullptr;
    Toast* m_toast = nullptr;
};
