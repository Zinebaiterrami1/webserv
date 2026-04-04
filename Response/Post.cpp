#include "Response.hpp"


std::string getStatusMessage(int code){
    switch(code){
        case 405: return "Methode Not Allowed";
        case 411: return "lengh Required";
        case 400: return "Bad Request";//lenght not number
        case 413: return "Payload Too Large"; // content-lenght > MAX_BODY_SIZE
        // case 415 return "Unsupported Media Type"; // content-type not supported
        default: return "Internal Server Error";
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
    std::ofstream file(LocationConfig::upload_path + "/upload.txt", std::ios::binary);
    if(!file.is_open())
        return error(500);
    file.write(request.getBody().c_str(), request.getBody().size());
    file.close();
    return "HTTP/1.1 201 OK\r\nContent-Length: 0\r\n\r\n";
}

std::string Posterrorhandling(){
    if(!LocationConfig::allowed_methods().find("POST" == std::string::npos))
        return error(405);
    if(!request.getValue("Content-Length"))//Si le client ne met pas Content-Length → serveur ne sait pas quand s’arrêter → impossible de lire le body correctement → il renvoie 411 Length Required
        return error(411);
    if(!isNumber(request.getValue("Content-Length"))) //Si le client met un Content-Length qui n’est pas un nombre → serveur ne peut pas lire le body correctement → il renvoie 400 Bad Request
        return error(400);
    if(stoi(request.getValue("Content-Length")) > MAX_BODY_SIZE) //koukou // est ce quil est tjr dans config file ?   //Si le client met
        return error(413);
    // if(request.hasHeader("Content-Type") && !isValidContentType(request.getHeader("Content-Type"))) //Si le client met un Content-Type qui n’est pas supporté par le serveur → serveur ne peut pas traiter la requête → il renvoie 415 Unsupported Media Type
    //     return error(415);
    if(request.getBody().size() != stoi(request.getValue("Content-Length")) //incomplet body or body to long 
        return error(400);
    return "";
}

std::string getExtention(const std::string path){
    size_t pos = path.find_last_of(".");
    if(pos == std::string::npos)
        return "";
    return path.substr(pos);
}


std::string response::executeCGI(){
    std::string extension = getFileExtension(request.getPath());//return path from URL (GET /cgi-bin/test.py HTTP/1.1) => /cgi-bin/test.py 
    if(LocationConfig::cgi_ext.find(extension) == LocationConfig::cgi_ext.end())//415 Unsupported Media type
        return error(415);
    //start CGI process
    std::string scriptPath = LocationConfig::root + request.getPath();
    //set environment variables
    setenv("REQUEST_METHOD", request.getMethod().c_str(), 1);  
    setenv("CONTENT_LENGTH", request.getValue("Content_Length").c_str(), 1);
    setenv("CONTENT_TYPE", request.getValue("Content_type").c_str(), 1);
    std::string cgiPath = LocationConfig::cgi_ext[extension];
    //execute CGI script and capture output 
    int fd[2];
    int fd2[2];
    pipe(fd);
    pipe(fd2);
    int pid = fork();

    write(fd[0],response.getBody(), response.getBody().size());
    if(pid == 0){
        close(fd[1]);
        dup(fd[0], STDIN_FILNO);
        close(fd2[0]);
        dup(fd2[1], STDOUT_FILNO);
        std::string args[3] = {cgiPath, scriptPath, NULL};
        execvp(cgiPath, args);//PATH name , args, env;
    }
    waitpid(pid);
    //construire;
    

    return "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n";
}


std::string response::handlePOST(){
    std::string errorResponse = Posterrorhandling();
    if(errorResponse != "")
        return errorResponse;
    if(Locationonfig::cgi_pas(s != "")//(hasCGI(reuest.getPath))//???
        return executeCGI();
    return saveToFile();
}

