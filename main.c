#include<stdio.h>
#include"shell.h"
#include"parse.h"

#define MAX_SIZE 1024

int main(){
    char line[MAX_SIZE];

    while(1){
        printf(">shell:");
        fgets(line, MAX_SIZE, stdin);
        eval(line);
    }
    return 0;
}