# Chapter 02 — QMake: Qt’s Build System (Qt 5.15)

This chapter introduces **qmake**, the build tool that ships with Qt 5.15 and drives many Qt projects through simple **`.pro`** project files. You will learn how `.pro` files are structured, how to organize multi-project builds, how static and shared libraries fit in, and how to build reliably on Windows and Unix-like systems—including **shadow builds** and reusable **`.pri`** snippets.

---

## 1. What Is QMake?

**QMake** is Qt’s own build-system generator. It does **not** compile your code by itself; it **reads** a project description (typically a `.pro` file) and **generates** platform-specific build files:

- On Linux and macOS, it usually produces **Makefiles** (`Makefile`, etc.).
- On Windows with Visual Studio, it can produce **Visual Studio project/solution** files when you run qmake with the right spec (for example `-spec win32-msvc`).
- With MinGW, it produces **Makefiles** that you build with `mingw32-make`.

**Workflow in one sentence:** you edit `.pro` → run `qmake` → run `make` (or `nmake`, `mingw32-make`, or build in Qt Creator).

The **`.pro`** file is the heart of the project: it lists sources, Qt modules, compiler flags, and install rules. QMake expands Qt-specific needs automatically (for example running **moc** on classes that use `Q_OBJECT`, **uic** on `.ui` files, and **rcc** on `.qrc` resources).

---

## 2. Why QMake (for Qt 5) vs CMake?

**CMake** is excellent and widely used; Qt 6 documentation pushes CMake heavily. For **Qt 5.15** beginners, qmake still has clear advantages:

| Topic | QMake | CMake |
|--------|--------|--------|
| **Integration with Qt 5** | Built in; same install as Qt; Qt Creator knows `.pro` natively | Works well but extra `find_package(Qt5 ...)` and target setup |
| **Syntax for small apps** | Often a dozen lines in one `.pro` | More boilerplate for targets, includes, and MOC |
| **Official Qt 5 “default”** | Historically the primary path for Qt 5 examples and wizards | Increasingly common in new material, but not the classic Qt 5 default |

**When qmake shines:** learning Qt 5, small to medium apps, teams that already use `.pro` files, and rapid prototyping inside Qt Creator.

**When CMake shines:** large polyglot codebases, non-Qt consumers of your build, or company standards that mandate CMake.

This course uses **qmake** so you understand Qt’s native project model before touching other generators.

---

## 3. Anatomy of a `.pro` File

A `.pro` file is a mix of **variable assignments** (`VAR = value`, `VAR += value`), **scopes** (`win32: { ... }`), and **functions** (`message()`, `include()`). Below are the variables you will see most often.

### 3.1 `TEMPLATE`

`TEMPLATE` selects **what** qmake is building:

| Value | Meaning |
|--------|--------|
| **`app`** | Executable application (default for many wizards). |
| **`lib`** | Library—static or shared depending on `CONFIG` (see §8). |
| **`subdirs`** | Meta-project: only lists subprojects under `SUBDIRS`; no single binary for the top `.pro`. |
| **`vcapp`** | Visual C++ application project (legacy/specialized; rare in new teaching material). |
| **`vclib`** | Visual C++ library project (same note as `vcapp`). |

Most day-to-day work uses **`app`**, **`lib`**, or **`subdirs`**.

### 3.2 `QT` — Adding and Removing Modules

`QT` lists **Qt modules** whose headers and libraries are linked into the target.

- **Add** a module: `QT += widgets network`
- **Remove** a module: `QT -= gui` (common for **console** programs that only need `QtCore`)

Typical module names (non-exhaustive):

- **`core`** — `QObject`, strings, containers, file I/O, threads (often implicit).
- **`gui`** — GUI basics without widgets (sometimes pulled in with widgets).
- **`widgets`** — `QWidget`, buttons, layouts, `QMainWindow`, etc.
- **`quick`**, **`qml`** — Qt Quick / QML.
- **`network`** — `QTcpSocket`, `QNetworkAccessManager`, etc.

