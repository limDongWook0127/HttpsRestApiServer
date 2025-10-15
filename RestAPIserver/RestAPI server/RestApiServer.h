#pragma once
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/asio.hpp>
#include <nlohmann/json.hpp>
#include <boost/asio/ssl.hpp>
#include <mutex>
#include <vector>
#include <string>
#include "IAccountManager.h"
#include "SessionSSL.h"
#include "JWTManager.h"

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
namespace ssl = boost::asio::ssl;
using tcp = net::ip::tcp;
using json = nlohmann::json;


struct Post 
{
    int id;
    std::string userid;
    std::string title;
    std::string content;
};

class RestApiServer 
{
public:
    RestApiServer(boost::asio::io_context& ioc,
        const boost::asio::ip::tcp::endpoint& endpoint,
        std::shared_ptr<std::string const> doc_root, IAccountManager& accountManager, JWTManager& jwtManager);

    // 요청 처리
    template<class Body, class Allocator>
    boost::beast::http::message_generator handle_request(
        boost::beast::http::request<Body, boost::beast::http::basic_fields<Allocator>>&& req);

    ssl::context& get_ssl_context() { return ctx_; }

private:
    boost::asio::io_context& ioc_;
  
    std::shared_ptr<std::string const> doc_root_;

    std::vector<Post> posts_;
    int nextId_ = 1;
    std::mutex postsMutex_;
    ssl::context ctx_;
    JWTManager& jwtManager_;
    IAccountManager& AccountManager_;

private:
    std::string GetTokenFromRequest(const http::request<http::string_body>& req);

};
