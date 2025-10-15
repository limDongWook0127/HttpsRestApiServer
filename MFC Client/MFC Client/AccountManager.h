#pragma once
#include <string>
class AccountManager
{
public:
	std::string GenerateSalt(size_t length = 16);
	std::string Argon2Hash(const std::string& password, const std::string& salt);
	bool RegisterUser(const std::string& id, const std::string& pw);
	bool VerifyUser(const std::string& id, const std::string& pw);
};

