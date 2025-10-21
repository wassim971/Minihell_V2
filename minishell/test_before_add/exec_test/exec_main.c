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

/*-------------------------------------------------------------*/

bool	main_exec(t_data *data)
{
	t_pipe	*tmp;

	tmp = data->pipes;
	if (tmp && tmp->skip_cmd == false && tmp->next == NULL && tmp->cmd[0]
		&& is_builtin(tmp->cmd[0]))
		return (launch_builtin(data, tmp));
	if (!tmp->next)
	{
		if (!exec_cmd(data, tmp))
			return (false);
		wait_all(data);
		return (true);
	}
	while (tmp != data->pipes)
	{
		if (pipe(tmp->pipefd) == -1)
			return (-1);
		if (!exec_cmd(data, tmp))
			return (false);
		tmp = tmp->next;
	}
	wait_all(data);
	return (true);
}
