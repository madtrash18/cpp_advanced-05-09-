# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: djang <djang@student.42gyeongsan.kr>       +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/01 02:10:14 by djang             #+#    #+#              #
#    Updated: 2025/11/01 02:10:15 by djang            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = mutantstack

CXX = c++
CXXFLAG = -Wall -Wextra -Werror -std=c++98

SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)
HEADERS = Mutantstack.hpp

# Colors

GREEN	= \033[0;32m
YELLOW	= \033[0;33m
RED		= \033[0;31m
RESET	= \033[0m


all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Linking $(NAME)...$(RESET)"
	@$(CXX) $(CXXFLAG) $(OBJS) -o $(NAME)
	@echo "$(GREEN) $(NAME) created successfully!$(RESET)"

%.o:%.cpp
	@echo "$(YELLOW)Compiling $<...$(RESET)"
	@$(CXX) $(CXXFLAG) -c $< -o $@

clean:
	@echo "$(RED)Removing object files...$(RESET)"
	@rm -f $(OBJS)
	@echo "$(GREEN) Clean complete!$(RESET)"

fclean: clean
	@echo "$(RED)Removing object files...$(RESET)"
	@rm -f $(NAME)
	@echo "$(GREEN) Full clean complete!$(RESET)"

re: fclean all

.PHONY: all clean fclean re
