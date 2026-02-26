# pragma once

# include <iostream>
# include <string>
# include <map>

struct HttpRequest
{
    std::string method; //post, get, delete
    std::string path; //upload
    std::string version; // HTTP/1.1
    std::map<std::string, std::string> headers;
    std::string body;
};

enum ParseState
{
    METHOD,
    PATH,
    VERSION,
    READING_HEADERS,
    READING_BODY,
    DONE
};

class HttpRequestParser
{
    private:
        HttpRequest req;
    public:
        HttpRequestParser();
        ~HttpRequestParser();
        HttpRequestParser& operator=(const HttpRequestParser& src);
        HttpRequestParser(const HttpRequestParser& src);
        int Request_Parser(std::string line);
};