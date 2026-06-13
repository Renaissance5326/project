基于UDP的TFTP文件传输项目

## 一、TFTP传输模型的介绍

​	基于UDP通信的TFTP（Trivial File Transfer Protocol，简单文件传输协议）模型是一种用于在网络上进行文件传输的简单协议。TFTP设计简单，易于实现，通常用于传输小文件或在不支持复杂协议的环境中使用

### 1.1 协议概述

TFTP使用UDP（User Datagram Protocol，用户数据报协议）作为传输层协议，默认端口号为69。

TFTP协议设计简单，仅支持五种类型的报文，分别是：
RRQ（Read Request）：客户端请求读取文件。
WRQ（Write Request）：客户端请求写入文件。
DATA：数据传输报文。
ACK：确认报文。
ERROR：错误报文。

### 1.2 通信流程

TFTP的通信流程通常分为两个阶段：**请求阶段和传输阶段**

#### 1.2.1 请求阶段

**客户端发送RRQ或WRQ**：客户端向服务器发送RRQ或WRQ报文，请求读取或写入文件。RRQ报文包含文件名和传输模式（通常是“netascii”或“octet”），WRQ报文类似。
**服务器响应**：服务器接收到RRQ或WRQ后，会分配一个新的UDP端口用于数据传输，并发送ACK（对于WRQ）或直接发送DATA（对于RRQ）作为响应。

#### 1.2.2 传输阶段

**数据传输**：在RRQ请求中，服务器开始发送DATA报文，每个DATA报文包含一个块编号和数据块。客户端接收到DATA报文后，发送ACK报文确认接收到的块编号。在WRQ请求中，客户端
发送DATA报文，服务器发送ACK报文确认。
**块编号**：每个DATA报文和ACK报文都包含一个16位的块编号，从1开始递增。块编号用于确保数据的有序传输和确认。
**结束传输**：当传输的文件大小小于512字节时，DATA报文的数据部分小于512字节，表示传输结束。对于WRQ请求，客户端发送一个小于512字节的DATA报文表示传输结束。

### 1.3 报文格式

![image-20250819172722418](C:\Users\吴佳鑫\AppData\Roaming\Typora\typora-user-images\image-20250819172722418.png)

```c++
有关错误码对应的信息：
0   未定义，差错错误信息
1   File Not Found
2   访问违规
3   磁盘满或分配超出。
4   非法操作
5   未知的传输ID。
6   文件已存在
7   没有该用户
```

### 1.4 传输模型

![image-20250819175003804](C:\Users\吴佳鑫\AppData\Roaming\Typora\typora-user-images\image-20250819175003804.png)

## 二、项目流程图

### 2.1 客户端流程图

主程序流程图

![image-20250820083825807](C:\Users\吴佳鑫\AppData\Roaming\Typora\typora-user-images\image-20250820083825807.png)

上传流程

![image-20250820083902849](C:\Users\吴佳鑫\AppData\Roaming\Typora\typora-user-images\image-20250820083902849.png)

文件下载流程

![image-20250820083935005](C:\Users\吴佳鑫\AppData\Roaming\Typora\typora-user-images\image-20250820083935005.png)

### 2.2客户端源码实现

#### 1>tftp_client.h

```c++
#pragma once

//引入头文件
#include<myhead.h>

class tftp_client {
private:
    //服务器端口号
    static const int port = 6666;
    //协议包的大小
    static const int BUFFER_SIZE = 516;
    //套接字
    int sfd;
    //接收服务器的IP地址和端口号
    struct sockaddr_in server_addr;
    //下载
    int doDownload();
    //上传
    int doUpload();
    //清屏
    void clearscream();
    //等待输入
    void waitFORinput();
    //展示菜单
    void showMenu();

public:
    //构造函数
    tftp_client(const string& server_ip);
    //析构函数
    ~tftp_client();
    //运行客户端
    void run();
};
```

#### 2>tftp_client.cpp

