#pragma once

enum ArgType {
    ARG_INT,
    ARG_FLOAT,
    ARG_BOOL,   
    ARG_STRING
};


struct Argument {
    char shortName;          
    const char* longName;    
    ArgType type;           
    void* target;            
    const char* description; 
    bool isPositional;       
};

struct ArgParser {
    const char* name;        
    Argument* args;          
    int count;          
    int capacity;           

    char** positionalBuffer; 
    int positionalCount;
    int positionalCapacity;
};


ArgParser* CreateParser(const char* name);
void DestroyParser(ArgParser* p);

void AddInt(ArgParser* p, char shortName, const char* longName, int* target, const char* desc = "");
void AddFloat(ArgParser* p, char shortName, const char* longName, double* target, const char* desc = "");
void AddFlag(ArgParser* p, char shortName, const char* longName, bool* target, const char* desc = "");
void AddString(ArgParser* p, char shortName, const char* longName, char* target, const char* desc = "");


bool Parse(ArgParser* p, int argc, char** argv);

void PrintHelp(ArgParser* p);