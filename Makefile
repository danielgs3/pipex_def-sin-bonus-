# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: danielg3 <danielg3@student.42madrid.com    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/02/10 11:04:05 by danielg3          #+#    #+#              #
#    Updated: 2026/02/12 11:27:29 by danielg3         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = pipex

CC = gcc

CFLAGS = -Werror -Wall -Wextra -g -I inc -I inc/libft

RM = rm -rf

SRCDIR = src

SRCS = 	$(SRCDIR)/pipex.c\
		$(SRCDIR)/pipex_utils.c\
		$(SRCDIR)/pipex_path_utils.c\

OBJDIR = objs

OBJS = $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

LIBFT_DIR = inc/libft
LIBFT = $(LIBFT_DIR)/libft.a

$(NAME): $(OBJDIR) $(LIBFT) $(OBJS)
	@echo "🔗 Linking $(NAME)..."
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)
	@echo "✅ Compilation completed!"

$(OBJDIR):
	@mkdir -p $(OBJDIR)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@echo "⚙️ Compiling $<..."
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBFT):
	@echo "📚 Compiling libft..."
	@make -C $(LIBFT_DIR)


all: $(NAME)

clean:
	@echo "🧹 Cleaning objects..."
	$(RM) $(OBJDIR)
	@make clean -C $(LIBFT_DIR)

fclean: clean
	@echo "🗑️ Cleaning binaries..."
	$(RM) $(NAME)
	@make fclean -C $(LIBFT_DIR)

re: fclean all
