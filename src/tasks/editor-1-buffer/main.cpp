#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "func.h"

int main() {
    std::ios::sync_with_stdio(false);
    Editor editor;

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
        if (line == "backspace") {
            editor.backspace();
        } else if (line.starts_with("type ")) {
            editor.type(line.substr(5));
        }
    }
}
