#include "cell.h"

void Getcwd(char* buf, size_t size)
{
    if(getcwd(buf, size) == NULL)
    {
        printf(R "getcwd FAILED" RST);
    }
    else
    {
        char *dir = strrchr(buf, '/');
        dir = dir ? dir + 1 : buf;
        strcpy(buf, dir);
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