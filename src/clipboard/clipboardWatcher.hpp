#pragma once

#include <QObject>
#include <QClipboard>
class Application;
#include <QGuiApplication>
#include <QMessageBox>
#include <QTimer>
#include "translation/translator.hpp"

class ClipboardWatcher : public QObject {

    Q_OBJECT
    public:
    explicit ClipboardWatcher(Translator& translator);

    private slots:
    void onClipboardChanged();

    private:
    QClipboard* m_clipboard;
    Translator& m_translator;
    std::string lastText = "";
};