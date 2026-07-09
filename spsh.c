#include "cell.h"

char *cell_read_line(void)
{
    char *buf;
    size_t bufsize;
    char cwd[BUFSIZ];

    Getcwd(cwd, sizeof(cwd));

    printf(G "%s $> " RST, cwd);

    if(getline(&buf, &bufsize, stdin) == -1)
    {
        buf = NULL;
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

    while(line = cell_read_line())
    {
        //get line
        
        printf("%s\n", line);

        //get tokens

        //execute 
    }
}