
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*prev;
	struct s_env	*next;
}					t_env;

int	ft_isalpha(int a)
{
	if ((a >= 'A' && a <= 'Z') || (a >= 'a' && a <= 'z'))
		return (1);
	return (0);
}

int	ft_isdigit(int a)
{
	if (a >= '0' && a <= '9')
		return (1);
	return (0);
}

int	ft_isalnum(int a)
{
	if (ft_isalpha(a) || ft_isdigit(a))
		return (1);
	return (0);
}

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
char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i] != '\0')
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if (s[i] == (char)c)
		return ((char *)&s[i]);
	return (NULL);
}
/*------utils-------*/

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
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
	new_node->key = ft_strndup(str, var_len);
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
		free(node->key);
		free(node->value);
		free(node);
		node = tmp;
	}
}

t_env	*get_env(char **envp)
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

int	check_char_var(const char *str, char c) // c == '='
{
	int i;

	i = 0;
	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (ERROR);
	i++;
	while (str[i] && (str[i] != c))
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (ERROR);
		i++;
	}
	return (SUCCESS);
}

void	buildin_env(t_env *env)
{
	t_env	*tmp;

	if (!env)
		return ;
	tmp = env;
	while (tmp)
	{
		if (tmp->value)
			printf("%s=%s\n", tmp->key, tmp->value);
		tmp = tmp->next;
	}
}
void	unset_var(t_env **env, const char *name)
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

int	builtin_unset(int ac, char **av, t_env **env)
{
	int	i;

	if (ac < 2)
		return (0);
	i = 1;
	while (av[i])
	{
		if (check_char_var(av[i], '=') == ERROR)
			printf("bash: unset: `%s': not a valid identifier\n", av[i]);
		else
			unset_var(env, av[i]);
		i++;
	}
	return (0);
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
