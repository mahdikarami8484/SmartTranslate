# SmartTranslate

SmartTranslate is a Windows desktop translation assistant built with C++17 and Qt 6. It watches the system clipboard, sends copied text to a local Ollama model, and displays the translated result in a small floating tooltip near the mouse cursor.

The application is designed to stay out of the way: it runs without closing when its settings window is hidden, provides a draggable floating button for quick access to settings, and shows translations as overlay popups instead of replacing clipboard contents.

## Features

- Clipboard-based translation: copy text from any application and SmartTranslate translates it automatically.
- Local AI backend: uses Ollama through its HTTP API at `http://127.0.0.1:11434`.
- Floating translation tooltip: translated text appears near the current cursor position.
- Draggable floating button: click the `ترجمه` button to open the settings window.
- Configurable display: adjust tooltip font size, display duration per word, and persistent visibility.
- Qt resource styling: loads the bundled QSS stylesheet and Vazir font from `resources/resources.qrc`.
- Windows-native networking and clipboard support: uses WinHTTP and Windows clipboard APIs.
- Asynchronous logging utilities for debug builds.

## How It Works

1. `src/main.cpp` starts a Qt `QApplication`, loads the stylesheet and font, and starts the application singleton.
2. `Application` creates the Ollama client, translator, clipboard watcher, floating button, settings window, and tooltip.
3. `ClipboardWatcher` listens for `QClipboard::dataChanged` events.
4. When new text is copied, `Translator` builds a translation prompt and sends it to Ollama.
5. `Ollama` calls `/api/generate` using the hardcoded model `translategemma:4b`.
6. The translated text is shown in `FloatingTooltip` near the cursor.

## Requirements

- Windows 10 or newer.
- CMake 3.10 or newer.
- A C++17-capable compiler. The current CMake file is configured for MSVC and Qt installed at `D:/Qt/6.9.1/msvc2022_64`.
- Qt 6 with the `Core`, `Gui`, and `Widgets` components.
- Ollama running locally.
- The Ollama model used by the code: `translategemma:4b`.

## Ollama Setup

Install and start Ollama, then pull the model expected by the current code:

```powershell
ollama pull translategemma:4b
ollama serve
```

SmartTranslate expects the Ollama API to be available at:

```text
http://127.0.0.1:11434
```

If you want to use another Ollama host, port, or model, update the defaults in:

- `src/ai/ollama.hpp` for the base URL.
- `src/translation/translator.cpp` for the model name.

## Build Instructions

From the repository root:

```powershell
mkdir build
cd build
cmake ..
cmake --build .
```

The current `CMakeLists.txt` contains Windows-specific Qt paths and a post-build call to `windeployqt.exe`:

```cmake
set(CMAKE_PREFIX_PATH "D:/Qt/6.9.1/msvc2022_64")
```

If Qt is installed somewhere else, change `CMAKE_PREFIX_PATH` and the `windeployqt.exe` path before configuring the project.

## Running

After building, run the generated `SmartTranslate.exe` from the build output directory.

Typical usage:

1. Start Ollama and make sure `translategemma:4b` is available.
2. Launch `SmartTranslate.exe`.
3. Copy text from any application.
4. Wait for the floating tooltip to appear near your cursor with the translated result.
5. Click the floating `ترجمه` button to open settings.

## Settings

The settings window stores values using `QSettings` under the organization `SmartTranslate` and application `SmartTranslateApp`.

Available settings:

- Font Size: controls the tooltip text size.
- Tooltip Duration: controls how long the tooltip remains visible, calculated per word.
- Never hide: keeps the tooltip visible until it is closed manually.
- Language Code: passed to the translation prompt as the target language. Examples: `en`, `fa`, `de`, `fr`, `es`.

Note: the code currently names this setting `sourceLang`, but it is used as the translation target language in `Translator::translate`.

## Project Structure

```text
SmartTranslate/
|-- CMakeLists.txt
|-- README.md
|-- LICENSE
|-- resources/
|   |-- fonts/Vazir.ttf
|   |-- resources.qrc
|   `-- styles/styles.qss
`-- src/
    |-- ai/             # Ollama API client
    |-- app/            # Application singleton and object wiring
    |-- clipboard/      # Clipboard access and clipboard change watcher
    |-- gui/            # Floating button, tooltip, and settings window
    |-- logging/        # Async logger and circular buffer
    |-- network/        # WinHTTP-based HTTP client
    |-- translation/    # Translation prompt and model call
    `-- utils/          # Encoding and stylesheet helpers
```

## Important Implementation Notes

- This project is currently Windows-focused because it includes `Windows.h`, WinHTTP, and Windows clipboard APIs.
- The translation model is currently hardcoded as `translategemma:4b`.
- The default Ollama endpoint is hardcoded as `http://127.0.0.1:11434`.
- Clipboard text is read as Unicode and converted to UTF-8 before being sent to the translator.
- The tooltip is selectable with the mouse and includes close and drag controls.
- The application keeps running when windows are closed because `setQuitOnLastWindowClosed(false)` is enabled.

## Troubleshooting

- No translation appears: confirm Ollama is running and `ollama list` includes `translategemma:4b`.
- Build cannot find Qt: update `CMAKE_PREFIX_PATH` in `CMakeLists.txt` to your Qt installation path.
- `windeployqt.exe` fails: update the post-build command path in `CMakeLists.txt`.
- Tooltip disappears too quickly: increase `Tooltip Duration` or enable `Never hide` in settings.
- Translations are in the wrong language: set the language code in settings to the intended target language.

## Contributing

Contributions are welcome. If you want to contribute:

1. Fork the repository.
2. Create a focused branch for your change.
3. Keep changes small and easy to review.
4. Build and test the project before opening a pull request.
5. Describe what changed, why it changed, and how it was tested.

Good contribution areas include:

- Making the Ollama model and endpoint configurable from the UI.
- Renaming `sourceLang` to a clearer target-language setting.
- Improving error messages when Ollama is unavailable.
- Adding cross-platform networking and clipboard support.
- Adding automated tests for prompt generation, parsing, and settings behavior.
- Improving packaging and installation instructions.

## License

This project is licensed under the GNU General Public License, version 3.0. See the `LICENSE` file for the full license text.

In short, you may use, study, modify, and redistribute this project, but distributed modified versions must also remain under the GPL and include the corresponding source code as required by the license.
