# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vpoka                                      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/27 16:49:07 by hasaliho          #+#    #+#              #
#    Updated: 2025/06/19 20:03:18 by vpoka            ###   ########.fr        #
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
       $(wildcard $(SRC_DIR)/memory/*.c) \
       $(wildcard $(SRC_DIR)/built-ins/*.c) \
       $(wildcard $(SRC_DIR)/built-ins/*/*.c) \
       $(wildcard $(SRC_DIR)/execution/*.c) \
	   $(wildcard $(SRC_DIR)/execution/*/*.c) \
	   $(wildcard $(SRC_DIR)/expansion/*.c) \
	   $(wildcard $(SRC_DIR)/expansion/*/*.c) \
       $(wildcard $(SRC_DIR)/parsing/*.c) \
       $(wildcard $(SRC_DIR)/utils/*.c)

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Libraries
LIBFT = $(LIBFT_DIR)/libft.a

# Include paths
INCLUDES = -I$(INC_DIR) -I$(LIBFT_DIR)

# Text styles
RESET = \033[0m
BOLD = \033[1m
DIM = \033[2m
ITALIC = \033[3m
UNDERLINE = \033[4m
STRIKETHROUGH = \033[9m

# Color codes
RED = \033[31m
GREEN = \033[32m
YELLOW = \033[33m
BLUE = \033[34m
MAGENTA = \033[35m
CYAN = \033[36m

# Main target
all: $(LIBFT) $(NAME)

# Test target for token parser
test_token_parser: $(LIBFT) tests/test_token_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c) \
$(wildcard src/built-ins/utils/*.c) \
$(wildcard src/built-ins/export/*.c)
	@echo "$(BLUE)Building test_token_parser...$(RESET)"
	$(CC) $(CFLAGS) tests/test_token_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_token_parser
	@./test_token_parser 

# Test target for command parser
test_command_parser: $(LIBFT) tests/test_command_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c)
	@echo "$(BLUE)Building test_command_parser...$(RESET)"
	$(CC) $(CFLAGS) tests/test_command_parser.c $(wildcard src/parsing/*.c) $(wildcard src/utils/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_command_parser
	@./test_command_parser 

# Test target for fusion_str
# Include expansion, utils, and required built-ins components
test_fusion_str: $(LIBFT) tests/test_fusion_str.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c)
	@echo "$(BLUE)Building test_fusion_str...$(RESET)"
	$(CC) $(CFLAGS) tests/test_fusion_str.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_fusion_str
	@./test_fusion_str

# Test target for expander_loop
test_expander_loop: $(LIBFT) tests/test_expander_loop.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c)
	@echo "$(BLUE)Building test_expander_loop...$(RESET)"
	$(CC) $(CFLAGS) tests/test_expander_loop.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_expander_loop
	@./test_expander_loop

# Test target for full pipeline
TEST_FULL_PIPELINE_SRCS =	tests/test_full_pipeline.c \
							$(wildcard src/parsing/*.c) \
							$(wildcard src/expansion/*.c) \
							$(wildcard src/utils/*.c) \
							$(wildcard src/built-ins/utils/*.c) \
							$(wildcard src/built-ins/export/*.c)

test_full_pipeline: $(LIBFT) $(TEST_FULL_PIPELINE_SRCS)
	@echo "$(BLUE)Building test_full_pipeline...$(RESET)"
	$(CC) $(CFLAGS) $(TEST_FULL_PIPELINE_SRCS) $(INCLUDES) $(LIBFT) -lreadline -o test_full_pipeline
	@./test_full_pipeline

# Test target for execution with Valgrind memory leak checking
test_execute: $(LIBFT) tests/execute/test_execute.c $(wildcard src/execution/*.c) $(wildcard src/execution/*/*.c) $(wildcard src/built-ins/*.c) $(wildcard src/built-ins/*/*.c) $(wildcard src/parsing/*.c) src/utils/char_utils.c
	@echo "$(BLUE)Building test_execute...$(RESET)"
	$(CC) $(CFLAGS) tests/execute/test_execute.c $(wildcard src/execution/*.c) $(wildcard src/execution/*/*.c) $(wildcard src/built-ins/*.c) $(wildcard src/built-ins/*/*.c) $(wildcard src/parsing/*.c) src/utils/char_utils.c $(INCLUDES) $(LIBFT) -lreadline -lcriterion -o test_execute
	@echo "$(CYAN)$(BOLD)->    Running tests with Valgrind memory leak checking...$(RESET)"
	@valgrind --leak-check=full \
		--show-leak-kinds=all \
		--track-origins=yes \
		--trace-children=yes \
		--track-fds=yes \
		--suppressions=tests/execute/minishell.supp \
		--log-file="valgrind.log" \
		./test_execute --verbose
	@if grep -q "ERROR SUMMARY: 0 errors" "valgrind.log"; then \
		echo "$(GREEN)✓ No memory leaks detected$(RESET)"; \
	else \
		echo "$(RED)✗ Memory issues detected: $$(grep "ERROR SUMMARY:" "valgrind.log")$(RESET)"; \
	fi

test_builtin: $(LIBFT) tests/test_builtin.c $(wildcard src/built-ins/*.c) $(wildcard src/built-ins/*/*.c)
	@echo "$(BLUE)mBuilding test_builtin...$(RESET)"
	$(CC) $(CFLAGS) tests/test_builtin.c $(wildcard src/built-ins/*.c) $(wildcard src/built-ins/*/*.c) libft/libft.a -o test_builtin
	@echo "$(CYAN)$(BOLD)-> to run tests: ./test_builtin [command] [args]$(RESET)"

