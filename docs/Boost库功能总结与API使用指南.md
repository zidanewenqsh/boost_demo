# Boost库功能总结与API使用指南

本文档基于项目中的5个实际示例，总结了Boost库中常用组件的功能、API接口和使用方法。

## 目录

- [1. Boost.Filesystem - 文件系统操作](#1-boostfilesystem---文件系统操作)
- [2. Boost.Thread - 多线程编程](#2-boostthread---多线程编程)
- [3. Boost.Regex - 正则表达式](#3-boostregex---正则表达式)
- [4. Boost.Asio - 异步IO与网络编程](#4-boostasio---异步io与网络编程)
- [5. Boost.Algorithm - 算法库](#5-boostalgorithm---算法库)

---

## 1. Boost.Filesystem - 文件系统操作

### 功能概述
Boost.Filesystem提供了跨平台的文件系统操作功能，包括路径处理、文件和目录操作、文件信息获取等。

### 核心头文件
```cpp
#include <boost/filesystem.hpp>
```

### 主要API接口

#### 1.1 命名空间和路径操作
```cpp
namespace fs = boost::filesystem;

// 路径构造和操作
fs::path current_path = fs::current_path();           // 获取当前路径
fs::path test_dir = current_path / "test_directory";  // 路径拼接
fs::path test_file = test_dir / "test.txt";          // 文件路径
```

#### 1.2 目录操作
```cpp
// 检查路径是否存在
bool exists = fs::exists(test_dir);

// 创建目录
bool created = fs::create_directory(test_dir);
bool created_all = fs::create_directories(test_dir); // 递归创建

// 遍历目录（非递归）
for (const auto& entry : fs::directory_iterator(test_dir)) {
    std::cout << entry.path().filename() << std::endl;
}

// 递归遍历目录
for (const auto& entry : fs::recursive_directory_iterator(test_dir)) {
    std::cout << entry.path() << std::endl;
    
    // 判断文件类型
    if (fs::is_directory(entry)) {
        std::cout << "  [目录]" << std::endl;
    } else if (fs::is_regular_file(entry)) {
        std::cout << "  [文件] 大小: " << fs::file_size(entry) << " 字节" << std::endl;
    }
}

// 删除目录和文件
fs::remove(test_file);        // 删除单个文件
fs::remove_all(test_dir);     // 递归删除目录
```

#### 1.3 文件信息获取
```cpp
// 获取文件大小
uintmax_t size = fs::file_size(test_file);

// 获取文件名
std::string filename = test_file.filename().string();

// 路径转字符串
std::string path_str = test_file.string();

// 文件类型检查
bool is_file = fs::is_regular_file(path);
bool is_dir = fs::is_directory(path);
bool is_symlink = fs::is_symlink(path);

// 获取文件状态
fs::file_status status = fs::status(path);
fs::file_type type = status.type();

// 获取文件时间（需要包含相应头文件）
std::time_t last_write = fs::last_write_time(path);
```

#### 1.4 异常处理
```cpp
try {
    // 文件系统操作
} catch (const fs::filesystem_error& ex) {
    std::cerr << "文件系统错误: " << ex.what() << std::endl;
}
```

### 使用示例
```cpp
// 完整的文件操作流程
fs::path current_path = fs::current_path();
fs::path test_dir = current_path / "test_directory";

if (!fs::exists(test_dir)) {
    fs::create_directory(test_dir);
}

fs::path test_file = test_dir / "test.txt";
std::ofstream file(test_file.string());
file << "Hello, Boost!" << std::endl;
file.close();

// 读取文件内容
std::ifstream read_file(test_file.string());
std::string line;
while (std::getline(read_file, line)) {
    std::cout << line << std::endl;
}
```

### 递归遍历高级示例
```cpp
// 高级递归遍历：带过滤和深度控制
void traverse_directory_advanced(const fs::path& dir, int max_depth = -1) {
    fs::recursive_directory_iterator iter(dir);
    fs::recursive_directory_iterator end;
    
    for (; iter != end; ++iter) {
        try {
            // 获取当前深度
            int depth = iter.depth();
            
            // 深度控制
            if (max_depth >= 0 && depth >= max_depth) {
                iter.no_push();  // 不进入更深的子目录
                continue;
            }
            
            // 跳过隐藏文件和特定目录
            std::string filename = iter->path().filename().string();
            if (filename[0] == '.' || filename == "__pycache__") {
                iter.no_push();
                continue;
            }
            
            // 格式化输出
            std::string indent(depth * 2, ' ');
            std::cout << indent << "├─ " << filename;
            
            if (fs::is_directory(*iter)) {
                std::cout << " [目录]" << std::endl;
            } else if (fs::is_regular_file(*iter)) {
                uintmax_t size = fs::file_size(*iter);
                std::cout << " [文件, " << size << " 字节";
                
                // 显示文件扩展名
                if (iter->path().has_extension()) {
                    std::cout << ", " << iter->path().extension();
                }
                std::cout << "]" << std::endl;
            }
            
        } catch (const fs::filesystem_error& ex) {
            std::cerr << "访问 " << iter->path() << " 时出错: " << ex.what() << std::endl;
        }
    }
}

// 按文件类型过滤的递归查找
std::vector<fs::path> find_files_by_extension(const fs::path& dir, const std::string& ext) {
    std::vector<fs::path> found_files;
    
    for (const auto& entry : fs::recursive_directory_iterator(dir)) {
        if (fs::is_regular_file(entry) && entry.path().extension() == ext) {
            found_files.push_back(entry.path());
        }
    }
    
    return found_files;
}

// 使用示例
auto cpp_files = find_files_by_extension("/path/to/project", ".cpp");
for (const auto& file : cpp_files) {
    std::cout << "找到C++文件: " << file << std::endl;
}
```

---

## 2. Boost.Thread - 多线程编程

### 功能概述
Boost.Thread提供了跨平台的多线程编程支持，包括线程创建、同步机制、互斥锁等。

### 核心头文件
```cpp
#include <boost/thread.hpp>
#include <boost/chrono.hpp>
```

### 主要API接口

#### 2.1 线程创建和管理
```cpp
// 线程函数
void worker_function(int id, int work_time) {
    // 线程睡眠
    boost::this_thread::sleep_for(boost::chrono::milliseconds(work_time));
}

// 创建线程
boost::thread t1(worker_function, 1, 1000);

// 使用容器管理多个线程
std::vector<boost::thread> threads;
threads.emplace_back(worker_function, 1, 1000);

// 等待线程完成
t1.join();
for (auto& t : threads) {
    t.join();
}
```

#### 2.2 互斥锁和同步
```cpp
// 互斥锁
boost::mutex mutex;

// 锁保护
{
    boost::lock_guard<boost::mutex> lock(mutex);
    // 临界区代码
    shared_variable++;
}

// Lambda表达式中使用锁
auto safe_function = [&mutex, &shared_counter]() {
    boost::lock_guard<boost::mutex> lock(mutex);
    ++shared_counter;
};
```

#### 2.3 时间操作
```cpp
// 线程睡眠
boost::this_thread::sleep_for(boost::chrono::seconds(1));
boost::this_thread::sleep_for(boost::chrono::milliseconds(500));
```

### 使用示例
```cpp
// 多线程计数器示例
boost::mutex mutex;
int shared_counter = 0;

auto increment_function = [&mutex, &shared_counter]() {
    for (int i = 0; i < 1000; ++i) {
        boost::lock_guard<boost::mutex> lock(mutex);
        ++shared_counter;
    }
};

boost::thread t1(increment_function);
boost::thread t2(increment_function);

t1.join();
t2.join();

std::cout << "最终计数: " << shared_counter << std::endl;
```

---

## 3. Boost.Regex - 正则表达式

### 功能概述
Boost.Regex提供了强大的正则表达式功能，支持模式匹配、查找、替换等操作。

### 核心头文件
```cpp
#include <boost/regex.hpp>
```

### 主要API接口

#### 3.1 正则表达式创建
```cpp
// 创建正则表达式对象
boost::regex email_pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
boost::regex phone_pattern(R"(\d{3}-\d{4}-\d{4})");
```

#### 3.2 模式匹配和查找

##### 3.2.1 三种匹配方式详解

**重要说明**: Boost.Regex的行为与Python等语言不同！

```cpp
std::string text1 = "123";          // 纯数字
std::string text2 = "123abc";       // 数字开头
std::string text3 = "hello123";     // 数字在中间
std::string text4 = "hello123world"; // 数字在中间

boost::regex pattern(R"(\d+)");  // 匹配数字

// regex_match: 完全匹配整个字符串（不是从头匹配）
boost::smatch match;
if (boost::regex_match(text1, pattern)) {
    std::cout << "text1完全匹配: 成功" << std::endl;  // ✅ 会执行：整个字符串都是数字
}
if (boost::regex_match(text2, pattern)) {
    std::cout << "text2完全匹配: 成功" << std::endl;  // ❌ 不执行：有非数字字符
} else {
    std::cout << "text2完全匹配: 失败" << std::endl;  // ✅ 会执行
}

// regex_search: 在字符串中搜索匹配的子串
if (boost::regex_search(text2, match, pattern)) {
    std::cout << "text2搜索匹配: " << match.str() << std::endl;  // ✅ 输出: "123"
}
if (boost::regex_search(text4, match, pattern)) {
    std::cout << "text4搜索匹配: " << match.str() << std::endl;  // ✅ 输出: "123"
}
```

##### 3.2.2 与Python正则表达式的对比
```cpp
/*
Python中的行为对比：
import re
pattern = r'\d+'

# Python re.match() - 从头匹配（但不要求完全匹配）
re.match(pattern, "123")      # 匹配成功
re.match(pattern, "123abc")   # 匹配成功（只匹配开头的"123"）
re.match(pattern, "abc123")   # 匹配失败（开头不是数字）

# Python re.fullmatch() - 完全匹配（等同于Boost的regex_match）
re.fullmatch(pattern, "123")     # 匹配成功
re.fullmatch(pattern, "123abc")  # 匹配失败
re.fullmatch(pattern, "abc123")  # 匹配失败

# Python re.search() - 搜索匹配（等同于Boost的regex_search）
re.search(pattern, "123")       # 匹配成功
re.search(pattern, "123abc")    # 匹配成功
re.search(pattern, "abc123")    # 匹配成功
*/

// Boost中没有等同于Python re.match()的"从头匹配"功能
// 如果需要从头匹配，需要使用anchors：
boost::regex head_pattern(R"(^\d+)");  // 使用^锚定开头

std::string text = "123abc";
if (boost::regex_search(text, match, head_pattern)) {
    std::cout << "从头匹配成功: " << match.str() << std::endl;  // 输出: "123"
}
```

##### 3.2.3 Boost匹配模式总结
```cpp
std::string email = "user@example.com";
std::string text_with_email = "我的邮箱是 user@example.com 请联系我";
boost::regex email_pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");

// regex_match: 检查整个字符串是否完全符合模式
if (boost::regex_match(email, email_pattern)) {
    std::cout << "这是一个有效的邮箱地址" << std::endl;  // 会执行
}

if (boost::regex_match(text_with_email, email_pattern)) {
    std::cout << "整个文本都是邮箱" << std::endl;  // 不会执行
} else {
    std::cout << "整个文本不是邮箱格式" << std::endl;  // 会执行
}

// regex_search: 在文本中查找符合模式的部分
boost::smatch search_match;
if (boost::regex_search(text_with_email, search_match, email_pattern)) {
    std::cout << "在文本中找到邮箱: " << search_match.str() << std::endl;  // 输出邮箱地址
}
```

##### 3.2.4 实现从头匹配的方法
```cpp
// 方法1: 使用锚点^实现从头匹配
boost::regex head_anchor_pattern(R"(^\d+)");  // ^表示开头
std::string text = "123abc";

boost::smatch match;
if (boost::regex_search(text, match, head_anchor_pattern)) {
    std::cout << "从头匹配: " << match.str() << std::endl;  // 输出: "123"
}

// 方法2: 手动检查匹配位置
boost::regex pattern(R"(\d+)");
if (boost::regex_search(text, match, pattern) && match.position() == 0) {
    std::cout << "从头匹配: " << match.str() << std::endl;  // 输出: "123"
}

// 方法3: 使用match_results的prefix()检查
if (boost::regex_search(text, match, pattern) && match.prefix().length() == 0) {
    std::cout << "从头匹配: " << match.str() << std::endl;  // 输出: "123"
}
```

##### 3.2.5 多次匹配（迭代器）
```cpp
// 使用迭代器查找所有匹配项（基于regex_search）
boost::sregex_iterator iter(text.begin(), text.end(), pattern);
boost::sregex_iterator end;

for (; iter != end; ++iter) {
    const boost::smatch& match = *iter;
    std::cout << "匹配结果: " << match.str() << std::endl;
    std::cout << "位置: " << match.position() << "-" << (match.position() + match.length()) << std::endl;
}
```

#### 3.3 字符串替换
```cpp
// 替换所有匹配项
std::string result = boost::regex_replace(text, pattern, replacement);
```

### 使用示例

#### 完整匹配示例
```cpp
// 验证输入格式
std::vector<std::string> test_inputs = {
    "user@example.com",           // 纯邮箱
    "我的邮箱: user@example.com",   // 包含邮箱的文本
    "123-456-7890",              // 纯电话号码
    "电话: 123-456-7890"          // 包含电话的文本
};

boost::regex email_pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
boost::regex phone_pattern(R"(\d{3}-\d{3}-\d{4})");

for (const auto& input : test_inputs) {
    std::cout << "测试输入: \"" << input << "\"" << std::endl;
    
    // 完全匹配检查
    if (boost::regex_match(input, email_pattern)) {
        std::cout << "  ✓ 这是一个纯邮箱地址" << std::endl;
    } else if (boost::regex_match(input, phone_pattern)) {
        std::cout << "  ✓ 这是一个纯电话号码" << std::endl;
    } else {
        std::cout << "  ✗ 不是纯邮箱或电话格式" << std::endl;
    }
    
    // 搜索匹配检查
    boost::smatch match;
    if (boost::regex_search(input, match, email_pattern)) {
        std::cout << "  → 包含邮箱: " << match.str() << std::endl;
    } else if (boost::regex_search(input, match, phone_pattern)) {
        std::cout << "  → 包含电话: " << match.str() << std::endl;
    }
    
    std::cout << std::endl;
}
```

#### 实际应用场景对比
```cpp
// 场景1: 表单验证（需要完全匹配）
bool validate_email(const std::string& email) {
    boost::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    return boost::regex_match(email, pattern);  // 整个字符串必须是邮箱格式
}

// 场景2: 文本挖掘（需要搜索匹配）
std::vector<std::string> extract_emails(const std::string& text) {
    std::vector<std::string> emails;
    boost::regex pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    
    boost::sregex_iterator iter(text.begin(), text.end(), pattern);
    boost::sregex_iterator end;
    
    for (; iter != end; ++iter) {
        emails.push_back(iter->str());
    }
    
    return emails;
}

// 使用示例
std::string user_input = "admin@test.com";
std::string document = "联系方式: admin@test.org 或 support@company.cn";

if (validate_email(user_input)) {
    std::cout << "有效的邮箱地址" << std::endl;
}

auto found_emails = extract_emails(document);
for (const auto& email : found_emails) {
    std::cout << "文档中的邮箱: " << email << std::endl;
}
```

---

## 4. Boost.Asio - 异步IO与网络编程

### 功能概述
Boost.Asio提供了异步IO和网络编程功能，包括定时器、TCP/UDP通信、异步操作等。

### 核心头文件
```cpp
#include <boost/asio.hpp>
#include <boost/bind/bind.hpp>
```

### 主要API接口

#### 4.1 IO上下文和定时器
```cpp
// IO上下文
boost::asio::io_context io_context;

// 定时器
boost::asio::steady_timer timer(io_context, boost::asio::chrono::seconds(1));

// 异步等待
timer.async_wait([](const boost::system::error_code& error) {
    if (!error) {
        std::cout << "定时器触发" << std::endl;
    }
});

// 运行IO服务
io_context.run();
```

#### 4.2 TCP网络编程
```cpp
using boost::asio::ip::tcp;

// 域名解析
tcp::resolver resolver(io_context);
auto endpoints = resolver.resolve("example.com", "80");

// TCP套接字
tcp::socket socket(io_context);

// 连接
boost::asio::connect(socket, endpoints);

// 发送数据
std::string request = "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n";
boost::asio::write(socket, boost::asio::buffer(request));

// 接收数据
char buffer[1024];
size_t len = socket.read_some(boost::asio::buffer(buffer));
```

#### 4.3 错误处理
```cpp
boost::system::error_code error;
size_t len = socket.read_some(boost::asio::buffer(buffer), error);

if (error == boost::asio::error::eof) {
    // 连接关闭
} else if (error) {
    throw boost::system::system_error(error);
}
```

### 使用示例
```cpp
// 异步定时器类
class AsyncTimer {
private:
    boost::asio::steady_timer timer_;
    int count_;

public:
    AsyncTimer(boost::asio::io_context& io) 
        : timer_(io, boost::asio::chrono::seconds(1)), count_(0) {
        timer_.async_wait(boost::bind(&AsyncTimer::handle_timeout, this));
    }

    void handle_timeout() {
        std::cout << "定时器触发 " << ++count_ << " 次" << std::endl;
        
        if (count_ < 5) {
            timer_.expires_at(timer_.expiry() + boost::asio::chrono::seconds(1));
            timer_.async_wait(boost::bind(&AsyncTimer::handle_timeout, this));
        }
    }
};
```

---

## 5. Boost.Algorithm - 算法库

### 功能概述
Boost.Algorithm提供了丰富的字符串处理和容器算法，是标准库算法的有力补充。

### 核心头文件
```cpp
#include <boost/algorithm/string.hpp>
#include <boost/range/algorithm.hpp>
```

### 主要API接口

#### 5.1 字符串处理算法
```cpp
// 去除空白字符
std::string trimmed = boost::algorithm::trim_copy(text);
boost::algorithm::trim(text);  // 就地修改

// 大小写转换
std::string upper = boost::algorithm::to_upper_copy(text);
std::string lower = boost::algorithm::to_lower_copy(text);

// 字符串分割
std::vector<std::string> parts;
boost::algorithm::split(parts, text, boost::is_any_of(",;"));

// 字符串连接
std::string joined = boost::algorithm::join(parts, " | ");

// 字符串替换
std::string replaced = boost::algorithm::replace_all_copy(text, "old", "new");
```

#### 5.2 字符串检查
```cpp
// 检查字符串属性
bool is_lower = boost::algorithm::all(str, boost::algorithm::is_lower());
bool is_upper = boost::algorithm::all(str, boost::algorithm::is_upper());
bool is_digit = boost::algorithm::all(str, boost::algorithm::is_digit());

// 前缀/后缀检查
bool starts = boost::algorithm::starts_with(str, "prefix");
bool ends = boost::algorithm::ends_with(str, "suffix");
```

#### 5.3 容器算法
```cpp
// 计数算法
auto count = boost::count_if(container, [](int n) { return n % 2 == 0; });

// 变换算法
std::vector<int> result;
boost::transform(input, std::back_inserter(result), [](int n) { return n * n; });

// 查找算法
auto it = boost::find_if(container, predicate);
```

### 使用示例
```cpp
// 字符串处理完整示例
std::string text = "  Hello, Boost World!  ";

// 去除空白并转换大小写
std::string processed = boost::algorithm::to_upper_copy(
    boost::algorithm::trim_copy(text)
);

// CSV数据处理
std::string csv = "apple,banana,cherry,date";
std::vector<std::string> fruits;
boost::algorithm::split(fruits, csv, boost::is_any_of(","));

// 重新组合
std::string result = boost::algorithm::join(fruits, " | ");

// 批量替换
boost::algorithm::replace_all(result, "apple", "苹果");
```

---

## 总结

### 各库的适用场景

| 库名 | 主要用途 | 典型应用场景 |
|------|----------|--------------|
| **Filesystem** | 文件系统操作 | 文件管理、配置读取、日志处理 |
| **Thread** | 多线程编程 | 并发处理、异步执行、资源同步 |
| **Regex** | 正则表达式 | 文本解析、数据验证、模式匹配 |
| **Asio** | 异步IO和网络 | 网络服务器、异步操作、定时任务 |
| **Algorithm** | 算法和字符串 | 数据处理、字符串操作、容器算法 |

### 集成建议

1. **头文件包含**: 只包含需要的特定头文件，避免包含整个boost库
2. **命名空间**: 使用命名空间别名简化代码 (`namespace fs = boost::filesystem`)
3. **异常处理**: 注意各库特有的异常类型，做好错误处理
4. **性能考虑**: Asio适合高并发场景，Thread适合CPU密集型任务
5. **跨平台**: 所有示例中的库都支持跨平台，但要注意平台特定的实现差异

### 编译配置

确保CMakeLists.txt中包含必要的Boost组件：
```cmake
find_package(Boost REQUIRED COMPONENTS 
    system filesystem thread regex chrono
)
```

本文档基于Boost 1.89版本编写，API可能会在不同版本间有所变化，请参考官方文档获取最新信息。
