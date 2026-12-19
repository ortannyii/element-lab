#include "ui/Theme.h"

#include <QApplication>
#include <QFontDatabase>
#include <QLinearGradient>
#include <QPalette>
#include <QPainterPath>
#include <QStyleFactory>
#include <QtMath>

namespace Theme {

namespace {
bool g_bodyFont = false;
bool g_displayFont = false;
bool g_numberFont = false;
}

void loadFonts()
{
    auto families = [](const char* path) {
        const int id = QFontDatabase::addApplicationFont(QString::fromLatin1(path));
        if (id < 0)
            return QStringList();
        return QFontDatabase::applicationFontFamilies(id);
    };
    const QStringList body = families(":/fonts/PingFangSC-Medium.otf");
    families(":/fonts/PingFangSC-Semibold.otf");
    const QStringList disp = families(":/fonts/STHUPO.TTF");
    const QStringList num = families(":/fonts/bahnschrift.ttf");
    g_bodyFont = body.contains(QStringLiteral("PingFang SC"));
    g_displayFont = disp.contains(QStringLiteral("STHupo"));
    g_numberFont = num.contains(QStringLiteral("Bahnschrift"));
}

QFont font(int px, bool bold, qreal spacing)
{
    QFont f(g_bodyFont ? QStringLiteral("PingFang SC") : QStringLiteral("Microsoft YaHei UI"));
    f.setPixelSize(px);
    f.setWeight(bold ? QFont::DemiBold : QFont::Medium);
    if (spacing > 0.0)
        f.setLetterSpacing(QFont::AbsoluteSpacing, spacing);
    f.setHintingPreference(QFont::PreferNoHinting);
    return f;
}

QFont display(int px, bool bold)
{
    QFont f(g_displayFont ? QStringLiteral("STHupo") : (g_bodyFont ? QStringLiteral("PingFang SC") : QStringLiteral("Microsoft YaHei UI")));
    f.setPixelSize(px);
    if (bold)
        f.setWeight(QFont::Bold);
    return f;
}

QFont mono(int px, bool bold)
{
    QFont f(g_numberFont ? QStringLiteral("Bahnschrift") : QStringLiteral("Consolas"));
    f.setPixelSize(px);
    f.setWeight(bold ? QFont::DemiBold : QFont::Normal);
    if (g_numberFont)
        f.setLetterSpacing(QFont::AbsoluteSpacing, 0.6);
    return f;
}

QColor alpha(const QColor& c, int a)
{
    QColor r = c;
    r.setAlpha(a);
    return r;
}

QColor mix(const QColor& a, const QColor& b, qreal t)
{
    return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * t,
                            a.greenF() + (b.greenF() - a.greenF()) * t,
                            a.blueF() + (b.blueF() - a.blueF()) * t,
                            a.alphaF() + (b.alphaF() - a.alphaF()) * t);
}

void applyTheme(QApplication& app)
{
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));
    QPalette pal;
    pal.setColor(QPalette::Window, Bg0);
    pal.setColor(QPalette::WindowText, Text);
    pal.setColor(QPalette::Base, Bg1);
    pal.setColor(QPalette::AlternateBase, Bg2);
    pal.setColor(QPalette::ToolTipBase, QColor(27, 42, 34));
    pal.setColor(QPalette::ToolTipText, Text);
    pal.setColor(QPalette::Text, Text);
    pal.setColor(QPalette::Button, Bg2);
    pal.setColor(QPalette::ButtonText, Text);
    pal.setColor(QPalette::BrightText, Qt::white);
    pal.setColor(QPalette::Link, Accent);
    pal.setColor(QPalette::Highlight, Accent);
    pal.setColor(QPalette::HighlightedText, QColor(12, 18, 16));
    pal.setColor(QPalette::PlaceholderText, TextDim);
    pal.setColor(QPalette::Disabled, QPalette::Text, TextDim);
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, TextDim);
    pal.setColor(QPalette::Disabled, QPalette::WindowText, TextDim);
    app.setPalette(pal);
}

