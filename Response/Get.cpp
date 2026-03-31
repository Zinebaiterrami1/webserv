#include "Response.hpp"
#include <unistd.h> // pour stat

std::string error(int code) {
    if (code == 405)
        return "HTTP/1.1 405 Method Not Allowed\r\nContent-Length: 0\r\n\r\n";
    else if (code == 404)
        return "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
    else if (code == 403)
        return "HTTP/1.1 403 Forbidden\r\nContent-Length: 0\r\n\r\n";
    else if (code == 500)
        return "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 0\r\n\r\n";
    return "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
}

std::string response::handleGet() {
    // 1️⃣ Vérifier si GET est autorisé
    if (std::find(locationConfig.allowed_methods.begin(), locationConfig.allowed_methods.end(), "GET") == locationConfig.allowed_methods.end())
        return error(405);

    // 2️⃣ Construire le chemin complet
    std::string fullPath = locationConfig.root + request.path;

    // 3️⃣ Vérifier si le fichier existe
    struct stat st;
    if (stat(fullPath.c_str(), &st) == -1)
        return error(404);

    // 4️⃣ Si dossier, ajouter index.html
    if (S_ISDIR(st.st_mode)) {
        if (fullPath[fullPath.size() - 1] != '/')
            fullPath += "/";
        fullPath += "index.html";

        if (stat(fullPath.c_str(), &st) == -1)
            return error(403);
    }

    // 5️⃣ Lire le fichier
    std::ifstream file(fullPath.c_str(), std::ios::binary);
    if (!file.is_open())
        return error(500);

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string body = buffer.str();
    file.close();

    // 6️⃣ Déterminer Content-Type
    std::string contentType = "text/plain";
    if (fullPath.find(".html") != std::string::npos) contentType = "text/html";
    else if (fullPath.find(".css") != std::string::npos) contentType = "text/css";
    else if (fullPath.find(".js") != std::string::npos) contentType = "application/javascript";
    else if (fullPath.find(".png") != std::string::npos) contentType = "image/png";
    else if (fullPath.find(".jpg") != std::string::npos || fullPath.find(".jpeg") != std::string::npos) contentType = "image/jpeg";

    // 7️⃣ Content-Length
    std::stringstream ss;
    ss << body.size();
    std::string contentLength = ss.str();

    // 8️⃣ Construire la réponse HTTP
    std::string responseStr =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: " + contentType + "\r\n"
        "Content-Length: " + contentLength + "\r\n"
        "\r\n" + body;

    return responseStr;
}
