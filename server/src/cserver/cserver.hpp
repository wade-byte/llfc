#ifndef CSERVER_H
#define CSERVER_H

#include <memory>
#include "global.hpp"

// CServer类，负责接受客户端连接并创建HttpConnection会话，本身是一个共享指针类
class CServer : public std::enable_shared_from_this<CServer>
{
public:
    CServer(boost::asio::io_context& ioc, short port);
    void Start();

private:
    void do_accept();

    // 接收外部事件循环的上下文
    boost::asio::io_context& ioc_;

    // 接受连接的Acceptor
    tcp::acceptor acceptor_;

    // 用于转移socket的临时变量
    boost::asio::ip::tcp::socket socket_;
};



#endif