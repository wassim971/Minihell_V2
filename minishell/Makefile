NAME = minishell

CC = cc 
CFLAGS = -Wall -Wextra -Werror -g 

INCLUDE = -Iinclude -Ilibft


#-------------------------- Import lib -------------------------#

LIBFT = ./libft/libft.a
LIBS = -lreadline

#-------------------------- Sources -----------------------------#

SRCS = \
	src/main.c \
	src/builtin/builtin_cd.c src/builtin/builtin_echo.c src/builtin/builtin_env.c src/builtin/builtin_exit.c \
	src/builtin/builtin_export.c src/builtin/builtin_pwd.c src/builtin/builtin_unset.c src/builtin/utils_builtin.c \
	src/builtin/utils_builtin2.c src/builtin/utils_builtin3.c \
	src/env/get_env.c \
	src/exec/child_process.c src/exec/exec.c src/exec/exec_signal.c src/exec/find_cmd.c \
	src/exec/launch_builtin.c \
	src/parsing/check_line.c src/parsing/check_line2.c src/parsing/expand.c \
	src/parsing/expand2.c src/parsing/heredoc.c src/parsing/parsing.c \
	src/parsing/pipes.c src/parsing/redirection.c src/parsing/signal.c \
	src/parsing/token.c src/parsing/token2.c src/parsing/token3.c \
	src/utils/free_all.c src/utils/free.c src/utils/utils_array.c src/utils/utils.c \
	src/utils/utils2.c

OBJS = $(SRCS:.c=.o)

#----------------------------------------------------------------#

all: $(NAME)
	
$(NAME): $(OBJS) $(LIBFT)
	@echo "\033[1;33m↻ Compilation de minishell...\033[0m"
	@$(CC) $(CFLAGS) $(INCLUDE) $(OBJS) $(LIBFT) $(LIBS) -o $(NAME) > /dev/null 2>&1
	@echo "\033[1;32m✔ Compilation terminée avec succès !\033[0m"
	
$(LIBFT):
	@echo "\033[1;33m↻ Compilation de libft...\033[0m"
	@$(MAKE) -s -C libft

.c.o:
	@$(CC) $(CFLAGS) $(INCLUDE) -c $< -o $@

clean:
	@rm -f $(OBJS)
	@$(MAKE) -s -C libft clean
	@echo "\033[1;32m✔ Clean effectué\033[0m"

fclean: clean
	@rm -f $(NAME)
	@$(MAKE) -s -C libft fclean
	@echo "\033[1;32m✔ Fclean effectué\033[0m"

re: fclean all

.PHONY: all clean fclean re