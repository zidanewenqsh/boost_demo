#include <boost/filesystem.hpp>
#include <iostream>
#include <string>
#include <fstream>

namespace fs = boost::filesystem;

int main() {
    std::cout << "=== Boost.Filesystem 示例 ===" << std::endl;
    
    try {
        // 获取当前路径
        fs::path current_path = fs::current_path();
        std::cout << "当前路径: " << current_path << std::endl;
        
        // 创建目录
        fs::path test_dir = current_path / "test_directory";
        if (!fs::exists(test_dir)) {
            fs::create_directory(test_dir);
            std::cout << "创建目录: " << test_dir << std::endl;
        }
        
        // 创建文件
        fs::path test_file = test_dir / "test.txt";
        std::ofstream file(test_file.string());
        if (file.is_open()) {
            file << "这是一个测试文件" << std::endl;
            file.close();
            std::cout << "创建文件: " << test_file << std::endl;
        }
        
        // 遍历目录（非递归）
        std::cout << "目录内容:" << std::endl;
        for (const auto& entry : fs::directory_iterator(test_dir)) {
            std::cout << "  " << entry.path().filename() << std::endl;
        }
        
        // 创建子目录和文件来演示递归遍历
        fs::path sub_dir = test_dir / "sub_directory";
        fs::create_directory(sub_dir);
        
        fs::path sub_file = sub_dir / "sub_test.txt";
        std::ofstream sub_file_stream(sub_file.string());
        sub_file_stream << "这是子目录中的文件" << std::endl;
        sub_file_stream.close();
        
        // 递归遍历目录
        std::cout << "\n递归遍历目录结构:" << std::endl;
        for (const auto& entry : fs::recursive_directory_iterator(test_dir)) {
            // 计算缩进（基于深度）
            fs::path relative = fs::relative(entry.path(), test_dir);
            std::string indent(std::distance(relative.begin(), relative.end()) - 1, ' ');
            
            std::cout << indent << "├─ " << entry.path().filename();
            
            if (fs::is_directory(entry)) {
                std::cout << " [目录]" << std::endl;
            } else if (fs::is_regular_file(entry)) {
                std::cout << " [文件, " << fs::file_size(entry) << " 字节]" << std::endl;
            }
        }
        
        // 读取并打印文件内容
        if (fs::exists(test_file)) {
            std::cout << "\n文件内容:" << std::endl;
            std::ifstream read_file(test_file.string());
            if (read_file.is_open()) {
                std::string line;
                while (std::getline(read_file, line)) {
                    std::cout << "  " << line << std::endl;
                }
                read_file.close();
            } else {
                std::cout << "  无法打开文件读取" << std::endl;
            }
        }
        
        // 获取文件信息
        if (fs::exists(test_file)) {
            std::cout << "文件大小: " << fs::file_size(test_file) << " 字节" << std::endl;
        }
        
        // 清理
        fs::remove_all(test_dir);
        std::cout << "清理完成" << std::endl;
        
    } catch (const fs::filesystem_error& ex) {
        std::cerr << "文件系统错误: " << ex.what() << std::endl;
        return 1;
    }
    
    return 0;
}
