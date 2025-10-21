#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

typedef struct s_env
{
	char			*var;
	char			*value;
	struct s_env	*next;
	struct s_env	*prev;
}					t_env;

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup(const char *s)
{
	char	*copy;
	size_t	i;

	if (!s)
		return (NULL);
	copy = malloc(sizeof(char) * (ft_strlen(s) + 1));
	i = 0;
	if (!copy)
		return (NULL);
	while (s[i] != '\0')
	{
		copy[i] = s[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

char	*ft_strndup(const char *str, size_t len)
{
	char	*copy;
	size_t	i;

	i = 0;
	if (!str || !len)
		return (NULL);
	copy = malloc(sizeof(char) * (len + 1));
	if (!copy)
		return (NULL);
	while (i < len && str[i])
	{
		copy[i] = str[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

t_env	*new_env_node(const char *str)
{
	t_env	*new_node;
	char	*sep;
	size_t	var_len;

	sep = strchr(str, '=');
	new_node = malloc(sizeof(t_env));
	if (!new_node || !sep)
		return (NULL);
	var_len = sep - str;
	new_node->var = ft_strndup(str, var_len);
	new_node->value = ft_strdup(sep + 1);
	new_node->next = NULL;
	new_node->prev = NULL;
	return (new_node);
}

void	env_add_next(t_env **lst, t_env *new_node)
{
	t_env	*tmp;

	if (!*lst)
	{
		*lst = new_node;
		return ;
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new_node;
	new_node->prev = tmp;
}
void	ft_free_lst_env(t_env *node)
{
	t_env	*tmp;

	if (!node)
		return ;
	while (node)
	{
		tmp = node->next;
		free(node->var);
		free(node->value);
		free(node);
		node = tmp;
	}
}

t_env	*copy_env(char **envp)
{
	t_env	*env_list;
	t_env	*node;
	int		i;

	env_list = NULL;
	i = 0;
	while (envp[i])
	{
		node = new_env_node(envp[i]);
		if (!node)
		{
			ft_free_lst_env(node);
			return (NULL);
		}
		env_add_next(&env_list, node);
		i++;
	}
	return (env_list);
}

int	main(int ac, char **av, char **envp)
{
	t_env	*env;
	t_env	*tmp;

	env = copy_env(envp);
	if (!env)
		return (ERROR);
	tmp = env;
	while (tmp)
	{
		printf("%s=%s\n", tmp->var, tmp->value);
		tmp = tmp->next;
	}
	ft_free_lst_env(env);
	return (SUCCESS);
}
