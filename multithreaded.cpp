#include <bits/stdc++.h>
using namespace std;

/*
 MULTI-THREADED GOOGLE DOCS LLD
 --------------------------------
 Comments marked with:
 // [THREAD-SAFETY]
 show exactly where and why thread-safety was added.
*/

/* ===================== USERS ===================== */

class User {
public:
    string id;
    string name;

    User(string id, string name) : id(id), name(name) {}
};

/* ===================== DOCUMENT ===================== */

class Document {
public:
    virtual string getId() const = 0;
    virtual string getContent() const = 0;
    virtual void insert(int pos, const string& text) = 0;
    virtual void erase(int pos, int len) = 0;
    virtual ~Document() = default;
};

class TextDocument : public Document {
    string id;
    string content;

    mutable std::mutex mtx; // [THREAD-SAFETY] protects document state

public:
    TextDocument(string id) : id(id) {}

    string getId() const override {
        return id;
    }

    string getContent() const override {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        return content;
    }

    void insert(int pos, const string& text) override {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        content.insert(pos, text);
    }

    void erase(int pos, int len) override {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        content.erase(pos, len);
    }
};

/* ===================== VERSIONING ===================== */

class Version {
public:
    string snapshot;
    time_t timestamp;

    Version(string s) : snapshot(move(s)), timestamp(time(nullptr)) {}
};

class VersionHistory {
    vector<Version> versions;
    mutable std::mutex mtx; // [THREAD-SAFETY]

public:
    void addVersion(const string& content) {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        versions.emplace_back(content);
    }

    Version latest() const {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        return versions.back();
    }
};

/* ===================== COMMAND ===================== */

class EditOperation {
public:
    virtual void execute(Document& doc) = 0;
    virtual void undo(Document& doc) = 0;
    virtual ~EditOperation() = default;
};

class InsertOperation : public EditOperation {
    int position;
    string text;

public:
    InsertOperation(int pos, string txt)
        : position(pos), text(move(txt)) {}

    void execute(Document& doc) override {
        doc.insert(position, text);
    }

    void undo(Document& doc) override {
        doc.erase(position, text.size());
    }
};

class DeleteOperation : public EditOperation {
    int position;
    int length;
    string deletedText;

public:
    DeleteOperation(int pos, int len)
        : position(pos), length(len) {}

    void execute(Document& doc) override {
        deletedText = doc.getContent().substr(position, length);
        doc.erase(position, length);
    }

    void undo(Document& doc) override {
        doc.insert(position, deletedText);
    }
};

/* ===================== FACTORY ===================== */

class OperationFactory {
public:
    static unique_ptr<EditOperation> createInsert(int pos, const string& text) {
        return make_unique<InsertOperation>(pos, text);
    }

    static unique_ptr<EditOperation> createDelete(int pos, int len) {
        return make_unique<DeleteOperation>(pos, len);
    }
};

/* ===================== STRATEGY ===================== */

class EditingStrategy {
public:
    virtual void apply(EditOperation& op, Document& doc) = 0;
    virtual ~EditingStrategy() = default;
};

class DefaultEditingStrategy : public EditingStrategy {
public:
    void apply(EditOperation& op, Document& doc) override {
        op.execute(doc);
    }
};

/* ===================== STORAGE ===================== */

class DocumentStorage {
    unordered_map<string, shared_ptr<Document>> documents;
    mutable std::mutex mtx; // [THREAD-SAFETY]

public:
    void save(shared_ptr<Document> doc) {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        documents[doc->getId()] = doc;
    }

    shared_ptr<Document> get(const string& id) {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        return documents[id];
    }
};

/* ===================== EDITOR ===================== */

class DocumentEditor {
    shared_ptr<Document> document;
    unique_ptr<EditingStrategy> strategy;
    VersionHistory history;
    stack<unique_ptr<EditOperation>> undoStack;

    mutable std::mutex mtx; // [THREAD-SAFETY] protects editor-level state

public:
    DocumentEditor(shared_ptr<Document> doc)
        : document(doc),
          strategy(make_unique<DefaultEditingStrategy>()) {}

    void applyOperation(unique_ptr<EditOperation> op) {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        strategy->apply(*op, *document);
        history.addVersion(document->getContent());
        undoStack.push(move(op));
    }

    void undo() {
        std::lock_guard<std::mutex> lock(mtx); // [THREAD-SAFETY]
        if (undoStack.empty()) return;
        auto& op = undoStack.top();
        op->undo(*document);
        undoStack.pop();
    }

    string getContent() const {
        return document->getContent(); // document handles its own locking
    }
};

