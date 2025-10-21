#include "cserver.hpp"
#include "httpconnection.hpp"
#include <iostream>

CServer::CServer(boost::asio::io_context& ioc, short port)
    : ioc_(ioc),
      acceptor_(ioc, tcp::endpoint(tcp::v4(), port)),
      socket_(ioc)
{
    Start();
}

void CServer::Start()
{
    do_accept();
}

void CServer::do_accept()
{
    auto self = shared_from_this();
    acceptor_.async_accept(socket_,
        [self](boost::system::error_code ec)
        {
            try {
                if(ec) {
                    std::cerr << "accept error: " << e.what() << std::endl;
                    self->do_accept();
                }

                auto new_chat = std::make_shared<HttpConnection>(std::move(self->socket_));
                self->do_accept();

            }
            catch (const std::exception& e) {
                std::cerr << "accept error: " << e.what() << std::endl;
                self->do_accept();
            }
        });
}