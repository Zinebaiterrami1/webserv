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

Si c est vers un script (PHP, Python…) :

    Le serveur crée un environnement CGI

    1 - Il passe les headers en variables d’environnement

    2 - Il envoie le body au script via stdin

    3 - Le script traite les données

    4 - Le script génère une réponse (HTML, JSON…)

    5 - Le serveur renvoie ça au client

3️⃣ Qu’est-ce que POST retourne ?

✅ POST retourne toujours :

    HTTP/1.1 STATUS_CODE
    Headers

    Body

    Mais le status change selon le résultat.

    ✅ Cas normal (succès)
    🟢 200 OK

    Action réussie.

    🟢 201 Created

    Nouvelle ressource créée (upload par exemple).

    🟢 204 No Content

    Réussi mais pas de body.