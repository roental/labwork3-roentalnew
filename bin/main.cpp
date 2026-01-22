#include <iostream>
#include "argparser.h"
#include <cstring> 

int main(int argc, char** argv) {
    // 1. Создаем парсер
    ArgParser* parser = CreateParser("MyParser");

    int number = 0;
    bool isSum = false;
    char userName[256];
    std::memset(userName, 0, 256);


    AddInt(parser, 'n', "number", &number, "Just a number");
    AddFlag(parser, 's', "sum", &isSum, "Enable sum mode");
    AddString(parser, 'u', "user", userName, "User name");

    if (!Parse(parser, argc, argv)) {
        std::cout << "Parsing failed!\n";
        DestroyParser(parser);
        return 1;
    }

    if (isSum) {
        std::cout << "Mode: SUM active\n";
    }
    
    if (number > 0) {
        std::cout << "Number is: " << number << "\n";
    }

    if (userName[0] != '\0') {
        std::cout << "Hello, " << userName << "!\n";
    } else {
        std::cout << "Hello, Stranger!\n";
        PrintHelp(parser);
    }

    DestroyParser(parser);
    return 0;
}