#pragma once

#include "core/Element.h"

#include <QAbstractButton>
#include <QColor>
#include <QDialog>
#include <QFrame>
#include <QPainter>
#include <QPixmap>

enum class Glyph {
    None, Play, Pause, Undo, Trash, Folder, Save, Image, Preset,
    Back, Reset, Help, SpeakerOn, SpeakerOff, Flask, Scroll, Book, Check, Close, ArrowRight
};

enum class ButtonKind { Primary, Normal, Soft, Ghost, Danger };

namespace GameArt {

void paintGlyph(QPainter& p, Glyph glyph, const QRectF& r, const QColor& color);
QPixmap elementIcon(Element e);
void drawPanel(QPainter& p, const QRectF& r, qreal radius = 16.0, bool cornerTicks = false);
void drawGoldText(QPainter& p, const QRectF& r, const QString& text, const QFont& font, int flags = Qt::AlignLeft | Qt::AlignVCenter);

} // namespace GameArt

class GameButton : public QAbstractButton {
    Q_OBJECT
public:
    explicit GameButton(const QString& text = QString(), ButtonKind kind = ButtonKind::Normal,
                        Glyph glyph = Glyph::None, QWidget* parent = nullptr);

    void setGlyph(Glyph glyph);
    void setKind(ButtonKind kind);
    void setPopupIndicator(bool on) { m_popup = on; update(); }
    QSize sizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    ButtonKind m_kind;
    Glyph m_glyph;
    bool m_popup = false;
};

class GamePanel : public QFrame {
    Q_OBJECT
public:
    explicit GamePanel(QWidget* parent = nullptr, bool cornerTicks = false);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    bool m_ticks = false;
};

class CanvasFrame : public QFrame {
    Q_OBJECT
public:
    explicit CanvasFrame(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
};

class ConfirmDialog : public QDialog {
    Q_OBJECT
public:
    ConfirmDialog(const QString& title, const QString& message, const QString& confirmText,
                  bool danger, QWidget* parent = nullptr);
    bool confirmed() const { return m_confirmed; }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    bool m_confirmed = false;
};