If you use a class from a module, ensure that module is in `QT` (or you link manually—usually unnecessary for standard Qt modules).

### 3.3 `TARGET`

`TARGET` is the **base name** of the output (executable or library), **without** the platform suffix (`.exe`, `.dll`, `.so`, `.dylib`). Example: `TARGET = myapp` → `myapp.exe` on Windows, `myapp` on Linux.

### 3.4 `CONFIG`

`CONFIG` turns on **build and toolchain behaviors**. You **append** flags with `+=` and **remove** with `-=` when needed.

Common entries:

- **C++ standard:** `c++11`, `c++14`, `c++17` (Qt 5.15 supports requesting these where the compiler allows).
- **`console`** — Windows: build as a **console** app (shows a terminal); without it, GUI apps may not attach a console.
- **`release`** / **`debug`** — bias toward release or debug builds (often overridden by how you invoke qmake or Qt Creator’s kit).
- **`warn_on`** — enable sensible warnings (often default).
- **`staticlib`** — with `TEMPLATE = lib`, build a **static** library.
- **`shared`** or **`dll`** — build a **shared** library (see §8).
- **`ordered`** — with `TEMPLATE = subdirs`, build subprojects in **list order** (useful with dependencies; see §7).

macOS GUI apps sometimes use `CONFIG -= app_bundle` for a plain executable instead of an `.app` bundle—common in **console** examples.

### 3.5 `SOURCES`, `HEADERS`, `FORMS`, `RESOURCES`

| Variable | Role |
|----------|------|
| **`SOURCES`** | `.cpp` / `.c` implementation files. |
| **`HEADERS`** | `.h` / `.hpp` files (qmake runs **moc** when needed). |
| **`FORMS`** | Qt Designer `.ui` files (processed by **uic**). |
| **`RESOURCES`** | `.qrc` Qt resource files (processed by **rcc**). |

Use `+=` to append files as the project grows.

### 3.6 `INCLUDEPATH`, `LIBS`

- **`INCLUDEPATH`** — extra **include directories** for the compiler (`-I` on GCC/Clang, `/I` on MSVC).
- **`LIBS`** — extra **libraries** to link. Often looks like `-Lpath -lname` on Unix-style toolchains; on Windows with MSVC you may use explicit `.lib` paths. QMake can also absorb **pkg-config**-style usage in some setups.

When linking a **subproject** built in a sibling folder, the **library output directory** may differ between in-source and shadow builds—plan `DESTDIR` or relative paths accordingly (see §11 and best practices).

### 3.7 `DEFINES`

`DEFINES` adds **preprocessor macros** (`-DNAME` or `-DNAME=value`). Typical uses:

- Feature toggles: `DEFINES += USE_OPENSSL`
- **Export macros** for shared libraries: `DEFINES += MYLIB_LIBRARY` when **building** the library (see example `03_library_project`).

### 3.8 `DESTDIR`, `OBJECTS_DIR`, `MOC_DIR`, `UI_DIR`

These control **where files land**, which keeps trees clean—especially with shadow builds.

| Variable | Meaning |
|----------|--------|
| **`DESTDIR`** | Directory for the **final** binary or library. |
| **`OBJECTS_DIR`** | Where **object files** (`.o` / `.obj`) are placed. |
| **`MOC_DIR`** | Generated **moc** sources. |
| **`UI_DIR`** | Generated **uic** headers from `.ui` files. |

Setting these avoids cluttering your source tree with build artifacts when you build **inside** the source directory (still prefer shadow builds when you can).

### 3.9 `INSTALLS`

`INSTALLS` describes **install** rules: which files to copy and where when you run `make install` (or equivalent). You define **install set** variables and list them in `INSTALLS`.

Example pattern (conceptual):

```qmake
target.path = /usr/local/bin
INSTALLS += target
```

Paths are often made portable with `$$PREFIX` or `qmake` features; for learning, start with local `DESTDIR` and add `INSTALLS` when you package software.

---

## 4. QMake Functions

