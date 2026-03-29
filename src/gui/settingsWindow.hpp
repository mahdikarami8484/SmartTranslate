#pragma once

#include <QWidget>
#include <QSpinBox>
#include <QLineEdit>
#include <QCheckBox>

class SettingsWindow : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsWindow(QWidget *parent = nullptr);

private slots:
    void saveSettings();

private:
    QSpinBox *fontSizeSpin;
    QSpinBox *durationSpin;
    QCheckBox *neverHideCheck;
    QLineEdit *sourceLangEdit;
};
