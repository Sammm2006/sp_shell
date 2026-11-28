#include "cell.h"

static void cd_error(const char* path)
{
    switch (errno) {
        case ENOENT:
            fprintf(stderr, "cd: %s: no such directory\n", path);
            break;
        case ENOTDIR:
            fprintf(stderr, "cd: %s: not a directory\n", path);
            break;
        case EACCES:
            fprintf(stderr, "cd: %s: permission denied\n", path);
            break;
        default:
            fprintf(stderr, "cd: %s: %s\n", path, strerror(errno));
    }
}

int spsh_cd(char** args)
{
    const char *target = args[1];
    char oldpwd[PATH_MAX];
    char newpwd[PATH_MAX];

    if (target == NULL)
    {
        target = getenv("HOME");
        if (target == NULL)
        {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    }

    if (getcwd(oldpwd, sizeof(oldpwd)) == NULL)
        oldpwd[0] = '\0';

    if (chdir(target) != 0)
    {
        cd_error(target);
        return 1;
    }

    if (oldpwd[0] != '\0')
        setenv("OLDPWD", oldpwd, 1);
    if (getcwd(newpwd, sizeof(newpwd)) != NULL)
        setenv("PWD", newpwd, 1);

    return 1;
}

int spsh_echo(char** args)
{
    for(int i = 1; args[i]; i++)
    {
        if(i > 1)
            putchar(' ');
        fputs(args[i], stdout);
    }

    putchar('\n');

    return 1;
}

int spsh_pwd(char** args)
{
    (void)args;
    char cwd[PATH_MAX];

    if(getcwd(cwd, sizeof(cwd)) == NULL)
        perror("pwd");
    else
        printf("%s\n", cwd);

    return 1;
}

/*
 * Pulls <, > and >> out of args (compacting args in place) and records the files in r.
 * Returns 0 on success, -1 on a syntax error (missing filename).
 */
int parse_redirection(char** args, redir_t* r)
{
    int j = 0;

    r->infile = NULL;
    r->outfile = NULL;
    r->append = 0;

    for (int i = 0; args[i] != NULL; i++)
    {
        int is_out = strcmp(args[i], ">") == 0;
        int is_app = strcmp(args[i], ">>") == 0;
        int is_in  = strcmp(args[i], "<") == 0;

        if (!is_out && !is_app && !is_in)
        {
            args[j++] = args[i];
            continue;
        }

        if (args[i + 1] == NULL)
        {
            fprintf(stderr, "spsh: syntax error: expected filename after '%s'\n", args[i]);
            args[j] = NULL;
            return -1;
        }

        if (is_in)
        {
            r->infile = args[++i];
        } else
        {
            r->outfile = args[++i];
            r->append = is_app;
        }
    }
    args[j] = NULL;

    return 0;
}

/* Opens the files in r and dup2's them onto stdin/stdout. Returns 0 on success, -1 on error. */
int apply_redirection(const redir_t* r)
{
    if(r->infile != NULL)
    {
        int fd = open(r->infile, O_RDONLY);
        if(fd == -1)
        {
            fprintf(stderr, "spsh: %s: %s\n", r->infile, strerror(errno));
            return -1;
        }
        dup2(fd, STDIN_FILENO);
        close(fd);
    }

    if(r->outfile != NULL)
    {
        int flags = O_WRONLY | O_CREAT | (r->append ? O_APPEND : O_TRUNC);
        int fd = open(r->outfile, flags, 0644);
        if(fd == -1)
        {
            fprintf(stderr, "spsh: %s: %s\n", r->outfile, strerror(errno));
            return -1;
        }
        dup2(fd, STDOUT_FILENO);
        close(fd);
    }

    return 0;
}

int spsh_exit()
{
    return 0;
}
