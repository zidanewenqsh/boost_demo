#include <boost/regex.hpp>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::cout << "=== Boost.Regex 示例 ===" << std::endl;
    
    // 示例文本
    std::vector<std::string> texts = {
        "我的邮箱是 user@example.com",
        "联系方式: admin@test.org 或 support@company.cn",
        "无效邮箱: not-an-email",
        "电话: 138-1234-5678"
    };
    
    // 邮箱正则表达式
    boost::regex email_pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");
    
    std::cout << "查找邮箱地址:" << std::endl;
    for (const auto& text : texts) {
        std::cout << "文本: \"" << text << "\"" << std::endl;
        
        boost::sregex_iterator iter(text.begin(), text.end(), email_pattern);
        boost::sregex_iterator end;
        
        bool found = false;
        for (; iter != end; ++iter) {
            const boost::smatch& match = *iter;
            std::cout << "  找到邮箱: " << match.str() << std::endl;
            found = true;
        }
        
        if (!found) {
            std::cout << "  未找到邮箱" << std::endl;
        }
        std::cout << std::endl;
    }
    
    // 电话号码正则表达式
    boost::regex phone_pattern(R"(\d{3}-\d{4}-\d{4})");
    
    std::cout << "查找电话号码:" << std::endl;
    for (const auto& text : texts) {
        boost::smatch match;
        if (boost::regex_search(text, match, phone_pattern)) {
            std::cout << "在 \"" << text << "\" 中找到电话: " << match.str() << std::endl;
        }
    }
    
    // 替换示例
    std::string sample_text = "今天是2024年1月1日，明天是2024年1月2日";
    boost::regex date_pattern(R"(\d{4}年\d{1,2}月\d{1,2}日)");
    
    std::cout << "\n替换示例:" << std::endl;
    std::cout << "原文: " << sample_text << std::endl;
    
    std::string replaced = boost::regex_replace(sample_text, date_pattern, "[日期]");
    std::cout << "替换后: " << replaced << std::endl;
    
    return 0;
}
