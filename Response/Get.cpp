#include "Response.hpp"
#include <fstream>
#include <sstream>
#include <sys/stat.h>
#include <algorithm>

// Fonction utilitaire pour construire les erreurs HTTP
std::string error(int code) {
    switch (code) {
        case 400: return "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
        case 403: return "HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\n\r\n";
        case 404: return "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
        case 405: return "HTTP/1.1 405 Method Not Allowed\r\nContent-Length: 0\r\n\r\n";
        case 500: return "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 0\r\n\r\n";
        default:  return "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
    }
}

std::string response::handleGet() {
    if (std::find(locationConfig.allowed_methods.begin(),
                  locationConfig.allowed_methods.end(),
                  "GET") == locationConfig.allowed_methods.end()) {
        return error(405);
    }

    std::string fullPath = serverConfig->root; 

    if (request.path == "/") {
        fullPath += "/";
        fullPath += serverConfig->index.empty() ? "index.html" : serverConfig->index;
    } else {
        if (request.path[0] != '/')
            fullPath += "/";
        fullPath += request.path;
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
    file.close();

    std::string contentType = "text/plain";
    if (fullPath.find(".html") != std::string::npos) contentType = "text/html";
    else if (fullPath.find(".css") != std::string::npos) contentType = "text/css";
    else if (fullPath.find(".js") != std::string::npos) contentType = "application/javascript";
    else if (fullPath.find(".png") != std::string::npos) contentType = "image/png";
    else if (fullPath.find(".jpg") != std::string::npos || fullPath.find(".jpeg") != std::string::npos)
        contentType = "image/jpeg";

    // 7️⃣ Content-Length
    std::stringstream ss;
    ss << body.size();
    std::string contentLength = ss.str();

    // 8️⃣ Construire la réponse HTTP complète
    std::string responseStr =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: " + contentType + "\r\n"
        "Content-Length: " + contentLength + "\r\n"
        "\r\n" + body;

    return responseStr;
}
