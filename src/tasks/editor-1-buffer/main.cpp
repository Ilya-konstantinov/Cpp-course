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
        if (line.starts_with("left ") || line.starts_with("right ")) {
            const bool left = line.starts_with("left ");
            const int count = std::stoi(line.substr(left ? 5 : 6));
            if (left) editor.left(count);
            else editor.right(count);
            continue;
        }
        if (line.starts_with("delete ")) {
            const int count = std::stoi(line.substr(7));
            editor.erase(count);
        } else if (line.starts_with("type ")) {
            editor.type(line.substr(5));
        }
    }
}
