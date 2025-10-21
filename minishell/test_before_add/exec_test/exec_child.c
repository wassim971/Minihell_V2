#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

#define CMD_NOT_FOUND 127
#define CMD_NOT_EXECUTABLE 126

#ifndef PATH_MAX
# define PATH_MAX 4096
#endif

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
	bool			empty_env;
	struct s_env	*prev;
	struct s_env	*next;
}					t_env;

typedef struct s_pipe
{
	char			**cmd;
	bool skip_cmd; // true = skip, false = exec cmd
	int instd;     // 0 pour oui et 1 pour non
	int outstd;    // 1 pour oui et 0 pour non
	int				pipefd[2];
	char			**path;
	struct s_pipe	*next;
	struct s_pipe	*prev;

}					t_pipe;

typedef struct s_token
{
	char			**word;
	t_type			type;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

typedef struct s_data
{
	t_token			*token;
	t_pipe			*pipes;
	t_env			*env;
	int exit_code; // 0 => non pb
}					t_data;

static bool	redirections_io(t_pipe *pipe)
{
	if (pipe->instd >= 0)
	{
		if (dup2(pipe->instd, STDIN_FILENO) == -1)
		{
			perror("dup2 infile");
			return (false);
		}
		close(pipe->instd);
	}
	if (pipe->outstd >= 0)
	{
		if (dup2(pipe->outstd, STDOUT_FILENO) == -1)
		{
			perror("dup2 outfile");
			return (false);
		}
		close(pipe->outstd);
	}
	return (true);
}

static bool	setup_pipes(t_pipe *pipe)
{
	if (pipe->prev)
	{
		if (dup2(pipe->prev->pipefd[0], STDIN_FILENO) == -1)
			return (perror("dup2 prev pipe"), false);
		close(pipe->prev->pipefd[0]);
		close(pipe->prev->pipefd[1]);
	}
	if (pipe->next)
	{
		if (dup2(pipe->pipefd[1], STDOUT_FILENO) == -1)
			return (perror("dup2 next pipe"), false);
		close(pipe->pipefd[0]);
		close(pipe->pipefd[1]);
	}
	return (true);
}

void	child_process(t_data *data, t_pipe *pipe)
{
	char	*cmd_path;
	char	**envp;

	cmd_path = NULL;
	if (pipe->skip_cmd)
		free_all(data, 1);
	if (!setup_redirections(pipe) || !setup_pipes(pipe))
		free_all(data, 1);
	if (is_builtin(pipe->cmd[0]))
		exec_builtin(data, pipe);
	else
	{
		cmd_path = get_cmd_path(data, pipe->cmd[0]);
		envp = lst_to_arr(data->env);
		if (!cmd_path || !envp)
			free_all(data, 127);
		execve(cmd_path, pipe->cmd, envp);
		perror(pipe->cmd[0]);
		free(cmd_path);
		free_tab(envp);
		free_all(data, 127);
	}
}

// 127	Commande introuvable