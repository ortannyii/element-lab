#pragma once

#include <QColor>
#include <QTimer>
#include <QWidget>

class QPropertyAnimation;

class Toast : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal fade READ fade WRITE setFade)
public:
    explicit Toast(QWidget* parent = nullptr);

    void showMessage(const QString& text, const QColor& accent = QColor(240, 178, 74), int durationMs = 2200);
    void reposition();

    qreal fade() const { return m_fade; }
    void setFade(qreal f);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString m_text;
    QColor m_accent;
    qreal m_fade = 0.0;
    QTimer m_holdTimer;
    QPropertyAnimation* m_anim = nullptr;
};
