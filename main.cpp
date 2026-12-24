#include <iostream>
#include <string>

#include "tokenizer.h"
#include "executor.h"


int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        auto tokens = tokenize_input(line); 
        execute(tokens.value()); 
        if (line.empty()) continue;
    }
}
