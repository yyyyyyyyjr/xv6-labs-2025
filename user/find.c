// user/find.c
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

// // 用到的系统调用
// int open(char *file, int flags)	打开一个文件；flags表示read/write；返回一个fd（文件描述符）
// int fstat(int fd, struct stat *st)	将打开文件fd的信息放入*st
// int read(int fd, char *buf, int n)	将n 个字节读入buf；返回读取的字节数；如果文件结束，返回0
// int stat(char *file, struct stat *st)	将指定名称的文件信息放入*st

void find(char *path, char *target) // 递归函数插值path的目录下是否有目标文件target
// 其中path代表路径，也是指向路径的指针
// 如find(argv[1], argv[2])，即find(".", "b")；
// 此时argv[1]的地址复制给了path，并且为一个char指针类型，指向对应字符串的起始内存地址
{
    char buf[512], *p; // buf是临时存放字符串的一个缓冲区
    int fd;            // 文件描述符，为一个非负整数，操作系统内核中每一个文件都有一个对应的数字
    struct dirent de;  // 目录条目，结构体，包括文件或者目录的inode号和名称
    struct stat st;    // 文件状态，结构体，包括类型，设备号，inode号，链接数，文件大小
    // 打开目录  // fd即为打开的目录文件
    if ((fd = open(path, 0)) < 0) // 打开path下的目录，若打开失败则返回
    {
        fprintf(2, "find: cannot open %s\n", path);
        return;
    }
    // 获取目录的状态信息
    if (fstat(fd, &st) < 0) // 将目标目录的信息放入st中，若石失败则关闭fd并返回
    {
        fprintf(2, "find: cannot stat %s\n", path);
        close(fd);
        return;
    }
    char *filename; // 定义指向路径path中文件名的指针
    switch (st.type)
    {
        // 如果是文件
    case T_FILE:

        // 让前面声明的filename指向真正文件名
        for (filename = path + strlen(path); filename >= path && *filename != '/'; filename--)
            filename++;
        // strlen传入两个指针，对其指向的字符串内容进行比较 比较真正文件名和目标名字的指针
        if (strcmp(filename, target) == 0)
        {
            printf("%s\n", path);
        }
        break;

        // 如果是目录
    case T_DIR:
        // 拼接目录前，需要考虑当前路径与下一个拼接的路径的总长度，不能超过我们设置的缓冲区
        // 即当前目录+'/'+一个文件最大长度+'\0' < buf(预先设置的缓冲区)
        // 为了防止拼接后的新路径超出我们的临时缓冲区 `buf` 的大小，必须先进行安全检查。
        if (strlen(path) + 1 + DIRSIZ + 1 > sizeof buf)
        {
            printf("find: path too long\n"); // 如果超过缓冲区则结束继续比较
            break;
        }
        strcpy(buf, path);     // 为拼接做准备，把path复制到buf里面
        p = buf + strlen(buf); // p先指向buf的末尾
        *p++ = '/';            // buf末尾位置加上一个/，p再往后移一位，即指向需要拼接的首地址
        // 读取目录项
        // 从fd这个文件描述符对应的文件里面读取数据放入目录条目de里面，大小为de这么大
        // == 检测读取的数量是不是等于de的大小，即读满了
        while (read(fd, &de, sizeof(de)) == sizeof(de))
        {
            if (de.inum == 0) // 若de对应号为0表示为空则跳过后面执行
                continue;
            memmove(p, de.name, DIRSIZ); // 把de的文件名称复制到p对应的地址上，即实现拼接
            p[DIRSIZ] = 0;               // 在结尾加\0
            // 获取目录项状态信息
            if (stat(buf, &st) < 0) // 把拼接好的buf路径信息放在st里面，失败则打印并跳过后面
            {
                printf("find: cannot stat %s\n", buf);
                continue;
            }
            // 先用最简单的方式，检查原始文件名 de.name
            if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
            {
                continue; // 如果是 "." 或 ".."，直接跳过，什么都不用干了
            }
            // 如果不是 "." 或 ".."，再根据 stat 获取到的类型来决定下一步
            if (st.type == T_DIR)
            {
                // 如果是目录，就进行递归调用
                find(buf, target);
            }
            else if (st.type == T_FILE)
            {
                // 如果是文件，就和目标文件名进行比较
                if (strcmp(de.name, target) == 0)
                {
                    printf("%s\n", buf); // 找到了，打印完整路径
                }
            }
        }
        break;
    }
    close(fd); // 关闭目录
}

int main(int argc, char *argv[]) // 参数1表示命令行参数数量，参数2依次存放指向各个参数的指针
// 如find . b，则argc = 3， argv里面都是char类型的指针，[0]->"find" [1]->"." [2]->"b"
{
    if (argc < 3)
    {
        exit(0);
    }
    find(argv[1], argv[2]);
    exit(0);
}