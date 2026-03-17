# include "../includes/request-parse.hpp"

HttpRequestParser::HttpRequestParser()
{
    req.method = "";
    req.path = "";
    req.version = "";
    req.body = "";
    req.headers = {};
    req.parsed = false;
}

HttpRequestParser::~HttpRequestParser() {}

std::string HttpRequestParser::getMethod() const
{
    return req.method;
}

std::string HttpRequestParser::getPath() const 
{
    return req.path;
}

std::string HttpRequestParser::getVersion() const
{
    return req.version;
}

// std::string HttpRequestParser::getHeader(const std::string& key) const
// {
//     std::map<std::string, std::string>::const_iterator it = req.headers.find(key);
//     if(it != req.headers.end())
//     {
//         return it->second;
//     }
//     return "";
// }

std::map<std::string, std::string> HttpRequestParser::getHeader() const
{
    std::map<std::string, std::string> mapHeader;

    std::map<std::string, std::string>::const_iterator it;
    for(it = req.headers.begin(); it != req.headers.end(); it++)
    {
        mapHeader[it->first] = it->second;
    }
    return mapHeader;
}

std::string HttpRequestParser::getBody() const
{
    return req.body;
}

bool HttpRequestParser::isParsed() const
{
    return true;
}

void HttpRequestParser::print()
{
    std::cout << "Method: " << req.method << std::endl;
    std::cout << "Path: " << req.path << std::endl;
    std::cout << "Version: " << req.version << std::endl;
    std::cout << "Body: " << req.body << std::endl;
    std::cout << "Header: " << std::endl;
    for(std::map<std::string, std::string>::const_iterator it = req.headers.begin(); it != req.headers.end(); it++)
    {
        std::cout << " " << it->first << " : " << it->second << std::endl;
    }
}
HttpRequestParser& HttpRequestParser::operator=(const HttpRequestParser& src)
{
    if(this != &src)
    {
        this->req.body = src.req.body;
        this->req.method = src.req.method;
        this->req.path = src.req.path;
        this->req.version = src.req.version;
        this->req.parsed = src.req.parsed;
        this->req.headers = src.req.headers;
    }
    return *this;
}

HttpRequestParser::HttpRequestParser(const HttpRequestParser& src)
{
    *this = src;
}


int isNumeric(const char *bytes)
{
    int i = 0;
    while(bytes[i] && isspace(bytes[i]))
        i++;
    if(bytes[i] == '+')
        i++;
    if(bytes[i] == '-')
        return 0;
    while(bytes[i] && isdigit(bytes[i]))
        i++;
    if(!bytes[i])
        return 1;
    return 0;
}

