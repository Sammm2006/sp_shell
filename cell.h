#ifndef CELL_H
#define CELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>


#define RST   "\033[0m"
#define R       "\033[31m"   // Red
#define G       "\033[32m"   // Green
#define Y       "\033[33m"   // Yellow
#define B       "\033[34m"   // Blue
#define C       "\033[36m"   // Cyan
#define W       "\033[37m"   // White
#define DEL " \t\n"

typedef struct {
    char *infile;
    char *outfile;
    int append;
} redir_t;

void Getcwd(char* buf, size_t size);
void printBanner();
int spsh_cd(char** args);
int spsh_exit();
int spsh_echo(char** args);
int spsh_pwd(char** args);
void cell_launch(char** args, const redir_t* r);
int parse_redirection(char** args, redir_t* r);
int apply_redirection(const redir_t* r);

#endif
