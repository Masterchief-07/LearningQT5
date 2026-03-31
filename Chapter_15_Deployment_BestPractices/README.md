# Chapter 15 — Deployment & Best Practices (Qt 5.15)

This **final chapter** ties the course together: how to **ship** Qt applications on major platforms, how to **organize** and **write** Qt code sustainably, **pitfalls** to avoid, and **where to learn** next. It assumes you have worked through **widgets**, **QML**, **models**, **networking**, **files**, and **threading** in earlier chapters.

---

## 1. Building for Release

### 1.1 `CONFIG += release` in `.pro`

In **qmake**, `CONFIG` selects build **flavors**:

| Setting | Typical use |
|--------|-------------|
| **`CONFIG += debug`** (often default) | Development: symbols, no aggressive optimization, extra checks. |
| **`CONFIG += release`** | Shipping: optimized code, smaller/faster binaries. |
| **`CONFIG += debug_and_release`** | Generates both variants (common on Windows with Qt Creator). |

You can set release explicitly:

```qmake
CONFIG += release
# or, to prefer release when both targets exist:
CONFIG -= debug
CONFIG += release
```

**Qt Creator:** Use the kit selector (Debug vs Release) or duplicate build configurations. The generated Makefile passes the matching `CONFIG` to qmake.

### 1.2 Debug vs release — what actually changes

- **Debug:** Larger binaries, **debug symbols** (`.pdb` on MSVC, DWARF on GCC/Clang), assertions and extra logging may remain enabled; **optimization** is usually low (`-O0` / `/Od`) so debugging matches source closely.
- **Release:** **Higher optimization** (`-O2`/`-O3` or `/O2`), **no** or **limited** debug info in the binary by default; behavior can differ slightly (e.g. unused variables removed, inlined functions).

Always **re-test** critical paths in a **release** build before shipping.

### 1.3 Stripping symbols

After linking, you can **strip** symbol tables from binaries to reduce size and obscure internal names (this is **not** a substitute for real security).

- **Linux:** `strip myapp`
- **macOS:** `strip myapp` (careful with code signing — strip **before** signing, or use consistent workflows)
- **Windows:** Often keep `.pdb` for crash reports but do not ship PDBs to end users unless you intend to; the `.exe` may still contain debug info depending on `/DEBUG` settings.

Qt Creator / MSVC: “Release” typically does not embed full debug info in the EXE when configured for production.

### 1.4 Optimization flags

qmake maps `CONFIG += release` to compiler-specific flags. You can tune further (only when you have a reason):

```qmake
# GCC/Clang example (use with care; test thoroughly)
QMAKE_CXXFLAGS_RELEASE += -O3
```

On **MSVC**, optimization is controlled via `/O2`, `/Ot`, etc., often via mkspecs or Creator’s project settings.

**Tip:** Profile first; **premature optimization** wastes time. For GUI apps, **I/O** and **algorithms** usually matter more than micro-flags.

---

## 2. Deploying on Windows

### 2.1 What `windeployqt` does

**`windeployqt`** is a Qt tool that inspects your application (and optional QML trees) and **copies** into the output folder:

- **Qt DLLs** your executable depends on (e.g. `Qt5Core.dll`, `Qt5Gui.dll`, `Qt5Widgets.dll`, `Qt5Quick.dll`, `Qt5Network.dll`, …).
- **Platform plugins** (e.g. `platforms/qwindows.dll` — **required** for any Qt GUI on Windows).
- **Image format plugins** (`imageformats/`), **icon engines**, **QML** imports and **Qt Quick** dependencies when applicable.
- Optionally **compiler runtimes** (MSVC redistributable) and **translations**.

Without **`platforms/qwindows.dll`**, a typical GUI app fails at startup with errors about **missing platform plugin** or **failed to load platform plugin "windows"**.

### 2.2 Step-by-step (widgets or Qt Quick)

