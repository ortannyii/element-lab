#include "ui/ControlBar.h"

#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QButtonGroup>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QSlider>

ControlBar::ControlBar(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(968, 44);
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(10, 3, 10, 3);
    lay->setSpacing(6);

    m_pause = new GameButton(QStringLiteral("暂停"), ButtonKind::Normal, Glyph::Pause, this);
    m_pause->setFixedSize(78, 34);
    lay->addWidget(m_pause);
    connect(m_pause, &QAbstractButton::clicked, this, [this]() {
        m_paused = !m_paused;
        setPaused(m_paused);
        emit pauseToggled(m_paused);
    });

    lay->addSpacing(4);
    auto makeSpeed = [this, lay](const QString& text, int w) {
        auto* b = new GameButton(text, ButtonKind::Soft, Glyph::None, this);
        b->setCheckable(true);
        b->setFont(Theme::mono(12, true));
        b->setFixedSize(w, 32);
        lay->addWidget(b);
        return b;
    };
    m_speedSlow = makeSpeed(QStringLiteral("0.5×"), 46);
    m_speedNormal = makeSpeed(QStringLiteral("1×"), 42);
    m_speedFast = makeSpeed(QStringLiteral("2×"), 42);
    m_speedGroup = new QButtonGroup(this);
    m_speedGroup->setExclusive(true);
    for (GameButton* b : {m_speedSlow, m_speedNormal, m_speedFast})
        m_speedGroup->addButton(b);
    m_speedNormal->setChecked(true);
    m_speedSlow->setToolTip(QStringLiteral("慢速模拟"));
    m_speedNormal->setToolTip(QStringLiteral("正常速度"));
    m_speedFast->setToolTip(QStringLiteral("快速模拟"));
    connect(m_speedSlow, &QAbstractButton::clicked, this, [this]() { emit speedChanged(0.5); });
    connect(m_speedNormal, &QAbstractButton::clicked, this, [this]() { emit speedChanged(1.0); });
    connect(m_speedFast, &QAbstractButton::clicked, this, [this]() { emit speedChanged(2.0); });

    lay->addSpacing(4);
    auto* brushLabel = new QLabel(QStringLiteral("笔刷"), this);
    brushLabel->setFont(Theme::font(11));
    brushLabel->setStyleSheet(QStringLiteral("color:#9FB3A6;"));
    lay->addWidget(brushLabel);

    m_slider = new QSlider(Qt::Horizontal, this);
    m_slider->setRange(1, 12);
    m_slider->setValue(3);
    m_slider->setFixedWidth(92);
    m_slider->setCursor(Qt::PointingHandCursor);
    lay->addWidget(m_slider);

    m_sliderValue = new QLabel(QStringLiteral("3"), this);
    m_sliderValue->setFont(Theme::mono(12, true));
    m_sliderValue->setStyleSheet(QStringLiteral("color:#FFDFA0;"));
    m_sliderValue->setFixedWidth(20);
    m_sliderValue->setAlignment(Qt::AlignCenter);
    lay->addWidget(m_sliderValue);
    connect(m_slider, &QSlider::valueChanged, this, [this](int v) {
        m_sliderValue->setText(QString::number(v));
        emit brushChanged(v);
    });

    lay->addStretch(1);

    auto makeTool = [this, lay](const QString& text, Glyph glyph, int w, ButtonKind kind) {
        auto* b = new GameButton(text, kind, glyph, this);
        b->setFixedSize(w, 34);
        lay->addWidget(b);
        return b;
    };
    m_undo = makeTool(QStringLiteral("撤销"), Glyph::Undo, 74, ButtonKind::Soft);
    m_clear = makeTool(QStringLiteral("清空"), Glyph::Trash, 74, ButtonKind::Danger);
    m_open = makeTool(QStringLiteral("打开"), Glyph::Folder, 74, ButtonKind::Soft);
    m_save = makeTool(QStringLiteral("保存"), Glyph::Save, 74, ButtonKind::Soft);
    m_export = makeTool(QStringLiteral("导出"), Glyph::Image, 74, ButtonKind::Soft);
    m_preset = makeTool(QStringLiteral("示例"), Glyph::Preset, 82, ButtonKind::Soft);
    m_preset->setPopupIndicator(true);

    m_undo->setToolTip(QStringLiteral("撤销上一步（Ctrl+Z）"));
    m_clear->setToolTip(QStringLiteral("清空整个画布"));
    m_open->setToolTip(QStringLiteral("打开场景文件（Ctrl+O）"));
    m_save->setToolTip(QStringLiteral("保存当前场景（Ctrl+S）"));
    m_export->setToolTip(QStringLiteral("把当前画面导出为 PNG 图片"));
    m_preset->setToolTip(QStringLiteral("载入一个示例场景"));

    connect(m_undo, &QAbstractButton::clicked, this, &ControlBar::undoRequested);
    connect(m_clear, &QAbstractButton::clicked, this, &ControlBar::clearRequested);
    connect(m_open, &QAbstractButton::clicked, this, &ControlBar::openRequested);
    connect(m_save, &QAbstractButton::clicked, this, &ControlBar::saveRequested);
    connect(m_export, &QAbstractButton::clicked, this, &ControlBar::exportRequested);
    m_undo->setEnabled(false);
}

void ControlBar::setPaused(bool paused)
{
    m_paused = paused;
    m_pause->setText(paused ? QStringLiteral("继续") : QStringLiteral("暂停"));
    m_pause->setGlyph(paused ? Glyph::Play : Glyph::Pause);
}

void ControlBar::setSpeed(double speed)
{
    m_speedSlow->setChecked(qFuzzyCompare(speed, 0.5));
    m_speedNormal->setChecked(qFuzzyCompare(speed, 1.0));
    m_speedFast->setChecked(qFuzzyCompare(speed, 2.0));
}

void ControlBar::setBrushRadius(int r)
{
    m_slider->blockSignals(true);
    m_slider->setValue(r);
    m_slider->blockSignals(false);
    m_sliderValue->setText(QString::number(r));
}

void ControlBar::setUndoEnabled(bool on)
{
    m_undo->setEnabled(on);
}

void ControlBar::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    GameArt::drawPanel(p, QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 13.0, false);
}
