# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: vpoka                                      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/09/11 13:31:15 by hasaliho          #+#    #+#              #
#    Updated: 2025/06/19 15:01:52 by vpoka            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

CC = cc
CFLAGS = -Wall -Wextra -Werror

NAME = libft.a

# src (mandatory part)
SRC = ft_bzero.c ft_isalnum.c ft_isalpha.c ft_isascii.c ft_isdigit.c ft_isprint.c \
      ft_memchr.c ft_memcmp.c ft_memcpy.c ft_memmove.c ft_memset.c ft_strchr.c \
      ft_strlcat.c ft_strlcpy.c ft_strlen.c ft_strncmp.c ft_strnstr.c ft_strrchr.c \
      ft_substr.c ft_tolower.c ft_toupper.c ft_atoi.c ft_calloc.c ft_strdup.c \
      ft_substr.c ft_strjoin.c ft_strtrim.c ft_split.c ft_itoa.c ft_strmapi.c \
      ft_striteri.c ft_putchar_fd.c ft_putstr_fd.c ft_putnbr_fd.c ft_putendl_fd.c \
      ft_printf/ft_printf.c ft_printf/ft_printf_format_helper.c ft_printf/ft_printf_char.c \
      ft_printf/ft_printf_string.c ft_printf/ft_printf_pointer_hex.c \
      ft_printf/ft_printf_int.c ft_printf/ft_printf_unsigned_int.c \
      ft_printf/ft_printf_hex.c ft_printf/ft_itoa_base.c ft_printf/ft_printf_width.c \
	  ft_lstadd_back_bonus.c ft_lstadd_front_bonus.c ft_lstclear_bonus.c \
	  ft_lstdelone_bonus.c ft_lstiter_bonus.c ft_lstlast_bonus.c \
	  ft_lstmap_bonus.c ft_lstnew_bonus.c ft_lstsize_bonus.c

# obj (mandatory part)
OBJ = $(SRC:.c=.o)

# Header files
HEADERS = libft.h

all: $(NAME)

$(NAME): $(OBJ)
	@echo "Building $(NAME)..."
	ar rcs $(NAME) $(OBJ)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re