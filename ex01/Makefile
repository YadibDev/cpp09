# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: yadib <yadib@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/13 13:58:57 by yadib             #+#    #+#              #
#    Updated: 2025/11/13 14:00:15 by yadib            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = RPN

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRC = main.cpp RPN.cpp
OBJ = $(SRC:.cpp=.o)
Headers = RPN.hpp

# Default rule
all: $(NAME)

# Linking rule
$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

# Object file compilation
%.o: %.cpp $(Headers)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean object files
clean:
	rm -f $(OBJ)

# Full clean (object files + binary)
fclean: clean
	rm -f $(NAME)

# Rebuild everything
re: fclean all

.PHONY: clean
