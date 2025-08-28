#include <boost/algorithm/string.hpp>
#include <boost/range/algorithm.hpp>
#include <iostream>
#include <vector>
#include <string>

int main() {
    std::cout << "=== Boost.Algorithm 示例 ===" << std::endl;
    
    // 字符串算法示例
    std::cout << "1. 字符串算法:" << std::endl;
    
    std::string text = "  Hello, Boost World!  ";
    std::cout << "原字符串: \"" << text << "\"" << std::endl;
    
    // 去除空白
    std::string trimmed = boost::algorithm::trim_copy(text);
    std::cout << "去除空白: \"" << trimmed << "\"" << std::endl;
    
    // 转换大小写
    std::string upper_text = boost::algorithm::to_upper_copy(trimmed);
    std::string lower_text = boost::algorithm::to_lower_copy(trimmed);
    std::cout << "转大写: \"" << upper_text << "\"" << std::endl;
    std::cout << "转小写: \"" << lower_text << "\"" << std::endl;
    
    // 字符串分割
    std::string csv_data = "apple,banana,cherry,date";
    std::vector<std::string> fruits;
    boost::algorithm::split(fruits, csv_data, boost::is_any_of(","));
    
    std::cout << "分割字符串:" << std::endl;
    for (const auto& fruit : fruits) {
        std::cout << "  - " << fruit << std::endl;
    }
    
    // 字符串连接
    std::string joined = boost::algorithm::join(fruits, " | ");
    std::cout << "连接字符串: \"" << joined << "\"" << std::endl;
    
    // 字符串替换
    std::string text_to_replace = "Hello World! Hello Everyone!";
    std::string replaced = boost::algorithm::replace_all_copy(text_to_replace, "Hello", "Hi");
    std::cout << "替换前: \"" << text_to_replace << "\"" << std::endl;
    std::cout << "替换后: \"" << replaced << "\"" << std::endl;
    
    // 字符串检查
    std::cout << "\n2. 字符串检查:" << std::endl;
    std::vector<std::string> test_strings = {"hello", "WORLD", "123", "Hello123"};
    
    for (const auto& str : test_strings) {
        std::cout << "\"" << str << "\": ";
        
        if (boost::algorithm::all(str, boost::algorithm::is_lower())) {
            std::cout << "全小写 ";
        }
        if (boost::algorithm::all(str, boost::algorithm::is_upper())) {
            std::cout << "全大写 ";
        }
        if (boost::algorithm::all(str, boost::algorithm::is_digit())) {
            std::cout << "全数字 ";
        }
        if (boost::algorithm::starts_with(str, "Hello")) {
            std::cout << "以Hello开始 ";
        }
        
        std::cout << std::endl;
    }
    
    // 容器算法示例
    std::cout << "\n3. 容器算法:" << std::endl;
    
    std::vector<int> numbers = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::cout << "原数组: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << std::endl;
    
    // 查找偶数
    auto even_count = boost::count_if(numbers, [](int n) { return n % 2 == 0; });
    std::cout << "偶数个数: " << even_count << std::endl;
    
    // 变换操作
    std::vector<int> squared;
    boost::transform(numbers, std::back_inserter(squared), [](int n) { return n * n; });
    
    std::cout << "平方后: ";
    for (int n : squared) {
        std::cout << n << " ";
    }
    std::cout << std::endl;
    
    return 0;
}
