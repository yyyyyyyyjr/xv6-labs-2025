#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// remove移除文件命令
int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放命令行参数
{
  int i;

  if (argc < 2) // 输入参数内容不够
  {
    fprintf(2, "Usage: rm files...\n");
    exit(1);
  }

  for (i = 1; i < argc; i++)
  {
    if (unlink(argv[i]) < 0) // unlink为系统调用命令，删除一个文件，如果返回值为-1表示出错，则打印出错信息
    {
      fprintf(2, "rm: %s failed to delete\n", argv[i]);
      break;
    }
  }

  exit(0);
}