```c++
#include"tftp_client.h"

//定义错误宏，输出错误所在的行，函数，文件名
#define ERR_LOG(msg) do{\
    perror(msg);\
    cout<<__LINE__<<" "<<__func__<<" "<<__FILE__<<endl;\
}while(0);

tftp_client::tftp_client(const string & server_ip) {
    //创建套接字
    this->sfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(this->sfd == -1) {
        ERR_LOG("socket error");
        return ;
    }
    //填充服务器结构体
    server_addr.sin_addr.s_addr = inet_addr(server_ip.c_str());
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
}

tftp_client::~tftp_client() {
    if(sfd > 0) {
        close(sfd);
    }
}

void tftp_client::run() {
    while(true) {
        showMenu();
        char choice;
        cin >> choice;
        waitFORinput();
        switch(choice) {
        case '1':
            doDownload();
            break;
        case '2':
            doUpload();
            break;
        case '3':
            return;
        default:
            cout << "您输入的功能有误,请重新输入" << endl;
            break;
        }
        //清屏
        clearscream();
    }
}

// 下载函数的定义
int tftp_client::doDownload() {
    // 存储要下载的文件名
    string filename;
    // 请输入要下载的文件文件名称：
    cout << "请输入要下载的文件名称:" ;
    // 既可以输入无空格的字符串，也可以输入有空格的字符串
    getline(cin, filename);

    // 封装下载请求
    char buf[BUFFER_SIZE] = "";
    int size=sprintf(buf, "%c%c%s%c%s%c", 0, 1, filename.c_str(), 0, "octet", 0);

    // 向服务器发送请求  strlen遇到\0结束，但是buf没有以\0结尾
    //sendto(sfd, buf, strlen(buf), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
    sendto(sfd, buf, size, 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
    // 循环接收服务器发来的数据包
    size_t recv_len;
    // 记录接收的数据块编号
    unsigned short num = 1;
    // 接收服务器地址信息结构体的大小
    socklen_t socklen = sizeof(server_addr);
    // 定义有关文件操作的遍历
    int flag = 0;
    // 文件描述符
    int fd;

    // 启动循环
    while(1) {
        // 清空消息容器
        bzero(buf, BUFFER_SIZE);

        // 读取服务器发来的消息
        recv_len = recvfrom(sfd, buf, BUFFER_SIZE, 0, (struct sockaddr*)&server_addr, &socklen);
        if(recv_len < 0) {
            ERR_LOG("recvfrom error");
            return -1;
        }

        // 对读取下来的数据进行分析
        // 判断是否为数据包
        if(3 == buf[1]) {
            // 读取数据操作
            // 打开文件操作
            // 表示文件没有被打开
            if(flag == 0) {
                fd = open(filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
                // 标识文件是否被打开
                if(fd == -1) {
                    ERR_LOG("open error");
                    return -1;
                }
                // 更改标识位
                flag = 1;
            }
            
            // 判断数据
            // 表示是传过来的相应的数据包
            if(htons(num) == *(unsigned short *)(buf + 2)) {
                // 将数据包中的数据写入文件
                if(write(fd, buf + 4, recv_len - 4) < 0) {
                    ERR_LOG("write error");
                    close(fd);
                    break;
                }

                // 组装 ACK 包，发送给服务器
                buf[1] = 4;
                if(sendto(sfd, buf, 4, 0, (struct sockaddr*)&server_addr, socklen) < 0) {
                    ERR_LOG("sendto error");
                    close(fd);
                    return -1;
                }

                // 判断收取的数据长度是否小于容器长度
                if(recv_len < BUFFER_SIZE) { // 表示该数据包是最后一个数据包了
                    cout << "-------文件下载完成-------" << endl;
                    close(fd);
                    return 0;
                }
                
                // 块编号自增
                num++;
            }
        } else if(5 == buf[1]) {
            // 说明有错误信息
            cout << "error:" << buf + 4 << endl;
            // 出现错误时，文件也需要关闭
            if(flag == 1) {
                close(fd);
            }
            break;
        }
    }
    return 0;
}

// 上传函数的定义
int tftp_client::doUpload() {
    // 存储要上传的文件名
    string filename;
    // 请输入要上传的文件名：
    cout << "请输入要上传的文件名:";
    getline(cin, filename);
    // 检查文件是否存在
    // 以只读的形式打开文件，如果文件不存在，则报错
    int fd = open(filename.c_str(), O_RDONLY);
    // 文件不存在
    if(fd < 0) {
        if(errno == ENOENT) {
            cout << "文件不存在" << endl;
            return -2;
        }
        ERR_LOG("open error");
        return -1;
    }
    // 程序执行至此，表示文件存在
    // 构造上传请求
    char buf[BUFFER_SIZE] = "";
    int size = sprintf(buf, "%c%c%s%c%s%c", 0, 2, filename.c_str(), 0, "octet", 0);

    //发送上传请求
    if(sendto(sfd, buf, size, 0, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        ERR_LOG("sendto error");
        close(fd);
        return -1;
    }

    // 循环接收服务器发来的消息
    // 接收的消息长度
    size_t recv_len;
    // 消息块
    unsigned short num = 0;
    //接收地址结构体的长度
    socklen_t socklen=sizeof(server_addr);

    while(1) {
        // 清空容器
        bzero(buf, BUFFER_SIZE);
        // 读取服务器发来的消息
        recv_len = recvfrom(sfd, buf, BUFFER_SIZE, 0, (struct sockaddr*)&server_addr, &socklen);
        if(recv_len < 0) {
            ERR_LOG("recvfrom error");
            close(fd);
            return -1;
        }

        // 判断消息类型
        if(4 == buf[1]) {
            // 表示收到的是服务器发来的 ACK 包
            // 判断块编号
            if(htons(num) == *(unsigned short*)(buf + 2)) {
                // 修改为数据包
                buf[1] = 3;
                // 块编号自增
                num++;
                // 修改块编号
                *(unsigned short*)(buf + 2) = htons(num);
            }

            // 组装下一个数据包
            // 从文件中读取数据
            int res = read(fd, buf + 4, BUFFER_SIZE - 4);
            if(res < 0) {
                // 说明读取失败
                ERR_LOG("read error");
                close(fd);
                return -1;
            }else if(res==0) {
                // 说明文件读完了
                cout << "------文件上传完成-------" << endl;
                close(fd);
                break;
            }

            // 向服务器发送数据包
            if(sendto(sfd, buf, res + 4, 0, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
                ERR_LOG("sendto error");
                close(fd);
                break;
            }
        } else if(5 == buf[1]) {
            // 表示服务器发来的是错误包
            cout << "error:" << buf+4<< endl;
            close(fd);
            return -1;
        }
    }
    return 0;
}

// 清屏函数的定义
void tftp_client::clearscream() {
    // 请输入任意字符进行清屏
    cout << "输入任意字符清屏" << endl;
    while(getchar() != '\n');
}

// 吸收垃圾字符的函数的定义
void tftp_client::waitFORinput() {
    while(getchar() != '\n');
}

// 菜单函数的定义
void tftp_client::showMenu() {
    // 清屏
    system("clear");
    cout << "******************基于UDP的TFTP文件传输********************" << endl;
    cout << "*********************1、下载************************" << endl;
    cout << "*********************2、上传************************" << endl;
    cout << "*********************3、退出************************" << endl;
    cout << "**********************************************************" << endl;
}
```

