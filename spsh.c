#include "cell.h"

void detect_buildins(char** args)
{
    if(strcmp(args[0], "cd") == 0)
    {
        spsh_cd(args);
    }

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
    }
    
    return buf;
}

int main()
{
    char *line;
    char **args;

    printBanner();

    while(line = cell_read_line())
    {
        args = cell_split_line(line);
        
        for(int i = 0; args[i]; i++)
            printf("%s\n", args[i]);
        
        detect_buildins(args);

        free(line);
        free(args);
    }
}