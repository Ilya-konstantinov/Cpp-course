#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include "func.h"

class AppendBang final : public Command {
public:
    void execute(Editor& editor) override {
        editor.insert(editor.text().size(), "!");
    }
};

int main() {
    Editor editor;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string op;
        input >> op;
        if (op == "show") {
            std::cout << '[' << editor.text() << "]\n";
            continue;
        }
        std::unique_ptr<Command> command;
        if (op == "insert") {
            std::size_t pos;
            input >> pos;
            input.get();
            std::string value;
            std::getline(input, value);
            command = std::make_unique<Insert>(pos, value);
        } else if (op == "erase") {
            std::size_t pos, count;
            input >> pos >> count;
            command = std::make_unique<Erase>(pos, count);
        } else {
            command = std::make_unique<AppendBang>();
        }
        command->execute(editor);
    }
}
