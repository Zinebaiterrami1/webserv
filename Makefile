NAME = webserv

CXX = g++

CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -Iparsing

SRC = main.cpp parsing/ConfigParser.cpp parsing/request_parser.cpp \
	src/Client.cpp src/Server.cpp Response/Get.cpp  Response/Delete.cpp  Response/Post.cpp Response/Response.cpp

OBJ = $(SRC:.cpp=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(NAME)

fclean: clean

re: clean all

.PHONY: all clean re
