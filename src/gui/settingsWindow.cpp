#include "settingsWindow.hpp"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QSettings>
#include <QApplication>
#include <QGroupBox>

SettingsWindow::SettingsWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("SmartTranslate Settings");
    resize(420,320);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    QSettings settings("SmartTranslate", "SmartTranslateApp");

    // --- Font Size ---
    QGroupBox *fontGroup = new QGroupBox("Translation Text");
    QHBoxLayout *fontLayout = new QHBoxLayout();

    QLabel *fontLabel = new QLabel("Font Size:");
    fontSizeSpin = new QSpinBox();
    fontSizeSpin->setRange(8, 72);
    fontSizeSpin->setValue(settings.value("fontSize", 14).toInt());

    fontLayout->addWidget(fontLabel);
    fontLayout->addWidget(fontSizeSpin);
    fontLayout->addStretch();
    fontGroup->setLayout(fontLayout);

    // --- Display Duration ---
    QGroupBox *durationGroup = new QGroupBox("Tooltip Duration ( per Word )");
    QHBoxLayout *durationLayout = new QHBoxLayout();

    QLabel *durationLabel = new QLabel("Miliseconds:");
    durationSpin = new QSpinBox();
    durationSpin->setRange(100, 5000);
    durationSpin->setValue(settings.value("duration", 600).toInt());

    neverHideCheck = new QCheckBox("Never hide");
    neverHideCheck->setChecked(settings.value("neverHide", false).toBool());

    durationLayout->addWidget(durationLabel);
    durationLayout->addWidget(durationSpin);
    durationLayout->addWidget(neverHideCheck);
    durationLayout->addStretch();
    durationGroup->setLayout(durationLayout);

    // --- Source Language ---
    QGroupBox *langGroup = new QGroupBox("Translation Source Language");
    QHBoxLayout *langLayout = new QHBoxLayout();

    QLabel *langLabel = new QLabel("Language Code:");
    sourceLangEdit = new QLineEdit();
    sourceLangEdit->setPlaceholderText("example: en, fa, de...");
    sourceLangEdit->setText(settings.value("sourceLang", "auto").toString());

    langLayout->addWidget(langLabel);
    langLayout->addWidget(sourceLangEdit);
    langGroup->setLayout(langLayout);

    // --- Buttons ---
    QHBoxLayout *buttonsLayout = new QHBoxLayout();

    QPushButton *saveBtn = new QPushButton("Save");
    QPushButton *cancelBtn = new QPushButton("Cancel");
    QPushButton *closeAppBtn = new QPushButton("Close Application");

    buttonsLayout->addStretch();
    buttonsLayout->addWidget(saveBtn);
    buttonsLayout->addWidget(cancelBtn);
    buttonsLayout->addWidget(closeAppBtn);

    mainLayout->addWidget(fontGroup);
    mainLayout->addWidget(durationGroup);
    mainLayout->addWidget(langGroup);
    mainLayout->addStretch();
    mainLayout->addLayout(buttonsLayout);

    // --- Connections ---
    connect(saveBtn, &QPushButton::clicked, this, &SettingsWindow::saveSettings);
    connect(cancelBtn, &QPushButton::clicked, this, &SettingsWindow::close);
    connect(closeAppBtn, &QPushButton::clicked, qApp, &QApplication::quit);
}

void SettingsWindow::saveSettings()
{
    QSettings settings("SmartTranslate", "SmartTranslateApp");

    settings.setValue("fontSize", fontSizeSpin->value());
    settings.setValue("duration", durationSpin->value());
    settings.setValue("neverHide", neverHideCheck->isChecked());
    settings.setValue("sourceLang", sourceLangEdit->text());

    settings.sync();

    close();
}
