#include "JWTManager.h"
#include <iostream>
#include <chrono>

JWTManager::JWTManager(const std::string& secret, const std::string& issuer)
    : secretKey_(secret), issuer_(issuer)
{
}

std::string JWTManager::GenerateToken(const std::string& userId, int expireMinutes) const //로그인 성공 시 id를 포함한 jwt 발급
{
    using jwt_traits = jwt::traits::nlohmann_json;
    auto token = jwt::create<jwt_traits>() //토큰 빌더 객체 생성
        .set_issuer(issuer_) //jwt를 발급한 서버 이름 저장
        .set_subject(userId) // 로그인 성공한 사용자의 id를 넣음, 서버가 토큰을 받을 때 누가 요청했는지 확인할때 사용
        .set_issued_at(std::chrono::system_clock::now()) // 토큰 발급시간
        .set_expires_at(std::chrono::system_clock::now() + std::chrono::minutes(expireMinutes)) //만료시간
        .sign(jwt::algorithm::hs256{ secretKey_ }); //secretKey는 서버만 알고있는 비밀 문자열, 이 키로 해더와 페이로드를 hs256알고리즘으로 서명해서 위조 불가능한 jwt 만들어냄

    return token;
}

bool JWTManager::VerifyToken(const std::string& token) const //요청마다 jwt 유효성 확인(서명/만료시간 검증)
{
    using jwt_traits = jwt::traits::nlohmann_json;
    try 
    {
        auto decoded = jwt::decode<jwt_traits>(token); //jwt 문자열을 header/payload/signature로 분리해서 메모리 구조체로 변환(base64->json)
        auto verifier = jwt::verify<jwt_traits>()//검증기 객체 생성
            .allow_algorithm(jwt::algorithm::hs256{ secretKey_ }) //어떤 알고리즘으로 서명했는지
            .with_issuer(issuer_); //누가 발급했는지

        verifier.verify(decoded); //검증 수행 - 서명, 만료시간, 발급자
        return true;
    }
    catch (const std::exception& e) 
    {
        std::cerr << "[JWT verify error] " << e.what() << std::endl;
        return false;
    }
}

std::string JWTManager::GetUserIdFromToken(const std::string& token) const //jwt토큰 안의 id를 꺼내옴
{
    using jwt_traits = jwt::traits::nlohmann_json;
    try 
    {
        auto decoded = jwt::decode<jwt_traits>(token);
        return decoded.get_subject(); // JWT의 sub 필드 → userId
    }
    catch (...) 
    {
        return "";
    }
}
