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

std::string error(int code){
    // return "HTTP/1.1 " + std::to_string(code) + " " + getStatusMessage(code) + "\r\n\r\n";
    if(code == 405)
        // return "HTTP/1.1 405 Methode Not Allowed\r\nAllow: " + loc.allowed_methods + "\r\nContent-Length: 0\r\n\r\n";
        return "HTTP/1.1 405 Methode Not Allowed\r\nContent-Length: 0\r\n\r\n";
    std::ostringstream oss;
    oss << code;
    return "HTTP/1.1 " + oss.str() + " " + getStatusMessage(code) + "\r\nContent-Length: 0\r\n\r\n";
}

bool isValideNumber(const std::string &str){
    for(size_t i = 0; i < str.size(); i++){
        if(!isdigit(str[i]) || str[i] == '-')
            return false;
    }
    return true;
}

std::string saveToFile(HttpRequestParser &request, LocationConfig loc){
    std::string path = loc.upload_path + "/upload.txt";
    std::ofstream file(path.c_str(), std::ios::binary);
    if(!file.is_open())
        return error(500);
    file.write(request.getBody().c_str(), request.getBody().size());
    file.close();
    return "HTTP/1.1 201 Created\r\nContent-Length: 0\r\n\r\n";
}

std::string response::errorhandling(){
    if (std::find(loc.allowed_methods.begin(),
                  loc.allowed_methods.end(),
                  request.getMethod()) == loc.allowed_methods.end())
        return error(405);
    if(request.getValue("Content-Length").empty())//Si le client ne met pas Content-Length → serveur ne sait pas quand s’arrêter → impossible de lire le body correctement → il renvoie 411 Length Required
        return error(411);
    if(!isValideNumber(request.getValue("Content-Length"))) //Si le client met un Content-Length qui n’est pas un nombre → serveur ne peut pas lire le body correctement → il renvoie 400 Bad Request
        return error(400);
    if((size_t)atoi(request.getValue("Content-Length").c_str()) > serverConfig->client_max_body_size) //koukou // est ce quil est tjr dans config file ?   //Si le client met
        return error(413);
    // if(request.hasHeader("Content-Type") && !isValidContentType(request.getHeader("Content-Type"))) //Si le client met un Content-Type qui n’est pas supporté par le serveur → serveur ne peut pas traiter la requête → il renvoie 415 Unsupported Media Type
    //     return error(415);
    if(request.getBody().size() != (size_t)atoi(request.getValue("Content-Length").c_str())) //incomplet body or body to long 
        return error(400);
    return "";
}

std::string getExtension(const std::string path){
    size_t pos = path.find_last_of(".");
    if(pos == std::string::npos)
        return "";
    return path.substr(pos);
}

long getTimeMs()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

std::string response::executeCGI(){
    std::string extension = getExtension(request.getPath());//return path from URL (GET /cgi-bin/test.py HTTP/1.1) => /cgi-bin/test.py 
    if(loc.cgi_ext.find(extension) == loc.cgi_ext.end())//415 Unsupported Media type
        return error(415);

    std::string scriptPath = loc.root + request.getPath();
    std::string cgiPath = loc.cgi_ext[extension];

    //set environment variables
    std::string RM = "REQUEST_METHOD=" + request.getMethod();
    std::string CL = "CONTENT_LENGTH=" + request.getValue("Content_Length");//le script sait combien lire depuis stdin
    std::string CT = "CONTENT_TYPE=" + request.getValue("Content_Type");//le script sait comment parser le body
    std::string SN = "SCRIPT_NAME=" + request.getPath();//chemin du scrpt
    std::string PI = "PATH_INFO=" + request.getPathinfo();
    std::string SP = "SERVER_PROTOCOL=" + request.getVersion();
    std::string QS = "QUERY_STRING=" + request.getQuery();
    std::string GI = "GATEWAY_INTERFACE=CGI/1.1";

    char *env[] = {
        (char*)RM.c_str(),
        (char*)CL.c_str(),
        (char*)CT.c_str(),
        (char*)SN.c_str(),
        (char*)PI.c_str(),
        (char*)SP.c_str(),
        (char*)QS.c_str(),
        (char*)GI.c_str(),
        NULL
    };

    char *args[] = {
        (char*)cgiPath.c_str(),
        (char*)scriptPath.c_str(),
        NULL
    };

    int in_pipe[2];
    int out_pipe[2];
    if(pipe(in_pipe) < 0 || pipe(out_pipe) < 0)
        return error(500);
    pid_t pid = fork();
    if(pid < 0)
        return error(500);
    if(pid == 0){
        close(in_pipe[1]);
        dup2(in_pipe[0], STDIN_FILENO);// seul dup2 peut remplace stdin out
        close(out_pipe[0]);
        dup2(out_pipe[1], STDOUT_FILENO);
        
        int start = getTimeMs();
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


    while(1){
    int result = waitpid(pid, &status, WNOHANG);
    if(WIFEXITED(status) && WEXITSTATUS(status) != 0)
        return error(500);
    if(result < 0)
        return error(500);
    if(result > 0)
        break;
    if(getTimeMs() - start > 5000)
    {
        kill(pid, SIGKILL);
        waitpid(pid, &status, 0);
        return error(504);
    }

    }
    if(output.find("Content-Type") == std::string::npos)
        return "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n" + output;
    return "HTTP/1.1 200 OK\r\n" + output;
}

std::string response::handlePOST(){

    std::string errorResponse = errorhandling();
    if(!errorResponse.empty())
        return errorResponse;
    std::string ext = getExtension(request.getPath());
    if(loc.cgi_ext.find(ext) != loc.cgi_ext.end())
        return executeCGI();
    return saveToFile(request, getLocation());
}

