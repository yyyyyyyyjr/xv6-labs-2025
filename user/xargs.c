// user/xargs.c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// // 用到的系统调用
// int fork()	创建一个进程，返回子进程的PID
// int exit(int status)	终止当前进程，并将状态报告给wait()函数。无返回
// int read(int fd, char *buf, int n)	将n 个字节读入buf；返回读取的字节数；如果文件结束，返回0
// int exec(char *file, char *argv[])	加载一个文件并使用参数执行它; 只有在出错时才返回

void run(char *program, char **args)
{
    // 创建子进程，在子进程厘米执行指定的程序
    if (fork() == 0)
    {
        exec(program, args);
        exit(0);
    }
    return;
}

int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放指向各个参数的指针
{
    char buf[2048];               // 字符容器
    char *p = buf, *last_p = buf; // 其指针指向字符容器的起始位置
    char *argsbuf[128];           // 指针容器
    char **args = argsbuf;        // 指向指针容器起始位置的指针

    for (int i = 1; i < argc; i++)
    {
        *args = argv[i]; // 依次把argv里面的指向参数的指针放在argsbuf这个指针容器里面
        args++;
    }
    // 记录当前位置
    char **pa = args; // 指向argsbuf指针容器刚才存入的最后一个数据的后面一个空位
    // 读取数据，存入缓冲区buf中
    while (read(0, p, 1) != 0)
    {
        // 指针p遍历缓冲区，遇到空格或者换行符，将其替换为字符串结束符
        if (*p == ' ' || *p == '\n')
        {
            *p = '\0';
            // 将参数添加到参数缓冲区argsbuf中
            *(pa++) = last_p;
            last_p = p + 1;
            // 遇到换行符n\，表示一组参数读取完，调用run函数执行程序
            if (*p == '\n')
            {
                *pa = 0;
                run(argv[1], argsbuf);
                pa = args;
            }
        }
        p++;
    }
    // 如果最后一行不是空行，再处理一次
    if (pa != args)
    {
        *p = '\0';
        *(pa++) = last_p;
        *pa = 0;
        run(argv[1], argsbuf);
    }
    while (wait(0) != -1) // 等待所有子进程结束
    {
    };
    exit(0);
}