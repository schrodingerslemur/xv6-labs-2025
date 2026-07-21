#include "kernel/types.h"
#include "user/user.h"
#include "kernel/fcntl.h"

void memdump(char *fmt, char *data);

int main(int argc, char *argv[])
{
  if (argc == 1)
  {
    printf("Example 1:\n");
    int a[2] = {61810, 2025};
    memdump("ii", (char *)a);

    printf("Example 2:\n");
    memdump("S", "a string");

    printf("Example 3:\n");
    char *s = "another";
    memdump("s", (char *)&s);

    struct sss
    {
      char *ptr;
      int num1;
      short num2;
      char byte;
      char bytes[8];
    } example;

    example.ptr = "hello";
    example.num1 = 1819438967;
    example.num2 = 100;
    example.byte = 'z';
    strcpy(example.bytes, "xyzzy");

    printf("Example 4:\n");
    memdump("pihcS", (char *)&example);

    printf("Example 5:\n");
    memdump("sccccc", (char *)&example);
  }
  else if (argc == 2)
  {
    // format in argv[1], up to 512 bytes of data from standard input.
    char data[512];
    int n = 0;
    memset(data, '\0', sizeof(data));
    while (n < sizeof(data))
    {
      int nn = read(0, data + n, sizeof(data) - n);
      if (nn <= 0)
        break;
      n += nn;
    }
    memdump(argv[1], data);
  }
  else
  {
    printf("Usage: memdump [format]\n");
    exit(1);
  }
  exit(0);
}

void memdump(char *fmt, char *data)
{
  char a;
  char *b = data;
  char *c;
  uint str_len = strlen(fmt);

  for (int i = 0; i < str_len; i++)
  {
    a = fmt[i];

    if (strchr("i", a))
    {
      printf("%d\n", *((int *)b));
      b = b + 4;
    }
    else if (strchr("p", a))
    {
      printf("%lx\n", *(long *)b);
      b = b + 8;
    }
    else if (strchr("h", a))
    {
      printf("%d\n", *(ushort *)b);
      b = b + 2;
    }
    else if (strchr("c", a))
    {
      printf("%c\n", *(char *)b);
      b++;
    }
    else if (strchr("s", a))
    {
      c = (char *)(*(long *)b);
      printf("%s\n", c);
      b = b + 8;
    }
    else if (strchr("S", a))
    {
      printf("%s\n", b);
    }
    else
    {
      fprintf(2, "Error: Invalid format, got %c\n", a);
    }
  }
}