#include "ui/CodexPage.h"

#include "app/ProfileStore.h"
#include "ui/GameWidgets.h"
#include "ui/Theme.h"

#include <QEnterEvent>
#include <QFrame>
#include <QSizePolicy>
#include <QFontMetrics>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLinearGradient>
#include <QPainter>
#include <QRadialGradient>
#include <QPainterPath>
#include <QPushButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>

namespace {

void drawElementSwatch(QPainter& p, const QRectF& r, Element e)
{
    const QPixmap icon = GameArt::elementIcon(e);
    if (!icon.isNull()) {
        p.save();
        p.setRenderHint(QPainter::SmoothPixmapTransform, true);
        p.drawPixmap(r.toRect(), icon);
        p.restore();
        return;
    }
    const QColor base = ElementRegistry::info(e).color;
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    QPainterPath clip;
    clip.addRoundedRect(r, 7, 7);
    p.setClipPath(clip);
    const int n = 4;
    const qreal cell = r.width() / n;
    for (int y = 0; y < n; ++y) {
        for (int x = 0; x < n; ++x) {
            const int seed = (x * 7 + y * 13 + x * y) % 4;
            QColor c = base;
            if (seed == 1) c = base.darker(115);
            else if (seed == 2) c = base.lighter(112);
            else if (seed == 3) c = base.darker(106);
            p.fillRect(QRectF(r.left() + x * cell, r.top() + y * cell, cell + 0.3, cell + 0.3), c);
        }
    }
    p.restore();
    p.setPen(QPen(Theme::alpha(base.lighter(135), 110), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(r.adjusted(0.5, 0.5, -0.5, -0.5), 7, 7);
}

} // namespace

CodexElementCard::CodexElementCard(Element e, QWidget* parent)
    : QAbstractButton(parent)
    , m_element(e)
{
    setFixedSize(206, 104);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::NoFocus);
}

void CodexElementCard::setSelected(bool on)
{
    m_selected = on;
    update();
}

void CodexElementCard::enterEvent(QEnterEvent* event)
{
    QAbstractButton::enterEvent(event);
    m_hover = true;
    update();
}

void CodexElementCard::leaveEvent(QEvent* event)
{
    QAbstractButton::leaveEvent(event);
    m_hover = false;
    update();
}

void CodexElementCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    const ElementInfo& info = ElementRegistry::info(m_element);
    GameArt::drawPanel(p, r, 13.0, false);

    if (m_selected) {
        p.setBrush(QColor(255, 214, 130, 18));
        p.setPen(QPen(QColor(255, 214, 130), 1.7));
        p.drawRoundedRect(r, 13, 13);
    } else if (m_hover) {
        p.setBrush(QColor(255, 255, 255, 9));
        p.setPen(QPen(QColor(255, 214, 130, 165), 1.3));
        p.drawRoundedRect(r, 13, 13);
    }

    drawElementSwatch(p, QRectF(14, 14, 40, 40), m_element);

    p.setPen(Theme::Text);
    p.setFont(Theme::display(17));
    p.drawText(QRectF(62, 11, 134, 26), Qt::AlignVCenter | Qt::AlignLeft, info.name);

    p.setPen(Theme::TextSub);
    p.setFont(Theme::font(11));
    p.drawText(QRectF(62, 38, 134, 18), Qt::AlignVCenter | Qt::AlignLeft, info.category);

    p.setPen(Qt::NoPen);
    p.setBrush(Theme::alpha(Theme::Accent, 180));
    p.drawEllipse(QPointF(18, 84), 2.1, 2.1);
    p.setPen(Theme::TextDim);
    p.setFont(Theme::font(11));
    p.drawText(QRectF(25, 74, 172, 18), Qt::AlignVCenter | Qt::AlignLeft,
               QStringLiteral("相关反应 %1 项").arg(info.reactions.size()));
}

CodexDetail::CodexDetail(QWidget* parent)
    : QWidget(parent)
{
    setFixedSize(360, 590);
}

void CodexDetail::setElement(Element e)
{
    m_element = e;
    update();
}

