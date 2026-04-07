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

std::string response::error(int code){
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

std::string saveToFile(request &request){
    std::ofstream file(request.getLocation().upload_path() + "/upload.txt", std::ios::binary);
    if(!file.is_open())
        return error(500);
    file.write(request.getBody().c_str(), request.getBody().size());
    file.close();
    return "HTTP/1.1 201 Created OK\r\nContent-Length: 0\r\n\r\n";
}

std::string Posterrorhandling(request &request){
    if(request.getLocation().allowed_methods().find("POST") == std::string::npos)
        return error(405);
    if(!request.getValue("Content-Length"))//Si le client ne met pas Content-Length → serveur ne sait pas quand s’arrêter → impossible de lire le body correctement → il renvoie 411 Length Required
        return error(411);
    if(!isNumber(request.getValue("Content-Length"))) //Si le client met un Content-Length qui n’est pas un nombre → serveur ne peut pas lire le body correctement → il renvoie 400 Bad Request
        return error(400);
    if(stoi(request.getValue("Content-Length")) > MAX_BODY_SIZE) //koukou // est ce quil est tjr dans config file ?   //Si le client met
        return error(413);
    // if(request.hasHeader("Content-Type") && !isValidContentType(request.getHeader("Content-Type"))) //Si le client met un Content-Type qui n’est pas supporté par le serveur → serveur ne peut pas traiter la requête → il renvoie 415 Unsupported Media Type
    //     return error(415);
    if(request.getBody().size() != stoi(request.getValue("Content-Length"))) //incomplet body or body to long 
        return error(400);
    return "";
}

std::string getExtension(const std::string path){
    size_t pos = path.find_last_of(".");
    if(pos == std::string::npos)
        return "";
    return path.substr(pos);
}


std::string response::executeCGI(){
    std::string extension = getExtension(request.getPath());//return path from URL (GET /cgi-bin/test.py HTTP/1.1) => /cgi-bin/test.py 
    if(LocationConfig::cgi_ext.find(extension) == LocationConfig::cgi_ext.end())//415 Unsupported Media type
        return error(415);

    std::string scriptPath = LocationConfig::root + request.getPath();
    std::string cgiPath = LocationConfig::cgi_ext[extension];

    //set environment variables
    std::string RM = "REQUEST_METHOD=" + request.getMethod();
    std::string CL = "CONTENT_LENGTH=" + request.getValue("Content_Length");//le script sait combien lire depuis stdin
    std::string CT = "CONTENT_TYPE=" + request.getValue("Content_Type");//le script sait comment parser le body
    std::string SN = "SCRIPT_NAME=" + request.getPath();//chemin du scrpt
    std::string PI = "PATH_INFO=" + request.getPath();
    std::string SP = "SERVER_PROTOCOL=" + request.version();
    std::string QS = "QUERY_STRING=" + request.getPath();
    std::string GI = "GATEWAY_INTERFACE=" + "CGI/1.1";

    char *env[4];
    env[0] = (char*)RM.c_str();//car .c_str return const char* et execve atond char* ;
    env[1] = (char*)CL.c_str();
    env[2] = (char*)CT.c_str();
    env[3] = (char*)SN.c_str();
    env[4] = (char*)PI.c_str();
    env[5] = (char*)SP.c_str();
    env[6] = (char*)QS.c_str();
    env[7] = (char*)GI.c_str();
    env[8] = NULL;

    char *args[3];
    args[0] = (char*)cgiPath.c_str(); 
    args[1] = (char*)scriptPath.c_str(); 
    args[2] = NULL;

    int in_pipe[2];
    int out_pipe[2];
    pipe(in_pipe);
    pipe(out_pipe);
    pid_t pid = fork();
    if(pid < 0)
        return error(500);
    if(pid == 0){
        close(in_pipe[1]);
        dup2(in_pipe[0], STDIN_FILENO);// seul dup2 peut remplace stdin out
        close(out_pipe[0]);
        dup2(out_pipe[1], STDOUT_FILENO);
        
        execve(cgiPath.c_str(), args, env);//PATH name , args, env;
        exit(1);
    }

    close(in_pipe[0]);
    close(out_pipe[1]);

    std::string body = request.getBody();
    write(in_pipe[1], body.c_str(), body.size());
    close(in_pipe[1]);
    //construire la repense ;
    char buffer[1000];
    std::string output;
    int bytes;
    while((bytes = read(out_pipe[0], buffer, sizeof(buffer))) > 0){
        output.append(buffer, bytes);
    }

    close(out_pipe[0]);
    int status;
    waitpid(pid, &status, 0);
    if(WIFEXITED(status) && WEXITSTATUS(status) != 0)
        return error(500);

    if(output.find("content-type") == std::string::npos)
        return "HTTP/1.1 200 OK\r\n" + "content-type = text/html" + output;
    return "HTTP/1.1 200 OK\r\n" + output;
}

std::string response::handlePOST(){

    std::string errorResponse = Posterrorhandling(rsp);
    if(!errorResponse.empty())
        return errorResponse;
    if(!getExtension(getPath().empty()))//???
        return executeCGI(request);
    return saveToFile(request);
}

