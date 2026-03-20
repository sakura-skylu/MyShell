#ifndef SHELL_H
#define SHELL_H

int transCmd(char* argv);
void eval(char* cmd);
void executePipe(char* cmd);
#endif
