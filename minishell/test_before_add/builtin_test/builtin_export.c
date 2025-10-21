
#include <errno.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

#define EXIST 0
#define UNEXIST 1

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
	struct s_env	*prev;
}					t_env;

/*------------libft------------*/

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

char	*ft_strndup(const char *str, int n)
{
	char	*copy;
	int		i;

	i = 0;
	if (!str)
		return (NULL);
	copy = malloc(sizeof(char) * (n + 1));
	if (!copy)
		return (NULL);
	while (i < n)
	{
		copy[i] = str[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*----------built-in export----------*/

/*verifie les caracteres valides*/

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

char	*get_key(char *str)
{
	char	*sep;
	int		len;
	char	*key_name;

	sep = ft_strchr(str, '=');
	if (sep != NULL)
		len = sep - str;
	else
		len = ft_strlen(str);
	key_name = ft_strndup(str, len);
	if (!key_name)
	{
		perror("malloc failed for key_name");
		return (NULL); // ajoute d'une verif si le malloc est echoue
	}
	return (key_name);
}
char	*get_value(char *str)
{
	char	*sep;
	char	*value;

	sep = ft_strchr(str, '=');
	if (sep)
	{
		value = ft_strdup(sep + 1);
		if (!value)
		{
			perror("malloc failed for value");
			return (NULL);
		}
	}
	else
		value = NULL;
	return (value);
}

/*verifie si le key existe dans envp*/

int	update_if_exist(char *key_name, char *value, t_env **envp)
{
	t_env	*tmp;

	tmp = *envp;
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

t_env	*fill_new_node(t_env *new_node, char *key_name, char *value)
{
	new_node->key = key_name;
	new_node->value = value;
	new_node->prev = NULL;
	new_node->next = NULL;
	return (new_node);
}

t_env	*create_var(char *key_name, char *value, t_env **envp)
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
	if (!(*envp))
		*envp = new_node;
	else
	{
		last = *envp;
		while (last->next != NULL)
			last = last->next;
		last->next = new_node;
		new_node->prev = last;
	}
	return (new_node);
}

void	print_env(t_env *envp)
{
	while (envp)
	{
		if (envp->value)
			printf("declare -x %s=\"%s\"\n", envp->key, envp->value);
		else
			printf("declare -x %s\n", envp->key);
		envp = envp->next;
	}
}
t_env	*buildin_export(char *str, t_env **envp)
{
	char	*key_name;
	char	*value;

	if (str == NULL)
	{
		print_env(*envp);
		return (*envp);
	}
	if (check_char_var(str, '=') == ERROR)
	{
		printf("export: %s': not a valid identifier\n", str);
		return (*envp);
	}
	key_name = get_key(str);
	if (!key_name)
		return (*envp);
	value = get_value(str);
	if (ft_strchr(str, '=') && !value)
	{
		free(key_name);
		return (*envp);
	}
	if (update_if_exist(key_name, value, envp) == UNEXIST)
	{
		create_var(key_name, value, envp);
	}
	else
		free(key_name);
	return (*envp);
}
void	free_env(t_env **envp)
{
	t_env	*tmp;
	t_env	*next;

	if (!envp || !(*envp))
		return ;
	tmp = *envp;
	while (tmp)
	{
		next = tmp->next;
		if (tmp->key)
			free(tmp->key);
		if (tmp->value)
			free(tmp->value);
		free(tmp);
		tmp = next;
	}
	*envp = NULL;
}
int	main(void)
{
	t_env	*env;

	env = NULL;
	buildin_export("USER=tester", &env);
	buildin_export("PATH=/usr/bin", &env);
	buildin_export("DEBUG", &env);
	buildin_export(NULL, &env);           // affiche toutes les variables
	buildin_export("USER=updated", &env); // met à jour USER
	buildin_export(NULL, &env);
	free_env(&env); // important de free apres utilisation
	return (0);
}