#### 3>main.cpp

```c++
#include<myhead.h>
#include"tftp_client.h"

int main(int argc, const char* argv[]) {
    if(argc < 2) {
        cout << "input error" << endl;
        cout << "eg:./a.out 192.168.28.129" << endl;
        return -1;
    }

    try {
        //实例化客户端
        tftp_client client(argv[1]);
        //运行客户端
        client.run();
    }
    catch(const std::exception& e){
        std::cerr << e.what() << '\n';
    }

    return 0;
}
```

#### 4>CMakeLists.txt

```cmake
#设置最小版本
cmake_minimum_required(VERSION 2.8)

#设置项目名称
project(tftp_client)

#设置c++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#添加可执行程序
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/tftp_client.cpp
)

#添加相关路径
target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${PROJECT_SOURCE_DIR}/header
)
```



### 2.3 服务器端流程图

1> 主程序流程图

<img src="D:\code\C++\项目\assets\image-20250820233825640.png" alt="image-20250820233825640" style="zoom:50%;" />

2> 下载请求流程图

<img src="D:\code\C++\项目\assets\image-20250820233910177.png" alt="image-20250820233910177" style="zoom:50%;" />

3> 上传请求流程图

<img src="D:\code\C++\项目\assets\image-20250820234026324.png" alt="image-20250820234026324" style="zoom:50%;" />

### 2.4服务器端源码实现

#### 1>tftp_server.h

