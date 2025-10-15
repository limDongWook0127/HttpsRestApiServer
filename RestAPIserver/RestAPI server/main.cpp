
#include "RestApiServer.h"
#include "FileAccountManager.h"
#include "Listener.h"
#include <boost/asio.hpp>
#include <iostream>
#include <thread>
#include <vector>
namespace net = boost::asio;
using tcp = net::ip::tcp;

int main(int argc, char* argv[])
{
    try
    {
        if (argc != 5)
        {
            std::cerr <<
                "Usage: rest-api-server <address> <port> <doc_root> <threads>\n"
                "Example:\n"
                "    rest-api-server 0.0.0.0 8080 . 1\n";
            return EXIT_FAILURE;
        }

        // 명령줄 인자
        auto const address = net::ip::make_address(argv[1]);
        auto const port = static_cast<unsigned short>(std::atoi(argv[2])); //https port 8443설정
        auto const doc_root = std::make_shared<std::string>(argv[3]);
        auto const threads = std::max<int>(1, std::atoi(argv[4]));

        // I/O 컨텍스트
        net::io_context ioc{ threads };

        // endpoint (address + port)
        tcp::endpoint endpoint{ address, port };

        FileAccountManager filemanager("accounts.txt");
        JWTManager jwtmanager("my_secret_key_123", "RestApiServer");
        // 서버 객체 생성
        RestApiServer server(ioc, endpoint, doc_root, filemanager, jwtmanager);
        auto listener = std::make_shared<Listener>(
            ioc,
            tcp::endpoint{ address, port },
            server);
        listener->run();

        // 스레드 풀 실행
        std::vector<std::thread> v;
        v.reserve(threads - 1);
        for (auto i = threads - 1; i > 0; --i)
        {
            v.emplace_back(
                [&ioc]
                {
                    ioc.run();
                });
        }

        // 메인 스레드에서도 run 실행
        ioc.run();
    }
    catch (std::exception& e)
    {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
