#include <readline/history.h>
#include <readline/readline.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef enum s_tok
{
	CMD,
	ARG,
	REDIR,
	OPE,
	EOL,
}					t_tok;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*prev;
	struct s_env	*next;
}					t_env;

typedef struct s_cmd
{
	t_tok			CMD;
	bool			buildin;

}					t_cmd;


void	buildin_env(char **env)
{
	t_env	*tmp;
	t_env	*env_list;

	if (!env)
		return ;
	env_list = get_env(env);
	if (!env_list)
		return ;
	tmp = env_list;
	while (env_list)
	{
		printf("%s=%s\n", tmp->key, tmp->value);
		tmp = tmp->next;
	}
	ft_free_lst_env(env);
}
