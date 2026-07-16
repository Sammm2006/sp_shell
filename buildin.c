#include "cell.h"

int spsh_cd(char** args)
{
    if (args[1] == NULL) 
    {
        char *home = getenv("HOME");
        if (home == NULL) 
        {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
        if (chdir(home) != 0)
        {
            perror("cd");
        }
    } else {
        if (chdir(args[1]) != 0)
        {
            switch (errno) {
                case ENOENT:
                    fprintf(stderr, "cd: %s: no such directory\n", args[1]);
                    break;
                case ENOTDIR:
                    fprintf(stderr, "cd: %s: not a directory\n", args[1]);
                    break;
                case EACCES:
                    fprintf(stderr, "cd: %s: permission denied\n", args[1]);
                    break;
                default:
                    fprintf(stderr, "cd: %s: %s\n", args[1], strerror(errno));
            }
        }     
    }

    return 1;
}

int spsh_echo(char** args)
{
    for(int i = 1; args[i]; i++)
        printf("%s ", args[i]);

    printf("\n");

    return 1;
}

void spsh_redirection(char** args)
{
    char *clean_args[20];
    int j = 0;
    char *infile = NULL, *outfile = NULL;
    int append = 0;

    for (int i = 0; args[i] != NULL; i++) 
    {
        if (strcmp(args[i], ">") == 0) 
        {
            outfile = args[++i]; 
            append = 0;
        } else if (strcmp(args[i], ">>") == 0) 
        {
            outfile = args[++i];
            append = 1;
        } else if (strcmp(args[i], "<") == 0) 
        {
            infile = args[++i];
        } else 
        {
            clean_args[j++] = args[i]; 
        }
    }
    clean_args[j] = NULL;

    if(fork() == 0)
    {
        if(outfile != NULL)
        {
            int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
            int fd = open(outfile, flags, 0644);
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        if(infile != NULL)
        {
            int fd = open(infile, O_RDONLY);
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        execvp(clean_args[0], clean_args);
        _exit(127);
    } else {
        wait(0);
    }
}

int spsh_exit()
{
    return 0;
}