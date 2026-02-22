handlePOST()
│
├── vérifier erreurs
│
├── if (isCGI)
│       return executeCGI()
│
└── else
        saveToFile()

Si method == POST
    Si body vide → erreur 400
    Sinon
        créer fichier
        écrire body dedans
        retourner 201 Created

Si extension du fichier == .py (ou config CGI)
    exécuter script
    envoyer body au script
    récupérer sortie
    retourner sortie


    class HttpRequest {
    std::string method;
    std::string path;
    std::string version;
    std::map<std::string, std::string> headers;
    std::string body;
};