#include <iostream>
#include <fstream>
#include <stack>
#include <string>
using namespace std;

// ====================== Base Class ======================
class Editor {
public:
    virtual void insertText(const string &text) = 0;
    virtual void deleteText(int count) = 0;
    virtual void undo() = 0;
    virtual void redo() = 0;
    virtual void display() const = 0;
    virtual void saveToFile(const string &filename) = 0;
    virtual void loadFromFile(const string &filename) = 0;
    virtual ~Editor() {}
};

// ====================== Derived Class ======================
class TextEditor : public Editor {
private:
    string content;
    stack<string> undoStack;
    stack<string> redoStack;

public:
    // Insert text
    void insertText(const string &text) override {
        undoStack.push(content);
        content += text;
        while (!redoStack.empty()) redoStack.pop(); // clear redo after new edit
    }

    // Delete last n characters
    void deleteText(int count) override {
        if (count > (int)content.size()) count = content.size();
        undoStack.push(content);
        content.erase(content.size() - count);
        while (!redoStack.empty()) redoStack.pop();
    }

    // Undo last change
    void undo() override {
        if (undoStack.empty()) {
            cout << "Nothing to undo.\n";
            return;
        }
        redoStack.push(content);
        content = undoStack.top();
        undoStack.pop();
    }

    // Redo undone change
    void redo() override {
        if (redoStack.empty()) {
            cout << "Nothing to redo.\n";
            return;
        }
        undoStack.push(content);
        content = redoStack.top();
        redoStack.pop();
    }

    // Display current content
    void display() const override {
        cout << "\nCurrent Text:\n------------------\n";
        cout << content << "\n------------------\n";
    }

    // Save content to file
    void saveToFile(const string &filename) override {
        ofstream file(filename);
        if (!file) {
            cout << "Error saving file!\n";
            return;
        }
        file << content;
        file.close();
        cout << "File saved successfully as '" << filename << "'.\n";
    }

    // Load content from file
    void loadFromFile(const string &filename) override {
        ifstream file(filename);
        if (!file) {
            cout << "Error loading file!\n";
            return;
        }
        undoStack.push(content);
        content = "";
        string line;
        while (getline(file, line))
            content += line + "\n";
        file.close();
        cout << "File loaded successfully.\n";
    }
};

// ====================== Another Derived Class (Polymorphism) ======================
class CodeEditor : public TextEditor {
public:
    void display() const override {
        cout << "\nCode Editor Mode 🧠\n------------------\n";
        TextEditor::display(); // Fixed call
    }
};


// ====================== MAIN FUNCTION ======================
int main() {
    Editor *editor;
    int choice;
    string filename, text;
    int n;

    cout << "Choose Editor Type:\n1. Text Editor\n2. Code Editor\nEnter choice: ";
    cin >> choice;
    cin.ignore();

    if (choice == 2)
        editor = new CodeEditor();
    else
        editor = new TextEditor();

    while (true) {
        cout << "\n===== MENU =====\n";
        cout << "1. Insert Text\n2. Delete Text\n3. Undo\n4. Redo\n5. Display\n6. Save to File\n7. Load from File\n8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter text to insert: ";
                getline(cin, text);
                editor->insertText(text);
                break;
            case 2:
                cout << "Enter number of characters to delete: ";
                cin >> n;
                editor->deleteText(n);
                break;
            case 3:
                editor->undo();
                break;
            case 4:
                editor->redo();
                break;
            case 5:
                editor->display();
                break;
            case 6:
                cout << "Enter filename to save: ";
                cin >> filename;
                editor->saveToFile(filename);
                break;
            case 7:
                cout << "Enter filename to load: ";
                cin >> filename;
                editor->loadFromFile(filename);
                break;
            case 8:
                cout << "Exiting...\n";
                delete editor;
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}
