#include "Response.hpp"

std::string response::handleGet() {

    if (request.getMethod() != "GET")
        return error(405);

    std::string fullPath = locationConfig.root;
    std::cout << "Location root 1é: " << locationConfig.root << std::endl;

    std::string reqPath = request.getPath();

    if (reqPath == "/") {
        fullPath += "/";
        fullPath += serverConfig->index.empty() ? "index.html" : serverConfig->index;
    } else {
        if (reqPath[0] != '/')
            fullPath += "/";
        fullPath += reqPath;
    }

    struct stat st;
    if (stat(fullPath.c_str(), &st) == -1)
        return error(404);

    if (S_ISDIR(st.st_mode)) {
        if (fullPath[fullPath.size() - 1] != '/')
            fullPath += "/";
        fullPath += serverConfig->index.empty() ? "index.html" : serverConfig->index;

        if (stat(fullPath.c_str(), &st) == -1)
            return error(403);
    }

    std::ifstream file(fullPath.c_str(), std::ios::binary);
    if (!file.is_open())
        return error(500);

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string body = buffer.str();

    std::string contentType;

    if (fullPath.find(".html") != std::string::npos)
            contentType = "text/html";
    else if (fullPath.find(".css") != std::string::npos)
        contentType = "text/css";
    else if (fullPath.find(".js") != std::string::npos)
        contentType = "application/javascript";
    else if (fullPath.find(".png") != std::string::npos)
        contentType = "image/png";
    else if (fullPath.find(".jpg") != std::string::npos || fullPath.find(".jpeg") != std::string::npos)
        contentType = "image/jpeg";
    else if (fullPath.find(".gif") != std::string::npos)
        contentType = "image/gif";
    else if (fullPath.find(".txt") != std::string::npos)
        contentType = "text/plain";
    else
        contentType = "application/octet-stream";

    std::stringstream ss;
    ss << body.size();

    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: " + contentType + "\r\n"
           "Content-Length: " + ss.str() + "\r\n"
           "\r\n" + body;
}
