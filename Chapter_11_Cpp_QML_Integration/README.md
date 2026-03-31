# Chapter 11 — C++ and QML Integration

This chapter connects everything you have learned about **QML** (declarative UI) with **C++** (types, logic, performance). Qt is designed so that QML and C++ cooperate: you choose where each piece of your application lives, and you wire them together with context properties, registered types, and models.

---

## 1. Why Integrate C++ with QML?

**QML** excels at fluid, animated user interfaces. You describe *what* the UI looks like and how it reacts to state with bindings and small snippets of JavaScript-style logic.

**C++** excels at:

- **Business rules** — validation, workflows, domain logic you want to keep out of QML.
- **Performance** — tight loops, image processing, parsing large files, integration with native libraries.
- **Reuse** — existing C++ code, third-party SDKs, and Qt modules that are easier to use from C++.
- **Type safety and tooling** — compile-time checks, debuggers, and static analysis on the core logic.

The usual split is: **QML for presentation and interaction**, **C++ for everything that must be robust, fast, or shared** across multiple UIs. You still use signals and slots across the boundary so the two layers stay loosely coupled.

**Takeaway:** Treat QML as your UI layer and C++ as your engine. Integrate them deliberately—this chapter shows the main patterns.

---

## 2. Loading QML from C++

A minimal Qt Quick application uses **`QGuiApplication`** (no widgets unless you mix toolkits) and **`QQmlApplicationEngine`**, which loads `.qml` files and instantiates the object tree.

```cpp
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
```

- **`engine.load(url)`** — parses the QML, creates the root objects, and runs the component. If loading fails (file missing, syntax error), **`rootObjects()`** may be empty.
- **`rootObjects()`** — returns the list of root `QObject*` instances created by the last successful load. For a typical `ApplicationWindow` or `Window` root, you often only check that the list is not empty.

Resources are usually embedded with a **`.qrc`** file so the path is `qrc:/main.qml` (see earlier chapters).

**Takeaway:** Always verify `rootObjects()` after `load()` in production code so you fail fast instead of running with no window.

---

## 3. Context Properties — Exposing a C++ `QObject` Globally

You can inject a C++ object into **every** QML file loaded by that engine under a chosen name using the **root QML context**:

```cpp
#include <QQmlContext>

Backend backend;
QQmlApplicationEngine engine;
engine.rootContext()->setContextProperty(QStringLiteral("backend"), &backend);
engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
```

In QML, `backend` behaves like a global object:

```qml
import QtQuick 2.15

Text {
    text: backend.userName
}
```

Anything **public on the `QObject`** that the meta-object system knows about is visible to QML:

- **`Q_PROPERTY`** — readable/writable with bindings when you provide **`NOTIFY`** for dependent properties.
- **Signals** — can be handled in QML with `onSignalName: { ... }`.
- **Public slots** — callable from QML.
- **`Q_INVOKABLE` methods** — callable from QML like functions (see section 5).

### Pros

- **Simple** — one line to expose an object.
- **Good for singletons** — application controller, settings bridge, session object.

### Cons

- **No QML type checking** — typos in property names fail at runtime.
- **Global scope** — every component can use `backend`; harder to see dependencies than with explicit types.
- **Lifetime** — the C++ object must **outlive** the engine’s use of it (stack in `main` is fine; be careful with heap and early deletion).

### Example: `main.cpp` wiring order

Create the C++ object **before** `load()`, register the context property, then load QML so bindings resolve immediately:

```cpp
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Backend backend;

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("backend"), &backend);
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
```

### Example: `Q_PROPERTY` with `READ`, `WRITE`, and `NOTIFY`

Readable and writable properties that QML can **bind to** must emit **`NOTIFY`** whenever the stored value changes (including from C++):

```cpp
class Backend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString userName READ userName WRITE setUserName NOTIFY userNameChanged)
    Q_PROPERTY(int counter READ counter NOTIFY counterChanged)

public:
    QString userName() const { return m_userName; }
    void setUserName(const QString &name)
    {
        if (m_userName == name)
            return;
        m_userName = name;
        emit userNameChanged();
    }

    int counter() const { return m_counter; }

signals:
    void userNameChanged();
    void counterChanged();

private:
    QString m_userName;
    int m_counter = 0;
};
```

Read-only properties (no `WRITE`) still need **`NOTIFY`** if QML should update when the value changes from C++.

### Example: reacting to C++ signals in QML

If `Backend` emits `void counterChanged();`, QML can run script on that signal:

