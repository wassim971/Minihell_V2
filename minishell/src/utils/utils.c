#include "minishell.h"

char	*ft_strndup(const char *str, size_t n)
{
	char	*copy;
	size_t		len;
	size_t i;

	i = 0;
	len = 0;
	if (!str)
		return (NULL);
	while (str[len] && len < n)
		len++;
	copy = malloc(sizeof(char) * (len + 1));
	if (!copy)
		return (NULL);
	while (str[i] && i < n)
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

int	count_redir(t_token *token)
{
	int		r;
	t_token	*tmp;

	r = 0;
	tmp = token;
	while (tmp && tmp->type != OPE)
	{
		if (tmp->type == APPEND || tmp->type == HEREDOC || tmp->type == TRUNC
			|| tmp->type == INPUT) // pour sauter les redir et file
		{
			r += 2;
			if (tmp->next)
				tmp = tmp->next->next;
			else
				break;
		}
		else
			tmp = tmp->next;
	}
	return (r);
}

t_pipe	*last_pipe(t_pipe *lst)
{
	if (!lst)
		return (NULL);
	while (lst->next)
		lst = lst->next;
	return (lst);
}

void print_error(char *str)
{
	write(2, str, ft_strlen(str));
}

t_token *tokenlast(t_token *token)
{
	if (!token)
		return (NULL);
	while (token->next)
		token = token->next;
	return (token);
}

