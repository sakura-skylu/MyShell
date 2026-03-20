#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parse.h"

char** parseStr(char* cmd){
    char** argv=malloc(sizeof(char*) * 64);//申请64个指针
    int location=0;
    char* token=strtok(cmd," \n\t");

    while(token!=NULL){
        argv[location]=token;
        location++;
        token = strtok(NULL, " \t\n");
    }
    
    argv[location] = NULL;
    return argv;

}//分解命令

char** parsePipe(char* cmd,int* count){
    char** argv = malloc(sizeof(char*)* 64);
    int location=0;
    char* token=strtok(cmd,"|");

    while(token!=NULL){
        while(*token == ' ' || *token == '\t'){
            token++;
        }
        argv[location]=token;
        location++;
        token = strtok(NULL,"|");
    }
    argv[location]= NULL;
    *count =location;
    return argv;
}

RedircetType isRedirct(char** argv){
    int i=0;
    while(argv[i]!=NULL){
        char* token =argv[i];
        if(strcmp(token,">>")==0) {return redir_append;}
        if(strcmp(token,"<")==0) {return redir_in;}
        if(strcmp(token,">")==0) {return redir_out;}
        i++;
    }
    return NONE;
}

