#include "Response.hpp"
#include <sys/stat.h>
#include <fstream>
#include <sstream>

std::string response::buildFullPath()
{
    std::string fullPath = locationConfig.root;
    std::string reqPath = request.getPath();

    if (reqPath == "/")
        fullPath += "/" + (serverConfig->index.empty() ? "index.html" : serverConfig->index);
    else
    {
        if (reqPath[0] != '/')
            fullPath += "/";
        fullPath += reqPath;
    }

    return fullPath;
}

bool response::isValidPath(const std::string& path)
{
    struct stat st;
    return (stat(path.c_str(), &st) != -1);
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

    path += serverConfig->index.empty() ? "index.html" : serverConfig->index;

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

std::string response::executeCGI(const std::string& path, const std::string& interpreter)
{
    int fd[2];
    if (pipe(fd) == -1)
        return error(500);
    pid_t pid = fork();
    if (pid == 0)
    {
            dup2(fd[1], STDOUT_FILENO);
            close(fd[0]);
            setenv("REQUEST_METHOD", request.getMethod().c_str(), 1);
            setenv("SCRIPT_FILENAME", path.c_str(), 1);

            char *args[3];
            args[0] = (char *)interpreter.c_str();
            args[1] = (char *)path.c_str();
            args[2] = NULL;

            execve(args[0], args, environ);
            exit(1);
    }
    else
    {
        // close(fd[0]);
        close(fd[1]);
        // return error(500);
        char buffer[1024];
        std::string output;
        int n;
        while ((n = read(fd[0], buffer, sizeof(buffer))) > 0)
            output.append(buffer, n);
        close(fd[0]);
        waitpid(pid, NULL, 0);

        return "HTTP/1.1 200 OK\r\n" + output;
    }
}
std::string response::handleGet()
{
    if (request.getMethod() != "GET")
        return error(405);

    std::string fullPath = buildFullPath();

    if (!isValidPath(fullPath))
        return error(404);

    if (isDirectory(fullPath))
        fullPath = handleDirectory(fullPath);

    if (!isValidPath(fullPath))
        return error(403);

    std::string ext;
    size_t dot = fullPath.find_last_of('.');
    if (dot != std::string::npos)
        ext = fullPath.substr(dot);

    std::string body = readFile(fullPath);
    if (body.empty())
        return error(500);

    std::string contentType = getContentType(fullPath);
    if (locationConfig.cgi_ext.count(ext))
    {
        return executeCGI(fullPath, locationConfig.cgi_ext[ext]);
    }

    return buildResponse(body, contentType);
}
