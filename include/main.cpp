#include <iostream>
#include "translator.h"

int main() {
    Translator calc;

    std::cout << "Enter 'exit' to quit" << std::endl;

    while (true) {
        std::string input;
        std::getline(std::cin, input);

        if (input == "exit") {
            break;
        }

        if (input.empty()) {
            continue;
        }

        try {
            double result = calc.calculate(input);
            std::cout << " = " << result << std::endl;
        }
        catch (const char* msg) {
            std::cout << msg << std::endl;
        }
    }

    return 0;
}