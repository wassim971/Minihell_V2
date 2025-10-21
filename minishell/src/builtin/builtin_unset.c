#include "minishell.h"

static void	unset_var(t_env **env, const char *name)
{
	t_env	*tmp;

	if (!env || !*env)
		return ;
	tmp = *env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, name) == 0)
		{
			if (tmp->prev)
				tmp->prev->next = tmp->next;
			else
				*env = tmp->next; // supprime l'en-tete
			if (tmp->next)
				tmp->next->prev = tmp->prev;
			free(tmp->key);
			free(tmp->value);
			free(tmp);
			return ;
		}
		tmp = tmp->next;
	}
}

int	builtin_unset(t_env **env, char **av)
{
	int	i;
	int exit_code;

	exit_code = 0;
	if (!av[0] || !av[1])
		return (0);
	i = 1;
	while (av[i])
	{
		if (check_char_var(av[i], '=') == ERROR)
		{
			print_error("bash : unset : not a valid identifier\n");
			exit_code = 1;
		}
		else
			unset_var(env, av[i]);
		i++;
	}
	return (exit_code);
}
// int	main(int ac, char **av, char **envp)
// {
// 	t_env	*env;

// 	env = get_env(envp);
// 	printf("Avant unset:\n");
// 	buildin_env(env);
// 	builtin_unset(ac, av, &env);
// 	printf("\nAprès unset:\n");
// 	buildin_env(env);
// 	ft_free_lst_env(env);
// 	return (0);
// }
