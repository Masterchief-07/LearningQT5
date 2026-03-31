# Qt5.15 and QML -- Complete Beginner Course

Welcome to the **Qt5.15 and QML Complete Teaching Course**. This course takes you from zero to proficient Qt developer through 15 progressive chapters, each with detailed explanations and working example projects.

## Who Is This Course For?

- C++ developers who want to build desktop applications with Qt
- Developers curious about QML and declarative UI programming
- Anyone who wants a structured, hands-on path through the Qt framework

## Prerequisites

- **C++ fundamentals**: classes, inheritance, pointers, templates, lambdas (C++11 or later)
- A computer running **Windows**, **macOS**, or **Linux**
- Basic comfort with a terminal / command line

## Setting Up Qt 5.15

1. **Download the Qt Online Installer** from [https://www.qt.io/download-qt-installer](https://www.qt.io/download-qt-installer).
2. Run the installer and sign in with a free Qt account.
3. In the component selection screen, expand **Qt 5.15.x** and check:
   - The compiler kit for your platform (e.g., MSVC 2019 64-bit on Windows, clang on macOS, gcc on Linux)
   - **Qt Quick** (included by default)
   - **Qt Network**, **Qt Concurrent** (for later chapters)
4. Make sure **Qt Creator** is selected under "Developer and Designer Tools".
5. Finish the installation.

### Verifying the Installation

Open a terminal and run:

```bash
qmake --version
```

You should see output similar to:

```
QMake version 3.1
Using Qt version 5.15.x in /path/to/Qt/5.15.x/compiler/lib
```

If `qmake` is not found, add `<Qt-install-dir>/5.15.x/<compiler>/bin` to your system `PATH`.

## Course Structure

| # | Chapter | Topics |
|---|---------|--------|
| 01 | [Introduction](Chapter_01_Introduction/) | What is Qt, architecture, first program |
| 02 | [QMake Build System](Chapter_02_QMake/) | .pro files, variables, subdirs, libraries |
| 03 | [Qt Core Fundamentals](Chapter_03_Qt_Core/) | QObject, signals & slots, properties, memory |
| 04 | [Widgets Basics](Chapter_04_Widgets_Basics/) | QMainWindow, common widgets, events |
| 05 | [Layouts and Dialogs](Chapter_05_Layouts_and_Dialogs/) | Layout managers, QDialog, built-in dialogs |
| 06 | [Model/View Programming](Chapter_06_Model_View/) | Models, views, delegates |
| 07 | [QML Basics](Chapter_07_QML_Basics/) | QML syntax, basic types, bindings |
| 08 | [QML Components](Chapter_08_QML_Components/) | Custom components, properties, signals |
| 09 | [QML Layouts & Positioners](Chapter_09_QML_Layouts_Positioners/) | Row, Column, anchors, Layouts module |
| 10 | [Qt Quick Controls 2](Chapter_10_QtQuick_Controls2/) | Controls, theming, customization |
| 11 | [C++ and QML Integration](Chapter_11_Cpp_QML_Integration/) | Context properties, registered types, models |
| 12 | [File I/O and Resources](Chapter_12_File_IO_Resources/) | QFile, QSettings, .qrc resource system |
| 13 | [Networking](Chapter_13_Networking/) | HTTP requests, JSON parsing |
| 14 | [Multithreading](Chapter_14_Multithreading/) | QThread, QtConcurrent, thread safety |
| 15 | [Deployment & Best Practices](Chapter_15_Deployment_BestPractices/) | Deploying apps, coding conventions, full app |

## How to Build the Examples

Every example is a self-contained project with a `.pro` file. To build and run any example:

```bash
cd Chapter_XX_Name/examples/01_example_name
qmake
make          # (or nmake / mingw32-make on Windows)
./example_name
```

Or open the `.pro` file directly in **Qt Creator** and click the green **Run** button.

## Conventions Used in This Course

- **Best Practice** sections highlight recommended patterns.
- Code comments explain *why*, not *what*.
- Each example compiles and runs independently -- no cross-chapter dependencies.
- All examples target **Qt 5.15** with **QMake**.

## License

This course material is provided for educational purposes. Feel free to use, modify, and share it.
