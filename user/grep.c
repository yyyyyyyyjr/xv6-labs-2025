// Simple grep.  Only supports ^ . * $ operators.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

char buf[1024];
int match(char *, char *);

void grep(char *pattern, int fd)
{
  int n, m;
  char *p, *q;

  m = 0;
  while ((n = read(fd, buf + m, sizeof(buf) - m - 1)) > 0)
  {
    m += n;
    buf[m] = '\0';
    p = buf;
    while ((q = strchr(p, '\n')) != 0)
    {
      *q = 0;
      if (match(pattern, p))
      {
        *q = '\n';
        write(1, p, q + 1 - p);
      }
      p = q + 1;
    }
    if (m > 0)
    {
      m -= p - buf;
      memmove(buf, p, m);
    }
  }
}

// 命令 grep "Error" server.log
// 在server.log文件中把有Error的行打印出来
// argc = 3， argv[0] = grep, argv[1] = Error, argv[2] = server.log,
int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放命令行参数
{
  int fd, i;
  char *pattern;

  if (argc <= 1) // 参数数量小于等于1表示输入内容不够
  {
    fprintf(2, "usage: grep pattern [file ...]\n");
    exit(1);
  }
  pattern = argv[1]; // 从输入的第二个参数开始，不算指令名称（指定搜索模式）

  if (argc <= 2) // 没有指定文件名，那么就从标准输入 (standard input) 读取数据。标准输入的文件描述符是 0。这时它会调用 grep(pattern, 0);
  {
    grep(pattern, 0);
    exit(0);
  }

  for (i = 2; i < argc; i++) // 如果用户指定了一个或多个文件名（如 grep pattern file1.txt file2.txt），就遍历这些文件名。
  {
    if ((fd = open(argv[i], 0)) < 0)
    {
      printf("grep: cannot open %s\n", argv[i]);
      exit(1);
    }
    grep(pattern, fd);
    close(fd);
  }
  exit(0);
}

// Regexp matcher from Kernighan & Pike,
// The Practice of Programming, Chapter 9.

int matchhere(char *, char *);
int matchstar(int, char *, char *);

int match(char *re, char *text)
{
  if (re[0] == '^')
    return matchhere(re + 1, text);
  do
  { // must look at empty string
    if (matchhere(re, text))
      return 1;
  } while (*text++ != '\0');
  return 0;
}

// matchhere: search for re at beginning of text
int matchhere(char *re, char *text)
{
  if (re[0] == '\0')
    return 1;
  if (re[1] == '*')
    return matchstar(re[0], re + 2, text);
  if (re[0] == '$' && re[1] == '\0')
    return *text == '\0';
  if (*text != '\0' && (re[0] == '.' || re[0] == *text))
    return matchhere(re + 1, text + 1);
  return 0;
}

// matchstar: search for c*re at beginning of text
int matchstar(int c, char *re, char *text)
{
  do
  { // a * matches zero or more instances
    if (matchhere(re, text))
      return 1;
  } while (*text != '\0' && (*text++ == c || c == '.'));
  return 0;
}
