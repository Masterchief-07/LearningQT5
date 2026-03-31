# Chapter 12 — File I/O and Resources (Qt 5.15)

This chapter covers how Qt reads and writes **files**, manages **directories** and **metadata**, stores **application settings**, and **embeds assets** into your executable with the **Qt Resource System** (`.qrc`). You will use **`QFile`**, **`QTextStream`**, **`QDataStream`**, **`QDir`**, **`QFileInfo`**, and **`QSettings`**, then bundle data and QML inside the binary so deployments do not depend on loose files on disk.

---

## 1. `QFile` — Opening, Reading, and Writing

**`QFile`** is a subclass of **`QIODevice`** that operates on paths in the filesystem (and can also wrap special paths such as **`:/`** resources; see §7).

### 1.1 Open modes

`QFile::open()` takes **`QIODevice::OpenModeFlag`** values (combined with `|`):

| Flag | Role |
|------|------|
| **`QIODevice::ReadOnly`** | Read existing data; write fails. |
| **`QIODevice::WriteOnly`** | Write; truncates or creates; read fails unless combined. |
| **`QIODevice::ReadWrite`** | Read and write. |
| **`QIODevice::Append`** | Writes go to the **end** of the file. |
| **`QIODevice::Truncate`** | On open for write, length becomes zero first. |
| **`QIODevice::Text`** | On Windows, end-of-line translation (`\r\n` ↔ `\n`) when used with text-oriented APIs. |

Typical text file (overwrite):

```cpp
QFile file(path);
if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    qWarning() << file.errorString();
    return;
}
```

### 1.2 Core API

- **`open()` / `close()`** — Begin and end access. `QFile` also closes in the destructor, but closing explicitly keeps intent clear when you reuse the object.
- **`readAll()`** — Returns **`QByteArray`** with the entire remaining content (watch memory on huge files).
- **`readLine()`** — Reads one line into **`QByteArray`** or **`char*` buffer** (binary-oriented; for Unicode text prefer **`QTextStream`** below).
- **`write(const char *data, qint64 len)`** / **`write(const QByteArray &)`** — Raw bytes.

### 1.3 Error handling

Always check **`open()`**’s return value. For diagnostics after a failure (or after some operations), use **`errorString()`**:

```cpp
QFile f("missing.txt");
if (!f.open(QIODevice::ReadOnly))
    qWarning() << "Open failed:" << f.errorString();
```

You can also query **`QFileDevice::FileError`** via **`error()`** when you need to branch on error kind.

---

## 2. `QTextStream` — Text-Mode I/O

**`QTextStream`** sits on top of a **`QIODevice`** (including **`QFile`**) or a **`QString`**. It provides **`operator<<`** and **`operator>>`** for human-readable text and handles **encoding** more safely than raw byte reads.

### 2.1 Writing and reading

```cpp
QFile outFile(path);
outFile.open(QIODevice::WriteOnly | QIODevice::Text);
QTextStream out(&outFile);
out.setCodec("UTF-8");
out << "Line 1" << Qt::endl;
out << "Value: " << 42 << "\n";
```

Reading line by line:

```cpp
QFile inFile(path);
inFile.open(QIODevice::ReadOnly | QIODevice::Text);
QTextStream in(&inFile);
in.setCodec("UTF-8");
while (!in.atEnd()) {
    const QString line = in.readLine();
    // process line
}
```

### 2.2 UTF-8 and `setCodec()`

On **Qt 5.15**, call **`setCodec("UTF-8")`** (or **`QTextCodec::codecForName("UTF-8")`**) so text is interpreted consistently across platforms. (Qt 6 replaces this with **`setEncoding(QStringConverter::Utf8)`**; the idea is the same.)

### 2.3 `endl` vs `"\n"`

- **`"\n"`** — Inserts a newline character. With **`QIODevice::Text`** on **`QFile`**, Qt may translate to **`CRLF`** on Windows when writing through the file layer.
- **`Qt::endl`** (or the **`endl`** manipulator on **`QTextStream`**) — Writes a newline and **flushes** the stream. Use sparingly in tight loops (flushing is slower); for bulk output, **`"\n"`** is often enough, with a final flush or close at the end.

---

## 3. `QDataStream` — Binary I/O

**`QDataStream`** serializes **binary** data in a **defined order** and **byte order** (Qt defaults to **big-endian** on the wire for cross-platform consistency). It knows how to read and write many **Qt types** (`QString`, `QList`, `QMap`, `QVariant`, etc.) when you stream them with **`<<`** and **`>>`**.

