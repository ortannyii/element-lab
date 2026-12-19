#pragma once

#include <QAbstractButton>

class IconButton : public QAbstractButton {
    Q_OBJECT
public:
    enum Icon { SpeakerOn, SpeakerOff, Help };

    explicit IconButton(Icon icon, QWidget* parent = nullptr);
    void setIconType(Icon icon);
    QSize sizeHint() const override { return QSize(36, 36); }

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    Icon m_icon;
};
