cmake_minimum_required(VERSION 3.12)
project(CPP_System_Projects CXX)

# 设置全局编译属性
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加子模块项目
add_subdirectory(threadPool)
add_subdirectory(student_manager)
add_subdirectory(tftp_client)
add_subdirectory(tftp_server)
add_subdirectory(chatRoom/chatClient)
add_subdirectory(chatRoom/chatServer)
add_subdirectory(dictionary/dicclient)
add_subdirectory(dictionary/dicserver)