```qml
Connections {
    target: backend
    function onCounterChanged() {
        console.log("Counter updated from C++")
    }
}
```

**Example project:** `examples/01_context_property/`

---

## 4. Registering QML Types — `qmlRegisterType`

For reusable, **instantiable** C++ types in QML, register them with a **URI** and **version**:

```cpp
#include <QtQml>

// Before engine.load():
qmlRegisterType<ColorMaker>("com.example", 1, 0, "ColorMaker");
```

QML then **imports** the module and uses the type like any other QML element:

```qml
import QtQuick 2.15
import com.example 1.0

ColorMaker {
    id: maker
    algorithm: ColorMaker.Linear
}
```

### Pros

- **Type-safe in tooling** — Qt Creator’s QML code model can resolve `ColorMaker` and enums.
- **Multiple instances** — each `ColorMaker { }` is its own object.
- **Clear ownership** — QML’s parent/child rules apply.

### Cons

- **Slightly more setup** — registration macro, headers included in `main.cpp`, rebuild when the API changes.

**Example project:** `examples/02_registered_type/`

---

## 5. `Q_INVOKABLE` Methods

Only **signals**, **slots**, and **`Q_INVOKABLE`** member functions are callable from QML on a C++ `QObject`. Ordinary public methods are **not** exposed automatically.

```cpp
class Backend : public QObject
{
    Q_OBJECT
public:
    Q_INVOKABLE void incrementCounter();
    Q_INVOKABLE QString getGreeting() const;
};
```

QML:

```qml
Button {
    onClicked: backend.incrementCounter()
}
Text {
    text: backend.getGreeting()
}
```

Use **`Q_INVOKABLE`** for operations that are logically “commands” or queries, especially when they are not slots. Parameters and return types must be types Qt can convert to/from `QVariant` (common Qt and primitive types work well).

### Slots vs `Q_INVOKABLE`

**Public slots** are also invokable from QML. Many teams use **`Q_INVOKABLE`** for “actions” that are not really slots in the Qt sense, and reserve **`slots:`** for cross-thread or traditional signal/slot connections. Either works from QML as long as the signature uses types QML can pass.

```cpp
public slots:
    void reset();

    Q_INVOKABLE void clearAll();
```

```qml
Button { onClicked: backend.reset() }
Button { onClicked: backend.clearAll() }
```

---

## 6. `Q_ENUM` — Exposing C++ Enums to QML

Declare an `enum` (or `enum class` with appropriate registration) inside your `QObject` subclass and mark it for the meta-object system:

```cpp
class ColorMaker : public QObject
{
    Q_OBJECT
public:
    enum Algorithm {
        Random,
        Linear,
        Gradient
    };
    Q_ENUM(Algorithm)

    Q_PROPERTY(Algorithm algorithm READ algorithm WRITE setAlgorithm NOTIFY algorithmChanged)
};
```

QML can then write:

```qml
algorithm: ColorMaker.Random
ComboBox {
    model: [
        { text: "Random", value: ColorMaker.Random },
        { text: "Linear", value: ColorMaker.Linear }
    ]
}
```

Without **`Q_ENUM`**, QML sees integers or opaque values and you lose readable names and tooling support.

---

## 7. `QAbstractListModel` for QML

Widgets often use **`QTableView`** with a model where **`data(index, column)`** maps **column index** to fields. In **QML `ListView`/`GridView`**, delegates usually bind to **named roles**, not column numbers.

You subclass **`QAbstractListModel`** and:

1. Define **role constants** (typically `Qt::UserRole + 1`, …).
2. Override **`roleNames()`** to map each role integer to a **string** (e.g. `"name"`, `"phone"`).
3. Implement **`rowCount()`** and **`data()`** for those roles.

```cpp
enum Roles {
    NameRole = Qt::UserRole + 1,
    PhoneRole,
    EmailRole
};

QHash<int, QByteArray> ContactModel::roleNames() const
{
    return {
        { NameRole, "name" },
        { PhoneRole, "phone" },
        { EmailRole, "email" }
    };
}
```

```cpp
QVariant ContactModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() < 0 || index.row() >= m_contacts.size())
        return QVariant();

    const Contact &c = m_contacts.at(index.row());
    switch (role) {
    case NameRole:  return c.name;
    case PhoneRole: return c.phone;
    case EmailRole: return c.email;
    default: return QVariant();
    }
}
```

QML delegate:

