# Chapter 13 — Networking (Qt 5.15)

This chapter introduces **Qt Network**: HTTP and HTTPS clients, **`QNetworkAccessManager`**, requests and replies, and **JSON** parsing with **`QJsonDocument`**. You will fetch data from REST-style APIs, send POST bodies, and handle errors and SSL in a safe, Qt-idiomatic way.

---

## 1. Qt Network Module

Networking lives in the **Qt Network** module. Add it to your **`.pro`** file so **qmake** links the right libraries and **MOC** sees the headers when needed:

```pro
QT += core network
QT -= gui          # console tools often omit gui
```

Include types from **`QtNetwork`** (and **`QtCore`** for **`QUrl`**, **`QByteArray`**, etc.):

```cpp
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkReply>
```

**Best practice:** One **`QNetworkAccessManager`** per logical scope (often **one per application** or **one per long-lived service object**). The manager holds connection state, cookies, and proxy settings; creating dozens of managers wastes resources and splits that state.

---

## 2. `QNetworkAccessManager` — Central Entry Point

**`QNetworkAccessManager`** (**QNAM**) is the main class for **HTTP**, **HTTPS**, and **FTP** (and related operations). You do **not** open sockets by hand for typical REST calls—you build a **`QNetworkRequest`**, call **`get()`**, **`post()`**, **`put()`**, or **`deleteResource()`**, and receive a **`QNetworkReply`**.

Typical ownership pattern:

```cpp
class ApiClient : public QObject
{
    Q_OBJECT
public:
    explicit ApiClient(QObject *parent = nullptr)
        : QObject(parent)
        , m_nam(new QNetworkAccessManager(this))  // child of this
    {}

private:
    QNetworkAccessManager *m_nam;
};
```

The manager emits **`authenticationRequired`**, **`proxyAuthenticationRequired`**, and **`networkAccessibleChanged`** when relevant; most beginner apps only connect to each reply’s **`finished`** signal.

---

## 3. `QNetworkRequest` — URL and Headers

**`QNetworkRequest`** describes **what** to fetch: a **URL**, optional **headers**, redirect policy, SSL configuration, and more.

| API | Role |
|-----|------|
| **`setUrl(const QUrl &)`** | Target (**`https://...`**). Use **`QUrl`** so encoding and schemes are handled consistently. |
| **`setHeader(QNetworkRequest::KnownHeaders, QVariant)`** | Typed headers (e.g. **`ContentTypeHeader`**, **`UserAgentHeader`**). |
| **`setRawHeader(QByteArray, QByteArray)`** | Arbitrary header name/value as raw bytes (must match HTTP token rules). |

Example:

```cpp
QNetworkRequest request(QUrl(QStringLiteral("https://api.example.com/v1/items")));
request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("MyApp/1.0"));
request.setRawHeader("X-API-Key", apiKey.toUtf8());
```

**`QUrl`** tips:

- Prefer **`QStringLiteral("https://...")`** or **`QUrl::fromUserInput()`** for user-typed URLs.
- Call **`QUrl::isValid()`** before sending if the URL comes from untrusted input.

---

## 4. `QNetworkReply` — Response and Streaming

**`QNetworkReply`** is a **`QIODevice`** subclass returned by the manager’s **`get()`** / **`post()`** / **`put()`** / **`deleteResource()`**. It is **asynchronous**: the HTTP transaction continues while your event loop runs.

Important **signals**:

| Signal | When it fires |
|--------|----------------|
| **`finished()`** | Transfer finished (success or failure—always check **`error()`**). |
| **`readyRead()`** | New bytes available (optional; for large bodies you may read incrementally). |
| **`error(QNetworkReply::NetworkError)`** | Deprecated in favor of **`errorOccurred`** in Qt 5.15; still seen in older samples. |
| **`sslErrors(const QList<QSslError> &)`** | SSL handshake or certificate issues (HTTPS). |

Useful methods:

- **`readAll()`** — Remaining body as **`QByteArray`** (fine for small JSON responses).
- **`error()`** — **`QNetworkReply::NetworkError`**; compare to **`QNetworkReply::NoError`**.
- **`errorString()`** — Human-readable message for logging or UI.
- **`attribute(QNetworkRequest::HttpStatusCodeAttribute)`** — HTTP status (e.g. **200**, **404**) when available.

**Memory management:** A reply is owned by the caller’s responsibility pattern: after **`finished`**, call **`reply->deleteLater()`** so Qt deletes it safely on the event loop. **Do not** **`delete`** the reply synchronously inside the slot unless you know exactly what you are doing—**`deleteLater()`** is the standard approach.

