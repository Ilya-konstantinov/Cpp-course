#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "func.h"

class AppendBang final : public Command {
    Type insert{"!"};

public:
    void execute(Editor& editor) override {
        insert.execute(editor);
    }

    void undo(Editor& editor) override {
        insert.undo(editor);
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    Editor editor;
    History history(editor);

    for (std::string line; std::getline(std::cin, line);) {
        if (line == "show") {
            std::string text = editor.text();
            text.insert(editor.cursor(), 1, '|');
            std::cout << '[' << text << "]\n";
            continue;
        }
        if (line == "left") {
            editor.left();
            continue;
        }
        if (line == "right") {
            editor.right();
            continue;
        }
        if (line == "undo") {
            history.undo();
            continue;
        }
        if (line == "redo") {
            history.redo();
            continue;
        }

        std::unique_ptr<Command> command;
        if (line == "bang") {
            command = std::make_unique<AppendBang>();
        } else if (line == "backspace") {
            command = std::make_unique<Backspace>();
        } else if (line.starts_with("type ")) {
            command = std::make_unique<Type>(line.substr(5));
        } else {
            continue;
        }
        history.apply(std::move(command));
    }
}
