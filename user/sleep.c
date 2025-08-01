// user/sleep.c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放命令行参数
{
    if (argc < 2) // 至少包含命令和暂停时间参数，至少两个
    {
        printf("usage: sleep<ticks>\n");
    }
    sleep(atoi(argv[1]));
    exit(0);
}