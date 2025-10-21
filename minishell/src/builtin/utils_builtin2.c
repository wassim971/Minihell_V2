#include "minishell.h"

int	search_in_env(char *key_name, char *value, t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key_name) == 0)
		{
			free(tmp->value);
			tmp->value = value;
			return (EXIST);
		}
		tmp = tmp->next;
	}
	return (UNEXIST);
}

char	*get_env_value(t_env *env, char *var)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, var) == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

static t_env	*fill_new_node(t_env *new_node, char *key_name, char *value)
{
	new_node->key = key_name;
	new_node->value = value;
	new_node->prev = NULL;
	new_node->next = NULL;
	return (new_node);
}

t_env	*create_var(char *key_name, char *value, t_env **env)
{
	t_env	*new_node;
	t_env	*last;

	new_node = malloc(sizeof(t_env));
	if (!new_node)
	{
		perror("malloc failed for new_node");
		free(key_name);
		if (value)
			free(value);
		return (NULL);
	}
	fill_new_node(new_node, key_name, value);
	if (!*env)
		*env = new_node;
	else
	{
		last = *env;
		while (last->next != NULL)
			last = last->next;
		last->next = new_node;
		new_node->prev = last;
	}
	return (new_node);
}
