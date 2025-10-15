#include "SessionSSL.h"
#include <iostream>
#include "RestApiServer.h"

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
namespace ssl = net::ssl;
using tcp = net::ip::tcp;

SessionSSL::SessionSSL(tcp::socket&& socket,
    RestApiServer& server,
    ssl::context& ctx)
    : stream_(std::move(socket), ctx), server_(server)
{
}

void SessionSSL::run() {
   
    std::shared_ptr<SessionSSL> self = shared_from_this();
    std::cout << "[DEBUG] SessionSSL::run() - handshake 시작" << std::endl; //삭제필요
    stream_.async_handshake(ssl::stream_base::server,
        [self](beast::error_code ec) {
            self->on_handshake(ec);
        });
}

void SessionSSL::on_handshake(beast::error_code ec) {
    if (!ec)
    {
        std::cout << "[SSL] handshake success " << std::endl;
        do_read();
    }
    else
        std::cerr << "handshake error: " << ec.message() << std::endl;
}

void SessionSSL::do_read() 
{
    req_ = {};
    //keep-alive 구조에서는 타임아웃 제거
    stream_.next_layer().expires_never();
    //stream_ → ssl::stream<tcp::socket> : SSL 암호화 계층을 감싼 스트림
    //next_layer()는 내부의 진짜 tcp::socket 객체 반환

    http::async_read(stream_, buffer_, req_,
        beast::bind_front_handler(&SessionSSL::on_read, shared_from_this()));
}

void SessionSSL::on_read(beast::error_code ec, std::size_t bytes) 
{
    boost::ignore_unused(bytes);
    if (ec == http::error::end_of_stream)
        return do_close();
    if (ec) {
        std::cerr << "read error: " << ec.message() << std::endl;
        return;
    }
    //응답 보내기 전 Content-Length 자동 계산
    auto response = server_.handle_request(std::move(req_));
    send_response(std::move(response)); //send_response : server_.handle_request()의 결과(응답 메시지)를 받아서 클라이언트에게 전송.
}

void SessionSSL::send_response(http::message_generator&& msg) {
    bool keep_alive = msg.keep_alive();

    beast::async_write(
        stream_,
        std::move(msg),
        beast::bind_front_handler(
            &SessionSSL::on_write, shared_from_this(), keep_alive));
}

void SessionSSL::on_write(bool keep_alive, beast::error_code ec, std::size_t) {
    if (ec) {
        std::cerr << "write error: " << ec.message() << std::endl;
        return;
    }

    if (!keep_alive) {
        return do_close();
    }

    do_read();
}

void SessionSSL::do_close() {
    beast::error_code ec;
    stream_.shutdown(ec);
}
