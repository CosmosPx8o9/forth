#include <stdio.h>
#include "optn.h"
#ifdef _WIN32
#include <io.h>
#define read _read
#define open _open
#else
#include <unistd.h>
#include <fcntl.h>
#endif

int main(int argc, char *argv[])
{
    options opt = DEFAULT_OPTION;
    if (parse_cli(argc, argv, &opt))
    {
        return 1;
    }

    printf("End program..\n");
    return 0;
}
