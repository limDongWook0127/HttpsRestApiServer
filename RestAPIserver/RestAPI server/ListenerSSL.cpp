#include "ListenerSSL.h"
#include <iostream>

ListenerSSL::ListenerSSL(net::io_context& ioc, tcp::endpoint endpoint, ssl::context& ctx, RestApiServer& server)
    : ioc_(ioc), acceptor_(net::make_strand(ioc)), ctx_(ctx), server_(server)
{
    beast::error_code ec;

    // 1️ 소켓 오픈
    acceptor_.open(endpoint.protocol(), ec);
    if (ec) {
        std::cerr << "[SSL] open: " << ec.message() << std::endl;
        return;
    }

    // 2️ 소켓 재사용 옵션 설정
    acceptor_.set_option(net::socket_base::reuse_address(true), ec);
    if (ec) {
        std::cerr << "[SSL] set_option: " << ec.message() << std::endl;
        return;
    }

    // 3️ 포트 바인드
    acceptor_.bind(endpoint, ec);
    if (ec) {
        std::cerr << "[SSL] bind: " << ec.message() << std::endl;
        return;
    }

    // 4️ 리슨 시작
    acceptor_.listen(net::socket_base::max_listen_connections, ec);
    if (ec) {
        std::cerr << "[SSL] listen: " << ec.message() << std::endl;
        return;
    }

    std::cout << "[SSL] Listening on port " << endpoint.port() << std::endl;
}

void ListenerSSL::run()
{
    do_accept();
}

void ListenerSSL::do_accept()
{
    acceptor_.async_accept(
        net::make_strand(ioc_),
        beast::bind_front_handler(
            &ListenerSSL::on_accept,
            shared_from_this()));
}

void ListenerSSL::on_accept(beast::error_code ec, tcp::socket socket)
{
    if (ec)
    {
        std::cerr << "[SSL] accept: " << ec.message() << std::endl;
    }
    else
    {
        std::cout << "[SSL] Client connected" << std::endl;

        // SSL 세션 생성
        std::make_shared<SessionSSL>(
            std::move(socket),
            server_,
            ctx_
        )->run();
    }

    // 다음 연결 대기
    do_accept();
}
