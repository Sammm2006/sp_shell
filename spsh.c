#include "cell.h"

void cell_launch(char** args)
{
    if(fork() == 0)
    {
        execvp(args[0], args);
    } else {
        wait(0);
    }
}

int detect_buildins(char** args)
{   if(args[0]!=NULL)
    {
        if(strcmp(args[0], "cd") == 0)
        {
            return spsh_cd(args);
        }
        if(strcmp(args[0], "exit") == 0)
        {
            return spsh_exit();
        }
        if(strcmp(args[0], "echo") == 0)
        {
            return spsh_echo(args);
        }

        for(int i = 0; args[i]; i++){
            if(strcmp(args[i], "<") == 0 || strcmp(args[i], ">") == 0 || strcmp(args[i], ">>") == 0){
                spsh_redirection(args);
                return 1;
            }
        }
    }

    return -1; //not a build in
}

char **cell_split_line(char* line)
{
    char **tokens;
    unsigned int position;
    size_t bufsize;

    bufsize = BUFSIZ;
    tokens = malloc(BUFSIZ * sizeof *tokens);
    position = 0;

    for(char *token = strtok(line, DEL); token; token = strtok(NULL, DEL))
    {
        tokens[position++] = token;
        if(position >= bufsize)
        {
            bufsize *= 2;
            tokens = realloc(tokens, bufsize * sizeof(*tokens));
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

    while(line = cell_read_line())
    {
        args = cell_split_line(line);
        
        status = detect_buildins(args);

        if(status == -1)
            cell_launch(args);

        free(line);
        free(args);

        if(status == 0)
            break;
    }
}