### 3.1 Versioning

Always set a **format version** matching how the data was written, so Qt can evolve serialization without breaking old files:

```cpp
QDataStream out(&file);
out.setVersion(QDataStream::Qt_5_15);

QDataStream in(&file);
in.setVersion(QDataStream::Qt_5_15);
```

Use the **same** version on read and write. For long-lived file formats, document the version in a file header or use **`QDataStream::Qt_5_15`** consistently within one application.

### 3.2 Structured data example

```cpp
QString name = "Ada";
int age = 20;
double grade = 93.5;

QDataStream out(&file);
out.setVersion(QDataStream::Qt_5_15);
out << name << age << grade;

// Reading back (same order, same types)
QDataStream in(&file);
in.setVersion(QDataStream::Qt_5_15);
in >> name >> age >> grade;
```

For **`QList<QString>`** or **`QMap<QString, int>`**, stream the whole container once both ends use the same stream version.

---

## 4. `QDir` — Directory Operations

**`QDir`** represents a path and offers directory-centric helpers.

| API | Purpose |
|-----|---------|
| **`exists()`** | Whether the directory path exists. |
| **`mkpath(relativeOrAbsolute)`** | Creates a directory tree (like `mkdir -p`). |
| **`entryList(filters, sort)`** | Names of files and subdirectories. |
| **`QDir::current()`** / **`QDir::home()`** / **`QDir::temp()`** | Well-known locations (static methods returning **`QDir`**). |

Filters (examples): **`QDir::Files`**, **`QDir::Dirs`**, **`QDir::NoDotAndDotDot`**. Sort flags include **`QDir::Name`**, **`QDir::Time`**, **`QDir::Size`**.

```cpp
QDir dir(QDir::tempPath());
const QStringList names = dir.entryList(QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
```

---

## 5. `QFileInfo` — File Metadata

**`QFileInfo`** wraps a path and answers questions without reading the whole file.

| API | Role |
|-----|------|
| **`fileName()`** | Base name with extension. |
| **`absoluteFilePath()`** | Full absolute path string. |
| **`suffix()`** | Extension after the last `.`. |
| **`size()`** | Length in bytes (if available). |
| **`created()`** / **`birthTime()`** | File creation metadata (platform-dependent; **`birthTime()`** preferred when both exist). |
| **`lastModified()`** | Last modification time. |
| **`isFile()`** / **`isDir()`** | Type checks. |
| **`exists()`** | Whether the path refers to something on disk. |

```cpp
QFileInfo info(path);
if (info.exists() && info.isFile()) {
    qDebug() << info.fileName() << info.suffix();
    qDebug() << info.absoluteFilePath() << info.size();
    qDebug() << "created:" << info.created() << "modified:" << info.lastModified();
}
```

---

## 6. `QSettings` — Application Configuration

**`QSettings`** stores **key–value** preferences in a **platform-appropriate** backing store:

- **Windows** — Registry (native format).
- **macOS** — Property list (`.plist`) domains.
- **Linux** — Often **INI-like** files under **`~/.config/...`** for the native format.

### 6.1 Basic use

```cpp
QSettings settings;
settings.setValue("window/width", 800);
settings.setValue("window/height", 600);

int w = settings.value("window/width", 640).toInt();
```

The second argument to **`value()`** is the **default** if the key is missing.

### 6.2 Groups

```cpp
settings.beginGroup("network");
settings.setValue("timeoutMs", 5000);
settings.endGroup();
```

### 6.3 Portable INI files

For a **single INI file** you ship or keep next to the app, use **`QSettings::IniFormat`** and an explicit path:

```cpp
const QString iniPath = QDir::homePath() + "/.config/MyApp/settings.ini";
QSettings settings(iniPath, QSettings::IniFormat);
```

This behaves the same across OSes (path aside), which helps tools and portable installs.

---

## 7. Qt Resource System (`.qrc`)

The **resource compiler (`rcc`)** turns a **`.qrc`** XML file into C++ (or a binary blob) linked into your executable. At runtime, files appear under the **`:/`** (and **`qrc:/`**) URL scheme—**no separate files** on disk for those assets.

### 7.1 Why embed?

