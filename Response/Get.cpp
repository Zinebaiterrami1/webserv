#include "Response.hpp"
#include <fcntl.h>    
#include <unistd.h>  
#include <sys/stat.h> 
#include <string.h>   
#include <errno.h> 

std::string response::handleGet() {
        std::cout << "Location root: " << locationConfig.root << std::endl;

    if (request.getMethod() != "GET")
        return error(405);

    std::string fullPath = locationConfig.root;
    std::string reqPath = request.getPath();

    if (reqPath == "/") {
        fullPath += "/";
        if (serverConfig->index.empty())
            fullPath += "index.html";
        else
            fullPath += serverConfig->index;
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
        if (serverConfig->index.empty())
            fullPath += "index.html";
        else
            fullPath += serverConfig->index;

        if (stat(fullPath.c_str(), &st) == -1)
            return error(403);
    }

    int fd = open(fullPath.c_str(), O_RDONLY);
    if (fd == -1)
        return error(500); 

    char buffer[1024];
    ssize_t bytesRead;
    std::string body;

    while ((bytesRead = read(fd, buffer, sizeof(buffer))) > 0) {
        body.append(buffer, bytesRead);
    }

    close(fd);

    if (bytesRead == -1)
        return error(500);

    std::string contentType = "text/plain";
    if (fullPath.find(".html") != std::string::npos) contentType = "text/html";
    else if (fullPath.find(".css") != std::string::npos) contentType = "text/css";
    else if (fullPath.find(".js") != std::string::npos) contentType = "application/javascript";
    else if (fullPath.find(".png") != std::string::npos) contentType = "image/png";
    else if (fullPath.find(".jpg") != std::string::npos || fullPath.find(".jpeg") != std::string::npos)
        contentType = "image/jpeg";
    std::stringstream ss;
    ss << body.size();
    std::string contentLength = ss.str();
    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: " + contentType + "\r\n"
           "Content-Length: " + contentLength + "\r\n"
           "\r\n" + body;
}
