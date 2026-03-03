#pragma once
#include <iostream>
#include "../parsing/request-parse.hpp"
#include "../parsing/LocationConfig.hpp"

class response{
private :
    HttpRequest req;

    //post 
    std::string handlePOST();
    std::string saveToFile();
    std::string executeCGI();
    //Get
    //Delet

public :
    response();
    response(const response &other);
    ~response();

    std::string makeResponse();
};

std::string getStatusMessage(int code){
    switch(code){
        case 405: return "Methode Not Allowed";
        case 411: return "lengh Required";
        case 400: return "Bad Request";//lenght not number
        case 413: return "Payload Too Large"; // content-lenght > MAX_BODY_SIZE
        // case 415 return "Unsupported Media Type"; // content-type not supported
        default return "Internal Server Error";
    }
}

str::string error(int code){
    // return "HTTP/1.1 " + std::to_string(code) + " " + getStatusMessage(code) + "\r\n\r\n";
    if(code == 405)
        return "HTTP/1.1 405 Methode Not Allowed\r\nAllow: " + LocationConfig::allowed_methods() + "\r\nContent-Length: 0\r\n\r\n";
    return "HTTP/1.1 " + std::to_string(code) + " " + getStatusMessage(code) + "\r\nContent-Length: 0\r\n\r\n";
}

bool isNumber(const std::string &str){
    for(size_t i = 0; i < str.size(); i++){
        if(!isdigit(str[i]))
            return false;
    }
    return true;
}

std::string response::saveToFile(){
    std::ofstream file(locationConfig::upload_path + "/upload.txt", std::ios::binary);
    if(!file.is_open())
        return error(500);
    file.write(request.getBody().c_str(), request.getBody().size());
    file.close();
    return "HTTP/1.1 201 OK\r\nContent-Length: 0\r\n\r\n";
}

std::string response::handlePOST(){
    if(!LocationConfig::allowed_methods().find("POST" == std::string::npos))
        return error(405);
    if(!request.hasHeader("Content-Length"))//Si le client ne met pas Content-Length → serveur ne sait pas quand s’arrêter → impossible de lire le body correctement → il renvoie 411 Length Required
        return error(411);
    if(!isNumber(request.getHeader("Content-Length"))) //Si le client met un Content-Length qui n’est pas un nombre → serveur ne peut pas lire le body correctement → il renvoie 400 Bad Request
        return error(400);
    if(request.getHeader("Content-Length") > MAX_BODY_SIZE) //koukou // est ce quil est tjr dans config file ?   //Si le client met
        return error(413);
    // if(request.hasHeader("Content-Type") && !isValidContentType(request.getHeader("Content-Type"))) //Si le client met un Content-Type qui n’est pas supporté par le serveur → serveur ne peut pas traiter la requête → il renvoie 415 Unsupported Media Type
    //     return error(415);
    if(request.getBody().size() != request.getHeader("Content-Length")) //incomplet body or body to long 
        return error(400);
    if(Locationonfig::cgi_pass != "")
        return executeCGI();
    return saveToFile();
}
C
std::string response::makeResponse(){
    if(req.methode == "Post")
        handlePOST();
    // if(req.methode == "Get")
    //     handelGet();
    // if(req.methode == Delet)
    //     hendelDelet();
}

