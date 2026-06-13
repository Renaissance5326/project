#ifndef MYHEAD_H
#define MYHEAD_H

/* ==========================================================================
 *                          标准 C 库头文件 (C Standard Library)
 * ========================================================================== */

#include <stdio.h>
// 作用: 标准输入输出库。
// 常用函数: 
//   - printf: 格式化输出到控制台。
//   - scanf: 从控制台读取格式化输入。
//   - sprintf: 格式化数据并写入字符串缓冲区。
//   - getchar: 从标准输入读取一个字符。
//   - perror: 打印系统错误信息 (将 errno 翻译为人类可读文本)。

#include <stdlib.h>
// 作用: 标准工具库。包含内存分配、进程控制、转换等函数。
// 常用函数:
//   - exit: 终止当前进程。
//   - atoi: 将字符串转换为整型数 (ASCII to Integer)。
//   - system: 执行操作系统命令 (如 system("clear") 清屏)。
//   - malloc / free: 动态内存分配与释放。

#include <string.h>
// 作用: C 风格字符串处理与内存操作库。
// 常用函数:
//   - memcpy: 内存拷贝。
//   - memset: 将某一块内存全部设置为指定的值。
//   - strncpy: 安全拷贝指定长度的字符串。
//   - strlen: 获取字符串长度。
//   - strcasecmp: 忽略大小写的字符串比较。

#include <time.h>
// 作用: 时间与日期处理库。
// 常用函数:
//   - time: 获取当前系统时间戳。
//   - ctime: 将时间戳转换为可读的字符串格式。

#include <errno.h>
// 作用: 系统错误号定义。
// 常用全局变量:
//   - errno: 存放最近一次系统调用失败的错误码。


/* ==========================================================================
 *                         标准 C++ 库头文件 (C++ Standard Library)
 * ========================================================================== */

#include <iostream>
// 作用: C++ 标准输入输出流。
// 常用对象:
//   - std::cout: 标准输出流。
//   - std::cin: 标准输入流。
//   - std::cerr: 标准错误流。
//   - std::endl: 输出换行并刷新缓冲区。
//   - std::getline: 从输入流中读取一行字符串 (包含空格)。

#include <vector>
// 作用: STL 动态数组容器。
// 常用操作: push_back、emplace_back、size、begin、end，用于管理动态连续内存的对象集合。

#include <queue>
// 作用: STL 队列容器 (先进先出 FIFO)。
// 常用操作: push、pop、front、empty，常用于任务队列、消息缓冲等。

#include <string>
// 作用: STL 字符串类。
// 提供安全、方便的字符串操作，免去了手动管理 C 风格字符数组的内存麻烦。

#include <mutex>
// 作用: C++11 互斥锁及相关同步工具。
// 常用类:
//   - std::mutex: 互斥锁，保护共享资源免受多线程同时访问。
//   - std::lock_guard: RAII 方式自动加锁和解锁。
//   - std::unique_lock: 更加灵活的 RAII 锁，支持手动解锁及条件变量配合使用。

#include <thread>
// 作用: C++11 线程支持库。
// 常用类/命名空间:
//   - std::thread: 创建与管理线程。
//   - std::this_thread::get_id(): 获取当前线程的 ID。
//   - std::this_thread::sleep_for(): 让当前线程休眠一段时间。

#include <condition_variable>
// 作用: C++11 条件变量同步工具。
// 用于多线程之间的等待/唤醒机制 (生产者-消费者模式必备)。
// 常用方法: wait (阻塞等待通知)、notify_one (唤醒一个等待线程)、notify_all (唤醒所有等待线程)。

#include <functional>
// 作用: C++11 函数对象与包装器。
// 常用类:
//   - std::function<void()>: 通用函数包装器，常用于存储回调函数、线程池任务等。

#include <utility>
// 作用: STL 通用工具库。
// 常用函数:
//   - std::move: 将对象转换为右值引用，实现高效的移动语义 (防止多余的拷贝)。

#include <memory>
// 作用: C++11 智能指针。
// 常用类/函数:
//   - std::shared_ptr: 共享所有权的智能指针 (引用计数)。
//   - std::make_shared: 安全且高效地分配内存并返回 shared_ptr。

#include <stdexcept>
// 作用: C++ 标准异常类。
// 常用类:
//   - std::runtime_error: 运行时错误异常。
//   - std::exception: 基类异常。

#include <chrono>
// 作用: C++ 时间与高精度计时库。
// 常用类型:
//   - std::chrono::milliseconds: 毫秒。
//   - std::chrono::seconds: 秒。

#include <fstream>
// 作用: C++ 文件流操作。
// 常用类:
//   - std::ifstream: 输入文件流，用于读文件。
//   - std::ofstream: 输出文件流，用于写文件。


/* ==========================================================================
 *                    POSIX & Linux 系统编程/网络编程头文件
 * ========================================================================== */

#include <sys/types.h>
// 作用: POSIX 基本系统数据类型定义。
// 例如: size_t, ssize_t, pid_t, mode_t 等。

#include <sys/stat.h>
// 作用: 文件属性与状态查询。
// 常用函数:
//   - stat: 获取文件大小、权限、修改时间等信息。
//   - chmod: 修改文件权限。

#include <fcntl.h>
// 作用: 文件控制与打开选项。
// 常用函数:
//   - open: 打开或创建底层文件描述符。
// 常用常量: O_RDONLY (只读), O_WRONLY (只写), O_CREAT (若不存在则创建)。

#include <unistd.h>
// 作用: POSIX 操作系统 API (Unix Standard)。
// 常用函数:
//   - close: 关闭文件描述符/套接字。
//   - read / write: 对文件描述符进行读写操作。
//   - sleep: 挂起当前线程 (单位秒)。

#include <sys/socket.h>
// 作用: 网络套接字 API 的核心接口。
// 常用函数/常量:
//   - socket: 创建套接字。
//   - bind: 将套接字与 IP/端口 绑定。
//   - listen: 设置服务器套接字为监听状态。
//   - accept: 阻塞接收客户端的连接。
//   - connect: 客户端连接服务器。
//   - send / recv: TCP 协议下的收发函数。
//   - sendto / recvfrom: UDP 协议下的收发函数。
//   - setsockopt: 设置套接字属性 (如设置端口重用 SO_REUSEADDR)。

#include <netinet/in.h>
// 作用: 网际协议族地址族结构体定义。
// 常用结构体:
//   - struct sockaddr_in: IPv4 地址信息结构体 (包括端口和 IP 地址)。

#include <arpa/inet.h>
// 作用: IP 地址转换函数与字节序转换工具。
// 常用函数:
//   - inet_addr: 将 "192.168.1.1" 这类点分十进制的 IP 字符串转换为 32位网络字节序整数。
//   - inet_ntoa: 将网络字节序的 IP 转换为字符串形式。
//   - htons / ntohs: 主机与网络字节序之间进行 16位短整数 (端口) 转换。
//   - htonl / ntohl: 主机与网络字节序之间进行 32位长整数 (IP、类型码) 转换。


/* ==========================================================================
 *                          第三方/数据库库头文件
 * ========================================================================== */

#include <sqlite3.h>
// 作用: SQLite3 嵌入式轻量级数据库 API。
// 常用函数:
//   - sqlite3_open: 打开或创建数据库文件。
//   - sqlite3_exec: 执行 SQL 语句。
//   - sqlite3_close: 关闭数据库连接。
//   - sqlite3_free: 释放错误消息申请的内存空间。
//   - sqlite3_errmsg: 获取最近一次操作失败的详细英文描述。

#endif // MYHEAD_H
