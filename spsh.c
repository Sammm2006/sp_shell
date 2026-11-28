#include "cell.h"

void cell_launch(char** args, const redir_t* r)
{
    pid_t pid = fork();

    if(pid < 0)
    {
        perror("fork");
        return;
    }

    if(pid == 0)
    {
        if(apply_redirection(r) == -1)
            _exit(1);

        execvp(args[0], args);
        fprintf(stderr, "spsh: %s: %s\n", args[0], strerror(errno));
        _exit(127);
    }

    int status;
    while(waitpid(pid, &status, 0) == -1 && errno == EINTR)
        ;
}

/* Returns 1 to keep running, 0 to exit, -1 if args[0] is not a builtin. */
int detect_buildins(char** args)
{
    if(strcmp(args[0], "cd") == 0)
        return spsh_cd(args);
    if(strcmp(args[0], "exit") == 0)
        return spsh_exit();
    if(strcmp(args[0], "echo") == 0)
        return spsh_echo(args);
    if(strcmp(args[0], "pwd") == 0)
        return spsh_pwd(args);

    return -1; //not a build in
}

/* Runs a builtin with redirection applied to the shell itself, then restores stdin/stdout. */
int run_builtin(char** args, const redir_t* r)
{
    int saved_in = -1, saved_out = -1;
    int status;

    if(r->infile == NULL && r->outfile == NULL)
        return detect_buildins(args);

    fflush(stdout);
    saved_in = dup(STDIN_FILENO);
    saved_out = dup(STDOUT_FILENO);

    if(apply_redirection(r) == -1)
        status = 1;
    else
        status = detect_buildins(args);

    fflush(stdout);
    dup2(saved_in, STDIN_FILENO);
    dup2(saved_out, STDOUT_FILENO);
    close(saved_in);
    close(saved_out);

    return status;
}

int is_buildin(const char* name)
{
    return strcmp(name, "cd") == 0 || strcmp(name, "exit") == 0 ||
           strcmp(name, "echo") == 0 || strcmp(name, "pwd") == 0;
}

char **cell_split_line(char* line)
{
    char **tokens;
    unsigned int position;
    size_t bufsize;

    bufsize = 64;
    tokens = malloc(bufsize * sizeof *tokens);
    if(tokens == NULL)
    {
        perror("malloc");
        return NULL;
    }
    position = 0;

    for(char *token = strtok(line, DEL); token; token = strtok(NULL, DEL))
    {
        tokens[position++] = token;
        if(position >= bufsize)
        {
            bufsize *= 2;
            char **tmp = realloc(tokens, bufsize * sizeof(*tokens));
            if(tmp == NULL)
            {
                perror("realloc");
                free(tokens);
                return NULL;
            }
            tokens = tmp;
        }
    }

    tokens[position] = NULL;
    return tokens;
}


char *cell_read_line(void)
{
    char *buf = NULL;
    size_t bufsize = 0;
    char cwd[BUFSIZ];

    Getcwd(cwd, sizeof(cwd));

    printf(G "%s $> " RST, cwd);
    fflush(stdout);

    if(getline(&buf, &bufsize, stdin) == -1)
    {
        free(buf);
        if(feof(stdin))
            printf(R "[EOF]\n" RST);
        else
            printf(R "GetLine Failed!\n" RST);

        return NULL;
    }

    return buf;
}

int main()
{
    char *line;
    char **args;
    int status = 1; //running

    printBanner();

    while((line = cell_read_line()))
    {
        args = cell_split_line(line);

        if(args != NULL && args[0] != NULL)
        {
            redir_t r;

            if(parse_redirection(args, &r) == 0 && args[0] != NULL)
            {
                if(is_buildin(args[0]))
                    status = run_builtin(args, &r);
                else
                    cell_launch(args, &r);
            }
        }

        free(line);
        free(args);

        if(status == 0)
            break;
    }

    return 0;
}
