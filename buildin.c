#include "cell.h"

int spsh_cd(char** args)
{
    if (args[1] == NULL) {
        char *home = getenv("HOME");
        if (home == NULL) {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
        if (chdir(home) != 0)
            perror("cd");
    } else {
        if (chdir(args[1]) != 0)
            perror("cd");
    }

    return 1;
}