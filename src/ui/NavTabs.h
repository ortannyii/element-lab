#pragma once

#include <QStringList>
#include <QVector>
#include <QWidget>

class QPropertyAnimation;

class NavTabs : public QWidget {
    Q_OBJECT
    Q_PROPERTY(qreal slide READ slide WRITE setSlide)
public:
    explicit NavTabs(const QStringList& labels, QWidget* parent = nullptr);

    int currentIndex() const { return m_index; }
    void setCurrentIndex(int index, bool animate = true);

    qreal slide() const { return m_slide; }
    void setSlide(qreal s);
    QSize sizeHint() const override;

signals:
    void currentChanged(int index);
    void tabClicked(int index);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    int indexAt(const QPointF& pos) const;

    QStringList m_labels;
    int m_index = 0;
    int m_hover = -1;
    qreal m_slide = 0.0;
    int m_itemWidth = 104;
    int m_height = 46;
    int m_pad = 5;
    QPropertyAnimation* m_anim = nullptr;
};
