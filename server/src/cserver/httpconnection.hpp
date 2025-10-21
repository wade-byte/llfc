#ifndef HTTPCONNECTION_H
#define HTTPCONNECTION_H
#include <memory>

#include "global.hpp"


class HttpConnection : public std::enable_shared_from_this<HttpConnection>
{

public:
    HttpConnection(boost::asio::ip::tcp::socket socket);
    void Start();

    void checkDeadline();
    void writeResponse();
    void handleRequest();
    



private:
    boost::asio::ip::tcp::socket socket_;

    #define BUFFER_SIZE 8192
    beast::flat_buffer buffer_ {BUFFER_SIZE};

    beast::http::request<http::dynamic_body> req_;

    beast::http::response<beast::http::dynamic_body> res_;

    #define SECOND_LIMIT 60
    net::steady_timer timer_{socket_.get_executor(), 
                            std::chrono::seconds(SECOND_LIMIT)};
};



#endif