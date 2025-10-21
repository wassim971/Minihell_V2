#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft.h"
# include <fcntl.h>
# include <limits.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

# define SUCCESS 0
# define ERROR 1

# define EXIST 0
# define UNEXIST 1

# define CMD_NOT_FOUND 127
# define CMD_NOT_EXECUTABLE 126

# ifndef PATH_MAX
#  define PATH_MAX 4096
# endif

extern int			g_exit_status;

typedef enum e_type
{
	CMD,
	BLT,
	ARG,
	OPE,
	REDIR,
	APPEND,
	TRUNC,
	INPUT,
	HEREDOC,
	SKIP,
}					t_type;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*prev;
	struct s_env	*next;
}					t_env;

typedef struct s_pipe
{
	char			**cmd;
	bool skip_cmd; // true = skip, false = exec cmd
	int instd;     // 0 pour oui et 1 pour non
	int outstd;    // 1 pour oui et 0 pour non
	int pipefd[2]; // pour les pipe redirections
	int				pipe_transfert;
	pid_t			pid;
	char			**path;
	struct s_pipe	*next;
	struct s_pipe	*prev;

}					t_pipe;

typedef struct s_token
{
	char			*word;
	t_type			type;
	bool			quoted;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

typedef struct s_data
{
	int				o_stdin;
	char			**lines;
	t_token			*token;
	t_pipe			*pipes;
	t_env			*env;
	int exit_code; // 0 => non pb
}					t_data;

// main
int					parsing(char *line, t_data *data);
void				init_datasig(t_data *data);

// src - check line
char				*check_line(char *line, t_data *data);
bool				open_pipe(char *line);
int					check_invalid(char *line);
int					check_double(char *line, int double_quote, int i);
int					check_single(char *line, int single, int i);

// src - expand
char				*is_expand(char *str, t_env *envp);
char				*expand_type(char *str, t_env *envp, int i);
char				*change_str(char *str, char *replace, int i);
int					reduce_size(char *str, int i);
char				*special_c(char *new, char *str, char *replace, int i);
char				*change_str2(char *str, char *replace, int i);
char				*find_expand(char *str, int i, t_env *envp);
char				*get_word(char *str, int i);

// src - token
t_token				*init_token(char *line);
int					word_size(char *line, int i);
int					open_quote(char *line, int stop);
bool				add_node(t_token **token, char *line, int i, int size);
char				*add_word(char *line, int size, int i, bool *quoted);
char				*cpyline(char *line, int size, int i, char *tab);
t_type				test_exec(t_env *env, t_token *token);
void				assign_type(t_token *token, t_data *data);
t_type				check_cmd(t_token *token);
t_type				search_exec(t_token *token, char **paths);

// src - pipe
t_pipe				*init_pipes(t_data *data, t_token *token);
bool				add_pipe(t_data *data, t_token *token, int size,
						t_pipe **pipes);
void				add_pipe2(t_pipe **pipes, t_pipe *node);
bool				add_cmd(t_data *data, t_pipe *pipes, t_token *tmp,
						int size);
// bool				check_pipes(t_token *token);

// src - redirection
bool				redir_std(t_data *data, t_token *token, t_pipe *pipes);
bool				redir_outfile(t_data *data, t_token *token, t_pipe *pipes);
bool				redir_infile(t_data *data, t_token *token, t_pipe *pipes);
int					open_fd(t_data *data, t_token *token);
bool				valid_next(t_token *tmp);

// src - heredoc
int					here_doc(t_data *data, bool quoted, char *delim);
int					heredoc_handle(t_data *data, int fd, char *delim,
						bool quoted);
int					heredoc_child(t_data *data, int fd, char *delim,
						bool quoted);
void				heredoc_signal(int sig);

// src - signal
void				sigint_handler(int sig);
void				init_signals(void);

// env
t_env				*new_env_node(const char *str);
bool				env_add_next(t_env **lst, t_env *new_node);
t_env				*make_env(t_data *data);
t_env				*get_env(t_data *data, char **envp);

// builtins
int					builtin_cd(t_data *data, char **args);
int					builtin_echo(t_pipe *pipe);
int					builtin_env(t_env *env);
void				builtin_exit(t_data *data, char **args);
int					builtin_export(t_env **env, char **args);
int					builtin_pwd(void);
int					builtin_unset(t_env **env, char **av);

// builtins - utils
int					ft_isspace(char c);
int					ft_isdigit2(char c);
int					check_char_var(const char *str, char c);
char				*get_key(char *str);
char				*get_value(char *str);
int					search_in_env(char *key_name, char *value, t_env *env);
char				*get_env_value(t_env *env, char *var);
t_env				*create_var(char *key_name, char *value, t_env **env);
int					print_env(t_env **env);

// exec
bool				is_builtin(char *cmd);
bool				launch_builtin(t_data *data, t_pipe *pipe);
char				*find_path_from_env(t_data *data);
char				**get_paths(t_data *data);
char				*get_cmd_path(t_data *data, char *cmd_name);
void				child_process(t_data *data, t_pipe *pipe);
void				parent_process(t_data *data, t_pipe *pipe);
bool				exec_cmd(t_data *data, t_pipe *pipe);
bool				exec(t_data *data);
void				close_fd_if_valid(int *fd);

// exec - signals
void				set_signals_shell(void);
void				set_signals_parent(void);
void				setup_child_signals(void);

// error - free
void				free_token(t_token *token);
void				free_env(t_env **envp);
void				free_tab(char **tab);
void				free_pipes(t_pipe *pipes);
void				free_all(t_data *data, int g_exit_status);
bool				free_cmd_on_error(t_pipe *pipes, int i);

// utils
char				*ft_strndup(const char *str, size_t n);
int					ft_strcmp(const char *s1, const char *s2);
int					count_redir(t_token *token);
t_pipe				*last_pipe(t_pipe *lst);
char				**lst_to_arr(t_env *env);
void				print_error(char *str);
t_token				*tokenlast(t_token *token);
char				*ft_strjoin3(char *s1, char *s2, char *s3);

#endif