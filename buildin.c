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

int spsh_exit()
{
    return 0;
}