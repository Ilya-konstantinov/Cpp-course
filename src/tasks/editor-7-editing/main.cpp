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
    Clipboard clipboard;
    Editor documents[2];
    History first(documents[0]), second(documents[1]);
    History* histories[] = {&first, &second};
    int active = 0;
    std::vector<std::unique_ptr<Macro>> groups;

    for (std::string line; std::getline(std::cin, line);) {
        if (line == "use 0" || line == "use 1") {
            active = line.back() - '0';
            continue;
        }
        Editor& editor = documents[active];
        History& history = *histories[active];
        if (line == "mark") {
            editor.mark();
            continue;
        }
        if (line == "unmark") {
            editor.unmark();
            continue;
        }
        if (line == "copy") {
            editor.copy(clipboard);
            continue;
        }
        if (line == "show") {
            std::string text = editor.text();
            text.insert(editor.cursor(), 1, '|');
            std::cout << active << ' ' << editor.anchor() << " [" << text
                      << "] [" << clipboard.value << "]\n";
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
        } else if (line == "cut") {
            command = std::make_unique<Cut>(clipboard);
        } else if (line == "paste") {
            command = std::make_unique<Paste>(clipboard);
        } else if (line == "delete") {
            command = std::make_unique<Delete>();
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
