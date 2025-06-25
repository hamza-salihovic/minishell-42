# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vpoka                                      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/27 16:49:07 by hasaliho          #+#    #+#              #
#    Updated: 2025/06/25 10:59:46 by vpoka            ###   ########.fr        #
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
       $(SRC_DIR)/built-ins/echo.c \
       $(SRC_DIR)/built-ins/cd.c \
       $(SRC_DIR)/built-ins/pwd.c \
       $(SRC_DIR)/built-ins/env.c \
       $(SRC_DIR)/built-ins/unset.c \
       $(SRC_DIR)/built-ins/exit.c \
       $(SRC_DIR)/built-ins/export/export.c \
       $(SRC_DIR)/built-ins/export/export_with_args.c \
       $(SRC_DIR)/built-ins/export/export_without_args.c \
       $(SRC_DIR)/execution/execution.c \
       $(SRC_DIR)/execution/cmd_path_resolver.c \
       $(SRC_DIR)/execution/execute_single_builtin.c \
       $(SRC_DIR)/execution/redir_file_handlers.c \
       $(SRC_DIR)/execution/redirections.c \
       $(SRC_DIR)/execution/cmd_path_utils.c \
       $(SRC_DIR)/execution/execution_utils.c \
       $(SRC_DIR)/execution/execution_cleanup.c \
       $(SRC_DIR)/execution/pipes.c \
       $(SRC_DIR)/execution/execute_commands.c \
       $(SRC_DIR)/execution/heredoc/heredoc_expansion_fusion.c \
       $(SRC_DIR)/execution/heredoc/heredoc_filename_generator.c \
       $(SRC_DIR)/execution/heredoc/heredoc_setup.c \
       $(SRC_DIR)/execution/heredoc/heredoc_utils.c \
       $(SRC_DIR)/execution/heredoc/heredoc_core.c \
       $(SRC_DIR)/execution/heredoc/heredoc_expansion.c \
       $(SRC_DIR)/expansion/process_commands_for_expansion.c \
       $(SRC_DIR)/expansion/expansion_helpers.c \
       $(SRC_DIR)/expansion/expansion.c \
       $(SRC_DIR)/expansion/expansion_cleanup.c \
       $(SRC_DIR)/expansion/word_splitting/word_splitting.c \
       $(SRC_DIR)/expansion/word_splitting/quote_utils.c \
       $(SRC_DIR)/expansion/word_splitting/redir_split.c \
       $(SRC_DIR)/expansion/word_splitting/word_splitting_helper.c \
       $(SRC_DIR)/expansion/fusion_str/fusion_str.c \
       $(SRC_DIR)/parsing/tokenizer.c \
       $(SRC_DIR)/parsing/redirect_utils.c \
       $(SRC_DIR)/parsing/command_utils.c \
       $(SRC_DIR)/parsing/validate_syntax_token.c \
       $(SRC_DIR)/parsing/handle_token.c \
       $(SRC_DIR)/parsing/token_lst_cleanup.c \
       $(SRC_DIR)/parsing/token_utils.c \
       $(SRC_DIR)/parsing/command_parser.c \
       $(SRC_DIR)/parsing/cleanup_utils.c \
       $(SRC_DIR)/utils/signals.c \
       $(SRC_DIR)/utils/message.c \
       $(SRC_DIR)/utils/env_vars.c \
       $(SRC_DIR)/utils/quotes_remover.c \
       $(SRC_DIR)/utils/char_utils.c \
       $(SRC_DIR)/utils/exit_status.c \
       $(SRC_DIR)/utils/environment_setup.c \
       $(SRC_DIR)/utils/expansion_utils.c \
       $(SRC_DIR)/utils/main_helpers.c \
       $(SRC_DIR)/utils/basic_environment_setters.c \
       $(SRC_DIR)/utils/memory.c \
       $(SRC_DIR)/utils/arrays.c

# Object files
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

# Libraries
LIBFT = $(LIBFT_DIR)/libft.a

# Include paths
INCLUDES = -I$(INC_DIR) -I$(LIBFT_DIR)

# Main target
all: $(LIBFT) $(NAME)

# Compile the project
$(NAME): $(OBJ_DIR) $(OBJS)
	$(CC) $(OBJS) $(LIBFT) -lreadline -o $(NAME)

# Compile libft
$(LIBFT):
	make -C $(LIBFT_DIR)

# Create necessary directories
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compile objects
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# compile with valgrind and readline suppressions
test:
	make all
	valgrind --leak-check=full \
		--show-leak-kinds=all \
		--track-origins=yes \
		--trace-children=yes \
		--track-fds=yes \
		--suppressions=minishell.supp \
		./minishell

# Clean object files
clean:
	rm -rf $(OBJ_DIR)
	make -C $(LIBFT_DIR) clean

# Clean everything
fclean: clean
	rm -f $(NAME)
	make -C $(LIBFT_DIR) fclean

# Rebuild everything
re: fclean all

.PHONY: all clean fclean re
