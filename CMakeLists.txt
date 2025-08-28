cmake_minimum_required(VERSION 3.14)
project(BoostDemo)

# 设置 CMake 政策
if(POLICY CMP0144)
    cmake_policy(SET CMP0144 NEW)  # 使用新的 <PACKAGENAME>_ROOT 变量政策
endif()
if(POLICY CMP0167)
    cmake_policy(SET CMP0167 OLD)  # 继续使用 FindBoost 模块
endif()

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置 Boost 路径和选项
set(BOOST_ROOT "E:/Face/3rdparty/boost_1_89_0")
set(Boost_USE_STATIC_LIBS ON)
set(Boost_USE_MULTITHREADED ON)
set(Boost_NO_SYSTEM_PATHS ON)
set(Boost_NO_BOOST_CMAKE ON)  # 禁用 Boost 的 CMake 配置
set(Boost_DEBUG ON)  # 启用调试输出

# Release版本也包含调试信息，支持打断点
if(WIN32)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /Zi")
    set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /DEBUG")
endif()

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Windows 特定定义
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0601 -DWIN32_LEAN_AND_MEAN)
endif()

# 添加子目录
add_subdirectory(src)
