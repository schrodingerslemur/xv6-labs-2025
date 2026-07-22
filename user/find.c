// Write a simple version of the UNIX find program for xv6:
// find all the files in a pathectory tree with a specific name.
// Your solution should be in the file user/find.c.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void find(char *path, char *filename)
{
    int fd, path_len, file_len;
    char buf[256];
    struct stat st;
    struct dirent de;

    if ((fd = open(path, O_RDONLY)) < 0)
    {
        fprintf(2, "Error: cannot open %s\n", path);
        return;
    }

    if (fstat(fd, &st) < 0)
    {
        fprintf(2, "Error: cannot stat %s/n", path);
        close(fd);
        return;
    }

    switch (st.type)
    {
    case T_DEVICE:
        close(fd);
        return;
    case T_FILE:
        close(fd);
        path_len = strlen(path);
        file_len = strlen(filename);

        // path does not include filename
        if (path_len < file_len)
            return;

        // path is filename
        else if (path_len == file_len)
        {
            if (strcmp(
                    &path[path_len - file_len],
                    filename) == 0)
            {
                printf("%s\n", path);
                return;
            }
        }

        // path includes filename
        else if (
            (strchr(&path[path_len - file_len - 1], '/')) &&
            (strcmp(&path[path_len - file_len], filename) == 0))
        {
            printf("%s\n", path);
            return;
        }

        // path does not include filename
        else
        {
            return;
        }
        break;

    case T_DIR:
        while (read(fd, &de, sizeof(de)) == sizeof(de))
        {
            if (de.inum == 0)
                continue;
            else
            {
                if ((strcmp(de.name, ".") == 0) || (strcmp(de.name, "..") == 0))
                    continue;
                strcpy(buf, path);
                strcpy(buf + strlen(buf), "/");
                strcpy(buf + strlen(buf), de.name);
                find(buf, filename);
            }
        }
        close(fd);
        return;
        break;
    }
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        fprintf(2, "Usage: find [path] [filename]\n");
        exit(1);
    }
    else
    {
        find(argv[1], argv[2]);
        exit(0);
    }
}