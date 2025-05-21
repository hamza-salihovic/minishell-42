# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: hasaliho                                   +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/27 16:49:07 by hasaliho          #+#    #+#              #
#    Updated: 2025/05/21 06:10:54 by hasaliho         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror -g

NAME = minishell

SRC_DIR = src
OBJ_DIR = obj
LIBFT_DIR = libft
INC_DIR = includes

# Source files
SRCS = $(SRC_DIR)/main.c \
       $(wildcard $(SRC_DIR)/builtins/*.c) \
       $(wildcard $(SRC_DIR)/execution/*.c) \
       $(wildcard $(SRC_DIR)/parsing/*.c) \
       $(wildcard $(SRC_DIR)/utils/*.c)

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Libraries
LIBFT = $(LIBFT_DIR)/libft.a

# Include paths
INCLUDES = -I$(INC_DIR) -I$(LIBFT_DIR)

# Main target
all: $(LIBFT) $(NAME)

# Test target for token parser
test_token_parser: $(LIBFT) tests/test_token_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c)
	@echo "Building test_token_parser..."
	$(CC) $(CFLAGS) tests/test_token_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_token_parser
	@./test_token_parser

# Test target for command parser
test_command_parser: $(LIBFT) tests/test_command_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c)
	@echo "Building test_command_parser..."
	$(CC) $(CFLAGS) tests/test_command_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_command_parser
	@./test_command_parser

# Test target for fusion_str
# Only include expansion and utils (not all built-ins or export)
test_fusion_str: $(LIBFT) tests/test_fusion_str.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c)
	@echo "Building test_fusion_str..."
	$(CC) $(CFLAGS) tests/test_fusion_str.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_fusion_str
	@./test_fusion_str

# Create necessary directories
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Compile the project
$(NAME): $(OBJ_DIR) $(OBJS)
	@echo "Building $(NAME)..."
	$(CC) $(OBJS) $(LIBFT) -lreadline -o $(NAME)

# Compile libft
$(LIBFT):
	@echo "Building libft..."
	@make -C $(LIBFT_DIR)

# Compile objects
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean object files
clean:
	@echo "Cleaning object files..."
	@rm -rf $(OBJ_DIR)
	@make -C $(LIBFT_DIR) clean

# Clean everything
fclean: clean
	@echo "Cleaning everything..."
	@rm -f $(NAME)
	@make -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
