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
    return (stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode));
}


bool response::isDirectory(const std::string& path)
{
    struct stat st;
    stat(path.c_str(), &st);
    return S_ISDIR(st.st_mode);
}

std::string response::handleDirectory(std::string path)
{
    if (path[path.size() - 1] != '/')
        path += "/";

   if (!serverConfig->index.empty())
        path += serverConfig->index;
    else
        path += "index.html";


    return path;
}

std::string response::readFile(const std::string& path)
{
    std::ifstream file(path.c_str(), std::ios::in | std::ios::binary);

    std::cout << "READ FILE TRY: [" << path << "]" << std::endl;

    if (!file)
    {
        std::cout << "ERROR: cannot open file\n";
        return "";
    }

    file.seekg(0, std::ios::end);
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::string buffer(size, '\0');

    if (!file.read(&buffer[0], size))
    {
        std::cout << "ERROR: read failed\n";
        return "";
    }

    std::cout << "READ OK SIZE = " << buffer.size() << std::endl;

    return buffer;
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


std::string response::handleGet()
{
    try
    {
        loc = getLocation();

        if (request.getMethod() != "GET")
            throw 405;

        std::string reqPath = request.getPath();

        std::string ext = getExtension(reqPath);
        if (loc.path == ext && !loc.cgi_pass.empty())
            return executeCGI();

        if (reqPath.find(loc.path) == 0)
            reqPath.erase(0, loc.path.length());

        if (reqPath.empty())
            reqPath = "/";
        
        std::string root = loc.root;

        if (!root.empty() && root[root.size() - 1] != '/')
        root += "/";


        // if(!reqPath.empty())

        if (!reqPath.empty() && reqPath[0] == '/')
            reqPath.erase(0, 1);

        std::string fullPath = root + reqPath;
        std::cout << "FULL PATH = [" << fullPath << "]" << std::endl;

        if (!isValidPath(fullPath))
            throw 404;

        if (isDirectory(fullPath))
            fullPath = handleDirectory(fullPath);

        if (!isValidPath(fullPath))
            throw 403;

        std::string body = readFile(fullPath);

    std::cout << "READ FILE: " << fullPath << std::endl;
    std::cout << "BODY SIZE: " << body.size() << std::endl;


        std::string contentType = getContentType(fullPath);

        return buildResponse(body, contentType);
    }
    catch (int code)
    {
        return buildErrorResponse(code);
    }
}
