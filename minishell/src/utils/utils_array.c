#include "minishell.h"

// transforme un seul élément key/value en "KEY=VALUE"

static char	*build_env_str(t_env *node)
{
	char	*str;
	int		len;
	int		i;

	if (!node || !node->key || !node->value)
		return (NULL);
	len = ft_strlen(node->key) + ft_strlen(node->value) + 2;
	str = malloc(sizeof(char) * len);
	if (!str)
		return (NULL);
	i = 0;
	while (node->key[i])
	{
		str[i] = node->key[i];
		i++;
	}
	str[i++] = '=';
	len = 0;
	while (node->value[len])
		str[i++] = node->value[len++];
	str[i] = '\0';
	return (str);
}

static int	env_lstsize(t_env *lst)
{
	int	len;

	len = 0;
	while (lst)
	{
		lst = lst->next;
		len++;
	}
	return (len);
}

// pour convertir la liste chaînée en tableau de chaînes de caractères

char	**lst_to_arr(t_env *env)
{
	char	**arr;
	t_env	*tmp;
	int		i;

	arr = malloc(sizeof(char *) * (env_lstsize(env) + 1));
	if (!arr)
		return (NULL);
	i = 0;
	tmp = env;
	while (tmp)
	{
		arr[i] = build_env_str(tmp);
		if (!arr[i])
		{
			free_tab(arr);
			return (NULL);
		}
		i++;
		tmp = tmp->next;
	}
	arr[i] = NULL;
	return (arr);
}
