#include "Listener.h"
#include "SessionSSL.h"
#include "RestApiServer.h"
#include <iostream>

namespace net = boost::asio;
namespace beast = boost::beast;
using tcp = net::ip::tcp;

Listener::Listener(net::io_context& ioc,
    const tcp::endpoint& endpoint,
    RestApiServer& server)
    : ioc_(ioc), acceptor_(net::make_strand(ioc)), server_(server)
{
    std::cout << "[DEBUG] Listener 생성자 진입" << std::endl;//삭제필요

    beast::error_code ec;
    acceptor_.open(endpoint.protocol(), ec);
    if (ec) { std::cerr << "open: " << ec.message() << std::endl; return; }

    acceptor_.set_option(net::socket_base::reuse_address(true), ec);
    if (ec) { std::cerr << "set_option: " << ec.message() << std::endl; return; }

    acceptor_.bind(endpoint, ec);
    if (ec) { std::cerr << "bind: " << ec.message() << std::endl; return; }

    acceptor_.listen(net::socket_base::max_listen_connections, ec);
    if (ec) { std::cerr << "listen: " << ec.message() << std::endl; return; }

    std::cout << "[DEBUG] Listener 초기화 완료. 포트 " << endpoint.port() << " 리스닝 중" << std::endl;
}

void Listener::run() {
    std::cout << "[DEBUG] Listener::run() 호출됨, do_accept() 시작" << std::endl;//삭제필요
    do_accept();
}

void Listener::do_accept() {
    std::cout << "[DEBUG] do_accept() 등록됨" << std::endl;//삭제필요
    acceptor_.async_accept(
        net::make_strand(ioc_),
        beast::bind_front_handler(&Listener::on_accept, shared_from_this()));
}

void Listener::on_accept(beast::error_code ec, tcp::socket socket) {
    if (ec) {
        std::cout << "[DEBUG] Listener::on_accept() -실패" << std::endl; //삭제필요
        std::cerr << "accept: " << ec.message() << std::endl;
    }
    else {
        std::cout << "[DEBUG] Listener::on_accept() - 새 연결 수락됨" << std::endl; //삭제필요
        std::make_shared<SessionSSL>(std::move(socket), server_, server_.get_ssl_context())->run();
    }
    do_accept(); // 계속 새로운 연결 받기
}
