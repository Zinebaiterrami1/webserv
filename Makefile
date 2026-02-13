# Nom de l'exécutable
NAME = webserv

# Compilateur
CXX = g++

# Flags de compilation (42 style)
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

# Fichiers sources
SRC = main.cpp

# Fichiers objets (automatique)
OBJ = $(SRC:.cpp=.o)

# Règle par défaut : build de l'exécutable
all: $(NAME)

# Compilation des sources
$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

# Compilation d'un fichier .cpp en .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Supprimer les fichiers objets et l'exécutable
clean:
	rm -f $(OBJ) $(NAME)

# Raccourci pour tout supprimer et recompiler
re: clean all

# Règles "phonie" pour ne pas créer de fichier du même nom
.PHONY: all clean re