void CodexDetail::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    GameArt::drawPanel(p, QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 16.0, true);

    const ElementInfo& info = ElementRegistry::info(m_element);
    drawElementSwatch(p, QRectF(22, 22, 68, 68), m_element);

    GameArt::drawGoldText(p, QRectF(104, 22, 240, 36), info.name, Theme::display(27), Qt::AlignVCenter | Qt::AlignLeft);

    const QFontMetrics catFm(Theme::font(11));
    const QString cat = info.category;
    const int chipW = catFm.horizontalAdvance(cat) + 18;
    const QRectF chip(104, 60, chipW, 22);
    p.setPen(Qt::NoPen);
    p.setBrush(Theme::alpha(info.color, 44));
    p.drawRoundedRect(chip, 11, 11);
    p.setPen(QPen(Theme::alpha(info.color, 110), 1.0));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(chip, 11, 11);
    p.setPen(Theme::mix(info.color, Theme::Text, 0.5));
    p.setFont(Theme::font(11, true));
    p.drawText(chip, Qt::AlignCenter, cat);

    auto caption = [&p](const QString& text, qreal y) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::alpha(Theme::Accent, 190));
        p.drawEllipse(QPointF(25, y + 8), 2.2, 2.2);
        p.setPen(Theme::TextDim);
        p.setFont(Theme::font(11, false, 0.6));
        p.drawText(QRectF(33, y, 200, 16), Qt::AlignVCenter | Qt::AlignLeft, text);
    };

    QLinearGradient line(0, 0, width(), 0);
    line.setColorAt(0.0, QColor(240, 178, 74, 0));
    line.setColorAt(0.25, QColor(240, 178, 74, 90));
    line.setColorAt(0.5, QColor(255, 226, 160, 120));
    line.setColorAt(0.75, QColor(240, 178, 74, 90));
    line.setColorAt(1.0, QColor(240, 178, 74, 0));
    p.setPen(QPen(QBrush(line), 1.0));
    p.drawLine(QPointF(22, 108), QPointF(width() - 22, 108));

    caption(QStringLiteral("简介"), 116);

    const QFont bodyFont = Theme::font(13);
    const QFontMetrics fm(bodyFont);
    const int textW = width() - 44;
    const QRect bound = fm.boundingRect(QRect(22, 138, textW, 400), Qt::TextWordWrap, info.summary);
    p.setPen(Theme::TextSub);
    p.setFont(bodyFont);
    p.drawText(QRectF(22, 138, textW, bound.height() + 4), Qt::TextWordWrap | Qt::AlignLeft | Qt::AlignTop, info.summary);

    qreal y = 138 + bound.height() + 22;
    caption(QStringLiteral("相关反应"), y);
    y += 26;
    if (info.reactions.isEmpty()) {
        p.setFont(Theme::font(12));
        p.setPen(Theme::TextDim);
        p.drawText(QRectF(22, y, textW, 20), Qt::AlignVCenter | Qt::AlignLeft, QStringLiteral("暂无"));
    } else {
        p.setFont(Theme::font(12));
        for (const QString& ln : info.reactions) {
            p.setPen(Qt::NoPen);
            p.setBrush(Theme::Accent);
            p.drawEllipse(QPointF(27, y + 10), 2.4, 2.4);
            p.setPen(Theme::TextSub);
            p.drawText(QRectF(38, y, textW - 16, 20), Qt::AlignVCenter | Qt::AlignLeft, ln);
            y += 25;
        }
    }
}

ReactionCard::ReactionCard(const ReactionInfo& info, int index, QWidget* parent)
    : QWidget(parent)
    , m_info(info)
    , m_index(index)
{
    setFixedHeight(68);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

void ReactionCard::setDiscovered(bool on)
{
    m_discovered = on;
    update();
}

void ReactionCard::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRectF r = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
    GameArt::drawPanel(p, r, 13.0, false);
    if (m_discovered) {
        p.setBrush(QColor(95, 211, 160, 12));
        p.setPen(QPen(QColor(95, 211, 160, 125), 1.3));
        p.drawRoundedRect(r, 13, 13);
    }

    p.setPen(m_discovered ? QColor(255, 206, 122) : Theme::TextDim);
    p.setFont(Theme::mono(15, true));
    p.drawText(QRectF(18, 0, 36, height()), Qt::AlignVCenter | Qt::AlignLeft,
               QString::number(m_index + 1).rightJustified(2, QLatin1Char('0')));

    p.setPen(m_discovered ? Theme::Text : Theme::TextDim);
    p.setFont(Theme::font(14, true));
    p.drawText(QRectF(60, 10, width() - 120, 24), Qt::AlignVCenter | Qt::AlignLeft,
               m_discovered ? m_info.name : QStringLiteral("？？？"));

    p.setFont(Theme::font(11));
    p.setPen(m_discovered ? Theme::TextSub : Theme::TextDim);
    p.drawText(QRectF(60, 35, width() - 112, 20), Qt::AlignVCenter | Qt::AlignLeft,
               m_discovered ? m_info.description : QStringLiteral("尚未发现，到实验台上创造它"));

    const QPointF c(width() - 32.0, height() / 2.0);
    if (m_discovered) {
        p.setPen(Qt::NoPen);
        p.setBrush(Theme::Accent2);
        p.drawEllipse(c, 11.0, 11.0);
        GameArt::paintGlyph(p, Glyph::Check, QRectF(c.x() - 7, c.y() - 7, 14, 14), QColor(12, 18, 16));
    } else {
        p.setPen(QPen(Theme::TextDim, 1.3));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(c, 9.0, 9.0);
    }
}

