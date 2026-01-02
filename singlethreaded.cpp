#include <bits/stdc++.h>
using namespace std;

/*
 SINGLE-THREADED GOOGLE DOCS LLD
 --------------------------------
 No multithreading
 No smart pointers
 Plain ownership
 Interview-clean baseline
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

public:
    TextDocument(string id) : id(id) {}

    string getId() const override {
        return id;
    }

    string getContent() const override {
        return content;
    }

    void insert(int pos, const string& text) override {
        content.insert(pos, text);
    }

    void erase(int pos, int len) override {
        content.erase(pos, len);
    }
};

/* ===================== VERSIONING ===================== */

class Version {
public:
    string snapshot;
    time_t timestamp;

    Version(const string& s)
        : snapshot(s), timestamp(time(nullptr)) {}
};

class VersionHistory {
    vector<Version> versions;

public:
    void addVersion(const string& content) {
        versions.emplace_back(content);
    }

    Version latest() const {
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
    InsertOperation(int pos, const string& txt)
        : position(pos), text(txt) {}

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
    static EditOperation* createInsert(int pos, const string& text) {
        return new InsertOperation(pos, text);
    }

    static EditOperation* createDelete(int pos, int len) {
        return new DeleteOperation(pos, len);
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
    unordered_map<string, Document*> documents;

public:
    void save(Document* doc) {
        documents[doc->getId()] = doc;
    }

    Document* get(const string& id) {
        return documents[id];
    }
};

/* ===================== EDITOR ===================== */

class DocumentEditor {
    Document* document;
    EditingStrategy* strategy;
    VersionHistory history;
    stack<EditOperation*> undoStack;

public:
    DocumentEditor(Document* doc)
        : document(doc), strategy(new DefaultEditingStrategy()) {}

    ~DocumentEditor() {
        delete strategy;
        while (!undoStack.empty()) {
            delete undoStack.top();
            undoStack.pop();
        }
    }

    void applyOperation(EditOperation* op) {
        strategy->apply(*op, *document);
        history.addVersion(document->getContent());
        undoStack.push(op);
    }

    void undo() {
        if (undoStack.empty()) return;
        EditOperation* op = undoStack.top();
        undoStack.pop();
        op->undo(*document);
        delete op;
    }

    string getContent() const {
        return document->getContent();
    }
};