QMake provides **functions** for diagnostics and composition:

| Function | Role |
|----------|------|
| **`message(string)`** | Prints a message when qmake runs (useful for debugging `.pro` logic). |
| **`error(string)`** | Stops qmake and reports an error—use when a required condition fails. |
| **`exists(path)`** | Returns true if a path exists—often used in `!exists(...): error(...)`. |
| **`include(file)`** | Pulls in another `.pro` or **`.pri`** file (see §9). |
| **`system(command)`** | Runs a shell command during qmake (use sparingly—hurts portability). |

**Teaching tip:** prefer **`include()`** and variables over **`system()`** so projects stay reproducible on all platforms.

---

## 5. Conditional and Scope Syntax

Scopes restrict settings to **platforms** or **configurations**:

```qmake
win32: {
    LIBS += -lws2_32
}

unix:!macx: {
    # Linux, BSD, etc. — not macOS
}

macx: {
    # macOS-specific
}

debug: {
    DEFINES += DEBUG_BUILD
}

release: {
    DEFINES += NDEBUG
}
```

**Meaning:**

- **`win32`**, **`unix`**, **`macx`** — rough platform families (Windows vs Unix-like vs macOS).
- **`debug`** / **`release`** — active when qmake was configured for that build type.

You can **negate** with `!` and **combine** with `:` (AND). Complex conditions belong in a `.pri` to keep the main `.pro` readable.

---

## 6. `CONFIG += ordered` and `CONFIG += c++17`

- **`CONFIG += c++17`** — asks the toolchain for C++17 (where supported). Qt 5.15 works well with C++17 for many projects; match your team’s compiler baseline.

- **`CONFIG += ordered`** — with **`TEMPLATE = subdirs`**, builds **`SUBDIRS` in order** as listed. This pairs with explicit dependencies:

```qmake
SUBDIRS = utils app
app.depends = utils
```

`ordered` helps when `depends` alone is not enough for your qmake version or layout. Check Qt 5.15 docs for subtle interactions with parallel makes.

---

## 7. `TEMPLATE = subdirs` and `SUBDIRS`

A **subdirs** project is a **container**: each entry in **`SUBDIRS`** is typically a **subdirectory** containing its own `.pro` (default name matches the folder, e.g. `utils/utils.pro`).

- **`SUBDIRS`** — list of subprojects.
- **`subdirname.depends = other`** — build **order**: `app` waits for `utils`.

This chapter’s **`02_subdirs_project`** example builds a **static** `utils` library first, then a **console** `app` that links it.

**Note:** linking with `-L../utils -lutils` assumes the **static library** ends up where the linker looks (same directory or `DESTDIR`). If linking fails after a shadow build, point `LIBS` at the **actual** build output path or set **`DESTDIR`** consistently—see best practices below.

---

## 8. Static vs Shared Libraries (`TEMPLATE = lib`)

| Goal | Typical settings |
|------|------------------|
| **Static library** | `TEMPLATE = lib` and `CONFIG += staticlib` |
| **Shared library (DLL / .so)** | `TEMPLATE = lib` and `CONFIG += shared` (or `dll` on Windows-style setups) |

**Static linking:** the library’s object code is **copied into** the final executable. Simpler deployment for that lib; larger executable.

**Shared linking:** the executable loads the **DLL/.so** at runtime. You must ship the shared library (and on Windows often place it where the loader finds it).

**Export headers:** shared libraries on Windows need **`Q_DECL_EXPORT`** / **`Q_DECL_IMPORT`** (wrapped as `MYLIB_EXPORT` in the course examples) so symbols are visible across the DLL boundary.

---

## 9. `.pri` Files (Project Include Files)

A **`.pri`** (project include) file holds **snippets** of qmake variables and scopes. The main `.pro` pulls it in with:

```qmake
include(../common_flags.pri)
```

**Use `.pri` for:**

- Shared compiler flags and `DEFINES` across apps and libs.
- Common `INCLUDEPATH` for internal SDKs.
- Repeated platform blocks (`win32: { ... }` in one place).

