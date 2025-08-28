#include <boost/thread.hpp>
#include <boost/chrono.hpp>
#include <iostream>
#include <vector>

void worker_function(int id, int work_time) {
    std::cout << "线程 " << id << " 开始工作..." << std::endl;
    
    // 模拟工作
    boost::this_thread::sleep_for(boost::chrono::milliseconds(work_time));
    
    std::cout << "线程 " << id << " 完成工作 (用时 " << work_time << "ms)" << std::endl;
}

int main() {
    std::cout << "=== Boost.Thread 示例 ===" << std::endl;
    
    const int num_threads = 4;
    std::vector<boost::thread> threads;
    
    // 创建多个线程
    for (int i = 0; i < num_threads; ++i) {
        int work_time = (i + 1) * 1000; // 1秒, 2秒, 3秒, 4秒
        threads.emplace_back(worker_function, i + 1, work_time);
    }
    
    std::cout << "已启动 " << num_threads << " 个线程" << std::endl;
    
    // 等待所有线程完成
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "所有线程已完成" << std::endl;
    
    // 测试互斥锁
    boost::mutex mutex;
    int shared_counter = 0;
    
    auto increment_function = [&mutex, &shared_counter]() {
        for (int i = 0; i < 1000; ++i) {
            boost::lock_guard<boost::mutex> lock(mutex);
            ++shared_counter;
        }
    };
    
    // 创建两个线程同时修改共享变量
    boost::thread t1(increment_function);
    boost::thread t2(increment_function);
    
    t1.join();
    t2.join();
    
    std::cout << "共享计数器最终值: " << shared_counter << " (期望值: 2000)" << std::endl;
    
    return 0;
}
