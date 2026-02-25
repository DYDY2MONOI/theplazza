##
## EPITECH PROJECT, 2025
## header
## File description:
## makefile
##

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -I./include
LDFLAGS = -lpthread

NAME = plazza

SRCS_DIR = 	src/main.cpp \
			src/Parameter.cpp \
			src/Reception.cpp \
			src/Parser.cpp \
			src/IPChannel.cpp \
			src/Kitchen.cpp \
			src/Pizza.cpp \
			src/Stock.cpp \


OBJS_DIR = obj

SRCS = $(shell find $(SRCS_DIR) -name '*.cpp')

OBJS = $(patsubst $(SRCS_DIR)/%.cpp,$(OBJS_DIR)/%.o,$(SRCS))

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) -o $(NAME) $(LDFLAGS)

$(OBJS_DIR)/%.o: $(SRCS_DIR)/%.cpp
	@mkdir -p $(OBJS_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJS_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