```c++
#pragma once

#include<myhead.h>

//定义一个服务器类
class tftp_server {
private:
    //服务器端口号
    static const short port = 6666;
    static const int BUFF_SIZE = 516;

    //服务器套接字
    int sfd;
    //服务器套接字地址结构体
    struct sockaddr_in server_addr;

    //文件服务的根目录
    string root_dir;

    //处理读请求
    void headler_Read_Request(const char* filename,struct sockaddr_in client_addr,socklen_t socklen);
    //处理写请求
    void headler_Write_Request(const char* filename,struct sockaddr_in client_addr,socklen_t socklen);
    //发送错误信息给客户端
    int Error_send(const char* msg, struct sockaddr_in& client_addr);
    
public:
    tftp_server(const string &root=".");
    ~tftp_server();
    void run();
};
```

#### 2>tftp_server.cpp

```c++
#include"tftp_server.h"
//定义输出错误的宏
#define ERR_LOG(msg){\
    perror(msg);\
    cout<<__LINE__<<"  "<<__func__<<"  "<<__FILE__<<endl;\
}

tftp_server::tftp_server(const string& root) :root_dir(root) {
    //创建套接字
    sfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sfd < 0) {
        perror("socket error");
        return;
    }
    
    //设置端口号快速重用
    int set = 1;
    if(setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &set, sizeof(set)) < 0) {
        ERR_LOG("setsockopt error");
        return;
    }

    //填充服务器地址结构体
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    //表示可以接收任何ip地址的请求
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if(bind(sfd,(struct sockaddr*)&server_addr, sizeof(server_addr)) <0) {
        ERR_LOG("bind error");
        return;
    }
}

tftp_server::~tftp_server() {
    if(sfd > 0) {
        close(sfd);
    }
}

void tftp_server::run() {
    cout << "TFTP server started on port=" << port << endl;
    cout << "serving file from:" << root_dir << endl;

    //用于接收数据包
    char buf[BUFF_SIZE] = "";
    //用于接收客户端的地址结构体
    struct sockaddr_in client_addr;
    //用于接收客户端地址结构体的大小
    socklen_t socklen = sizeof(client_addr);

    //循环接收客户端请求
    while(true) {
        //清空buf
        bzero(buf, BUFF_SIZE);
        int size = recvfrom(sfd, buf, BUFF_SIZE, 0, (struct sockaddr*)&client_addr, &socklen);
        if(size < 0) {
            ERR_LOG("recvfrom error");
            return;
        }

        //解析数据包
        if(buf[0] != 0) continue;
        //获取文件名
        char* filename = buf + 2;
        //获取传输模式
        const char* mode = filename + strlen(filename) + 1;
        if(strcasecmp(mode, "octet") != 0) {
            Error_send("Only binary mode supportd", client_addr);
            continue;
        }

        switch(buf[1]) {
        case 1://表示接收到的是请求读的数据包
            cout << "read request filename:" << filename << endl;
            headler_Read_Request(filename, client_addr, socklen);
            break;
        case 2://表示接收到的是请求写的数据包
            cout << "write request filename:" << filename << endl;
            headler_Write_Request(filename, client_addr, socklen);
            break;
        default:
            Error_send("UNknown  request", client_addr);
            break;
        }
    }
}

//处理读请求
void tftp_server::headler_Read_Request(const char* filename, struct sockaddr_in client_addr, socklen_t socklen) {
    //补全文件路径
    string full_path = root_dir +'/'+ filename;

    //判断文件是否存在，如果存在将其打开
    int fd = open(full_path.c_str(), O_RDONLY);
    if(fd < 0) {
        Error_send("not find file", client_addr);
        return;
    }

    //用于构造数据包
    char buf[BUFF_SIZE] = "";
    //块编号
    unsigned short block_num = 1;

    //循环发送数据包
    while(1) {
        buf[0] = 0;
        buf[1] = 3;
        //设置块编号
        *(unsigned short*)(buf + 2) = htons(block_num);

        //读取文件数据
        int res = read(fd, buf + 4, BUFF_SIZE - 4);
        if(res < 0) {
            Error_send("read error", client_addr);
            close(fd);
            return;
        }

        //发送给客户端
        if(sendto(sfd, buf, res + 4, 0, (struct sockaddr*)&client_addr, socklen) < 0) {
            ERR_LOG("sendto error");
            close(fd);
            return;
        }

        //接收客户端发来的ACK数据报
        do {
            if(recvfrom(sfd, buf, BUFF_SIZE, 0, (struct sockaddr*)&client_addr, &socklen) < 0) {
                ERR_LOG("recvfrom error");
                close(fd);
                return;
            }
            //buf[1]==4 保证是ACK数据包       保证块编号相同
        } while(buf[1] != 4 && ntohs(*(unsigned short*)(buf + 2)) != block_num);

        //如果是最后一个数据包，退出循环
        if(res < BUFF_SIZE - 4) {
            break;
        }

        //块报文自增
        block_num++;
    }
    //关闭文件描述符
    close(fd);
}

//处理写请求
void tftp_server::headler_Write_Request(const char* filename, struct sockaddr_in client_addr, socklen_t socklen) {
    //补全路径
    string full_path = root_dir + '/' + filename;

    //创建一个用于存储的文件
    int fd = open(full_path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0664);
    if(fd < 0) {
        Error_send("open error", client_addr);
        return;
    }

    //用于接收数据包
    char buf[BUFF_SIZE] = "";
    //块编号
    unsigned short block_num = 0;

    //向客户端回复一个ACK包
    buf[0] = 0;
    buf[1] = 4;
    *(unsigned short*)(buf + 2) = htons(block_num);
    if(sendto(sfd, buf, 4, 0, (struct sockaddr*)&client_addr, socklen) < 0) {
        ERR_LOG("sendto error");
        close(fd);
        return;
    }

    //循环接收数据包
    while(1) {
        int size = recvfrom(sfd, buf, BUFF_SIZE, 0, (struct sockaddr*)&client_addr, &socklen);
        if(size < 0) {
            Error_send("recvfrom error", client_addr);
            close(fd);
            return;
        }

        //判断是否为相应的数据包
        if(3 == buf[1] && ntohs(*(unsigned short*)(buf + 2)) == (block_num + 1)) {
            //将数据写入相应文件中
            if(write(fd, buf + 4, size - 4) < 0) {
                Error_send("write error", client_addr);
                close(fd);
                return;
            }
            //块编号自增
            block_num++;

            //向客户端回复一个ACK包
            buf[1] = 4;
            *(unsigned short*)(buf + 2) = htons(block_num);
            if(sendto(sfd, buf, 4, 0, (struct sockaddr*)&client_addr, socklen) < 0) {
                Error_send("sendto error", client_addr);
                close(fd);
                return;
            }

            //判断是否为最后一个数据包
            if(size < BUFF_SIZE) {
                break;
            }
        }
    }
    close(fd);
}

//发送错误信息给客户端
int tftp_server::Error_send(const char* msg, struct sockaddr_in& client_addr) {
    char buf[BUFF_SIZE] = "";

    //构造错误数据包
    buf[0] = 0;
    buf[1] = 5;
    buf[2] = 0;
    buf[3] = 1;
    strcpy(buf + 4, msg);
    //strlen(msg)+5 需要补全字符串结尾的\0
    if(sendto(sfd, buf, strlen(msg) + 5, 0, (struct sockaddr*)&client_addr, sizeof(client_addr)) < 0) {
        ERR_LOG("sendto error");
        return -1;
    }
    return 0;
}
```

