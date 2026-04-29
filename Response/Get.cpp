#include "Response.hpp"
#include <sys/stat.h>
#include <fstream>
#include <sstream>


std::string response::getStatusMessage(int code)
{
    switch (code)
    {
        case 400: return "Bad Request";
        case 403: return "Forbidden";
        case 404: return "Not Found";
        case 405: return "Method Not Allowed";
        case 408: return "Request Timeout";
        case 411: return "Length Required";
        case 413: return "Payload Too Large";
        case 415: return "Unsupported Media Type";
        case 500: return "Internal Server Error";
        case 504: return "Gateway Timeout";
        case 505: return "HTTP Version Not Supported";
        default:  return "Unknown Error";
    }
}

std::string response::buildErrorResponse(int code)
{
    std::string body;
    std::string path;

    std::map<int, std::string>::const_iterator it;

    it = serverConfig->error_pages.find(code);

    if (it != serverConfig->error_pages.end())
    {
        path = it->second;

        std::string fullPath;

        if (!path.empty() && path[0] == '.')
            fullPath = path;
        else
        {
            fullPath = loc.root + "/" + path;

            std::cout << "path location" << fullPath<<std::endl; 

        }
        
        body = readFile(fullPath);
    }

    if (body.empty())
    {
        std::ostringstream oss;
        oss << "<html><head><title>Error " << code << "</title></head>"
            << "<body><h1>" << code << " - " << getStatusMessage(code)
            << "</h1></body></html>";

        body = oss.str();
    }

    std::ostringstream sizeStream;
    sizeStream << body.size();

    std::ostringstream codeStream;
    codeStream << code;

    std::string response =
        "HTTP/1.1 " + codeStream.str() + " " + getStatusMessage(code) + "\r\n"
        "Content-Type: text/html\r\n"
        "Content-Length: " + sizeStream.str() + "\r\n"
        "Connection: close\r\n"
        "\r\n" + body;

    return response;
}

// bool isValideNumber(const std::string &str){
//     for(size_t i = 0; i < str.size(); i++){
//         if(!isdigit(str[i]) || str[i] == '-')
//             return false;
//     }
//     return true;
// }

bool response::isValidPath(const std::string& path)
{
    struct stat st;
    return (stat(path.c_str(), &st) != -1);
}

bool response::isDirectory(const std::string& path)
{
    struct stat st;

    if (stat(path.c_str(), &st) != 0)
        return false;

    return S_ISDIR(st.st_mode);
}


    
std::string response::handleDirectory(std::string path)
{
    if (path[path.size() - 1] != '/')
        path += "/";

    path += serverConfig->index.empty() ? "index.html" : serverConfig->index;
            std::cout << "path location" << path <<std::endl; 


    return path;
}

std::string response::readFile(const std::string& path)
{
    std::ifstream file(path.c_str(), std::ios::binary);
    if (!file.is_open())
        return "";

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

std::string response::getContentType(const std::string& path)
{
    if (path.find(".html") != std::string::npos)
        return "text/html";
    else if (path.find(".css") != std::string::npos)
        return "text/css";
    else if (path.find(".js") != std::string::npos)
        return "application/javascript";
    else if (path.find(".png") != std::string::npos)
        return "image/png";
    else if (path.find(".jpg") != std::string::npos || path.find(".jpeg") != std::string::npos)
        return "image/jpeg";
    else if (path.find(".gif") != std::string::npos)
        return "image/gif";
    else if (path.find(".txt") != std::string::npos)
        return "text/plain";

    return "application/octet-stream";
}

std::string response::buildResponse(const std::string& body, const std::string& contentType)
{
    std::stringstream ss;
    ss << body.size();

    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: " + contentType + "\r\n"
           "Content-Length: " + ss.str() + "\r\n"
           "\r\n" + body;
}
std::string response::buildFullPath()
{
    std::string path = request.getPath();

    if (path.empty())
        return "";

    std::string fullPath = loc.root + path;

    return fullPath;
}
bool response::isReadable(const std::string& path)
{
    return (access(path.c_str(), R_OK) == 0);
}

std::string response::handleGet()
{
    try
    {
        loc = getLocation();

        if (request.getMethod() != "GET")
            throw 405;

        std::string ext = getExtension(request.getPath());

        // CGI GET
        if (loc.path == ext && !loc.cgi_pass.empty())
            return executeCGI();

        // Static file
        std::string fullPath = buildFullPath();

        if (!isValidPath(fullPath))
            throw 404;

        if (isDirectory(fullPath))
            {
                fullPath = handleDirectory(fullPath);

                if (!isValidPath(fullPath))
                    throw 403;
            }

        if (!isReadable(fullPath))
             throw 403;

        

        if (!isValidPath(fullPath))
            throw 403;

        std::string body = readFile(fullPath);

        // if (body.empty())
            // throw 500;

        std::string contentType = getContentType(fullPath);

        return buildResponse(body, contentType);//if have // 2 
    }
    catch (int code)
    {
        return buildErrorResponse(code);
    }
}
