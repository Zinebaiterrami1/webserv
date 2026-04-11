#include "Response.hpp"
#include <algorithm>
#include <cstdio>
#include <sys/stat.h>
#include <sstream>

std::string response::handleDelete()
{
    if (request.getMethod() != "DELETE")
        return buildErrorResponse(405);

    if (std::find(loc.allowed_methods.begin(),
                  loc.allowed_methods.end(),
                  "DELETE") == loc.allowed_methods.end())
        return buildErrorResponse(405);

    std::string path = request.getPath();
    std::string fullPath = loc.root;

    if (!path.empty() && path[0] != '/')
        fullPath += "/";

    fullPath += path;

    struct stat st;
    if (stat(fullPath.c_str(), &st) == -1)
        return buildErrorResponse(404);

    if (S_ISDIR(st.st_mode))
        return buildErrorResponse(403);

    if (std::remove(fullPath.c_str()) != 0)
        return buildErrorResponse(500);

    std::string body = "<html><body><h1>File deleted successfully</h1></body></html>";

    std::ostringstream ss;
    ss << body.size();

    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: text/html\r\n"
           "Content-Length: " + ss.str() + "\r\n"
           "Connection: close\r\n"
           "\r\n" + body;
}
