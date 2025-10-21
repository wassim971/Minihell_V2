#include <errno.h>
#include <fcntl.h>
#include <limits.h>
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

void	parent_process(t_data *data, t_pipe *pipe)
{
	(void)data;
	close(pipe->pipefd[1]);
	if (pipe->instd >= 0)
	{
		close(pipe->instd);
		pipe->instd = -1;
	}
	if (pipe->outstd >= 0)
	{
		close(pipe->outstd);
		pipe->outstd = -1;
	}
	if (pipe->next && pipe->next->instd == -2)
		pipe->next->instd = pipe->pipefd[0];
	else
		close(pipe->pipefd[0]);
}

// fermeture des fd inutiles pour éviter les fuites par le parent
// Si une commande suivante existe, elle récupère ce pipe comme entrée.

bool	exec_cmd(t_data *data, t_pipe *pipe)
{
	pid_t	pid;

	if (!data | !pipe || pipe->cmd)
	{
		write(2, "exec_cmd: no cmd to execute\n", 30);
		return (false);
	}
	pid = fork();
	if (pid == -1)
	{
		perror("minishell: fork failed");
		free_all(data);
		return (false);
	}
	if (pid == 0)
	{
		if (data->token)
			free_token(data->token); // car on en a plus besoin
		child_process(data, pipe);   // lancer le child
	}
	else
		parent_process(data, pipe); // fermer les fd inutiles
	return (true);
}
