#include "clipboardWatcher.hpp"
#include "app/application.hpp"

ClipboardWatcher::ClipboardWatcher(Translator& translator)
    : m_translator(translator)
{
    m_clipboard = QGuiApplication::clipboard();
    connect(m_clipboard, &QClipboard::dataChanged,
            this, &ClipboardWatcher::onClipboardChanged);
}

void ClipboardWatcher::onClipboardChanged()
{
    m_clipboard->blockSignals(true);

    QString text = m_clipboard->text();

    if (text.isEmpty()) {
        m_clipboard->blockSignals(false);
        return;
    }
    if(lastText == text.toStdString()) {
        m_clipboard->blockSignals(false);
        return;
    }
        
    QSettings settings("SmartTranslate", "SmartTranslateApp");
    std::string targetLang = settings.value("sourceLang", "auto").toString().toStdString();
    std::string rec = m_translator.translate(text.toStdString(), targetLang);
    
    lastText = rec;
    QPoint cursorPos = QCursor::pos();
    Application::instance().tooltip->showTextAt(QString::fromStdString(rec), cursorPos);
    // QMessageBox::information(nullptr, "Title", QString::fromStdString(rec));
    m_clipboard->blockSignals(false);
}