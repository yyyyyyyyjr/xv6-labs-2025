#include "kernel/param.h"
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// 系统调用
// int exit(int status)	终止当前进程，并将状态报告给wait()函数。无返回

int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放命令行参数
{
  int i;
  char *nargv[MAXARG]; // 定义新的字符串数组

  if (argc < 3 || (argv[1][0] < '0' || argv[1][0] > '9')) // 检查输入参数数量对不对和掩码是否是数字开头
  {
    fprintf(2, "Usage: %s mask command\n", argv[0]);
    exit(1);
  }

  if (trace(atoi(argv[1])) < 0) // argv[1]对应着要追踪的掩码。如果小于0则不对
  {
    fprintf(2, "%s: trace failed\n", argv[0]);
    exit(1);
  }

  for (i = 2; i < argc && i < MAXARG; i++) // i从2开始，因为0是trace，1是对应掩码，将其幅复制到nargv中
  {
    nargv[i - 2] = argv[i];
  }
  exec(nargv[0], nargv); // 此时nargv[0]存放的是命令，后面是参数
  exit(0);
}