- **Simple deployment** — Icons, QML, shaders, and small data ship inside the binary.
- **No accidental edits** — Users cannot trivially delete or rename bundled assets.
- **Fast path access** — Reading from resources avoids some filesystem variance (paths still look like paths).

Trade-off: changing an embedded asset requires **rebuilding** (or loading overrides from disk when you choose to support that).

### 7.2 `.qrc` XML shape

```xml
<RCC>
    <qresource prefix="/">
        <file>main.qml</file>
        <file>data/message.txt</file>
    </qresource>
</RCC>
```

- **`<qresource prefix="/">`** — Logical prefix; URL becomes **`qrc:/main.qml`**, **`qrc:/data/message.txt`** (equivalent **`:/`** form: **`:/main.qml`**, **`:/data/message.txt`**).

### 7.3 Adding to `.pro`

```pro
RESOURCES += resources.qrc
```

QMake invokes **`rcc`** automatically.

### 7.4 What to embed (images, QML, text, fonts)

Typical entries in **`<qresource>`**:

| Asset kind | `.qrc` entry | Typical access |
|------------|--------------|----------------|
| **QML / Qt Quick** | `<file>main.qml</file>` | `engine.load(QUrl("qrc:/main.qml"))` |
| **Images** | `<file>images/logo.png</file>` | QML: `Image { source: "qrc:/images/logo.png" }` |
| **Text / JSON** | `<file>data/config.json</file>` | C++: `QFile(":/data/config.json")`; QML: `XMLHttpRequest` + `qrc:/...` |
| **Fonts** | `<file>fonts/MyFont.ttf</file>` | After app start: `QFontDatabase::addApplicationFont(":/fonts/MyFont.ttf");` |

Keep the on-disk folder layout under your project directory; the **URL path** is **`prefix + alias or relative path`** from the XML.

### 7.5 Aliases

Map a disk path to a different **logical** resource path:

```xml
<file alias="msg.txt">data/message.txt</file>
```

Then open **`:/msg.txt`** regardless of the source folder layout. Use aliases when you want stable URLs after reorganizing files, or shorter paths in QML.

### 7.6 Compression

For large resources, Qt can store them **compressed** inside the resource bundle. In the `.qrc` file you can set attributes on **`<file>`** (see [Qt Resource Compiler](https://doc.qt.io/qt-5/rcc.html))—for example compression thresholds so **large** files are compressed and tiny ones stay uncompressed. Prefer this for **big** PNG/audio blobs; for small QML/text assets the win is usually negligible.

### 7.7 Access from C++ and QML

- **C++:** **`QFile file(":/data/message.txt");`** then open and read as usual.
- **QML engine:** **`engine.load(QUrl(QStringLiteral("qrc:/main.qml")));`**
- **QML content:** URLs such as **`"qrc:/images/logo.png"`** for **`Image { source: ... }`**, or **`Qt.resolvedUrl("qrc:/data/message.txt")`** with **`XMLHttpRequest`** for text.

---

## 8. Best Practices (Summary)

1. **Always** verify **`QFile::open()`** (and handle **`errorString()`**).
2. Use **`QTextStream`** for **text** and set **UTF-8** explicitly on Qt 5.15.
3. Use **`QDataStream`** for **binary** Qt-friendly data; **set and match** **`setVersion()`**.
4. Use **`QSettings`** for **user preferences**, not for large documents or blobs.
5. Use **`.qrc`** for **bundled** UI assets and small fixed data; use the filesystem for user documents and huge downloads.

---

## Examples in This Chapter

| Directory | What it demonstrates |
|-----------|----------------------|
| **`examples/01_file_operations/`** | `QTextStream`, `QDataStream`, `QDir`, `QFileInfo`, `QSettings` in a console program. |
| **`examples/02_resource_system/`** | `.qrc` embedding text + QML; reading **`:/data/message.txt`** in C++; loading QML and resource URLs from Qt Quick. |

Build any example with **`qmake`** then **`make`** (or **`mingw32-make`** / **`nmake`** on Windows), or open the `.pro` in **Qt Creator** and run.

---

## Further Reading

- [QFile](https://doc.qt.io/qt-5/qfile.html) — Qt 5 documentation  
- [QTextStream](https://doc.qt.io/qt-5/qtextstream.html)  
- [QDataStream](https://doc.qt.io/qt-5/qdatastream.html)  
- [The Qt Resource System](https://doc.qt.io/qt-5/resources.html)  
- [QSettings](https://doc.qt.io/qt-5/qsettings.html)
