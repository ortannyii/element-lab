#pragma once

#include <QWidget>

class QButtonGroup;
class QLabel;
class QSlider;
class GameButton;

class ControlBar : public QWidget {
    Q_OBJECT
public:
    explicit ControlBar(QWidget* parent = nullptr);

    void setPaused(bool paused);
    void setSpeed(double speed);
    void setBrushRadius(int r);
    void setUndoEnabled(bool on);
    GameButton* presetButton() const { return m_preset; }

signals:
    void pauseToggled(bool paused);
    void speedChanged(double speed);
    void brushChanged(int radius);
    void undoRequested();
    void clearRequested();
    void openRequested();
    void saveRequested();
    void exportRequested();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    GameButton* m_pause = nullptr;
    GameButton* m_speedSlow = nullptr;
    GameButton* m_speedNormal = nullptr;
    GameButton* m_speedFast = nullptr;
    QButtonGroup* m_speedGroup = nullptr;
    QSlider* m_slider = nullptr;
    QLabel* m_sliderValue = nullptr;
    GameButton* m_undo = nullptr;
    GameButton* m_clear = nullptr;
    GameButton* m_open = nullptr;
    GameButton* m_save = nullptr;
    GameButton* m_export = nullptr;
    GameButton* m_preset = nullptr;
    bool m_paused = false;
};
