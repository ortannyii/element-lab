#pragma once

#include <QWidget>

class StarRating : public QWidget {
    Q_OBJECT
public:
    explicit StarRating(int starSize = 16, QWidget* parent = nullptr);

    void setStars(int stars);
    int stars() const { return m_stars; }
    void setStarSize(int px);
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    int m_stars = 0;
    int m_size = 16;
    int m_gap = 4;
};
