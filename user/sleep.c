// Implement a user-level sleep program for xv6,
// along the lines of the UNIX sleep command.
// Your sleep should pause for a user-specified number of ticks.
// A tick is a notion of time defined by the xv6 kernel,
// namely the time between two interrupts from the timer chip.
// Your solution should be in the file user/sleep.c.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
    int ticks;

    if (argc != 2)
    {
        fprintf(2, "Expected 1 argument. Usage: sleep [number of ticks]\n");
        exit(1);
    }

    ticks = atoi(argv[1]);

    if (ticks == 0)
    {
        if (strcmp(argv[1], "0") == 0)
        {
            fprintf(2, "Error: expected > 0 number of ticks, got %s instead\n", argv[1]);
            exit(1);
        }
        else
        {
            fprintf(2, "Error: expected int argument, got %s instead\n", argv[1]);
        }
    }

    pause(ticks);
    exit(0);
}
