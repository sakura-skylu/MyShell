#include<stdio.h>
#include<unistd.h>
#include<string.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/wait.h>
#include"parse.h"
#include"shell.h"
#include <fcntl.h>

enum CMD{
    CMD_CD,
    CMD_LS,
    CMD_PWD,
    CMD_EXIT,
    CMD_ECHO,
    CMD_OTHER
};//较为简单的命令

void pwd(){
    char cwd[256];
    getcwd(cwd, sizeof(cwd));
    printf("cwd = %s\n", cwd);//打印当前所在
}

int transCmd(char* argv){
    if(strcmp(argv,"cd")==0) return CMD_CD;
    if(strcmp(argv,"ls")==0) return CMD_LS;
    if(strcmp(argv,"pwd")==0) return CMD_PWD;
    if(strcmp(argv,"exit")==0) return CMD_EXIT;
    if(strcmp(argv,"echo")==0) return CMD_ECHO;
    return CMD_OTHER;
}

/* 1. 提取 filename（重定向符后面的文件名）
// 2. 实际执行重定向（dup2）*/
void executeWithRedirect(Command cmd){
    int i=0;
    int location;
    char* filename=NULL;

    while(cmd.argv[i]!=NULL){
        if(strcmp(cmd.argv[i],"<")==0||strcmp(cmd.argv[i],">")==0||strcmp(cmd.argv[i],">>")==0){
            filename = cmd.argv[i+1];
            location = i;
            break;
        }
        i++;
    }

    pid_t pid =fork();
    if(pid==0){
        if(cmd.redir.type == redir_in){
            int fd = open(filename,O_RDONLY);
            if(fd<0){
                printf("Error");
                exit(1);
            }
            dup2(fd,0);
            close(fd);
        }
        else if(cmd.redir.type == redir_out){
            int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if(fd < 0){
                perror("open");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        else if(cmd.redir.type == redir_append){
            int fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
            if(fd < 0){
                perror("open");
                exit(1);
            }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        if(location>=0){
            cmd.argv[location] = NULL;
        }

        execvp(cmd.argv[0],cmd.argv);
    }
    else{
        wait(NULL);
    }
}

void executePipe(char* cmd){
    char cmd_copy[1024];
    strcpy(cmd_copy, cmd);

    int count=0;
    char** parts=parsePipe(cmd_copy,&count);

    char*** argvs = malloc(sizeof(char**) * count);
    for(int i=0;i<count;i++){
        argvs[i] = parseStr(parts[i]);
    }//字符串处理完成

    int pipes[count-1][2];
    for(int i=0;i<count;i++){
        pid_t pid = fork();
        if(pid==0){
            if(i>0){
                dup2(pipes[i-1][0],STDIN_FILENO);
            }
            if(i < count - 1){
                dup2(pipes[i][1], STDOUT_FILENO);
            }

            // 子进程里关闭所有 pipe
            for(int j = 0; j < count - 1; j++){
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            execvp(argvs[i][0], argvs[i]);
            perror("execvp");
            exit(1);
        }
    }

    // 父进程关闭所有 pipe
    for(int i = 0; i < count - 1; i++){
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    // 父进程等待所有子进程
    for(int i = 0; i < count; i++){
        wait(NULL);
    }

    // 释放内存
    for(int i = 0; i < count; i++){
        free(argvs[i]);
    }
    free(argvs);
    free(parts);

}


void eval(char* cmd){
    // 先处理管道
    if(strchr(cmd, '|') != NULL){
        executePipe(cmd);
        return;
    }

    Command ccmd;
    char** argv=parseStr(cmd);
    ccmd.argv = argv;
    ccmd.redir.type = isRedirct(argv);

    // 检 查是否有重定向
    if(ccmd.redir.type != NONE){
        executeWithRedirect(ccmd);
        free(argv);
        return;
    }

    
    // 处理内置命令和外部命令
    else{
    int opt=transCmd(argv[0]);

    switch (opt)
    {
    case 0: 
        /* code */
        printf("The type is cd\n");
        char* dir=argv[1];
        chdir(dir);
        pwd();
        break;
    
    case 1:
        printf("The type is ls\n");
        pid_t pid0=fork();
        if(pid0==0){
            execvp(argv[0],argv);//子进程 需要字符串数组
        }else{
            wait(NULL);//父进程
        }
        break;

    case 2:
        printf("The type is pwd\n");
        pwd();
        break;

    case 3:
        exit(0);
    
    case 4:
        printf("The type is echo\n");
        pid_t pid1=fork();
        if(pid1==0){
            execvp(argv[0],argv);
        }else {
            wait(NULL);
        }
        break;

    default:
        printf("Unknown");
        break;
    }
    }
    
    free(argv);
}