// Write a simple version of the UNIX find program for xv6:
// find all the files in a pathectory tree with a specific name.
// Your solution should be in the file user/find.c.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void find(char *path, char *filename, int do_exec, int exec_argc, char **exec_args)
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

// void find_exec(char *path, char *filename, int exec_argc, char **exec_args)
// {
//     // keep executing find
//     // for each time it prints to std output, append to exec_args[exec_argc]
//     // fork and exec
//     int p[2];
//     pipe(p);

//     char buf[256];

//     if (fork() == 0) // child (exec)
//     {
//         close(0);    // std input
//         dup(p[0]);   // read become std input
//         close(p[0]); // read end
//         close(p[1]); // write end
//         // exec every line

//         while (read(0, buf, sizeof(buf)) > 0)
//         {
//             exec_args[exec_argc] = buf;
//             exec(exec_args[0], exec_args);
//         }
//     }
//     else // parent
//     {
//         close(1);  // std output
//         dup(p[1]); // std output goes to write
//         close(p[0]);
//         close(p[1]);
//         find(path, filename);
//         wait(0);
//     }
//     return;
// }

int main(int argc, char *argv[])
{
    int exec_argc;
    char *exec_args[MAXARG];

    if (argc < 3)
    {
        fprintf(2, "Usage: find <path> <filename>\n");
        exit(1);
    }
    else if (argc > 3)
    {
        if (strcmp(argv[3], "-exec") == 0)
        {
            exec_argc = argc - 4;
            for (int i = 0; i < exec_argc; i++)
            {
                exec_args[i] = argv[i + 4];
            }
            find_exec(argv[1], argv[2], exec_argc, exec_args);
            exit(0);
        }
        else
        {
            fprintf(2, "Usage: find <path> <filename>\n");
            exit(1);
        }
    }
    else
    {
        find(argv[1], argv[2]);
        exit(0);
    }
}