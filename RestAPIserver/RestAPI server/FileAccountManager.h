#pragma once
#include "IAccountManager.h"
#include <string>


class FileAccountManager : public IAccountManager
{
public:
	explicit FileAccountManager(const std::string& filename)
		: filename_(filename) {}

	RegisterResult RegisterUser(const std::string& id, const std::string& pw) override;
	bool VerifyUser(const std::string& id, const std::string& pw) override;

	std::string GenerateSalt(size_t length = 16);
	std::string Argon2Hash(const std::string& password, const std::string& salt);
	bool DuplicateCheck(const std::string& id);
	bool PasswordLengthCheck(const std::string& pw);
private:
	std::string filename_;
};