bool HttpRequestParser::parseRequest(std::string& raw)
{
    //begin of req parse
    size_t EndofHeader = raw.find("\r\n\r\n");
    if(EndofHeader == std::string::npos)
    {
        std::cerr << "Request is incompleted!" << std::endl;
        return false;
    }
    size_t pos = raw.find("\r\n");
    std::string reqLine;
    if(pos != std::string::npos)
    {
        reqLine = raw.substr(0, pos); //extract full first line;
        size_t space1 = reqLine.find(' ');
        if(space1 != std::string::npos)
        {
            req.method = reqLine.substr(0, space1); //store method
        }
        size_t space2 = reqLine.find(' ', space1 + 1);
        if(space2 != std::string::npos)
        {
            req.path = reqLine.substr(space1 + 1, space2 - space1 - 1); //store path
        }
        if(space2 != std::string::npos)
        {
        req.version = reqLine.substr(space2 + 1); //store path
        }
        //finish of extraction req line
    }
    std::string headerSection = raw.substr(pos + 2, EndofHeader - (pos + 2));
    size_t start = 0;
    std::string key;
    std::string value;
    while(start < headerSection.size())
    {
        size_t LineEnd = headerSection.find("\r\n", start); //end of current line
        size_t len = (LineEnd == std::string::npos) ? headerSection.size() - start : LineEnd - start;
        std::string line = headerSection.substr(start, len); //One header line
        size_t colon = line.find(": ");
        if(colon != std::string::npos)
        {
            key = line.substr(0, colon);
            value = line.substr(colon + 2);
            req.headers[key] = value;
        }
        if(LineEnd == std::string::npos)
            break;
        start = LineEnd + 2; //jump past \r\n to next line
    }
    // std::string bytesBody;
    // std::string chunked;
    // int contentLength;
    // if(EndofHeader != std::string::npos) //endofheaderfound \r\n\r\n
    // {
    //     size_t start_body = EndofHeader + 4;
    //     for(std::map<std::string, std::string>::iterator it = req.headers.begin(); it != req.headers.end(); it++)
    //     {
    //         if(it->first == "Content-Length" || it->first == "content-length" || it->first == "CONTENT-LENGTH")
    //         {
    //             bytesBody = it->second;
    //             if(!isNumeric(bytesBody.c_str())) //check if content lenght is numeric and positive
    //                 return false;
    //             break;
    //         }
    //         //now i have byte from content lenght
    //     }
    //     for(std::map<std::string, std::string>::iterator it = req.headers.begin(); it != req.headers.end(); it++)
    //     {
    //         if(it->first == "Transfer-Encoding")
    //         {
    //             chunked = it->second;
    //             break;
    //         }
    //         //now i get if Transfer-Encoding is in map
    //     }
    //     if(bytesBody.empty())
    //         return true; //here body is empty
    //     else
    //     {
    //         contentLength = atoi(bytesBody.c_str());
    //         if(raw.size() >= start_body + contentLength)
    //         {
    //             //full body received, we must store the body,
    //             req.body = raw.substr(start_body, contentLength);
    //             return true;
    //         }
    //         else
    //             return false; //incomplete, wait for more data
    //     }
    // }
    std::string bytesBody;
    std::string chunked;
    std::string chunked_len;
    int chunked_size;
    int contentLength;
    if(EndofHeader != std::string::npos) //endofheaderfound \r\n\r\n
    {
        size_t start_body = EndofHeader + 4;
        for(std::map<std::string, std::string>::iterator it = req.headers.begin(); it != req.headers.end(); it++)
        {
            if(it->first == "Transfer-Encoding")
            {
                chunked = it->second;
                break;
            }
            else if(it->first == "Content-Length" || it->first == "content-length" || it->first == "CONTENT-LENGTH")
            {
                bytesBody = it->second;
                if(!isNumeric(bytesBody.c_str())) //check if content lenght is numeric and positive
                    return false;
                if(bytesBody.empty())
                    return true; //here body is empty
                else
                {
                    contentLength = atoi(bytesBody.c_str());
                    if(raw.size() >= start_body + contentLength)
                    {
                        //full body received, we must store the body,
                        req.body = raw.substr(start_body, contentLength);
                        return true;
                    }
                    else
                        return false; //incomplete, wait for more data
                }
                break;
            }
            //now i have byte from content lenght
        }
        if(chunked == "chunked")
        {
            size_t body_pos = start_body;
            while(body_pos < raw.size())
            {
                //fin end of chunk size line \r\n7
                size_t endofChunk = raw.find("\r\n", body_pos);
                if(endofChunk == std::string::npos)
                    return false; //Incomplete chunk size
                //Extract chunk size in hex
                chunked_len = raw.substr(body_pos, endofChunk - body_pos);
                if(chunked_len.empty())
                    return false; //Invalid chunk size
                //convert hex to decimal
                chunked_size = std::stoi(chunked_len, nullptr, 16);
                if(chunked_size == 0)
                {
                    body_pos = endofChunk + 2; //skip final \r\n
                    break; //end of chunks
                }
                //Move pasr the chunk size line
                body_pos = endofChunk + 2;

                //check if we have enough data fir this chunk 
                if(body_pos + chunked_size + 2 > raw.size())
                    return false; //Incomplete chunk data
                //Extract chunk data
                req.body += raw.substr(body_pos, chunked_size);

                //Move past chunk data and \r\n
                body_pos += chunked_size + 2;
            }
        }
    }
    req.parsed = true;
    return true;
}
