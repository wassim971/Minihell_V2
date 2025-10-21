#include "minishell.h"

t_env	*new_env_node(const char *str)
{
	t_env	*new_node;
	char	*sep;
	size_t	var_len;

	if (!str)
		return (NULL);
	sep = strchr(str, '=');
	if (!sep)
		return (NULL); // pas de '=' dans la variable
	new_node = malloc(sizeof(t_env));
	if (!new_node)
		return (NULL);
	var_len = sep - str;
	new_node->key = ft_strndup(str, var_len);
	new_node->value = ft_strdup(sep + 1);
	if (!new_node->key || !new_node->value)
	{
		free(new_node->key);
		free(new_node->value);
		free(new_node);
		return (NULL);
	}
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}

bool	env_add_next(t_env **lst, t_env *new_node)
{
	t_env	*tmp;

	if (!lst | !new_node)
		return (false);
	if (!(*lst))
	{
		*lst = new_node;
		return (true);
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_node;
	new_node->prev = tmp;
	return (true);
}

t_env	*make_env(t_data *data)
{
	char	path[PATH_MAX];
	t_env	*node;

	if (!getcwd(path, PATH_MAX))
		return (NULL);
	node = new_env_node("SHLVL=1");
	if (!node || !env_add_next(&data->env, node))
		return (free_env(&data->env), NULL);
	node = new_env_node("OLDPWD");
	if (!node || !env_add_next(&data->env, node))
		return (free_env(&data->env), NULL);
	node = new_env_node(ft_strjoin("PWD=", path));
	if (!node)
		return (free_env(&data->env), NULL);
	// env_add_next(&data->env, node);
	node = new_env_node("_=/usr/bin/env");
	if (!node || !env_add_next(&data->env, node))
		return (free_env(&data->env), NULL);
	return (data->env);
}

t_env	*get_env(t_data *data, char **envp)
{
	t_env	*env_list;
	t_env	*node;
	int		i;

	env_list = NULL;
	if (!envp || !envp[0])
		return (make_env(data));
	i = 0;
	while (envp[i])
	{
		node = new_env_node(envp[i]);
		if (!node)
		{
			free_env(&node);
			return (NULL);
		}
		env_add_next(&env_list, node);
		i++;
	}
	return (env_list);
}
