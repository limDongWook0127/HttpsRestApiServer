#include "FileAccountManager.h"
#include <argon2.h>
#include <random>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <iostream>


std::string FileAccountManager::GenerateSalt(size_t length)
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dis(0, 255);

	std::ostringstream oss;
	for (size_t i = 0; i < length; i++)
	{
		oss << std::hex << std::setw(2) << std::setfill('0') << dis(gen); //10진수로하면 200같은건 3자리라 바이트단위 불명확 hex는 0~255까지 두자리
		//setw 숫자가 6이어도 " 6"으로 설정(두자리칸을 만들어두기), 비어있으면 "06"으로 0채우기
	}
	return oss.str();
}

std::string FileAccountManager::Argon2Hash(const std::string& password, const std::string& salt)
{
	const uint32_t t_cost = 2;            // 연산 반복 횟수
	const uint32_t m_cost = 1 << 16;      // 메모리 비용
	const uint32_t parallelism = 1;       // 병렬성
	const size_t hash_len = 32;           // 해시 길이

	std::vector<uint8_t> hash(hash_len);

	int result = argon2i_hash_raw(
		t_cost, m_cost, parallelism,
		password.c_str(), password.size(),
		salt.c_str(), salt.size(),
		hash.data(), hash_len
	);

	if (result != ARGON2_OK)
		throw std::runtime_error("Argon2 해시에 실패했습니다.");

	std::ostringstream oss;
	for (uint8_t c : hash)
		oss << std::hex << std::setw(2) << std::setfill('0') << (int)c;

	return oss.str();
}

bool FileAccountManager::DuplicateCheck(const std::string& id)
{
	std::ifstream ifs(filename_);
	std::string line;

	while (std::getline(ifs, line))
	{
		auto pos = line.find(':');
		if (pos == std::string::npos)
		{
			continue;
		}
		std::string tempId = line.substr(0, pos);
		if (tempId == id)
			return true;
	}
	return false;
}

bool FileAccountManager::PasswordLengthCheck(const std::string& pw)
{
	if (pw.length() < 8 || pw.length() > 200)
	{
		std::cerr << "비밀번호는 8~20자 사이여야 합니다.\n";
		return false;
	}
	return true;
}

RegisterResult FileAccountManager::RegisterUser(const std::string& id, const std::string& pw)
{
	//비밀번호 길이검사(8~20)
	if (!PasswordLengthCheck(pw))
	{
		return RegisterResult::InvalidPassword;
	}
	//아이디 중복검사
	if (DuplicateCheck(id))
	{
		std::cerr << "중복된 아이디입니다.\n";
		return RegisterResult::DuplicateID;
	}
	std::string salt = GenerateSalt();
	std::string hash = Argon2Hash(pw, salt);

	std::ofstream ofs(filename_, std::ios::app);
	if (!ofs.is_open())
		return RegisterResult::FileError;

	ofs << id << ":" << salt << ":" << hash << "\n";
	ofs.flush();


	return RegisterResult::Success;
}

bool FileAccountManager::VerifyUser(const std::string& id, const std::string& pw)
{
	std::ifstream ifs(filename_);
	if (!ifs.is_open()) return false;

	std::string line;
	while (std::getline(ifs, line))
	{
		// "id:salt:hash" 구조 파싱
		auto p1 = line.find(':');
		auto p2 = line.find(':', p1 + 1);
		if (p1 == std::string::npos || p2 == std::string::npos) continue;

		std::string fid = line.substr(0, p1);
		std::string salt = line.substr(p1 + 1, p2 - (p1 + 1));
		std::string hash = line.substr(p2 + 1);

		// ID 일치하는지 확인
		if (fid == id)
		{
			// 입력된 pw + salt → Argon2 해시
			std::string inputHash = Argon2Hash(pw, salt);

			// 저장된 해시와 비교
			return (inputHash == hash);
		}
	}

	return false; // ID 못 찾음
}
