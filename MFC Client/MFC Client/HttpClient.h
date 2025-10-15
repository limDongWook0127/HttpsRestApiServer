#pragma once
#include <afx.h>
#include <vector>
#include <string>
#include <winhttp.h>
class HttpClient
{
public:
    HttpClient(const CString& host, int port);
    ~HttpClient();
    CString Get(const CString& path);
    CString Post(const CString& path, const CStringA& bodyJson);
    CString Put(const CString& path, const CStringA& bodyJson);
    CString Delete(const CString& path);

    CString AddPost(const CString& title, const CString& content);
    CString RegisterID(const CString& id, const CString& pw);
    CString Login(const CString& id, const CString& pw);
    CString SendRequest(const CString& method, const CString& path, const CStringA& body, const CString& contentType);
    inline void SetToken(const std::string& token) { m_token = token; }
    int GetStatusCode() const { return m_statusCode; }
private:
    CString m_host;
    int m_port;
    int m_statusCode;
    HINTERNET m_hSession;
    HINTERNET m_hConnect;
    std::string m_token;
};


