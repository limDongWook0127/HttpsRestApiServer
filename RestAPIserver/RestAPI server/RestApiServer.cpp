#include "RestApiServer.h"
#include "SessionSSL.h"
#include <boost/beast/version.hpp>
#include <iostream>

void to_json(json& j, const Post& p) {
	j = json{ {"id", p.id}, {"userid", p.userid}, {"title", p.title}, {"content", p.content} };
}

RestApiServer::RestApiServer(net::io_context& ioc,
	const tcp::endpoint& endpoint,
	std::shared_ptr<std::string const> doc_root,
	IAccountManager& accountManager, JWTManager& jwtManager)
	: ioc_(ioc),
	doc_root_(doc_root),
	AccountManager_(accountManager),
	jwtManager_(jwtManager),
	ctx_(ssl::context::tlsv12_server)// tlsv12_server - TLS(Transport Layer Security) 프로토콜의 버전 설정 값
{

	// SSL 인증서 로드
	ctx_.set_options(
		ssl::context::default_workarounds |
		ssl::context::no_sslv2 |
		ssl::context::no_sslv3 |
		ssl::context::no_tlsv1_3 |
		ssl::context::single_dh_use);


	//인증서(crt) 로드
	//서버키 로드(서버만 알고있어야하는 키)(세션키를 복호화하는 역할)
	ctx_.use_certificate_chain_file("server.crt");
	std::cout << "[DEBUG] server.crt 로드 완료" << std::endl;
	ctx_.use_private_key_file("server.key", ssl::context::pem);
	std::cout << "[DEBUG] server.key 로드 완료" << std::endl;
	

}

std::string RestApiServer::GetTokenFromRequest(const http::request<http::string_body>& req) //authorization 헤더에서 jwt 추출
{
	auto it = req.find("Authorization"); //변하지 않는 프로토콜 표준이므로 하드코딩 괜찮고 상수로 빼면 오버엔지니어링 될수있음
	if (it == req.end()) 
		return "";

	std::string authHeader(it->value().data(), it->value().size());
	if (authHeader.rfind("Bearer",0) ==0 ) //“0까지 거슬러 올라가며 각 지점에서 pattern 전체 비교 맞으면 0반환 틀리면 npos반환
		return authHeader.substr(7); //7인덱스부터 가져와라
	return "";
}



