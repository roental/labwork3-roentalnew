#include "argparser.h"
#include <cstring>
#include <iostream>
#include <cstdlib> 

void ResizeArgs(ArgParser* p) {
    if (p->count == p->capacity) {
        int newCapacity = (p->capacity == 0) ? 4 : p->capacity * 2;
        Argument* newArgs = new Argument[newCapacity];
        
        for (int i = 0; i < p->count; i++) {
            newArgs[i] = p->args[i];
        }

        if (p->args != nullptr) delete[] p->args;
        
        p->args = newArgs;
        p->capacity = newCapacity;
    }
}

ArgParser* CreateParser(const char* name) {
    ArgParser* p = new ArgParser;
    p->name = name;
    p->args = nullptr;
    p->count = 0;
    p->capacity = 0;
    p->positionalBuffer = nullptr;
    p->positionalCount = 0;
    p->positionalCapacity = 0;
    return p;
}

void DestroyParser(ArgParser* p) {
    if (p->args != nullptr) delete[] p->args;
    if (p->positionalBuffer != nullptr) delete[] p->positionalBuffer;
    delete p;
}


void AddInt(ArgParser* p, char shortName, const char* longName, int* target, const char* desc) {
    ResizeArgs(p);
    p->args[p->count] = {shortName, longName, ARG_INT, target, desc, false};
    p->count++;
}

void AddFloat(ArgParser* p, char shortName, const char* longName, double* target, const char* desc) {
    ResizeArgs(p);
    p->args[p->count] = {shortName, longName, ARG_FLOAT, target, desc, false};
    p->count++;
}

void AddFlag(ArgParser* p, char shortName, const char* longName, bool* target, const char* desc) {
    ResizeArgs(p);
    p->args[p->count] = {shortName, longName, ARG_BOOL, target, desc, false};
    *target = false; 
    p->count++;
}

void AddString(ArgParser* p, char shortName, const char* longName, char* target, const char* desc) {
    ResizeArgs(p);
    p->args[p->count] = {shortName, longName, ARG_STRING, target, desc, false};
    p->count++;
}

bool Parse(ArgParser* p, int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        char* currentArg = argv[i];
        bool parsed = false;


        if (currentArg[0] == '-') {
            // Ищем в нашем списке
            for (int j = 0; j < p->count; j++) {
                Argument& known = p->args[j];
                

                bool matchLong = (currentArg[1] == '-' && strcmp(currentArg + 2, known.longName) == 0);
                bool matchShort = (currentArg[1] != '-' && currentArg[1] == known.shortName && currentArg[2] == '\0');

                if (matchLong || matchShort) {
                    parsed = true;
                    
                    if (known.type == ARG_BOOL) {
                        *((bool*)known.target) = true;
                    } 
                    else {
                        if (i + 1 >= argc) {
                            std::cerr << "Error: Argument " << currentArg << " requires value.\n";
                            return false;
                        }
                        char* valueStr = argv[++i]; // Берем следующее слово
                        
                        if (known.type == ARG_INT) {
                            *((int*)known.target) = std::atoi(valueStr);
                        } else if (known.type == ARG_FLOAT) {
                            *((double*)known.target) = std::atof(valueStr);
                        } else if (known.type == ARG_STRING) {
                            std::strcpy((char*)known.target, valueStr);
                        }
                    }
                    break; // Нашли совпадение, выходим из внутреннего цикла
                }
            }
        } 
        
        if (!parsed) { 
        }
    }
    return true;
}

void PrintHelp(ArgParser* p) {
    std::cout << "Usage: " << p->name << " [options]\nOptions:\n";
    for (int i = 0; i < p->count; i++) {
        Argument& arg = p->args[i];
        std::cout << "  ";
        if (arg.shortName) std::cout << "-" << arg.shortName << ", ";
        std::cout << "--" << arg.longName << "\t" << arg.description << "\n";
    }
}