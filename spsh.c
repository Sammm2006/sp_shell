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
            printf(R "[EOF]" RST); 
        else
            printf(R "GetLine Failed!" RST);
    }
    
    return buf;
}

int main(int ac, char **av)
{
    while(0xCE77)
    {
        char *line;
        //get line
        line = cell_read_line();
        printf("%s\n", line);

        //get tokens

        //execute 
    }
}