template<class Body, class Allocator>
http::message_generator RestApiServer::handle_request(
	http::request<Body, http::basic_fields<Allocator>>&& req)
{
	std::cout << "[DEBUG] Incoming request: " << req.target() << std::endl;
	auto const jsonResponse = [&req](http::status status, std::string body) {
		http::response<http::string_body> res{ status, req.version() };
		res.set(http::field::server, BOOST_BEAST_VERSION_STRING);
		res.set(http::field::content_type, "application/json; charset=utf-8");
		res.keep_alive(req.keep_alive());
		res.body() = std::move(body);
		res.prepare_payload();
		return res;
		};

	// GET /posts
	if (req.method() == http::verb::get && req.target() == "/posts") 
	{
		//토큰 가져와서 검사하기 없거나 검증안되면 리턴
		std::string token = GetTokenFromRequest(req);
		if (token.empty() || !jwtManager_.VerifyToken(token))
		{
			json res = { {"error", "invalid or missing token"} };
			return jsonResponse(http::status::unauthorized, res.dump());
		}
		//토큰에서 유저 id 추출
		std::string userId = jwtManager_.GetUserIdFromToken(token);

		json arr = json::array();
		std::lock_guard<std::mutex> lock(postsMutex_);
		for (const auto& p : posts_) 
		{
			arr.push_back(p);
		}
		return jsonResponse(http::status::ok, arr.dump());
	}

	// POST /posts
	if (req.method() == http::verb::post && req.target() == "/posts") 
	{
		std::string token = GetTokenFromRequest(req);
		if (token.empty() || !jwtManager_.VerifyToken(token))
		{
			json res = { {"error", "invalid or missing token"} };
			return jsonResponse(http::status::unauthorized, res.dump());
		}
		std::string userid = jwtManager_.GetUserIdFromToken(token);
		json j = json::parse(req.body());
		std::lock_guard<std::mutex> lock(postsMutex_);
		Post newPost{ nextId_++,userid, j.value("title", ""), j.value("content", "") };
		posts_.push_back(newPost);
		json res = { {"msg", "write success"}, {"id", newPost.id}, {"writer", userid} };
		return jsonResponse(http::status::ok, res.dump());
	}

	// POST /registerID (회원가입)
	if (req.method() == http::verb::post && req.target() == "/registerID") {
		std::cout << "[DEBUG] req.body(): " << req.body() << std::endl;
		json j = json::parse(req.body());
		std::string id = j.value("id", "");
		std::string pw = j.value("pw", "");
		std::cout << "Register request: " << id << std::endl;
		RegisterResult successOrfailReason = AccountManager_.RegisterUser(id, pw);
		if (successOrfailReason == RegisterResult::Success)
		{
			json res = { {"msg", "register success"}, {"id", id} };
			return jsonResponse(http::status::ok, res.dump());
		}

		else if (successOrfailReason == RegisterResult::DuplicateID)
		{
			json res = { {"msg", "register fail"}, {"reason", "duplicate id"} };
			return jsonResponse(http::status::conflict, res.dump());
		}
		else if (successOrfailReason == RegisterResult::InvalidPassword)
		{
			json res = { {"msg", "register fail"}, {"reason", "password length must be 8~20"} };
			return jsonResponse(http::status::bad_request, res.dump());
		}
		else
		{
			json res = { {"msg", "register fail"}, {"reason", "unknown error"} };
			return jsonResponse(http::status::internal_server_error, res.dump());
		}

	}

	if (req.method() == http::verb::post && req.target() == "/login")
	{
		try {
			json j = json::parse(req.body());
			std::string id = j.value("id", "");
			std::string pw = j.value("pw", "");

			bool verified = AccountManager_.VerifyUser(id, pw);
			if (!verified)
			{
				json res = { {"error", "invalid id or password"} };
				return jsonResponse(http::status::unauthorized, res.dump());
			}

			// 로그인 성공 시 JWT 발급
			std::string token = jwtManager_.GenerateToken(id, 30); // 30분 유효
			std::cout << "[DEBUG] JWT generated for user: " << id << "\n";
			std::cout << "[DEBUG] Token = " << token << "\n";
			json res = {
				{"msg", "login success"},
				{"token", token},
				{"user", id}
			};
			return jsonResponse(http::status::ok, res.dump());
		}
		catch (const std::exception& e)
		{
			json res = { {"error", e.what()} };
			return jsonResponse(http::status::bad_request, res.dump());
		}
	}
	
	if (req.method() == http::verb::delete_ && req.target().starts_with("/posts/"))
	{
		//토큰 인증
		std::string token = GetTokenFromRequest(req);
		if (token.empty() || !jwtManager_.VerifyToken(token))
		{
			json res = { {"error", "invalid or missing token"} };
			return jsonResponse(http::status::unauthorized, res.dump());
		}
		//토큰에서 유저아이디 추출
		std::string userid = jwtManager_.GetUserIdFromToken(token);

		// URL에서 id 추출: "/posts/3" -> 3
		std::string target = std::string(req.target());
		int id = std::stoi(target.substr(std::string("/posts/").size()));

		bool removed = false;
		{
			std::lock_guard<std::mutex> lock(postsMutex_);
			//remove_if(범위~, ~범위, 조건) 조건은 람다 많이씀[외부변수](컨테이너 요소의 자료형 변수) {return값 true면 뒤로보냄}
			//“Erase?Remove Idiom”
			//(C++ STL에서 안전하게 조건부 삭제할 때 표준적으로 쓰는 방식)
			auto it = std::remove_if(posts_.begin(), posts_.end(),
				[&](const Post& p) { return p.id == id&& p.userid == userid; });
			if (it != posts_.end())
			{
				posts_.erase(it, posts_.end()); // 실제 삭제
				removed = true;
			}
		}

		if (removed) {
			json res = { {"msg", "delete success"}, {"id", id}, { "user", userid } };
			return jsonResponse(http::status::ok, res.dump());
		}
		else {
			json res = { {"msg", "not found"}, {"id", id}, { "user", userid } };
			return jsonResponse(http::status::not_found, res.dump());
		}
	}
}

// 템플릿 정의는 헤더/CPP 분리하면 링킹 오류 나므로 명시적 인스턴스화 필요
template boost::beast::http::message_generator
RestApiServer::handle_request(boost::beast::http::request<boost::beast::http::string_body>&&);
