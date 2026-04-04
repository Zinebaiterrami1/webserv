#include "Response.hpp"
#include <cstdio>

std::string response::handleDelete() {

    if (request.getMethod() != "DELETE")
        return error(405);

    if (std::find(locationConfig.allowed_methods.begin(),
                  locationConfig.allowed_methods.end(),
                  "DELETE") == locationConfig.allowed_methods.end())
        return error(405);

    std::string fullPath = locationConfig.root;
    std::string path = request.getPath();

    if (path[0] != '/')
        fullPath += "/";
    fullPath += path;

    struct stat st;
    if (stat(fullPath.c_str(), &st) == -1)
        return error(404);

    if (S_ISDIR(st.st_mode))
        return error(403);

    if (remove(fullPath.c_str()) != 0)
        return error(500);

    std::string body = "<html><body><h1>File deleted</h1></body></html>";

    std::stringstream ss;
    ss << body.size();

    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: text/html\r\n"
           "Content-Length: " + ss.str() + "\r\n"
           "\r\n" + body;
}
