#pragma once
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast/core.hpp>
#include <memory>

class RestApiServer;

class Listener : public std::enable_shared_from_this<Listener>  //클라이언트의 연결을 받아서 세션을 생성하는 역할
{
    boost::asio::io_context& ioc_;
    boost::asio::ip::tcp::acceptor acceptor_;
    RestApiServer& server_;
   
public:
    Listener(boost::asio::io_context& ioc,
        const boost::asio::ip::tcp::endpoint& endpoint,
        RestApiServer& server);

    void run();

private:
    void do_accept();
    void on_accept(boost::beast::error_code ec, boost::asio::ip::tcp::socket socket);
};
