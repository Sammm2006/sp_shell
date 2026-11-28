#include "cell.h"

void Getcwd(char* buf, size_t size)
{
    if(getcwd(buf, size) == NULL)
    {
        printf(R "getcwd FAILED" RST);
        buf[0] = '\0';
    }
    else
    {
        char *dir = strrchr(buf, '/');
        dir = dir ? dir + 1 : buf;
        if(*dir == '\0')        /* cwd is "/" */
            dir = "/";
        memmove(buf, dir, strlen(dir) + 1);   /* regions overlap: strcpy is UB here */
    }

}

void printBanner()
{
    printf(C "\n\n" 
"       ███████╗██████╗ ███████╗██╗  ██╗\n"
"       ██╔════╝██╔══██╗██╔════╝██║  ██║\n"
"       ███████╗██████╔╝███████╗███████║\n"
"       ╚════██║██╔═══╝ ╚════██║██╔══██║\n"
"       ███████║██║     ███████║██║  ██║\n"
"       ╚══════╝╚═╝     ╚══════╝╚═╝  ╚═╝\n" RST);

printf("\n");
}