```cpp
connect(reply, &QNetworkReply::finished, reply, &QNetworkReply::deleteLater);
```

Often you connect **`finished`** to a lambda that reads the body, then calls **`deleteLater()`** at the end of the slot.

---

## 5. HTTP GET — Step by Step

1. Ensure a **`QCoreApplication`** or **`QApplication`** is running (**`exec()`**), so network events are processed.
2. Create **`QNetworkAccessManager`** (once).
3. Build **`QNetworkRequest`** with **`setUrl()`**.
4. Call **`QNetworkAccessManager::get(request)`** → **`QNetworkReply*`**.
5. Connect **`reply->finished`** to your handler.
6. In the handler: check **`reply->error()`**, read **`reply->readAll()`**, then **`reply->deleteLater()`**.

```cpp
void MyClass::fetchPost(int id)
{
    const QUrl url(QStringLiteral("https://jsonplaceholder.typicode.com/posts/%1").arg(id));
    QNetworkRequest request(url);

    QNetworkReply *reply = m_nam->get(request);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << reply->errorString();
            reply->deleteLater();
            return;
        }

        const QByteArray body = reply->readAll();
        reply->deleteLater();

        emit dataReady(QString::fromUtf8(body));
    });
}
```

Without an event loop, **`finished`** never fires—so console examples use **`QCoreApplication::exec()`** until work completes.

---

## 6. HTTP POST — Body and `Content-Type`

**`post()`** takes a **`QNetworkRequest`** and a **`QIODevice*`** pointer (or **`QByteArray`** overloads depending on Qt version; Qt 5.15 provides **`post(request, QByteArray)`**).

For **JSON**, put UTF-8 bytes in a **`QByteArray`** and set the content type:

```cpp
QNetworkRequest request(url);
request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));

QJsonObject obj;
obj[QStringLiteral("title")] = QStringLiteral("Hello");
obj[QStringLiteral("body")] = QStringLiteral("World");
obj[QStringLiteral("userId")] = 1;

const QByteArray json = QJsonDocument(obj).toJson(QJsonDocument::Compact);
QNetworkReply *reply = m_nam->post(request, json);
```

Then handle **`finished`** the same way as GET: check errors, **`readAll()`**, **`deleteLater()`**.

---

## 7. JSON in Qt — `QJsonDocument`, `QJsonObject`, `QJsonArray`, `QJsonValue`

JSON support is in **Qt Core** (no **`QT += json`**—it is not a separate module).

| Type | Role |
|------|------|
| **`QJsonDocument`** | Top-level **parse** / **serialize**; holds either an **object** or an **array**. |
| **`QJsonObject`** | String-keyed map; use **`[]`** or **`value()`** for keys. |
| **`QJsonArray`** | Ordered list; index with **`[]`** or iterate with range-**`for`**. |
| **`QJsonValue`** | Variant-like holder: string, number, bool, null, nested object/array. |

**Parse** from **`QByteArray`** or **`QString`**:

```cpp
QJsonParseError parseError;
const QJsonDocument doc = QJsonDocument::fromJson(byteArray, &parseError);
if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
    qWarning() << parseError.errorString();
    return;
}

const QJsonObject root = doc.object();
const QString title = root[QStringLiteral("title")].toString();
const int userId = root[QStringLiteral("userId")].toInt();
```

**Serialize:**

```cpp
QJsonObject obj;
obj[QStringLiteral("name")] = QStringLiteral("Ada");
QJsonDocument doc(obj);
QByteArray utf8 = doc.toJson(QJsonDocument::Indented);  // or Compact
```

**`QJsonValue` and `QVariant`:**

- **`QJsonValue::toVariant()`** / **`QJsonValue::fromVariant()`** bridge to **`QVariant`** (useful with **`QVariantMap`**, **`QSettings`**, or abstract item models).
- Prefer staying in **`QJsonObject`** / **`QJsonArray`** when you are only handling JSON.

Example:

```cpp
QJsonValue jv = QJsonValue(QStringLiteral("hello"));
QVariant var = jv.toVariant();           // QVariant(QString, "hello")
QJsonValue back = QJsonValue::fromVariant(var);

QJsonObject obj;
obj[QStringLiteral("x")] = 99;
QVariantMap map = obj.toVariantMap();    // keys -> QVariant
QJsonObject roundTrip = QJsonObject::fromVariantMap(map);
```

Always call defensive **`isString()`**, **`isDouble()`**, etc., or check **`toString()`** defaults when APIs are unreliable.

