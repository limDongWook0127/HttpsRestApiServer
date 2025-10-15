#pragma once
#define JWT_DISABLE_PICOJSON
#include <jwt-cpp/traits/nlohmann-json/traits.h>
#include <string>
#include <jwt-cpp/jwt.h>


class JWTManager
{
public:
	JWTManager(const std::string& secret, const std::string& issuer = "RestApiServer");

	std::string GenerateToken(const std::string& userId, int expireMinutes = 30) const;
	bool VerifyToken(const std::string& token) const;
	std::string GetUserIdFromToken(const std::string& token) const;

private:
	std::string secretKey_;
	std::string issuer_;
};

