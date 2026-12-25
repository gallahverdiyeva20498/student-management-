#include <stdio.h>
#include "menu.h"

int main(int argc, char *argv[])
{
    Group group = {NULL, 0, 0};
    int result = 0;

    if (!loadGroup(&group, DATA_FILE)) {
        printf("Error: could not read %s.\n", DATA_FILE);
        freeGroup(&group);
        return 1;
    }

    if (argc > 1)
        result = runCommand(&group, argc, argv);
    else
        runMenu(&group);

    freeGroup(&group);
    return result;
}
