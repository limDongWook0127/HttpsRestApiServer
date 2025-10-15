#pragma once
#include <boost/asio.hpp>
#include <boost/asio/ssl.hpp>
#include <boost/beast.hpp>
#include "SessionSSL.h"
#include "RestApiServer.h"

namespace net = boost::asio;
namespace ssl = net::ssl;
namespace beast = boost::beast;
using tcp = net::ip::tcp;

// SSL 전용 리스너
class ListenerSSL : public std::enable_shared_from_this<ListenerSSL>
{
    net::io_context& ioc_;
    tcp::acceptor acceptor_;
    ssl::context& ctx_;
    RestApiServer& server_;

public:
    ListenerSSL(net::io_context& ioc, tcp::endpoint endpoint, ssl::context& ctx, RestApiServer& server);
    void run();

private:
    void do_accept();
    void on_accept(beast::error_code ec, tcp::socket socket);
};
