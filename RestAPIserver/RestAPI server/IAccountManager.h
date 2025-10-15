#pragma once
#include <string>
enum class RegisterResult
{
	Success,
	InvalidPassword,
	DuplicateID,
	FileError
};
class IAccountManager
{
public:
    virtual ~IAccountManager() = default;
    
    virtual RegisterResult RegisterUser(const std::string& id, const std::string& pw) = 0;
    virtual bool VerifyUser(const std::string& id, const std::string& pw) = 0;
};

