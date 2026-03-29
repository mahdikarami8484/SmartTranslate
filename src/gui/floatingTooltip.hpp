#pragma once
#include <QWidget>
#include <QLabel>
#include <QTimer>
#include <QVBoxLayout>
#include <QMouseEvent>
#include <QApplication>
#include <QPushButton>
#include <QSettings>

class FloatingTooltip : public QWidget
{
    Q_OBJECT

public:
    explicit FloatingTooltip(QWidget* parent = nullptr);

    void showTextAt(const QString& text, const QPoint& screenPos);

private:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    QSettings* settings;
    QLabel* m_label;
    QPushButton* dragButton;
    QTimer* m_hideTimer;
    QPoint dragPosition;
    QFrame* container;
    bool dragging = false;
};