CodexPage::CodexPage(QWidget* parent)
    : QWidget(parent)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(30, 20, 30, 16);
    root->setSpacing(0);

    auto* header = new QHBoxLayout();
    auto* titles = new QVBoxLayout();
    titles->setSpacing(2);
    auto* title = new QLabel(QStringLiteral("元素图鉴"), this);
    title->setFont(Theme::display(30));
    title->setStyleSheet(QStringLiteral("color:#F7DCA6;"));
    auto* sub = new QLabel(QStringLiteral("翻阅元素与反应，看看你已经发现了什么"), this);
    sub->setFont(Theme::font(13));
    sub->setStyleSheet(QStringLiteral("color:#9FB3A6;"));
    titles->addWidget(title);
    titles->addWidget(sub);
    header->addLayout(titles);
    header->addStretch(1);
    m_progress = new QLabel(QStringLiteral("反应发现 0 / 0"), this);
    m_progress->setFont(Theme::font(12, true));
    m_progress->setStyleSheet(QStringLiteral("color:#FFDFA0; background-color:#251F12; border:1px solid #5C4A26; border-radius:13px; padding:5px 14px;"));
    header->addWidget(m_progress, 0, Qt::AlignVCenter);
    root->addLayout(header);
    root->addSpacing(14);

    auto* tabs = new QHBoxLayout();
    tabs->setSpacing(8);
    m_tabElements = new GameButton(QStringLiteral("元素 · %1").arg(ElementRegistry::palette().size()),
                                   ButtonKind::Soft, Glyph::Flask, this);
    m_tabReactions = new GameButton(QStringLiteral("反应 · %1").arg(ElementRegistry::reactions().size()),
                                    ButtonKind::Soft, Glyph::Preset, this);
    for (GameButton* b : {m_tabElements, m_tabReactions}) {
        b->setCheckable(true);
        b->setFixedHeight(32);
        b->setMinimumWidth(122);
        b->setFont(Theme::font(12, true));
        tabs->addWidget(b);
    }
    tabs->addStretch(1);
    root->addLayout(tabs);
    root->addSpacing(12);

    m_stack = new QStackedWidget(this);

    auto* elementsPage = new QWidget(m_stack);
    auto* eLay = new QHBoxLayout(elementsPage);
    eLay->setContentsMargins(0, 0, 0, 0);
    eLay->setSpacing(18);
    auto* scroll = new QScrollArea(elementsPage);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet(QStringLiteral("QScrollArea { background: transparent; } QScrollArea > QWidget > QWidget { background: transparent; }"));
    auto* gridHost = new QWidget(scroll);
    auto* grid = new QGridLayout(gridHost);
    grid->setContentsMargins(0, 0, 8, 4);
    grid->setHorizontalSpacing(12);
    grid->setVerticalSpacing(12);
    grid->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    const QVector<Element>& pal = ElementRegistry::palette();
    for (int i = 0; i < pal.size(); ++i) {
        auto* card = new CodexElementCard(pal.at(i), gridHost);
        connect(card, &QAbstractButton::clicked, this, [this, card]() {
            m_selected = card->element();
            for (CodexElementCard* c : m_elementCards)
                c->setSelected(c->element() == m_selected);
            m_detail->setElement(m_selected);
        });
        grid->addWidget(card, i / 5, i % 5, Qt::AlignLeft | Qt::AlignTop);
        m_elementCards.append(card);
    }
    scroll->setWidget(gridHost);
    eLay->addWidget(scroll, 1);
    m_detail = new CodexDetail(elementsPage);
    m_detail->setElement(m_selected);
    eLay->addWidget(m_detail);
    m_stack->addWidget(elementsPage);

    auto* reactionsPage = new QWidget(m_stack);
    auto* rLay = new QGridLayout(reactionsPage);
    rLay->setContentsMargins(0, 0, 0, 4);
    rLay->setHorizontalSpacing(12);
    rLay->setVerticalSpacing(12);
    rLay->setAlignment(Qt::AlignTop);
    const QVector<ReactionInfo>& reacts = ElementRegistry::reactions();
    for (int i = 0; i < reacts.size(); ++i) {
        auto* card = new ReactionCard(reacts.at(i), i, reactionsPage);
        rLay->addWidget(card, i / 2, i % 2);
        m_reactionCards.append(card);
    }
    m_stack->addWidget(reactionsPage);
    root->addWidget(m_stack, 1);

    connect(m_tabElements, &QAbstractButton::clicked, this, [this]() { showElements(); });
    connect(m_tabReactions, &QAbstractButton::clicked, this, [this]() { showReactions(); });

    for (CodexElementCard* c : m_elementCards)
        c->setSelected(c->element() == m_selected);
    showElements();
}

void CodexPage::setContext(ProfileStore* profile)
{
    m_profile = profile;
    refresh();
}

void CodexPage::refresh()
{
    if (!m_profile)
        return;
    const int total = ElementRegistry::reactions().size();
    m_progress->setText(QStringLiteral("反应发现 %1 / %2").arg(m_profile->discoveredReactions()).arg(total));
    for (int i = 0; i < m_reactionCards.size(); ++i)
        m_reactionCards.at(i)->setDiscovered(m_profile->isReactionDiscovered(i));
}

void CodexPage::showElements()
{
    m_stack->setCurrentIndex(0);
    m_tabElements->setChecked(true);
    m_tabReactions->setChecked(false);
    m_tabElements->update();
    m_tabReactions->update();
}

void CodexPage::showReactions()
{
    m_stack->setCurrentIndex(1);
    m_tabElements->setChecked(false);
    m_tabReactions->setChecked(true);
    m_tabElements->update();
    m_tabReactions->update();
    refresh();
}
