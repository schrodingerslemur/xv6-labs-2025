// For each input file, sixfive must print all the numbers in the file that are multiples of 5 or 6.
// Number are a sequence of decimal digits separated by characters in the string " -\r\t\n./,".
// Thus, for the six in "xv6" sixfive shouldn't print 6 but, for example, "/6," it should.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

int is_sep(char *p)
{
    char q[8] = " -\r\t\n./,";

    for (int i = 0; i < 8; i++)
    {
        if (strchr(p, q[i]))
        {
            return 1;
        }
    }
    return 0;
}

int get_int(char *p)
{
    int num = atoi(p);

    if (num == 0)
    {
        if (strcmp(p, "0") == 0)
        {
            return 0;
        }
        else
        {
            return -1;
        }
    }
    else
        return num;
}

int main(int argc, char *argv[])
{
    int fd, m, n, count;
    char p[2];

    if (argc < 2)
    {
        fprintf(2, "Expected at least 1 argument. Usage: sixfive [.txt file]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++)
    {
        count = 0;
        m = 0;
        n = 0;

        if ((fd = open(argv[i], O_RDONLY)) < 0)
        {
            printf("sixfive: cannot open %s\n", argv[1]);
            exit(1);
        }

        while (read(fd, &p[0], 1) > 0)
        {
            p[1] = '\0';

            // Character is a separator
            if (is_sep(p))
            {
                if (count > 0)
                {
                    printf("%d\n", n);
                }
                n = 0;
                count = 0;
                continue;
            }

            if (count >= 0)
            {
                if ((m = (get_int(p))) >= 0)
                {
                    // Character is an integer
                    n = 10 * n + m;
                    count++;
                    continue;
                }
                else
                {
                    // Character is non-integer or separator
                    count = -1;
                    continue;
                }
            }
        }

        // EOF
        if (count > 0)
            printf("%d\n", n);
    }
    exit(0);
}
