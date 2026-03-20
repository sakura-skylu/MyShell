#ifndef PARSE_H
#define PARSE_H
#include <stdbool.h>
char** parseStr(char* cmd);
bool isPipe(char** argv);

typedef enum{
    NONE,
    redir_in,//<
    redir_out,//>
    redir_append//>>
}RedircetType;

struct Redircet{
    char* filename;
    RedircetType type;
};

struct Pipe{
    struct Command** command;  
};

struct Command{
    char** argv;
    struct Redircet redir;    
};

typedef struct Command Command;

RedircetType isRedirct(char** argv);
char** parsePipe(char* cmd,int* count);
#endif