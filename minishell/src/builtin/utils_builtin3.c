#include "minishell.h"

int	print_env(t_env **env)
{
	t_env	*tmp;

	if (!env || !*env)
		return (ERROR);
	tmp = *env;
	while (env)
	{
		if (tmp->value)
			printf("declare -x %s=\"%s\"\n", tmp->key, tmp->value);
		else
			printf("declare -x %s\n", tmp->key);
		tmp = tmp->next;
	}
	return (SUCCESS);
}
