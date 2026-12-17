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
    std::vector<std::unique_ptr<Macro>> groups;

    for (std::string line; std::getline(std::cin, line);) {
        if (line == "show") {
            std::string text = editor.text();
            text.insert(editor.cursor(), 1, '|');
            std::cout << '[' << text << "]\n";
            continue;
        }
        if (groups.empty() && line == "left") {
            editor.left();
            continue;
        }
        if (groups.empty() && line == "right") {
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
        } else if (line == "begin") {
            groups.push_back(std::make_unique<Macro>());
            continue;
        } else if (line == "end" && !groups.empty()) {
            command = std::move(groups.back());
            groups.pop_back();
        } else if (line == "left") {
            command = std::make_unique<Left>();
        } else if (line == "right") {
            command = std::make_unique<Right>();
        } else {
            command = parse_command(line);
            if (!command) {
                std::cout << "INVALID\n";
                continue;
            }
        }
        if (groups.empty()) {
            history.apply(std::move(command));
        } else {
            groups.back()->add(std::move(command));
        }
    }
}
