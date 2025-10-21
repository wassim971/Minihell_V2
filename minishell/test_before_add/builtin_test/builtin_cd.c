# include <limits.h>
# include <stdbool.h>
# include <stddef.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>

# define SUCCESS 0
# define ERROR 1

# define EXIST 0
# define UNEXIST 1

# define CMD_NOT_FOUND 127
# define CMD_NOT_EXECUTABLE 126

extern pid_t g_signal_pid;

typedef enum e_type
{
	CMD,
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

typedef struct s_token
{
	char			**word;
	t_type			type;
	bool			quoted;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

typedef struct s_pipe
{
	char			**cmd;
	bool skip_cmd; // true = skip, false = exec cmd
	int instd;     // 0 pour oui et 1 pour non
	int outstd;    // 1 pour oui et 0 pour non
	int pipefd[2]; // pour les pipe redirections
	char			**path;
	struct s_pipe	*next;
	struct s_pipe	*prev;

}					t_pipe;

typedef struct s_data
{
	t_token			*token;
	t_pipe			*pipes;
	t_env			*env;
	int exit_code; // 0 => non pb
}					t_data;

/*--------------------utils---------------------*/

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

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
}

/*----------------------------------------------*/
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

t_env	*fill_new_node(t_env *new_node, char *key_name, char *value)
{
	new_node->key = key_name;
	new_node->value = value;
	new_node->prev = NULL;
	new_node->next = NULL;
	return (new_node);
}

t_env	*create_var(char *key_name, char *value, t_env *env)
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
	if (!env)
		env = new_node;
	else
	{
		last = env;
		while (last->next != NULL)
			last = last->next;
		last->next = new_node;
		new_node->prev = last;
	}
	return (new_node);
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
static void    update_oldpwd(t_env *env)
{
    char    *old_pwd;
    char    *key;

    old_pwd = get_env_value(env, "PWD");
    if (!old_pwd)
        return ;
    key = ft_strdup("OLDPWD");
    if (!key)
    {
        perror("malloc failed");
        return ;
    }
    if (search_in_env(key, ft_strdup(old_pwd), env) == UNEXIST)
        create_var(key, ft_strdup(old_pwd), env);
    else
        free(key);
}
static void    update_pwd(t_env *env)
{
    char    cwd[PATH_MAX];
    char    *new_pwd;
    char    *key;

    if (!getcwd(cwd, PATH_MAX))
    {
        perror("cd: getcwd");
        return ;
    }
    key = ft_strdup("PWD");
    new_pwd = ft_strdup(cwd);
    if (!key || !new_pwd)
    {
        perror("malloc failed");
        free(key);
        free(new_pwd);
        return ;
    }
    if (search_in_env(key, new_pwd, env) == UNEXIST)
        create_var(key, new_pwd, env);
    else
        free(key);
}

int	builtin_cd(t_data *data, char **args)
{
	int		ret;
	char	*target;

	if (!args[1]) // pas d'argument → HOME
    {
        target = get_env_value(data->env, "HOME");
        if (!target)
        {
            write(2, "cd: HOME not set\n", 17);
            return (1);
        }
        ret = chdir(target);
    }
    else
        ret = chdir(args[1]);
    if (ret == -1)
    {
        perror("cd");
        return (ERROR);
    }
    update_oldpwd(data->env);
    update_pwd(data->env);
    return (SUCCESS);
}
// t_env *new_env_node(char *key, char *value)
// {
//     t_env *node = malloc(sizeof(t_env));
//     if (!node)
//         return NULL;
//     node->key = key;
//     node->value = value;
//     node->empty_env = 0;
//     node->next = NULL;
//     node->prev = NULL;
//     return node;
// }

// // Ajouter un noeud à la fin de la liste
// void add_env(t_env *env, t_env *new)
// {
//     t_env *tmp;

//     if (!env)
//     {
//         env = new;
//         return;
//     }
//     tmp = env;
//     while (tmp->next)
//         tmp = tmp->next;
//     tmp->next = new;
//     new->prev = tmp;
// }

// // Fonction utilitaire pour afficher l'environnement
// void print_env(t_env *env)
// {
//     t_env *tmp = env;
//     while (tmp)
//     {
//         printf("%s=%s\n", tmp->key, tmp->value);
//         tmp = tmp->next;
//     }
// }

// // ----- MAIN DE TEST -----
// int main(int ac, char **av)
// {
//     t_data data;
//     t_env *env = NULL;

//     (void)ac;
//     (void)av;

//     // On initialise un env minimal : PWD et HOME
//     add_env(env, new_env_node("PWD", getcwd(NULL, 0)));
//     add_env(env, new_env_node("HOME", "/tmp"));

//     data.env = env;

//     printf("== ENV INIT ==\n");
//     print_env(data.env);

//     // Test cd sans argument (doit aller dans HOME)
//     char *args1[] = {"cd", NULL};
//     builtin_cd(&data, args1);
//     printf("\n== APRES cd (HOME) ==\n");
//     print_env(data.env);

//     // Test cd avec chemin
//     char *args2[] = {"cd", "/", NULL};
//     builtin_cd(&data, args2);
//     printf("\n== APRES cd / ==\n");
//     print_env(data.env);

//     return 0;
// }