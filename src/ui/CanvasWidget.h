#pragma once

#include "core/Simulation.h"

#include <QImage>
#include <QTimer>
#include <QWidget>
#include <vector>

class CanvasWidget : public QWidget {
    Q_OBJECT
public:
    explicit CanvasWidget(QWidget* parent = nullptr);

    Simulation& simulation() { return m_sim; }
    const Simulation& simulation() const { return m_sim; }

    void setSelectedElement(Element e);
    Element selectedElement() const { return m_selected; }
    void setBrushRadius(int r);
    int brushRadius() const { return m_brush; }

    void setEditable(bool editable);
    void setMissionMode(bool on);
    void setPausedBadge(bool paused);
    void refresh() { update(); }
    QImage snapshotImage() const;
    void shake(qreal amplitude = 6.0, int durationMs = 280);

signals:
    void cellHovered(int x, int y, Element e);
    void mouseLeft();
    void strokeStarted();
    void strokeFinished();
    void brushRadiusChanged(int radius);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QPoint cellAt(const QPointF& pos) const;
    void paintLine(const QPoint& a, const QPoint& b, Element e);
    void rebuildPalette();

    Simulation m_sim;
    QImage m_image;
    QImage m_glow;
    std::vector<quint32> m_colors;
    std::vector<uint8_t> m_shade;
    Element m_selected = Element::Sand;
    int m_brush = 3;
    bool m_editable = true;
    bool m_missionMode = false;
    bool m_stroking = false;
    int m_strokeButton = 0;
    QPoint m_lastCell;
    QPoint m_hoverCell{-1, -1};
    bool m_hoverInside = false;
    bool m_pausedBadge = false;

    QTimer m_shakeTimer;
    int m_shakeTicksLeft = 0;
    int m_shakeTotalTicks = 0;
    qreal m_shakeAmp = 0.0;
    QPointF m_shakeOffset;
};
