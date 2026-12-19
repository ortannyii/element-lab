#pragma once

#include <QColor>
#include <QFont>
#include <QIcon>
#include <QPainter>
#include <QString>

class QApplication;

namespace Theme {

inline const QColor Bg0 = QColor(12, 18, 16);
inline const QColor Bg1 = QColor(18, 27, 23);
inline const QColor Bg2 = QColor(24, 36, 30);
inline const QColor Bg3 = QColor(31, 46, 39);
inline const QColor Line = QColor(42, 58, 50);
inline const QColor LineSoft = QColor(34, 49, 42);
inline const QColor Text = QColor(233, 241, 235);
inline const QColor TextSub = QColor(159, 179, 166);
inline const QColor TextDim = QColor(110, 131, 119);
inline const QColor Accent = QColor(240, 178, 74);
inline const QColor Accent2 = QColor(95, 211, 160);
inline const QColor Danger = QColor(228, 98, 90);
inline const QColor Blue = QColor(88, 183, 232);

void loadFonts();
QFont font(int px, bool bold = false, qreal spacing = 0.0);
QFont display(int px, bool bold = false);
QFont mono(int px, bool bold = false);
QColor alpha(const QColor& c, int a);
QColor mix(const QColor& a, const QColor& b, qreal t);

void applyTheme(QApplication& app);
QString styleSheet();

void drawStar(QPainter& p, const QRectF& rect, bool filled, const QColor& fill, const QColor& stroke);
void drawFlask(QPainter& p, const QRectF& rect);
QIcon appIcon();

} // namespace Theme
