#include <charconv>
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
        if (line.starts_with("left ") || line.starts_with("right ")) {
            const bool left = line.starts_with("left ");
            const char* end = line.data() + line.size();
            std::size_t count;
            auto result = std::from_chars(line.data() + (left ? 5 : 6), end, count);
            if (result.ec != std::errc{} || result.ptr != end || count > 1'000'000'000) {
                std::cout << "INVALID\n";
                continue;
            }
            if (!groups.empty()) {
                if (left) groups.back()->left(count);
                else groups.back()->right(count);
                continue;
            }
            if (left) editor.left(count);
            else editor.right(count);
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