1. **Build** your project in **Release** mode against the Qt version you will ship.
2. Locate **`yourapp.exe`** in the release build directory (e.g. `build-...-Release/release/yourapp.exe`).
3. Open **Qt 5.15.x** command prompt (or add Qt’s `bin` to `PATH`).
4. Run:

```text
cd path\to\folder\containing\yourapp.exe
windeployqt yourapp.exe
```

For **Qt Quick / QML** apps, point at your **QML** sources so **imports** are resolved:

```text
windeployqt yourapp.exe --qmldir C:\path\to\your\qml\folder
```

If QML is **only** in resources, you still often pass **`--qmldir`** to the **source** tree that mirrors your QML structure so the tool can scan `import` statements.

5. Copy the **entire** deployment folder (exe + Qt DLLs + `platforms` + plugins + `qml` if added) to a clean machine **without** Qt installed — verify it runs.

### 2.3 Useful `windeployqt` options

| Option | Purpose |
|--------|---------|
| **`--qmldir <dir>`** | Root directory of QML files to analyze for imports (essential for many Quick apps). |
| **`--no-translations`** | Skip copying `translations/*.qm` if you do not need Qt’s bundled translations. |
| **`--compiler-runtime`** | Include MSVC **VC++** runtime libraries when using Microsoft’s compiler (often needed on PCs without Visual C++ Redistributable). |
| **`--release`** | Force release-mode deployment assumptions (use with release builds). |

Run `windeployqt --help` for the full list for your Qt build.

### 2.4 Typical files you will see

Examples (exact set depends on modules):

- **Core / GUI / Widgets:** `Qt5Core.dll`, `Qt5Gui.dll`, `Qt5Widgets.dll`
- **Qt Quick:** `Qt5Qml.dll`, `Qt5Quick.dll`, `Qt5QuickControls2.dll`, …
- **Network:** `Qt5Network.dll`
- **Plugins:** `platforms/qwindows.dll`, `imageformats/qjpeg.dll`, etc.

Third-party DLLs (OpenSSL, your own libs) must be copied **manually** or by your installer.

### 2.5 Installers — Qt Installer Framework (brief)

