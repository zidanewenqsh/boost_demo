# Boost 1.89 Demo 项目

这是一个使用 Boost 1.89 库的 CMake 示例项目，包含多个不同功能模块的演示程序。

## 项目结构

```
boost_demo/
├── CMakeLists.txt          # 根目录 CMake 配置
├── build.sh                # 构建脚本 (Visual Studio 2022)
├── src/                    # 源代码目录
│   ├── CMakeLists.txt      # src 目录 CMake 配置
│   ├── example1_filesystem.cpp  # 文件系统操作示例
│   ├── example2_thread.cpp      # 多线程示例
│   ├── example3_regex.cpp       # 正则表达式示例
│   ├── example4_asio.cpp        # 异步IO示例
│   └── example5_algorithm.cpp   # 算法库示例
└── README.md               # 本文件
```

## 示例程序说明

### 1. example1_filesystem
- **功能**: 演示 Boost.Filesystem 库的使用
- **内容**: 文件和目录操作、路径处理、文件信息获取

### 2. example2_thread
- **功能**: 演示 Boost.Thread 库的使用  
- **内容**: 多线程创建、线程同步、互斥锁使用

### 3. example3_regex
- **功能**: 演示 Boost.Regex 库的使用
- **内容**: 正则表达式匹配、查找、替换

### 4. example4_asio
- **功能**: 演示 Boost.Asio 库的使用
- **内容**: 异步定时器、TCP客户端

### 5. example5_algorithm
- **功能**: 演示 Boost.Algorithm 库的使用
- **内容**: 字符串处理、容器算法

## 环境要求

- **操作系统**: Windows 10/11
- **编译器**: Visual Studio 2022
- **CMake**: 3.14 或更高版本
- **Boost**: 1.82 或更高版本 (推荐 1.89)

## 安装 Boost

### 当前配置
本项目已配置为使用位于 `E:\Face\3rdparty\boost_1_89_0` 的 Boost 库。

### 如果您的 Boost 安装在不同位置
1. **修改 CMakeLists.txt**：编辑根目录的 `CMakeLists.txt` 文件，更改第 10 行的路径：
   ```cmake
   set(BOOST_ROOT "您的/Boost/安装/路径")
   ```

2. **或者设置环境变量**：
   ```bash
   set BOOST_ROOT=您的\Boost\安装\路径
   ```

### 安装方法参考

#### 方法1: 使用 vcpkg
```bash
# 安装 vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
.\bootstrap-vcpkg.bat

# 安装 Boost
.\vcpkg install boost:x64-windows
```

#### 方法2: 手动编译
1. 从 [Boost 官网](https://www.boost.org/) 下载 Boost 1.89
2. 解压到目标位置 (如 `E:\Face\3rdparty\boost_1_89_0`)
3. 打开 Visual Studio 2022 开发者命令提示符
4. 编译 Boost:
```bash
cd E:\Face\3rdparty\boost_1_89_0
.\bootstrap.bat
.\b2 variant=release,debug threading=multi runtime-link=shared link=static,shared
```

### 验证 Boost 安装
CMake 配置时会自动检查 Boost 安装。也可以手动运行：
```bash
cmake -P check_boost.cmake
```

## 构建项目

### 使用构建脚本 (推荐)
```bash
# 在项目根目录执行
./build.sh
```

### 手动构建
```bash
# 创建构建目录
mkdir build
cd build

# 生成 Visual Studio 2022 项目文件
cmake .. -G "Visual Studio 17 2022" -A x64

# 构建 Release 版本 (包含调试信息，支持断点)
cmake --build . --config Release

# 构建 Debug 版本  
cmake --build . --config Debug
```

### 调试说明
- **Release版本**: 包含调试信息，支持打断点，性能优化开启
- **Debug版本**: 完整调试信息，无优化，便于调试

## 运行示例

构建完成后，可执行文件位于:
- Release 版本: `build/bin/Release/`
- Debug 版本: `build/bin/Debug/`

运行示例:
```bash
# 进入输出目录
cd build/bin/Release

# 运行各个示例
.\example1_filesystem.exe
.\example2_thread.exe
.\example3_regex.exe
.\example4_asio.exe
.\example5_algorithm.exe
```

## 常见问题

#### 1. 找不到 Boost 库
- **检查安装**: 运行 `cmake -P check_boost.cmake` 进行诊断
- **检查路径**: 确保 `E:\Face\3rdparty\boost_1_89_0` 目录存在
- **编译库**: 如果提示缺少库文件，需要编译 Boost

#### 2. 编译错误
- **VS版本**: 确保使用 Visual Studio 2022
- **C++标准**: 项目使用 C++17
- **库链接**: 检查库文件是否存在且匹配架构 (x64)

#### 3. 调试相关
- **Release调试**: Release版本已配置包含调试信息，可以正常打断点
- **性能**: Release版本在保持调试能力的同时启用了优化

## 扩展开发

要添加新的示例:

1. 在 `src/` 目录创建新的 `.cpp` 文件
2. 在 `src/CMakeLists.txt` 的 `EXAMPLES` 列表中添加新文件名
3. 如果使用新的 Boost 组件，在 `find_package` 中添加相应组件
4. 重新构建项目

## 许可证

本项目仅用于学习和演示目的。
