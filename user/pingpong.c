// user/pingpong.c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h" //系统调用接口

// // 用到的系统调用
// int pipe(int p[])	创建一个管道，把read/write文件描述符放在p[0]和p[1]中   (创建管道)
// int fork()	创建一个进程，返回子进程的PID   (创建子进程)
// int write(int fd, char *buf, int n)	从buf 写n 个字节到文件描述符fd; 返回n   (向管道里面写数据)
// int read(int fd, char *buf, int n)	将n 个字节读入buf；返回读取的字节数；如果文件结束，返回0  (读取管道数据)
// int getpid()	返回当前进程的PID  (获取进程pid)

// 定义读写宏常量
#define RE 0
#define WR 1

int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放命令行参数
{
    // 创建两个管道 ...(如fd_c2p[RE]是fd_c2p管道的读取端，fd_c2p[WR]是写入端)
    int fd_c2p[2]; // 子进程 -> 父进程
    int fd_p2c[2]; // Parent to Child (父进程 -> 子进程) 的通信
    pipe(fd_c2p);
    pipe(fd_p2c);

    // 在执行fork之前，只有原始进程（父进程），即（[原始进程] -> -> -> fork()），执行之后，系统克隆一个跟原始进程一模一样的子进程
    // 克隆成功会返回其PID（大于0的整数），克隆失败返回-1(父进程)
    // 克隆成功在子进程中返回0
    int PID = fork();

    if (PID < 0) // fork() 返回 -1 表示创建失败
    {
        fprintf(2, "fork failed\n");
        exit(1);
    }

    // 创建进程成功后，有两个进程，相当于两个一模一样的代码，父进程和子进程，父进程中PID大于0，子进程中PID等于0

    // 小心死锁问题，如果父进程与子进程都是WR RE，一样的顺序，那么两个进程都等着对方WR后再RE，就会造成死锁
    if (PID > 0) // 父进程块
    {
        write(fd_p2c[WR], "s", 1); // 像fd_p2c管道里面写入一个字节
        close(fd_p2c[WR]);     // 写完关闭管道

        char buf;
        read(fd_c2p[RE], &buf, 1); // 同时接收子进程写入管道的字节并打印
        close(fd_c2p[RE]);     // 读完关闭管道
        printf("%d: received pong\n", getpid());
    }

    if (PID == 0) // 子进程块
    {
        char buf;
        read(fd_p2c[RE], &buf, 1); // 同时接收父进程写入管道的字节并打印
        close(fd_p2c[RE]);     // 读完关闭管道
        printf("%d: received ping\n", getpid());

        write(fd_c2p[WR], "f", 1); // 像fd_c2p管道里面写入一个字节
        close(fd_c2p[WR]);     // 写完关闭管道
    }

    exit(0);
}