#### 3>main.cpp

```c++
#include"tftp_server.h"

int main(int argc, const char *argv[]){
    try{
        string root_dir = (argc > 1) ? argv[1] : ".";
        tftp_server server(root_dir);
        server.run();
    }
    catch(const std::exception& e){
        std::cerr << e.what() << '\n';
        return -1;
    }
    
    return 0;
}
```

#### 4>CMakeLists.txt

```cmake
#设置cmake最低版本
cmake_minimum_required(VERSION 2.8)

#设置项目名称
project(tftp_server)

#设置c++版本
set(CXX_STANDARD 11)
set(CXX_STANDARD_REQUIRED ON)

#添加可执行文件
add_executable(${PROJECT_NAME}
    src/main.cpp
    src/tftp_server.cpp
)

#添加相关路径
target_include_directories(${PROJECT_NAME}
    PRIVATE
    ${PROJECT_SOURCE_DIR}/header
)
```



## 补充：

```c++
1、__LINE__：宏会被替换为当前代码所在的行号（整数）
__func__：宏会被替换为当前所在函数的名称（字符串）
__FILE__：宏会被替换为当前源代码文件的名称（字符串）
    
2、string s;     s.c_str() 可以将c++风格的字符串转化为c风格的字符串

3、errno==ENOENT 文件不存在
    
4、strlen() 以字符串中的\0为结尾，如果字符串没有以\0结尾，则不能使用  
    
5、始终要保证发送的第一个数据包的块编号为1
```

