# pragma once

# include <iostream>
# include <string>
# include <map>
# include <cstdlib>

struct HttpRequest
{
    std::string method; //post, get, delete
    std::string path; //upload
    std::string version; // HTTP/1.1
    std::map<std::string, std::string> headers;
    std::string body;
    bool parsed;
    std::string content_length;
    std::string content_type;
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
        bool parseRequest(std::string& raw);

        //Getters
        std::string getMethod() const;
        std::string getPath() const;
        std::string getVersion() const;
        std::map<std::string, std::string> getHeader() const;
        std::string getBody() const;
        // bool isParsed() const;

        //Debug
        void print();

        class ParseReq : public std::exception
        {
            const char* what() const throw();
        };
};