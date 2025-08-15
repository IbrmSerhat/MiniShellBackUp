# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: iaktas <iaktas@student.42istanbul.com.t    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/07/15 00:00:00 by iaktas            #+#    #+#              #
#    Updated: 2025/08/15 12:52:16 by iaktas           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= minishell
CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I./includes -I./libft
LIBS		= -lreadline -L./libft -lft

# Directories
SRCDIR		= src
OBJDIR		= obj
LIBFTDIR	= libft
TESTDIR		= tests
TESTSRCDIR	= $(TESTDIR)/src
TESTOBJDIR	= $(TESTDIR)/obj

# Source files
SRCS		= $(SRCDIR)/main.c \
			  $(SRCDIR)/lexer.c \
			  $(SRCDIR)/advanced_lexer_utils.c \
			  $(SRCDIR)/advanced_lexer.c \
			  $(SRCDIR)/improved_expander.c \
			  $(SRCDIR)/post_expander.c \
			  $(SRCDIR)/quote_remover.c \
			  $(SRCDIR)/parser.c \
			  $(SRCDIR)/pipeline_tokenizer.c \
			  $(SRCDIR)/token_classifier.c \
			  $(SRCDIR)/utils.c \
			  $(SRCDIR)/eof_check.c \
			  $(SRCDIR)/syntax_check.c \
			  $(SRCDIR)/check_redirects.c \
			  $(SRCDIR)/advanced_lexer_utils_two.c \
			  $(SRCDIR)/viewer/interactive_viewer.c \
			  $(SRCDIR)/viewer/print_debug.c


# Library source files (without main.c for tests)
LIB_SRCS	= $(SRCDIR)/lexer.c \
			  $(SRCDIR)/advanced_lexer_utils.c \
			  $(SRCDIR)/advanced_lexer.c \
			  $(SRCDIR)/improved_expander.c \
			  $(SRCDIR)/post_expander.c \
			  $(SRCDIR)/quote_remover.c \
			  $(SRCDIR)/parser.c \
			  $(SRCDIR)/pipeline_tokenizer.c \
			  $(SRCDIR)/token_classifier.c \
			  $(SRCDIR)/utils.c \
			  $(SRCDIR)/env_utils.c \
			  $(SRCDIR)/eof_check.c \
			  $(SRCDIR)/syntax_check.c \
			  $(SRCDIR)/check_redirects.c \
			  $(SRCDIR)/advanced_lexer_utils_two.c

# Viewer source files
VIEWER_SRCS	= $(SRCDIR)/viewer/viewer_main.c \
			  $(SRCDIR)/viewer/interactive_viewer.c \
			  $(SRCDIR)/viewer/print_debug.c


# Object files
OBJS		= $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
LIB_OBJS	= $(LIB_SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)
VIEWER_OBJS	= $(VIEWER_SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Colors
RED			= \033[0;31m
GREEN		= \033[0;32m
YELLOW		= \033[0;33m
BLUE		= \033[0;34m
PURPLE		= \033[0;35m
CYAN		= \033[0;36m
RESET		= \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@echo "$(YELLOW)Compiling libft...$(RESET)"
	@make -C $(LIBFTDIR)
	@echo "$(GREEN)Linking $(NAME)...$(RESET)"
	@$(CC) $(OBJS) $(LIBS) -o $(NAME)
	@echo "$(GREEN)✓ $(NAME) compiled successfully!$(RESET)"

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@mkdir -p $(dir $@)
	@echo "$(BLUE)Compiling $<...$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

$(TESTOBJDIR)/%.o: $(TESTSRCDIR)/%.c
	@mkdir -p $(TESTOBJDIR)
	@echo "$(CYAN)Compiling test $<...$(RESET)"
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Interactive viewer
viewer: $(VIEWER_OBJS) $(LIB_OBJS)
	@echo "$(YELLOW)Building interactive viewer...$(RESET)"
	@$(CC) $^ $(LIBS) -o pipeline_viewer
	@echo "$(GREEN)✓ Interactive viewer built! Run: ./pipeline_viewer$(RESET)"

clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(OBJDIR)
	@rm -rf $(TESTOBJDIR)
	@make -C $(LIBFTDIR) clean

fclean: clean
	@echo "$(RED)Cleaning executable and tests...$(RESET)"
	@rm -f $(NAME)
	@rm -f pipeline_viewer
	@rm -f $(TESTDIR)/complex_test
	@rm -f $(TESTDIR)/pipeline_test
	@rm -f $(TESTDIR)/expansion_test
	@rm -f $(TESTDIR)/lexer_test
	@rm -f $(TESTDIR)/stage5_test
	@rm -f $(TESTDIR)/stage6_test
	@rm -f $(TESTDIR)/stage7_test
	@make -C $(LIBFTDIR) fclean

# viewer'ı projeyi vermeden önce kaldır.
re: fclean all viewer

norm:
	@echo "$(PURPLE)Checking norminette...$(RESET)"
	@norminette $(SRCDIR)/ includes/

.PHONY: all clean fclean re norm viewer test-complex test-pipeline test-expansion test-lexer test-stage5 test-stage6 test-stage7 test-all run-tests
