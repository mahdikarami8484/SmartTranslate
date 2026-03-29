#include "floatingButton.hpp"

FloatingButton::FloatingButton(QWidget *parent)
    : QWidget(parent)
{
    setWindowFlags(
        Qt::FramelessWindowHint |
        Qt::WindowStaysOnTopHint |
        Qt::Tool
    );

    setAttribute(Qt::WA_TranslucentBackground);

    resize(50, 50);

    button = new QPushButton("ترجمه", this);
    button->setGeometry(0,0,50,50);
    button->setObjectName("floatingButton");
    button->installEventFilter(this);
    connect(button, &QPushButton::clicked, this, &FloatingButton::clicked);

    move(20, 200);
}

bool FloatingButton::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == button)
    {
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

    return QWidget::eventFilter(obj, event);
}

