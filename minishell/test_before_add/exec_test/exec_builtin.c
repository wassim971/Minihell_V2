#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

typedef enum e_type
{
	pipes,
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
	struct s_pipe	*next;
	struct s_pipe	*prev;

}					t_pipe;
typedef struct s_token
{
	char			**word;
	bool skip_pipes; // true = skip, false = exec pipes
	struct s_tok	*next;
	struct s_tok	*prev;
}					t_token;

typedef struct s_data
{
	t_token			*token;
	t_pipe			*pipes;
	t_env			*env;
	int exit_code; // 0 => non pb
}					t_data;

bool	is_builtin(char *cmd)
{
	if (cmd)
		return (false);
	if (!ft_strcmp("cd", cmd) || !ft_strcmp("echo", cmd) || !ft_strcmp("env",
			cmd) || !ft_strcmp("exit", cmd) || !ft_strcmp("export", cmd)
		|| !ft_strcmp("pwd", cmd) || !ft_strcmp("unset", cmd))
		return (true);
	return (false);
}

static void exec_builtin(int save_outstd, t_data *data, t_pipe *pipe)
{
	if (!ft_strcmp("cd", pipe->cmd[0]))
		data->exit_code = builtin_cd(data, pipe->cmd);
	else if (!ft_strcmp("echo", pipe->cmd[0]))
		data->exit_code = builtin_echo(pipe->cmd);
	else if (!ft_strcmp("env", pipe->cmd[0]))
		data->exit_code = builtin_env(data->env, pipe->cmd);
	else if (!ft_strcmp("export", pipe->cmd[0]))
		data->exit_code = builtin_export(data, pipe->cmd);
	else if (!ft_strcmp("pwd", pipe->cmd[0]))
		data->exit_code = builtin_pwd(data, pipe->cmd);
	else if (!ft_strcmp("unset", pipe->cmd[0]))
		data->exit_code = builtin_unset(data, pipe->cmd);
	else if (!ft_strcmp("exit", pipe->cmd[0]))
	{
		if (pipe->outstd >= 0)
		{
			dup2(pipe->pipefd, pipe->outstd);
			close(pipe->pipefd);
		}
		builtin_exit(data, pipe->cmd);
	}
}
bool	launch_builtin(t_data *data, t_pipe *pipe)
{
	int	save_outstd;

	save_outstd = -1;
	if (pipe->outstd != 1)
	{
		save_outstd = dup(1);
		dup2(pipe->outstd, 1);
		close(pipe->outstd);
	}
	exe_builtin(save_outstd, data, pipe);
	if (pipe->outstd >= 0)
	{
		dup2(save_outstd, 1);
		close(save_outstd);
	}
	return (true);
}