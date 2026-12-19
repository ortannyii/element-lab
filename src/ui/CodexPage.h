#pragma once

#include "core/Element.h"

#include <QAbstractButton>
#include <QVector>
#include <QWidget>

class ProfileStore;
class QLabel;
class QPushButton;
class GameButton;
class QStackedWidget;
class QGridLayout;

class CodexElementCard : public QAbstractButton {
    Q_OBJECT
public:
    explicit CodexElementCard(Element e, QWidget* parent = nullptr);
    Element element() const { return m_element; }
    void setSelected(bool on);
    QSize sizeHint() const override { return QSize(206, 104); }

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    Element m_element;
    bool m_selected = false;
    bool m_hover = false;
};

class CodexDetail : public QWidget {
public:
    explicit CodexDetail(QWidget* parent = nullptr);
    void setElement(Element e);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Element m_element = Element::Water;
};

class ReactionCard : public QWidget {
public:
    ReactionCard(const ReactionInfo& info, int index, QWidget* parent = nullptr);
    void setDiscovered(bool on);
    QSize sizeHint() const override { return QSize(710, 68); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    ReactionInfo m_info;
    int m_index = 0;
    bool m_discovered = false;
};

class CodexPage : public QWidget {
    Q_OBJECT
public:
    explicit CodexPage(QWidget* parent = nullptr);

    void setContext(ProfileStore* profile);
    void refresh();

private:
    void showElements();
    void showReactions();

    ProfileStore* m_profile = nullptr;
    QLabel* m_progress = nullptr;
    GameButton* m_tabElements = nullptr;
    GameButton* m_tabReactions = nullptr;
    QStackedWidget* m_stack = nullptr;
    QVector<CodexElementCard*> m_elementCards;
    QVector<ReactionCard*> m_reactionCards;
    CodexDetail* m_detail = nullptr;
    Element m_selected = Element::Water;
};
