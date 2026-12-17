#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include "func.h"

class AppendBang final : public Command {
public:
    void execute(Editor& editor) override {
        editor.insert(editor.text().size(), "!");
    }
    void undo(Editor& editor) override {
        editor.erase(editor.text().size() - 1, 1);
    }
};

int main() {
    Editor editor;
    History history(editor);
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line == "show") {
            std::cout << '[' << editor.text() << "]\n";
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
        } else {
            command = parse_command(line);
            if (!command) {
                std::cout << "INVALID\n";
                continue;
            }
        }
        history.apply(std::move(command));
    }
}
