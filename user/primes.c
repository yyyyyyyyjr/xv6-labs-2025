// user/primes.c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// // 用到的系统调用
// int pipe(int p[])	创建一个管道，把read/write文件描述符放在p[0]和p[1]中   (创建管道)
// int fork()	创建一个进程，返回子进程的PID   (创建子进程)
// int write(int fd, char *buf, int n)	从buf 写n 个字节到文件描述符fd; 返回n   (向管道里面写数据)
// int read(int fd, char *buf, int n)	将n 个字节读入buf；返回读取的字节数；如果文件结束，返回0  (读取管道数据)
// int getpid()	返回当前进程的PID  (获取进程pid)

// 定义读写宏常量
#define RE 0
#define WR 1

void sieve(int pleft[2]) // 接收左管道的函数，用来消除质数
{
    int p;
    read(pleft[RE], &p, sizeof(p)); // p表示从左通道接收的第一个质数
    if (p == -1)
    { // 读取到-1表示结束，退出进程
        exit(0);
    }
    printf("prime %d\n", p); // 接收到的数字

    // 创建新的右管道
    int pright[2];
    pipe(pright);

    // 在执行fork之前，只有原始进程（父进程），即（[原始进程] -> -> -> fork()），执行之后，系统克隆一个跟原始进程一模一样的子进程
    // 克隆成功会返回其PID（大于0的整数），克隆失败返回-1(父进程)
    // 克隆成功在子进程中返回0
    int PID = fork();
    if (PID < 0) // 创建子进程失败
    {
        fprintf(2, "fork failed\n");
        exit(1);
    }
    if (PID == 0) // 对应右邻居（右边的子进程）
    {
        close(pright[WR]); // 有邻居只用读，左邻居只用写(关闭相应功能)
        close(pleft[RE]);  // 这个是父进程的左管道，前面打开了进行了读操作，也需要关掉
        sieve(pright);     // 递归调用函数，相当于创建的子进程在不断地创建新的子进程
    }
    if (PID > 0) // 当前进程（父进程）
    {
        close(pright[RE]); // 不用右管道的读
        // 从左边管道接收数据
        int buf;
        while (read(pleft[RE], &buf, sizeof(buf)) && buf != -1) // 不断从左通道接收数据
        {
            if (buf % p != 0) // 判断接收的数字不是第一个数字p的倍数，才可以往右边管道写入
            {
                write(pright[WR], &buf, sizeof(buf));
            }
        }
        buf = -1; // 传输完数据后要结束进程，先传-1给右边让右边子进程结束，然后相应结束自己
        write(pright[WR], &buf, sizeof(buf));
        wait(0); // 等待右边子进程结束
        exit(0);
    }
}

int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放命令行参数
{
    // 创建初始管道，传输第一批数据
    int intput_pipe[2];
    pipe(intput_pipe);

    // 在执行fork之前，只有原始进程（父进程），即（[原始进程] -> -> -> fork()），执行之后，系统克隆一个跟原始进程一模一样的子进程
    // 克隆成功会返回其PID（大于0的整数），克隆失败返回-1(父进程)
    // 克隆成功在子进程中返回0
    int PID = fork(); // 创建第一个子进程
    if (PID < 0)      // 创建子进程失败
    {
        fprintf(2, "fork failed\n");
        exit(1);
    }

    if (PID == 0) // 右邻居子进程操作
    {
        close(intput_pipe[WR]); // 右边子进程不用左边管道的写端（只读）
        sieve(intput_pipe);
        exit(0);
    }

    if (PID > 0) // 当前父进程操作
    {
        close(intput_pipe[RE]); // 父进程只给右边写数据，关闭读端
        // 写入2--35的整数
        int i;
        for (int i = 2; i <= 35; i++)
        {
            write(intput_pipe[WR], &i, sizeof(i));
        }
        // 写入结束标志
        i = -1;
        write(intput_pipe[WR], &i, sizeof(i));
        close(intput_pipe[WR]);
    }
    wait(0); // 等待子进程结束
    exit(0);
    return 0;
}