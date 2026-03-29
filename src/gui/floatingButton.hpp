#pragma once

#include <QWidget>
#include <QPushButton>
#include <QPushButton>
#include <QMouseEvent>

class FloatingButton : public QWidget
{
    Q_OBJECT

    public:
        explicit FloatingButton(QWidget *parent = nullptr);

    signals:
        void clicked();

    protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

    private:
        QPushButton *button;
        QPoint dragPosition;
        bool dragging = false;
};
