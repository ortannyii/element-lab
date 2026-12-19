#pragma once

#include <QDialog>

class ResultDialog : public QDialog {
    Q_OBJECT
public:
    enum Choice { Back, Retry, Next };

    ResultDialog(int stars, double seconds, double bestTime, int newFindings,
                 const QString& missionTitle, bool hasNext, QWidget* parent = nullptr);

    Choice choice() const { return m_choice; }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    Choice m_choice = Back;
};
