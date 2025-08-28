#include <boost/asio.hpp>
#include <boost/bind/bind.hpp>
#include <iostream>
#include <string>

using boost::asio::ip::tcp;

class timer_demo {
public:
    timer_demo(boost::asio::io_context& io)
        : timer_(io, boost::asio::chrono::seconds(1)),
          count_(0) {
        timer_.async_wait(boost::bind(&timer_demo::print, this));
    }

    ~timer_demo() {
        std::cout << "计时器演示结束" << std::endl;
    }

    void print() {
        if (count_ < 5) {
            std::cout << "计时器触发 " << count_ + 1 << " 次" << std::endl;
            ++count_;

            timer_.expires_at(timer_.expiry() + boost::asio::chrono::seconds(1));
            timer_.async_wait(boost::bind(&timer_demo::print, this));
        }
    }

private:
    boost::asio::steady_timer timer_;
    int count_;
};

void tcp_client_demo() {
    try {
        boost::asio::io_context io_context;

        tcp::resolver resolver(io_context);
        tcp::resolver::results_type endpoints =
            resolver.resolve("httpbin.org", "80");

        tcp::socket socket(io_context);
        boost::asio::connect(socket, endpoints);

        std::string request = "GET /get HTTP/1.1\r\n"
                             "Host: httpbin.org\r\n"
                             "Connection: close\r\n\r\n";

        boost::asio::write(socket, boost::asio::buffer(request));

        std::string response;
        boost::system::error_code error;
        
        while (true) {
            char buf[128];
            size_t len = socket.read_some(boost::asio::buffer(buf), error);
            
            if (error == boost::asio::error::eof) {
                break; // 连接正常关闭
            } else if (error) {
                throw boost::system::system_error(error);
            }
            
            response.append(buf, len);
        }
        
        // 只显示前200个字符
        std::cout << "\nHTTP响应前200字符:" << std::endl;
        std::cout << response.substr(0, 200) << "..." << std::endl;
        
    } catch (std::exception& e) {
        std::cerr << "TCP客户端错误: " << e.what() << std::endl;
    }
}

int main() {
    std::cout << "=== Boost.Asio 示例 ===" << std::endl;
    
    try {
        // 计时器演示
        std::cout << "1. 异步计时器演示:" << std::endl;
        boost::asio::io_context io;
        timer_demo t(io);
        io.run();
        
        std::cout << "\n2. TCP客户端演示:" << std::endl;
        tcp_client_demo();
        
    } catch (std::exception& e) {
        std::cerr << "错误: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