---

## 8. Parsing a REST API Response — End-to-End

Typical workflow:

1. **`GET`** the endpoint with **`QNetworkAccessManager::get`**.
2. On **`finished`**, verify **`error() == NoError`**.
3. Take **`readAll()`** as **`QByteArray`** (UTF-8 JSON).
4. **`QJsonDocument::fromJson`** → **`object()`** or **`array()`**.
5. Read fields with **`[]`** / **`value()`**; nested objects with **`toObject()`**.

```cpp
const QByteArray body = reply->readAll();
reply->deleteLater();

QJsonParseError err;
const QJsonDocument doc = QJsonDocument::fromJson(body, &err);
if (err.error != QJsonParseError::NoError) {
    qWarning() << "JSON:" << err.errorString();
    return;
}
if (!doc.isObject()) {
    qWarning() << "Expected JSON object";
    return;
}

const QJsonObject post = doc.object();
qDebug() << post[QStringLiteral("title")].toString();
```

---

## 9. Error Handling

### 9.1 `QNetworkReply::NoError`

Always compare **`reply->error()`** to **`QNetworkReply::NoError`** before treating the body as success:

```cpp
if (reply->error() != QNetworkReply::NoError) {
    emit failed(reply->errorString());
    reply->deleteLater();
    return;
}
```

### 9.2 HTTP status vs network error

A **reachable** server can still return **404** or **500**. Optionally read:

```cpp
const QVariant code = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute);
if (code.isValid()) {
    const int httpStatus = code.toInt();
    if (httpStatus < 200 || httpStatus >= 300) {
        // treat as application-level error
    }
}
```

### 9.3 SSL errors

For **HTTPS**, **`QNetworkReply`** can emit **`sslErrors`**. Default behavior may abort the request. For **learning** or **debugging only**, some samples call **`ignoreSslErrors()`**—**never** do that in production without pinning or proper trust validation.

Production-oriented approach: fix CA certificates, system time, and proxy settings; connect **`sslErrors`**, log **`QSslError::errorString()`**, and decide per policy.

### 9.4 Timeouts

**`QNetworkRequest`** in Qt 5.15 does not set a single “timeout” property on the request universally for all backends; a common pattern is **`QTimer::singleShot`** after issuing the request:

```cpp
QNetworkReply *reply = m_nam->get(request);
QTimer *timer = new QTimer(reply);
timer->setSingleShot(true);
timer->start(30000);  // 30 s

connect(timer, &QTimer::timeout, reply, [reply]() {
    if (reply->isRunning())
        reply->abort();  // finishes with error
});
```

Parenting the timer to **`reply`** cleans it up when the reply is deleted.

---

## 10. Best Practices (Summary)

| Practice | Why |
|----------|-----|
| **Connect to errors** | Handle **`finished`** **and** optionally **`errorOccurred`** / **`sslErrors`** so failures are visible. |
| **`deleteLater()` on replies** | Prevents leaks and double-deletes; matches Qt’s asynchronous lifecycle. |
| **One `QNetworkAccessManager`** (per app or service) | Shares connections, cookies, and configuration efficiently. |
| **SSL** | Do not blanket-**`ignoreSslErrors()`** in production; diagnose CA and hostname issues. |
| **Defensive JSON** | Check **`QJsonParseError`**, **`isObject()`** / **`isArray()`**, and key existence before use. |
| **Thread affinity** | Create and use **QNAM** on the **thread that owns the event loop** (usually the main thread). |

---

## Examples in This Chapter

| Example | Path | Focus |
|---------|------|--------|
| HTTP GET/POST client | `examples/01_http_request/` | **`HttpClient`**, **`QNetworkAccessManager`**, jsonplaceholder.typicode.com |
| JSON parse/build | `examples/02_json_parsing/` | **`QJsonDocument`**, objects, arrays, serialization |

Build from the example directory:

```bash
cd Chapter_13_Networking/examples/01_http_request
qmake
nmake          # or mingw32-make / make
```

Or open the **`.pro`** file in **Qt Creator** and run.

---

## Further Reading

- [QNetworkAccessManager](https://doc.qt.io/qt-5/qnetworkaccessmanager.html) — Qt 5 documentation  
- [JSON Support in Qt](https://doc.qt.io/qt-5/json.html) — **`QJsonDocument`** overview  
- [Network Request API](https://doc.qt.io/qt-5/qnetworkrequest.html) — Headers and attributes  

---

*Chapter 13 — Networking — Qt 5.15 Beginner Course*