test_quotes: $(LIBFT) tests/test_quote_removal.c src/utils/quotes_remover.c
	@echo "$(BLUE)mBuilding test_quotes...$(RESET)"
	$(CC) $(CFLAGS) tests/test_quote_removal.c src/utils/quotes_remover.c libft/libft.a -o test_quotes
	@echo "$(CYAN)$(BOLD)->    Running tests...$(RESET)"
	@./test_quotes

# Test target for word splitting
test_word_splitting: $(LIBFT) tests/test_word_splitting.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c)
	@echo "$(BLUE)Building test_word_splitting...$(RESET)"
	$(CC) $(CFLAGS) tests/test_word_splitting.c $(wildcard src/expansion/*.c) $(wildcard src/utils/*.c) $(wildcard src/built-ins/utils/*.c) $(wildcard src/built-ins/export/*.c) $(INCLUDES) $(LIBFT) -lreadline -o test_word_splitting
	@echo "$(CYAN)$(BOLD)->    Running tests...$(RESET)"
	@./test_word_splitting

# Demo target for word splitting
demo_word_splitting: $(LIBFT) tests/demo_word_splitting.c src/expansion/word_splitting.c src/utils/wrapper.c
	@echo "$(BLUE)Building demo_word_splitting...$(RESET)"
	$(CC) $(CFLAGS) tests/demo_word_splitting.c src/expansion/word_splitting.c src/utils/wrapper.c $(INCLUDES) $(LIBFT) -o demo_word_splitting
	@echo "$(CYAN)$(BOLD)->    Running demo...$(RESET)"
	@./demo_word_splitting

test:
	@make all
	@echo "$(CYAN)$(BOLD)->    Running minishell with Valgrind memory leak checking...$(RESET)"
	@valgrind --leak-check=full \
		--show-leak-kinds=all \
		--track-origins=yes \
		--trace-children=yes \
		--track-fds=yes \
		--suppressions=tests/execute/minishell.supp \
		./minishell

# Create necessary directories
$(OBJ_DIR):
	@mkdir -p $(OBJ_DIR)

# Compile the project
$(NAME): $(OBJ_DIR) $(OBJS)
	@echo "$(BLUE)Building $(NAME)...$(RESET)"
	$(CC) $(OBJS) $(LIBFT) -lreadline -o $(NAME)
	@echo "$(CYAN)$(BOLD)-> to execute type: ./minishell$(RESET)"

# Compile libft
$(LIBFT):
	@echo "$(BLUE)Building libft...$(RESET)"
	@make -C $(LIBFT_DIR)

# Compile objects
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean object files
clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)
	@make -C $(LIBFT_DIR) clean

# Clean everything
fclean: clean
	@echo "$(RED)Cleaning everything...$(RESET)"
	@rm -f $(NAME)
	@rm -f test_token_parser test_command_parser test_execute test_builtin \
	valgrind.log test_quotes test_word_splitting demo_word_splitting
	@make -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re test_token_parser test_command_parser test_execute test_word_splitting demo_word_splitting
