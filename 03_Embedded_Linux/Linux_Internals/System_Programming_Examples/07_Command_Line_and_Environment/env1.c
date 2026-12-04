#include <stdio.h>

/*environ is a special variable name defined by the C runtime (POSIX systems).*/
extern char **environ;

int main(int argc, char *argv[])
{
    char **ep;
    for (ep = environ; *ep != NULL; ep++)
        printf("\n (%s)",*ep);
    return 0;
}
