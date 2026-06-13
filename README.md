# C++ 系统编程经典项目源码整理

本仓库整理了 6 个经典的 C++ 系统编程与网络编程项目源码。所有代码均已解耦并规范化头文件引用（去除了对全局 `/usr/include/myhead.h` 的隐藏依赖，完全使用标准 C/C++ 库及 POSIX 系统调用接口），可以在支持 C++11/17 及 POSIX 标准的 Linux/WSL 环境下直接编译运行。

此外，本仓库在根目录下提供了一个独立、注释详尽的 [myhead.h](file:///D:/code/C++/项目/myhead.h) 头文件，供学习和参考所有涉及的标准头文件和系统调用头文件。

---

## 📂 项目列表

1. **`student_manager`** (学生管理系统)
   * **描述**: 基于 SQLite3 数据库实现的简易学生信息管理系统，支持添加、修改、删除和查询学生信息。
   * **编译依赖**: `sqlite3` 数据库库。
2. **`threadPool`** (多线程线程池)
   * **描述**: C++ 语言实现的经典多线程线程池，利用 C++11 标准的多线程并发库（`std::thread`、`std::mutex`、`std::condition_variable` 等）进行封装。
   * **编译依赖**: 标准 C++ 线程库。
3. **`tftp_client` & `tftp_server`** (TFTP 网络文件传输系统)
   * **描述**: 基于 UDP 协议与 TFTP 传输协议实现的经典客户端与服务端，支持文件的上传（Upload）与下载（Download）功能。
   * **编译依赖**: POSIX 套接字网络库。
4. **`chatRoom` (`chatClient` & `chatServer`)** (多线程 TCP 聊天室)
   * **描述**: 基于 TCP 协议实现的多人在线聊天室系统。服务端使用线程池并发处理客户端连接，实现登录、群发广播和优雅退出等协议处理。
   * **编译依赖**: POSIX 套接字网络库、标准 C++ 线程库。
5. **`dictionary` (`dicclient` & `dicserver`)** (网络电子词典)
   * **描述**: 基于 TCP 协议与 SQLite3 数据库的网络电子词典。支持用户注册、登录、查询英文单词（自动读取 `dict.txt` 并存入数据库）、记录历史查询记录等丰富功能。
   * **编译依赖**: POSIX 套接字网络库、SQLite3 数据库库、标准 C++ 线程库。

---

## 🛠️ 编译与运行说明

本仓库已配置统一的 **CMake** 构建系统。

### 1. 安装依赖环境 (以 Ubuntu/WSL 为例)
编译本项目需要安装 `g++`、`cmake` 以及 `sqlite3` 库：
```bash
sudo apt-get update
sudo apt-get install build-essential cmake sqlite3 libsqlite3-dev
```

### 2. 一键编译所有项目
您可以在仓库根目录下，直接使用 CMake 编译所有的 8 个目标程序（包含各项目的客户端与服务端）：
```bash
# 创建并进入构建目录
mkdir build && cd build

# 生成 Makefile
cmake ..

# 编译所有项目
make
```
编译完成后，生成的可执行二进制文件将会输出在各项目对应的构建子目录中。

### 3. 单独编译某个项目
如果您只想编译其中某一个项目，可以使用 `g++` 或进入其子目录编译：

*   **`student_manager`**:
    ```bash
    g++ -std=c++11 student_manager/main.cpp -lsqlite3 -o student_manager
    ```
*   **`threadPool`**:
    ```bash
    g++ -std=c++11 -pthread threadPool/main.cpp threadPool/threadPool.cpp -o test_threadpool
    ```
*   **`tftp_client` / `tftp_server`**:
    ```bash
    # 客户端
    g++ -std=c++11 tftp_client/src/*.cpp -I tftp_client/header -o tftp_client
    # 服务端
    g++ -std=c++11 tftp_server/src/*.cpp -I tftp_server/header -o tftp_server
    ```
*   **`chatRoom` (客户端与服务端)**:
    ```bash
    # 客户端
    g++ -std=c++11 -pthread chatRoom/chatClient/src/*.cpp -I chatRoom/chatClient/header -o chat_client
    # 服务端
    g++ -std=c++11 -pthread chatRoom/chatServer/src/*.cpp -I chatRoom/chatServer/header -o chat_server
    ```
*   **`dictionary` (客户端与服务端)**:
    ```bash
    # 客户端
    g++ -std=c++17 -pthread dictionary/dicclient/*.cpp -I dictionary/dicclient -o dic_client
    # 服务端
    g++ -std=c++17 -pthread dictionary/dicserver/src/*.cpp -I dictionary/dicserver/src -lsqlite3 -o dic_server
    ```

---

## 📖 关于 `myhead.h`

根目录下的 `myhead.h` 文件已被解耦独立，专为学习参考而保留。在它里面收录了上述所有项目中涉及的：
1. **标准 C 库头文件** (I/O, 内存分配, 字符串操作, 系统错误等)
2. **标准 C++ 库头文件** (STL 容器, 互斥锁, 条件变量, 多线程, 智能指针等)
3. **Linux / POSIX 套接字与网络编程库头文件** (网络套接字 API, IP地址与字节序转换等)
4. **数据库 SQLite3 库头文件**

所有的 `#include` 行上都用中文附有详细的功能注释和典型 API 说明，可随时打开查阅。
