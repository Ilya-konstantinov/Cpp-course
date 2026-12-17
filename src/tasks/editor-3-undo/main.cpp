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
    std::vector<std::unique_ptr<Command>> done;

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
            if (left) editor.left(count);
            else editor.right(count);
            continue;
        }
        if (line == "undo") {
            if (!done.empty()) {
                done.back()->undo(editor);
                done.pop_back();
            }
            continue;
        }

        std::unique_ptr<Command> command;
        if (line == "bang") {
            command = std::make_unique<AppendBang>();
        } else if (line.starts_with("delete ")) {
            const char* first = line.data() + 7;
            const char* end = line.data() + line.size();
            if (first != end && *first == '+') ++first;
            int count;
            auto result = std::from_chars(first, end, count);
            if (result.ec != std::errc{} || result.ptr != end) continue;
            command = std::make_unique<Delete>(count);
        } else if (line.starts_with("type ")) {
            command = std::make_unique<Type>(line.substr(5));
        } else {
            continue;
        }
        command->execute(editor);
        done.push_back(std::move(command));
    }
}