This keeps each `.pro` short and avoids copy-paste drift.

---

## 10. Running QMake and Building

**Typical command line (Makefile generators):**

1. `qmake path/to/project.pro` — generates Makefiles in the **current directory** (or use `-o` as needed).
2. **`make`** on Linux/macOS.
3. On Windows:
   - **MinGW:** `mingw32-make` (or `make` if in PATH).
   - **MSVC:** `nmake` after opening the correct **Developer Command Prompt**, or use the generated `.vcxproj` in Visual Studio.

**Qt Creator** runs these steps for you when you press **Build**.

**Tips:**

- If you change `.pro` heavily, re-run qmake (Qt Creator: *Build* → *Run qmake*).
- Clean rebuilds fix many “stale generated file” issues after renaming classes or moving `.ui`/`.qrc` files.

---

## 11. Shadow Builds (Out-of-Source Builds)

A **shadow build** means: **source** lives in one tree; **generated** Makefiles and objects live in a **separate** build directory.

**Why:**

- Keeps **git status** clean (ignore the build dir).
- Allows **multiple** configurations (debug/release, different kits) side by side.

**How (conceptual):**

```text
mkdir build && cd build
qmake ../path/to/project.pro
make
```

Paths in `.pro` files that assume “current dir = source dir” may need adjustment; prefer **`$$PWD`**, **`$$OUT_PWD`**, or **`DESTDIR`** for robustness.

---

## 12. Best Practices

1. **Keep `.pro` files focused** — one logical target per `.pro`; use **`subdirs`** for apps + libs.
2. **Reuse `.pri`** for flags and paths shared across targets.
3. **Set `DESTDIR` / `OBJECTS_DIR` / `MOC_DIR` / `UI_DIR`** to keep outputs predictable—especially in teams and CI.
4. **Avoid `system()`** in `.pro` unless there is no alternative; it breaks cross-platform builds easily.
5. **Document link paths** — when subprojects link each other, align **`LIBS`** with where qmake places the `.a` / `.lib` / `.dll` (shadow vs in-source).
6. **Version-control** `.pro`, `.pri`, sources, and `.qrc`/`.ui`; **do not** commit generated `Makefile` unless your team explicitly requires it.
7. **Prefer `QT +=`** for Qt modules over manual `LIBS` for Qt itself—qmake wires include paths and platform quirks correctly.

---

## Examples in This Chapter

| Folder | What it demonstrates |
|--------|----------------------|
| **`examples/01_basic_project`** | Minimal **widgets** app: `.pro` + `main.cpp`. |
| **`examples/02_subdirs_project`** | **`TEMPLATE = subdirs`**, static **`utils`** lib, **`app.depends`**, console app linking `-lutils`. |
| **`examples/03_library_project`** | **Shared** library with **`MYLIB_EXPORT`**, separate **`app`** consumer. |

### Building the examples (quick reference)

From an **empty build folder** next to the example (shadow build recommended):

```bash
qmake ../path/to/example.pro
make        # or mingw32-make / nmake on Windows
```

Adjust paths for your Qt installation’s `qmake` (or use Qt Creator: *Open Project* on the `.pro` file).

---

## Chapter summary

- **QMake** reads **`.pro`** files and generates Makefiles or IDE projects.
- **Variables** like **`TEMPLATE`**, **`QT`**, **`TARGET`**, **`CONFIG`**, **`SOURCES`**, **`LIBS`**, and **`DESTDIR`** describe your product.
- **Scopes** (`win32:`, `debug:`) and **functions** (`include`, `message`, `error`) keep logic maintainable.
- **`subdirs`** + **`SUBDIRS`** + **`depends`** organize multi-target workspaces.
- **Static** vs **shared** libraries are controlled mainly by **`CONFIG`** with **`TEMPLATE = lib`**.
- **`.pri`** files share settings; **shadow builds** keep sources clean.

You are now ready to read and write real Qt 5.15 projects with qmake—and to open the examples in Qt Creator and build them on your kit.
