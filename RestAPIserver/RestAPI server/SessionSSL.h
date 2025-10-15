#pragma once
#include <boost/beast.hpp>
#include <boost/beast/ssl.hpp>
#include <memory>

namespace ssl = boost::asio::ssl;
namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;
class RestApiServer;

class SessionSSL : public std::enable_shared_from_this<SessionSSL>
{
public:
    SessionSSL(tcp::socket&& socket,
        RestApiServer& server,
        ssl::context& ctx);

    void run();

private:
    void on_handshake(boost::beast::error_code ec);
    void do_read();
    void on_read(boost::beast::error_code ec, std::size_t bytes);
    void send_response(boost::beast::http::message_generator&& msg);
    void on_write(bool keep_alive, boost::beast::error_code ec, std::size_t bytes);
    void do_close();

    beast::ssl_stream<beast::tcp_stream> stream_;
    beast::flat_buffer buffer_;
    http::request<boost::beast::http::string_body> req_;
    RestApiServer& server_;
};
