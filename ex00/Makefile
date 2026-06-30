# **************************************************************************** #
#                                   Makefile                                   #
# **************************************************************************** #

NAME = btc

CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98

SRC = main.cpp BitcoinExchange.cpp
OBJ = $(SRC:.cpp=.o)
Headers =  BitcoinExchange.hpp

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