QString styleSheet()
{
    return QStringLiteral(R"QSS(
QWidget { color: #E9F1EB; font-size: 13px; }
QToolTip { background-color: #1B2A22; color: #E9F1EB; border: 1px solid #2A3A32; padding: 6px 8px; border-radius: 6px; font-size: 12px; }
QMessageBox { background-color: #121B17; }
QMessageBox QLabel { color: #E9F1EB; font-size: 13px; }
QMessageBox QPushButton { background-color: #1E3027; border: 1px solid #3B5245; border-radius: 8px; padding: 6px 18px; min-width: 64px; min-height: 26px; color: #E9F1EB; font-size: 12px; }
QMessageBox QPushButton:hover { background-color: #2A4034; border-color: #F0B24A; }
QMessageBox QPushButton:default { border-color: #F0B24A; }
QMenu { background-color: #18241E; border: 1px solid #2A3A32; padding: 6px; }
QMenu::item { padding: 7px 26px 7px 14px; border-radius: 5px; color: #C9D8CE; }
QMenu::item:selected { background-color: #24362D; color: #E9F1EB; }
QScrollBar:vertical { background: transparent; width: 8px; margin: 2px; }
QScrollBar::handle:vertical { background: #2A3A32; min-height: 30px; border-radius: 4px; }
QScrollBar::handle:vertical:hover { background: #3B5245; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
QSlider::groove:horizontal { height: 6px; background: #16241D; border: 1px solid #2A3E33; border-radius: 3px; }
QSlider::sub-page:horizontal { background-color: qlineargradient(x1:0,y1:0,x2:1,y2:0, stop:0 #D9942E, stop:1 #FFD67E); border-radius: 3px; }
QSlider::handle:horizontal { width: 14px; height: 14px; margin: -5px 0; border-radius: 7px; background: #FFE6B0; border: 1px solid #8A6428; }
QSlider::handle:horizontal:hover { background: #FFF6DE; }
QDialog { background-color: #121B17; }
)QSS");
}

void drawStar(QPainter& p, const QRectF& r, bool filled, const QColor& fill, const QColor& stroke)
{
    QPainterPath path;
    const QPointF c = r.center();
    const qreal outer = qMin(r.width(), r.height()) * 0.5;
    const qreal inner = outer * 0.45;
    for (int i = 0; i < 10; ++i) {
        const qreal angle = -M_PI / 2.0 + i * M_PI / 5.0;
        const qreal radius = (i % 2 == 0) ? outer : inner;
        const QPointF pt(c.x() + radius * qCos(angle), c.y() + radius * qSin(angle));
        if (i == 0)
            path.moveTo(pt);
        else
            path.lineTo(pt);
    }
    path.closeSubpath();
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    if (filled) {
        p.fillPath(path, fill);
        p.setPen(QPen(fill, 1.0));
        p.drawPath(path);
    } else {
        p.fillPath(path, alpha(stroke, 18));
        p.setPen(QPen(stroke, 1.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.drawPath(path);
    }
    p.restore();
}

void drawFlask(QPainter& p, const QRectF& r)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);

    QPainterPath bg;
    bg.addRoundedRect(r, r.width() * 0.28, r.width() * 0.28);
    QLinearGradient bgGrad(r.topLeft(), r.bottomRight());
    bgGrad.setColorAt(0.0, QColor(30, 46, 38));
    bgGrad.setColorAt(1.0, QColor(20, 32, 26));
    p.fillPath(bg, bgGrad);
    p.setPen(QPen(QColor(58, 82, 70), 1.4));
    p.drawPath(bg);

    const qreal cx = r.center().x();
    const qreal top = r.top() + r.height() * 0.17;
    const qreal neckBottom = r.top() + r.height() * 0.44;
    const qreal bottom = r.bottom() - r.height() * 0.15;
    const qreal neckHalf = r.width() * 0.105;
    const qreal bodyHalf = r.width() * 0.29;

    QPainterPath flask;
    flask.moveTo(cx - neckHalf, top);
    flask.lineTo(cx + neckHalf, top);
    flask.lineTo(cx + neckHalf, neckBottom);
    flask.lineTo(cx + bodyHalf, bottom - r.height() * 0.07);
    flask.quadTo(cx + bodyHalf, bottom, cx + bodyHalf - r.width() * 0.08, bottom);
    flask.lineTo(cx - bodyHalf + r.width() * 0.08, bottom);
    flask.quadTo(cx - bodyHalf, bottom, cx - bodyHalf, bottom - r.height() * 0.07);
    flask.lineTo(cx - neckHalf, neckBottom);
    flask.closeSubpath();

    p.setPen(QPen(QColor(203, 226, 213), 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.setBrush(Qt::NoBrush);
    p.drawPath(flask);
    p.drawLine(QPointF(cx - neckHalf - r.width() * 0.035, top),
               QPointF(cx + neckHalf + r.width() * 0.035, top));

    p.save();
    p.setClipPath(flask);
    const qreal level = r.top() + r.height() * 0.60;
    QLinearGradient liquid(QPointF(cx, level), QPointF(cx, bottom));
    liquid.setColorAt(0.0, QColor(250, 196, 96));
    liquid.setColorAt(1.0, QColor(228, 142, 46));
    p.fillRect(QRectF(r.left(), level, r.width(), r.height()), liquid);
    p.fillRect(QRectF(r.left(), level - r.height() * 0.02, r.width(), r.height() * 0.02),
               QColor(252, 214, 128, 200));
    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 232, 168, 190));
    const QPointF b1(cx - r.width() * 0.08, r.top() + r.height() * 0.74);
    const QPointF b2(cx + r.width() * 0.09, r.top() + r.height() * 0.80);
    const QPointF b3(cx - r.width() * 0.01, r.top() + r.height() * 0.68);
    p.drawEllipse(b1, r.width() * 0.032, r.width() * 0.032);
    p.drawEllipse(b2, r.width() * 0.024, r.width() * 0.024);
    p.drawEllipse(b3, r.width() * 0.018, r.width() * 0.018);
    p.restore();

    p.restore();
}

QIcon appIcon()
{
    return QIcon(QStringLiteral(":/icons/app.ico"));
}

} // namespace Theme
