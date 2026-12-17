#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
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
    Editor documents[2];
    History first(documents[0]), second(documents[1]);
    History* histories[] = {&first, &second};
    Clipboard clipboard;
    std::vector<std::unique_ptr<Macro>> groups;
    int active = 0;
    for (std::string line; std::getline(std::cin, line);) {
        std::istringstream input(line);
        std::string action;
        input >> action;
        Editor& doc = documents[active];
        History& history = *histories[active];
        if (action == "use") {
            int next;
            if (groups.empty() && input >> next && (next == 0 || next == 1)) active = next;
            else std::cout << "INVALID\n";
        } else if (action == "show") {
            std::cout << active << ' ' << doc.anchor() << ' ' << doc.cursor()
                      << " [" << doc.text() << "] [" << clipboard.value << "]\n";
        } else if (action == "move" || action == "select") {
            std::size_t pos;
            if (!(input >> pos)) {
                std::cout << "INVALID\n";
                continue;
            }
            if (action == "move") doc.move_to(pos);
            else {
                std::size_t end;
                if (input >> end) doc.select(pos, end);
                else std::cout << "INVALID\n";
            }
        } else if (action == "copy") doc.copy(clipboard);
        else if (action == "undo") history.undo();
        else if (action == "redo") history.redo();
        else if (action == "begin") groups.push_back(std::make_unique<Macro>());
        else {
            std::unique_ptr<Command> command;
            if (action == "end") {
                if (groups.empty()) {
                    std::cout << "INVALID\n";
                    continue;
                }
                command = std::move(groups.back());
                groups.pop_back();
            } else if (action == "type") {
                command = std::make_unique<Type>(line.size() > 4 ? line.substr(5) : "");
            } else if (action == "backspace") command = std::make_unique<Backspace>();
            else if (action == "delete") command = std::make_unique<Delete>();
            else if (action == "cut") command = std::make_unique<Cut>(clipboard);
            else if (action == "paste") command = std::make_unique<Paste>(clipboard);
            else if (action == "bang") command = std::make_unique<AppendBang>();
            else command = parse_command(line);
            if (!command) std::cout << "INVALID\n";
            else if (groups.empty()) history.apply(std::move(command));
            else groups.back()->add(std::move(command));
        }
    }
}
