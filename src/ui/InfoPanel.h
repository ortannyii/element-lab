#pragma once

#include "core/Element.h"

#include <QWidget>

class InfoPanel : public QWidget {
    Q_OBJECT
public:
    explicit InfoPanel(QWidget* parent = nullptr);

    void setElement(Element e);
    void setStats(int fps, int particles, int discovered, int total);
    void setHoverElement(Element e, bool has);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Element m_element = Element::Water;
    int m_fps = 0;
    int m_particles = 0;
    int m_discovered = 0;
    int m_total = 12;
    Element m_hover = Element::Empty;
    bool m_hasHover = false;
};
