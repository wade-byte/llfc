#include "httpconnection.hpp"
#include <iostream>

HttpConnection::HttpConnection(boost::asio::ip::tcp::socket socket) 
    : socket_(std::move(socket)) {
    
};



void HttpConnection::Start() {
   auto self = shared_from_this();
   http::async_read(
       socket_,
       buffer_,
       req_,
       [self](boost::system::error_code ec, std::size_t bytes_transferred) {
            try {
                if(ec) {
                    std::cout << "read error: " << ec.message() << std::endl;
                    return;
                }
                else {
                    boost::ignore_unused(bytes_transferred);
                    self->handleRequest();
                    self->checkDeadline();
                };
            }
            catch (const std::exception& e) {
                std::cout << "read error: " << e.what() << std::endl;
            }
       });
}

void HttpConnection::handleRequest()
{
    // 设置响应版本
    res_.version(req_.version());
    // 设置短链接
    res_.keep_alive(false);


    

}