```qml
ListView {
    model: contactModel
    delegate: Column {
        Label { text: model.name }
        Label { text: model.phone }
    }
}
```

### Role-based (QML) vs column-based (widgets)

| Aspect | Widgets (`QTableView`) | QML (`ListView`) |
|--------|-------------------------|------------------|
| Typical access | Column index + `DisplayRole` | Named roles from `roleNames()` |
| Layout | Table columns | One delegate per row; you layout inside |
| Flexibility | Good for spreadsheets | Good for custom rows/cards |

When you **insert** or **remove** rows, call **`beginInsertRows`/`endInsertRows`** or **`beginRemoveRows`/`endRemoveRows`** so views update correctly.

### Example: appending a row

```cpp
void ContactModel::addContact(const QString &name, const QString &phone, const QString &email)
{
    const int row = m_contacts.size();
    beginInsertRows(QModelIndex(), row, row);
    m_contacts.append({ name, phone, email });
    endInsertRows();
}
```

### Example: removing by row index

```cpp
void ContactModel::removeContact(int index)
{
    if (index < 0 || index >= m_contacts.size())
        return;

    beginRemoveRows(QModelIndex(), index, index);
    m_contacts.removeAt(index);
    endRemoveRows();
}
```

### Example: `Q_INVOKABLE` mutators called from QML

```qml
Button {
    onClicked: contactModel.addContact(nameField.text, phoneField.text, emailField.text)
}
```

```qml
ToolButton {
    onClicked: contactModel.removeContact(index)
}
```

The delegate’s **`index`** is provided by `ListView` and matches the model row.

### `rowCount()` for list models

```cpp
int ContactModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_contacts.size();
}
```

For a **list** model, only the **invalid** parent (`QModelIndex()`) represents the root list; nested data would use valid parent indexes.

**Example project:** `examples/03_cpp_model_in_qml/`

---

## 8. Best Practices

1. **Prefer `qmlRegisterType` (or singleton registration)** for reusable components and models; use **context properties** mainly for **one app-wide object** (facade, settings, auth).
2. **Always provide `NOTIFY` signals** on `Q_PROPERTY` values that QML should bind to; without them, bindings do not update when C++ changes the value.
3. **Use `Q_ENUM`** for enumerations you expose to QML.
4. **Keep QML thin** — bindings and small event handlers; push heavy logic to C++.
5. **Match thread affinity** — QML runs on the GUI thread; update exposed objects on that thread unless you use **`Qt::QueuedConnection`** or move work to workers and marshal results back safely.
6. **Check `engine.rootObjects()`** after load in real applications.

### Anti-pattern: heavy work inside QML handlers

Avoid doing large loops, file I/O, or blocking calls inside QML `onClicked` handlers. Call a **`Q_INVOKABLE`** or slot on a C++ object (possibly using **`QtConcurrent`** or a worker thread) and reflect results via properties and signals.

### Anti-pattern: missing `NOTIFY`

```cpp
// Bad for QML bindings: QML will not refresh when m_value changes from C++
Q_PROPERTY(int value READ value /* no NOTIFY */)
```

```cpp
// Good: QML bindings update when value changes
Q_PROPERTY(int value READ value NOTIFY valueChanged)
```

---

## Examples in This Chapter

| Directory | Idea |
|-----------|------|
| `examples/01_context_property/` | `Backend` exposed as `backend`; properties and `Q_INVOKABLE` calls from QML. |
| `examples/02_registered_type/` | `ColorMaker` registered as `com.example` 1.0; enum, timer, `generateColor()`. |
| `examples/03_cpp_model_in_qml/` | `ContactModel` (`QAbstractListModel`) with add/remove from QML and `ListView`. |

### Build and run

```bash
cd Chapter_11_Cpp_QML_Integration/examples/01_context_property
qmake
nmake          # MSVC, or mingw32-make / make
```

Or open the `.pro` file in **Qt Creator** and run.

---

## Summary

- Load QML with **`QQmlApplicationEngine`** and **`load()`**; validate **`rootObjects()`**.
- **`setContextProperty`** exposes a single C++ object globally—simple, but untyped and everywhere.
- **`qmlRegisterType`** gives named, versioned QML types—better for reusable pieces.
- **`Q_INVOKABLE`** and **`Q_ENUM`** extend what QML can call and express.
- **`QAbstractListModel`** with **`roleNames()`** feeds **`ListView`** with **`model.roleName`** bindings.

You are now equipped to structure real Qt Quick applications with a clean split between UI and implementation.
