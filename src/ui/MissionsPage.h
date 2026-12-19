#pragma once

#include "core/Level.h"

#include <QAbstractButton>
#include <QVector>
#include <QWidget>

class ProfileStore;
class QGridLayout;
class QLabel;
class QScrollArea;

class MissionCard : public QAbstractButton {
    Q_OBJECT
public:
    MissionCard(int index, const Mission& mission, QWidget* parent = nullptr);
    void setRecord(int stars, double bestTime);
    QSize sizeHint() const override { return QSize(474, 136); }

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    int m_index = 0;
    QString m_title;
    QString m_subtitle;
    int m_goalCount = 0;
    int m_stars = 0;
    double m_best = 0.0;
    bool m_hover = false;
};

class MissionsPage : public QWidget {
    Q_OBJECT
public:
    explicit MissionsPage(QWidget* parent = nullptr);

    void setContext(const QVector<Mission>* missions, ProfileStore* profile);
    void refresh();

signals:
    void missionChosen(int index);

private:
    const QVector<Mission>* m_missions = nullptr;
    ProfileStore* m_profile = nullptr;
    QVector<MissionCard*> m_cards;
    QLabel* m_summary = nullptr;
    QGridLayout* m_grid = nullptr;
};
