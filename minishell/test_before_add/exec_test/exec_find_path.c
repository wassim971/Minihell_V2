#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <readline/history.h>
#include <readline/readline.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

#define CMD_NOT_FOUND 127
#define CMD_NOT_EXECUTABLE 126

#ifndef PATH_MAX
# define PATH_MAX 4096
#endif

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

typedef struct s_pipe
{
	char			**cmd;
	bool skip_cmd; // true = skip, false = exec cmd
	int instd;     // 0 pour oui et 1 pour non
	int outstd;    // 1 pour oui et 0 pour non
	int				pipefd[2];
	char			**path;
	struct s_pipe	*next;
	struct s_pipe	*prev;

}					t_pipe;

typedef struct s_token
{
	char			**word;
	t_type			type;
	struct s_token	*next;
	struct s_token	*prev;
}					t_token;

typedef struct s_data
{
	t_token			*token;
	t_pipe			*pipes;
	t_env			*env;
	int exit_code; // 0 => non pb
}					t_data;

int	ft_strcmp(const char *s1, const char *s2)
{
	size_t	i;

	i = 0;
	while (s1[i] && s1[i] == s2[i])
		i++;
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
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
char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*snew;
	size_t	i;
	size_t	j;

	if (!s1 || !s2)
		return (NULL);
	snew = malloc((sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1)));
	if (!snew)
		return (NULL);
	i = 0;
	while (s1[i] != '\0')
	{
		snew[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j] != '\0')
	{
		snew[i + j] = s2[j];
		j++;
	}
	snew[i + j] = '\0';
	return (snew);
}
static void	ft_free(char **split)
{
	unsigned int	i;

	i = 0;
	if (!split)
		return ;
	while (split[i] != 0)
	{
		free(split[i]);
		i++;
	}
	free(split);
}

static unsigned int	count_word(char const *str, char c)
{
	unsigned int	i;
	unsigned int	count;

	i = 0;
	count = 0;
	while (str[i])
	{
		if (str[i] != c && (str[i + 1] == c || str[i + 1] == '\0'))
			count++;
		i++;
	}
	return (count);
}

static char	*write_word(char const *str, char c)
{
	char			*snew;
	unsigned int	i;
	unsigned int	len;

	i = 0;
	len = 0;
	while (str[len] != '\0' && str[len] != c)
		len++;
	snew = malloc(sizeof(char) * (len + 1));
	if (!snew)
		return (NULL);
	while (i < len)
	{
		snew[i] = str[i];
		i++;
	}
	snew[i] = '\0';
	return (snew);
}

char	**ft_split(const char *str, char c)
{
	char			**word;
	unsigned int	count;
	unsigned int	i;
	unsigned int	j;

	if (!str)
		return (NULL);
	count = count_word(str, c);
	word = malloc(sizeof(char *) * (count + 1));
	if (!word)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i] != '\0' && j < count)
	{
		while (str[i] != '\0' && str[i] == c)
			i++;
		word[j] = write_word(&str[i], c);
		if (!word[j])
			return (ft_free(word), NULL);
		i = i + ft_strlen(word[j]);
		j++;
	}
	word[j] = 0;
	return (word);
}
void	free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

char	*find_path_from_env(t_data *data)
{
	t_env	*tmp;

	tmp = data->env;
	while (tmp)
	{
		if ((ft_strcmp(tmp->key, "PATH") == 0))
			return (&(tmp->value[0]));
		tmp = tmp->next;
	}
	return (NULL);
}

static char	*cmd_not_found(char *cmd)
{
	write(2, cmd, ft_strlen(cmd));
	write(2, " : command not found\n", 21);
	return (NULL);
}

char	**get_paths(t_data *data, char *cmd)
{
	char	*path;
	char	**env_path;

	path = find_path_from_env(data); // on a la valeur de PATH
	if (!path)
		return (NULL);
	env_path = ft_split(path, ':'); // on split la valeur de PATH
	if (!env_path)
		return (NULL);
	return (env_path);
}
static char	*if_valid_access(char **paths, char *cmd_name)
{
	int		i;
	char	*cmd_path;

	cmd_path = NULL;
	i = 0;
	while (paths[i])
	{
		cmd_path = ft_strjoin(paths[i], cmd_name);
		if (!cmd_path)
		{
			perror("malloc"); // or create a error msg function
			return (NULL);
		}
		if (access(cmd_path, F_OK | X_OK) == 0)
			return (cmd_path);
		free(cmd_path);
		i++;
	}
	return (NULL);
}
char	*get_cmd_path(t_data *data, char *cmd_name)
{
	char	**env_paths;
	char	*cmd;
	char	*cmd_path;

	if (!cmd_name)
		return (NULL);
	env_paths = get_paths(data, cmd_name);
	if (!env_paths)
		return (NULL);
	cmd = ft_strjoin("/", cmd_name);
	if (!cmd)
	{
		free_tab(env_paths);
		return (NULL);
	}
	cmd_path = if_valid_access(env_paths, cmd);
	free(cmd);
	free_tab(env_paths);
	return (cmd_path);
}

// t_env	*new_env(char *key, char *value)
// {
// 	t_env	*node;

// 	node = malloc(sizeof(t_env));
// 	node->key = strdup(key);
// 	node->value = strdup(value);
// 	node->next = NULL;
// 	return (node);
// }
/*---------------tester-----------*/
// void	add_env(t_env **env, char *key, char *value)
// {
// 	t_env	*new;

// 	new = new_env(key, value);
// 	new->next = *env;
// 	*env = new;
// }

// int	main(void)
// {
// 	t_data data;
// 	data.env = NULL;

// 	// Simuler un PATH
// 	add_env(&data.env, "PATH",
// 		"/home/kyan/bin:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/bin");

// 	// Tester une commande existante
// 	char *cmd = get_cmd_path(&data, "ls");
// 	if (cmd)
// 	{
// 		printf("Commande trouvée : %s\n", cmd);
// 		free(cmd);
// 	}
// 	else
// 		printf("Commande 'ls' introuvable\n");

// 	// Tester une commande inexistante
// 	char *bad = get_cmd_path(&data, "blablacommande");
// 	if (bad)
// 	{
// 		printf("Commande trouvée : %s\n", bad);
// 		free(bad);
// 	}
// 	else
// 		printf("Commande 'blablacommande' introuvable\n");

// 	return (0);
// }