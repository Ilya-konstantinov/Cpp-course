#include <iostream>
#include <memory>
#include <string>
#include <vector>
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
    std::vector<std::unique_ptr<Macro>> groups;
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
        if (line == "begin") {
            groups.push_back(std::make_unique<Macro>());
            continue;
        }
        if (line == "end") {
            command = std::move(groups.back());
            groups.pop_back();
        } else if (line == "bang") {
            command = std::make_unique<AppendBang>();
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
