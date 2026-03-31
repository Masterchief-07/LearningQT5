# Chapter 06 — Model/View Programming

This chapter introduces **Qt’s model/view architecture**: how to separate **data** from **widgets that display it**, and how **delegates** customize appearance and editing. You will use built-in models, subclass `QAbstractListModel` and `QAbstractTableModel`, connect **views**, and write a simple **custom delegate**. This foundation matters for large tables, trees, and later for **QML** lists where models are first-class citizens.

---

## 1. MVC vs Qt’s Model / View / Delegate

Classic **Model–View–Controller (MVC)** splits:

- **Model** — data and business rules  
- **View** — presentation  
- **Controller** — translates user input into model updates  

Qt’s widgets module uses a related but distinct split:

| Piece | Responsibility |
|--------|----------------|
| **Model** | Holds data; exposes a uniform API (`rowCount`, `data`, `setData`, …) |
| **View** | Renders model data; handles **navigation and selection**; asks the model what to show |
| **Delegate** | Paints each **cell** (or item) and provides **edit widgets** when the user edits |

There is **no separate controller class**. The **view** coordinates interaction: it queries the model, tells the delegate to paint or open an editor, and forwards edits back to the model via `setData()`.

**Diagram (conceptual):**

```text
                    ┌─────────────┐
                    │    View     │
                    │ (QListView, │
                    │ QTableView) │
                    └──────┬──────┘
                           │ reads rows/columns, roles
                           │ selection, keyboard/mouse
           ┌───────────────┼───────────────┐
           ▼               ▼               ▼
    ┌─────────────┐ ┌─────────────┐ ┌─────────────┐
    │   Model     │ │  Selection  │ │  Delegate   │
    │ (data API)  │ │   model     │ │ paint/edit  │
    └─────────────┘ └─────────────┘ └─────────────┘
           ▲                               │
           └────────── setData() ──────────┘
                 (after editing)
```

**Takeaway:** Think **model = data**, **view = which items and how they are selected**, **delegate = how each item looks and how it is edited**.

---

## 2. Pre-built Models

Qt ships models you can use without subclassing.

### `QStringListModel`

Wraps a `QStringList`. Ideal for **combo boxes** and **simple lists**.

```cpp
QStringListModel *model = new QStringListModel(QStringList()
    << "Apple" << "Banana" << "Cherry", this);
listView->setModel(model);

// Later:
model->setStringList(model->stringList() << "Date");
```

### `QStandardItemModel`

Stores a **table** or **tree** of `QStandardItem` instances. Good for **prototyping** and small UIs; for large or dynamic data, custom `QAbstract*` models scale better.

```cpp
QStandardItemModel *model = new QStandardItemModel(4, 2, this);
model->setHorizontalHeaderLabels(QStringList() << "Name" << "Value");
model->setItem(0, 0, new QStandardItem("Width"));
model->setItem(0, 1, new QStandardItem("800"));
tableView->setModel(model);
```

### `QFileSystemModel`

Drives **file pickers** and folder trees: exposes files and directories with columns (name, size, date, …).

```cpp
QFileSystemModel *fs = new QFileSystemModel(this);
fs->setRootPath(QDir::homePath());
treeView->setModel(fs);
treeView->setRootIndex(fs->index(fs->rootPath()));
```

---

## 3. Subclassing `QAbstractListModel`

`QAbstractListModel` is for **one-dimensional** lists (one column of items, conceptually). You implement at least:

- `rowCount(parent)` — for lists, `parent` is invalid; return `m_items.size()` (or `0` if `parent` is valid).
- `data(index, role)` — return a `QVariant` for the given **role** (see below).

Optional but important for **QML** `ListView`:

- `roleNames()` — maps `int` roles to byte array names used from QML (e.g. `"display"` → `Qt::DisplayRole`).

**Header labels** (e.g. row numbers in a table-style list):

- `headerData(section, orientation, role)`

### Item roles

The same logical item can expose **different representations** via **roles**:

| Role | Typical use |
|------|-------------|
| `Qt::DisplayRole` | Main text shown in the view |
| `Qt::DecorationRole` | Icon (`QIcon`, `QPixmap`, …) |
| `Qt::EditRole` | Value used when editing (often same as display, sometimes raw, e.g. number) |
| `Qt::ToolTipRole` | String for tooltips |
| `Qt::UserRole` | First custom role for app-specific data |

Example `data()` fragment:

```cpp
QVariant TodoModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_items.size())
        return QVariant();

    if (role == Qt::DisplayRole || role == Qt::EditRole)
        return m_items.at(index.row());

    return QVariant();
}
```

### `roleNames()` (QML bridge)

```cpp
QHash<int, QByteArray> TodoModel::roleNames() const
{
    QHash<int, QByteArray> roles = QAbstractListModel::roleNames();
    roles[Qt::DisplayRole] = "display";
    roles[Qt::EditRole] = "edit";
    return roles;
}
```

When rows are **inserted or removed**, call `beginInsertRows` / `endInsertRows` (or remove variants) so views update correctly.

---

## 4. Subclassing `QAbstractTableModel`

For **rows × columns** tables, subclass `QAbstractTableModel` and implement:

- `rowCount(parent)` — for tables, return row count when `parent` is invalid.
- `columnCount(parent)` — column count when `parent` is invalid.
- `data(index, role)` — `index.row()` and `index.column()` pick the cell.
- `headerData(section, orientation, role)` — column titles (`Qt::Horizontal`) or row labels (`Qt::Vertical`).

