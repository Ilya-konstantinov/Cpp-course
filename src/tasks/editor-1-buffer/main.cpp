#include <iostream>
#include <sstream>
#include <string>
#include "func.h"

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
        if (op == "insert") {
            std::size_t pos;
            input >> pos;
            input.get();
            std::string value;
            std::getline(input, value);
            editor.insert(pos, value);
        } else if (op == "erase") {
            std::size_t pos, count;
            input >> pos >> count;
            std::cout << '[' << editor.erase(pos, count) << "]\n";
        }
    }
}
