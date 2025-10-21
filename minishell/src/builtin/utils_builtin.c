#include "minishell.h"

int	ft_isspace(char c)
{
	if ((c >= '\t' && c <= '\r') || c == ' ')
		return (1);
	return (0);
}

int	ft_isdigit2(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}
int	check_char_var(const char *str, char c) // c == '='
{
	int i;

	
	if (!str || (!ft_isalpha(str[0]) && str[0] != '_'))
		return (ERROR);
	i = 1;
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
