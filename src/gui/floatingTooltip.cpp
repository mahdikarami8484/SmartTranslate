#include "floatingTooltip.hpp"
#include "logging/logger.hpp"

using namespace Logging;

FloatingTooltip::FloatingTooltip(QWidget *parent)
    : QWidget(parent)
{
    setObjectName("floatingTooltip");

    setWindowFlags(
        Qt::Tool |
        Qt::Popup |
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint |
        Qt::BypassWindowManagerHint |
        Qt::X11BypassWindowManagerHint
    );

    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_StyledBackground, true);
    
    settings = new QSettings("SmartTranslate", "SmartTranslateApp");


    m_label = new QLabel(this);
    m_label->setObjectName("tooltipLabel");
    m_label->setTextInteractionFlags(Qt::TextSelectableByMouse);

    QPushButton *closeBtn = new QPushButton("✕", this);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setFixedSize(24, 24);
    closeBtn->setStyleSheet(
        "QPushButton { border: none; font-weight: bold; color: #888; }"
        "QPushButton:hover { color: red; }"
    );
    connect(closeBtn, &QPushButton::clicked, this, &FloatingTooltip::hide);

    dragButton = new QPushButton("⋮⋮⋮", this);
    dragButton->setCursor(Qt::PointingHandCursor);
    dragButton->setFixedSize(24, 24);
    dragButton->setStyleSheet(
        "QPushButton { border: none; font-weight: bold; color: #888; }"
        "QPushButton:hover { color: red; }"
    );
    dragButton->installEventFilter(this);

    auto* btnLayout = new QVBoxLayout();
    btnLayout->addWidget(closeBtn);
    btnLayout->addWidget(dragButton);
    btnLayout->addStretch();

    container = new QFrame(this);
    container->setObjectName("floatingTooltip");
    container->installEventFilter(this);
    container->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);


    auto* containerLayout = new QHBoxLayout(container);
    containerLayout->setContentsMargins(12, 12, 12, 12);
    containerLayout->addWidget(m_label);
    containerLayout->addLayout(btnLayout);

    auto* mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(container);

    m_hideTimer = new QTimer(this);
    connect(m_hideTimer, &QTimer::timeout, this, &FloatingTooltip::hide);
}

void FloatingTooltip::showTextAt(const QString &text, const QPoint &screenPos)
{
    hide();

    QFontMetrics fm(m_label->font());
    const int maxWidth = 420;
    QString wrapped;
    QStringList words = text.split(' ');
    QString line;

    for (const QString &word : words)
    {
        QString test = line.isEmpty() ? word : line + ' ' + word;
        if (fm.horizontalAdvance(test) > maxWidth) {
            wrapped += line + '\n';
            line = word;
        } else {
            line = test;
        }
    }
    wrapped += line;

    m_label->setText(wrapped);
    QFont font;
    font.setFamily(m_label->font().family());
    int fontSize = settings->value("fontSize", 14).toInt();
    font.setPointSize(fontSize);
    m_label->setFont(font);

    m_label->adjustSize();
    container->adjustSize();
    adjustSize();

    move(screenPos + QPoint(20, 20));
    show();
    raise();
    activateWindow();
    setFocus();

    int wordsCount = words.size();
    int duration = settings->value("duration", 600).toInt();
    bool neverHide = settings->value("neverHide", false).toBool();
    if(neverHide) return;
    m_hideTimer->start(qMax(1500, wordsCount * duration));
}

bool FloatingTooltip::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == container && event->type() == QEvent::WindowDeactivate) {
        hide();
    }
    if(watched == dragButton) {
        if (event->type() == QEvent::MouseButtonPress)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);

            if (mouseEvent->button() == Qt::LeftButton)
            {
                dragging = true;
                dragPosition = mouseEvent->globalPosition().toPoint() - frameGeometry().topLeft();
            }
        }

        if (event->type() == QEvent::MouseMove && dragging)
        {
            QMouseEvent *mouseEvent = static_cast<QMouseEvent*>(event);
            move(mouseEvent->globalPosition().toPoint() - dragPosition);
        }

        if (event->type() == QEvent::MouseButtonRelease)
        {
            dragging = false;
        }
    }
    

    return QWidget::eventFilter(watched, event);
}
