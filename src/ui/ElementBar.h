#pragma once

#include "core/Element.h"

#include <QAbstractButton>
#include <QVector>
#include <QWidget>

class QGridLayout;

class ElementButton : public QAbstractButton {
    Q_OBJECT
public:
    explicit ElementButton(Element e, QWidget* parent = nullptr);
    Element element() const { return m_element; }
    QSize sizeHint() const override { return QSize(68, 62); }

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    Element m_element;
    bool m_hover = false;
};

class ElementBar : public QWidget {
    Q_OBJECT
public:
    explicit ElementBar(QWidget* parent = nullptr);

    void setElements(const QVector<Element>& elements);
    void selectElement(Element e, bool emitSignal = false);
    void setMissionMode(bool on);
    void setSubtitle(const QString& text);
    Element selectedElement() const { return m_selected; }

signals:
    void elementSelected(Element e);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void rebuild();

    QVector<Element> m_elements;
    QVector<ElementButton*> m_buttons;
    QGridLayout* m_grid = nullptr;
    Element m_selected = Element::Sand;
    bool m_building = false;
    bool m_missionMode = false;
    QString m_subtitle;
};