The **[Qt Installer Framework](https://doc.qt.io/qtinstallerframework/)** (IFW) lets you build **offline/online** installers: license pages, component selection, start menu shortcuts, and file layout. For smaller projects, **ZIP + README**, **Inno Setup**, or **WiX** are also common. IFW shines when you ship **multiple Qt-based components** or need a **branded** maintenance tool.

---

## 3. Deploying on macOS — `macdeployqt`

**`macdeployqt`** bundles **Qt frameworks** into your **`.app`** and rewrites **rpaths** so the app runs on machines **without** a full Qt install.

Typical flow:

1. Build **Release** `.app`.
2. Run:

```text
macdeployqt MyApp.app -qmldir=/path/to/qml
```

Options may include **codesigning** hints and **DMG** creation depending on version. Always **codesign** and **notarize** (Apple’s requirements) for distribution outside the Mac App Store.

---

## 4. Deploying on Linux — `linuxdeployqt`, AppImage

**Linux** has many **distributions** and **library versions**. Tools help bundle dependencies:

- **`linuxdeployqt`** (third-party, [project site](https://github.com/probonopd/linuxdeployqt)) — similar idea to `windeployqt`: bundle Qt libs and plugins into an `AppDir` for **AppImage** or generic tarball.
- **AppImage** — single **executable** file users can `chmod +x` and run; pairs well with `linuxdeployqt` or **`linuxdeploy`** + **`appimagetool`**.

Also consider **distribution packages** (`.deb`/`.rpm`) or **Flatpak/Snap** for store-like distribution.

---

## 5. Static Linking

**Static linking** means **Qt** and your code are combined into **one binary** (no separate `Qt5Core.dll`).

**Pros**

- **Single file** deployment (simpler for small utilities).
- No **missing DLL** issues for Qt itself.

**Cons**

- **Much larger** binary; **link times** increase.
- **LGPL v3** (Qt’s open-source licensing): if you use Qt under LGPL and **statically** link, you typically must **comply** with LGPL obligations (e.g. **provide object files** or means to **relink** against a modified Qt). **This is legal/compliance territory** — read the **license** and **Qt licensing FAQ**; consult a lawyer for commercial products.
- **Security updates:** shared libraries can be patched system-wide; a static binary **embeds** Qt until you **rebuild** and **re-ship**.

Building static Qt requires a **static Qt build** from source or a prebuilt static kit; then `CONFIG += static` / static kit in Creator. Most **beginners** should prefer **shared Qt + `windeployqt`/`macdeployqt`**.

---

## 6. Project Organization Best Practices

### 6.1 Suggested folder layout

```
project/
  src/           # .cpp files
  include/       # public headers (for libraries)
  qml/           # .qml, grouped by feature
  resources/     # .qrc, images, fonts
  tests/         # unit tests, QTest, etc.
  project.pro    # or CMakeLists.txt
```

Not every app needs all folders; **consistency** matters more than dogma.

### 6.2 Naming conventions (common Qt/C++ style)

| Element | Convention | Example |
|---------|------------|---------|
| **Classes** | PascalCase / CamelCase | `ContactModel`, `MainWindow` |
| **Functions / methods** | camelCase | `addContact()`, `rowCount()` |
| **Member variables** | `m_` prefix | `m_contacts` |
| **Macros** | `SCREAMING_SNAKE_CASE` | `MYLIB_API` |
| **QML types / files** | PascalCase for types | `ContactForm.qml` → `ContactForm` |

Qt itself uses **mixed** historical styles in C++ API; **new code** in teams often follows **Qt Creator** defaults or a **written** style guide.

### 6.3 Header guards

Prevent **multiple inclusion**:

```cpp
#ifndef CONTACTMODEL_H
#define CONTACTMODEL_H
// ...
#endif
```

Or **`#pragma once`** (widely supported; not ISO C++ standard, but fine on MSVC/GCC/Clang for Qt work).

### 6.4 Forward declarations vs `#include` in headers

In **headers**, prefer **forward declarations** for pointers/references:

```cpp
class QModelIndex;  // instead of #include <QModelIndex> when only used as param/return
```

Include the **full** header in the **`.cpp`** where the type’s size or methods are needed. This **reduces** compile time and **coupling**.

### 6.5 PIMPL (pointer to implementation)

For **stable library APIs**, hide private members behind a **private** struct:

```cpp
class MyLib::Widget {
public:
    Widget();
    ~Widget();
private:
    class Private;
    QScopedPointer<Private> d;
};
```

**Benefits:** binary compatibility, faster recompiles when implementation changes. Optional for small apps; **valuable** for **shared libraries**.

### 6.6 One class per file pair

Prefer **`contactmodel.h` / `contactmodel.cpp`** for `ContactModel` — easier navigation, clearer ownership, parallel builds.

---

## 7. Qt 5.15 Coding Best Practices (Summary)

- **Signals/slots:** Use **pointer-to-member** syntax: `connect(a, &A::sig, b, &B::slot);` — compile-time checking, works with lambdas cleanly.
- **QML-exposed properties:** Use **`Q_PROPERTY(... NOTIFY ...)`** so QML **bindings** update when values change.
- **Memory:** Rely on **QObject parent-child** ownership; **`deleteLater()`** for `QObject`s in event-driven teardown; avoid **manual `delete`** on owned children.
- **Non-`QObject` heap objects:** **`QScopedPointer`** / **`std::unique_ptr`** for exclusive ownership.
- **Modern C++:** Use **`nullptr`**, **`auto`** when the type is obvious, **range-based `for`** where it improves clarity.
- **Strings:** **`QStringLiteral("...")`** for **compile-time** UTF-16 literals (avoid repeated allocations in hot paths).
- **Logging:** **`qCDebug(category)`** / **`QLoggingCategory`** for filterable logs instead of raw `qDebug()` everywhere.
- **UI thread:** **Never** block the **main thread**; use **async APIs**, **`QThread` + worker**, or **`QtConcurrent`** for heavy work.

---

## 8. Common Pitfalls

| Pitfall | Why it hurts | What to do |
|--------|----------------|------------|
| **Forgot `Q_OBJECT`** | Meta-object features (signals, slots, properties) **fail** or **link** errors. | Add **`Q_OBJECT`** in `private:` section; **re-run qmake** if MOC doesn’t run. |
| **`Q_PROPERTY` without `NOTIFY`** | QML **one-way** or **stale** bindings. | Add **`NOTIFY signalEmitted`** and **`emit`** when value changes. |
| **GUI from worker thread** | **Undefined behavior**, crashes, glitches. | **`moveToThread`**, **queued** connections, or **invokeMethod** to GUI thread. |
| **Files not in `.pro`** | **Undefined reference** / missing QML/resources. | Add **`SOURCES`**, **`HEADERS`**, **`RESOURCES`**, **`OTHER_FILES`** as needed; re-run qmake. |
| **Missing platform plugin** | App won’t start on a clean PC. | Run **`windeployqt`** / bundle **`platforms`** on all OSes. |
| **QML binding loops** | Infinite **re-evaluation**, UI freeze. | Break cycles with **`Binding`**, **`Qt.callLater`**, or **explicit updates** in C++. |
| **`QNetworkReply` not finished** | Leaks, stray callbacks. | Connect **`finished`**, then **`reply->deleteLater()`** (and handle **errors**). |

---

## 9. Where to Go from Here

- **Official docs:** [Qt 5.15 documentation](https://doc.qt.io/qt-5/) — start with **Qt Quick**, **Widgets**, **Networking**, **Multithreading** overviews.
- **Examples:** Qt ships **examples** and **demos** next to your install (`Examples/Qt-5.15.x`). Build and modify them.
- **Forum / community:** [Qt Forum](https://forum.qt.io/), Qt **mailing lists**, **Stack Overflow** (`qt` tag).
- **Books:** Search for **“Qt5”** / **“Qt6”** titles from recognized publishers; **Baldeshwinder Singh**’s *Introduction to Qt* style texts and **official Qt training** material are common entry points — pick one aligned with **widgets vs QML** focus.

---

## 10. Chapter example — `examples/01_complete_app`

The **Contact Manager** sample combines **C++** (`QAbstractListModel`, **`QSettings`** persistence) with **Qt Quick Controls 2** (toolbar, list, swipe, form popup). Build it in **Release**, run **`windeployqt`** (with **`--qmldir`** pointing at the project’s QML sources), and verify on a **clean** Windows VM or machine.

**Build**

```text
cd Chapter_15_Deployment_BestPractices/examples/01_complete_app
qmake complete_app.pro
nmake   # or mingw32-make / jom
```

Open **`complete_app.pro`** in Qt Creator, select a **Release** kit, build, run.

**Windows deployment (after a Release build)** — from the folder that contains `complete_app.exe`:

```text
windeployqt complete_app.exe --qmldir "C:\full\path\to\Chapter_15_Deployment_BestPractices\examples\01_complete_app" --release
```

Use your real path for `--qmldir` so bundled QML imports match the sources (even though this app loads UI from `qrc:`, `windeployqt` still uses `--qmldir` to discover `import` dependencies). Add **`--compiler-runtime`** if you use MSVC and target machines without the Visual C++ Redistributable.

This chapter concludes the **Qt 5.15 beginner track**. Apply **release builds**, **deployment tools**, and **consistent project habits** on your next real project — and keep the **documentation** and **examples** close at hand.