```cpp
int StudentModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_students.size();
}

int StudentModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return 3;
}

QVariant StudentModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_students.size())
        return QVariant();

    const Student &s = m_students.at(index.row());
    if (role == Qt::DisplayRole) {
        switch (index.column()) {
        case 0: return s.name;
        case 1: return s.age;
        case 2: return s.grade;
        }
    }
    return QVariant();
}
```

---

## 5. Views: `QListView`, `QTableView`, `QTreeView`

| View | Best for |
|------|----------|
| `QListView` | Lists (icons + text optional) |
| `QTableView` | Grids |
| `QTreeView` | Hierarchical models (`QAbstractItemModel` with tree structure) |

Attach a model with:

```cpp
view->setModel(myModel);
```

### Selection models

Each view uses a **`QItemSelectionModel`**: which items are selected, current item, and selection mode (`SingleSelection`, `ExtendedSelection`, …).

```cpp
QItemSelectionModel *sel = tableView->selectionModel();
connect(sel, &QItemSelectionModel::selectionChanged,
        this, &MyClass::onSelectionChanged);

QModelIndex current = tableView->currentIndex();
```

You can select programmatically with `selectionModel()->select(QItemSelection(...), flags)`.

---

## 6. Delegates: `QStyledItemDelegate`

Default painting and editing use **`QStyledItemDelegate`**, which respects **styles** and **themes**. Subclass it to:

- **`paint(painter, option, index)`** — custom drawing (progress bars, stars, thumbnails).
- **`sizeHint(option, index)`** — natural size for the cell.
- **`createEditor(parent, option, index)`** — return e.g. `QSpinBox` for numeric cells.
- **`setEditorData(editor, index)`** — copy model value into the editor (`Qt::EditRole`).
- **`setModelData(editor, model, index)`** — write editor value back with `model->setData(index, value, Qt::EditRole)`.

Minimal editor pattern:

```cpp
QWidget *MyDelegate::createEditor(QWidget *parent,
    const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    Q_UNUSED(option);
    QSpinBox *editor = new QSpinBox(parent);
    editor->setRange(0, 100);
    return editor;
}

void MyDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    int value = index.model()->data(index, Qt::EditRole).toInt();
    static_cast<QSpinBox *>(editor)->setValue(value);
}

void MyDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
    const QModelIndex &index) const
{
    int value = static_cast<QSpinBox *>(editor)->value();
    model->setData(index, value, Qt::EditRole);
}
```

Install on a view:

```cpp
tableView->setItemDelegate(new MyDelegate(tableView));
// Or only for one column:
tableView->setItemDelegateForColumn(2, new StarDelegate(tableView));
```

---

## 7. Editable Models: `flags()` and `setData()`

For in-place editing, the model must:

1. Return **`Qt::ItemIsEditable`** (with `Qt::ItemIsEnabled` and usually `Qt::ItemIsSelectable`) from `flags(index)`.
2. Implement **`setData(index, value, role)`** for `Qt::EditRole` (and optionally `Qt::DisplayRole`).
3. Emit **`dataChanged(topLeft, bottomRight, roles)`** after a successful update.

```cpp
Qt::ItemFlags TodoModel::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;
    return Qt::ItemIsEnabled | Qt::ItemIsSelectable | Qt::ItemIsEditable;
}

bool TodoModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (!index.isValid() || index.row() >= m_items.size())
        return false;

    if (role == Qt::EditRole) {
        QString text = value.toString();
        m_items[index.row()] = text;
        emit dataChanged(index, index, {Qt::DisplayRole, Qt::EditRole});
        return true;
    }
    return false;
}
```

If the delegate uses `Qt::EditRole` and the view commits, `setData` receives that role.

---

## 8. Best Practices

1. **Separate data from presentation** — Keep domain logic in the model (or separate services), not in the view. Views should not own your canonical data structures if you plan to reuse them.
2. **Use roles deliberately** — `DisplayRole` for what users see; `EditRole` for editor round-trip; custom `Qt::UserRole`+ for internal or QML-only payloads.
3. **Emit `dataChanged` when data updates** — Any change not covered by insert/remove/layout signals must notify views via `dataChanged` with the correct **role list** (Qt 5 supports role-specific updates).
4. **Prefer `QAbstractListModel` / `QAbstractTableModel`** for custom data — They match `QListView` / `QTableView` well and align with **QML** `ListView` / `TableView` when you expose models from C++.
5. **Batch inserts/removes** — Always pair `beginInsertRows`/`endInsertRows` (etc.) so views can optimize updates.
6. **Large tables** — Avoid `QStandardItemModel` with millions of cells; a thin `QAbstractTableModel` over your storage is more memory-friendly.

---

## Examples in This Chapter

| Example | Topic |
|---------|--------|
| `examples/01_list_model/` | `TodoModel` (`QAbstractListModel`), editable list, add/remove |
| `examples/02_table_model/` | `StudentModel` (`QAbstractTableModel`), `QTableView` |
| `examples/03_custom_delegate/` | `StarDelegate` — custom `paint()` / `sizeHint()` |

Build any example with:

```bash
cd Chapter_06_Model_View/examples/01_list_model
qmake list_model.pro
make   # or nmake / mingw32-make on Windows
```

Then run the generated executable from Qt Creator or the build directory.

---

## Summary

- Qt uses **model / view / delegate**; the **view** absorbs typical “controller” interaction.
- **Roles** multiplex several representations of one item.
- **Subclass** `QAbstractListModel` or `QAbstractTableModel` for custom data shapes.
- **Delegates** customize painting and editing per cell or column.
- **Editable** models need **`flags`**, **`setData`**, and **`dataChanged`**.
- This design scales to **QML** later: models you write here are the same abstraction QML views consume.

Next chapter: **QML basics** — declarative UI and bindings, building on the idea of models as data sources.
