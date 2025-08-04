# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: lmiguel- <lmiguel-@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2024/03/12 16:30:28 by lmiguel-          #+#    #+#              #
#    Updated: 2024/04/22 15:42:49 by lmiguel-         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME 		= pipex
CC 			= cc
FLAGS 		= -Wall -Werror -Wextra

OBJ_DIR 	= obj
OBJ			= $(addprefix $(OBJ_DIR)/, $(SRC:src/%.c=%.o))

LIBFT_DIR 	= ./libft/
LIBFT 		= $(LIBFT_DIR)libft.a

SRC			= $(addprefix src/, $(SOURCES))
SOURCES		=	all_free.c					\
				arg_split.c 				\
				child_process_functions.c	\
				error_handler.c				\
				exit_all.c					\
				fork_handle.c				\
				here_doc_checker.c			\
				here_doc_process_handle.c	\
				open_fds.c					\
				pipe_open.c					\
				pipex.c						\

all: 		$(NAME)

$(NAME):	$(OBJ) $(LIBFT)
			$(CC) $(FLAGS) $(OBJ) -o $@ $(LIBFT)

$(OBJ_DIR)/%.o: src/%.c
			mkdir -p $(OBJ_DIR)
			$(CC) $(FLAGS) -c $< -o $@

$(LIBFT):
			$(MAKE) -C $(LIBFT_DIR)

clean:
			$(MAKE) clean -C $(LIBFT_DIR)
			rm -rf $(OBJ_DIR)

fclean:		clean
			$(MAKE) fclean -C $(LIBFT_DIR)
			rm -rf $(NAME)

re:			fclean all

.PHONY:		all clean fclean re
