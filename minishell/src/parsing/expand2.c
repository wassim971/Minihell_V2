/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helene <helene@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 17:05:09 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/19 21:24:00 by helene           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*get_word(char *str, int i)
{
	int		k;
	int		j;
	char	*word;

	j = ++i;
	k = 0;
	while (str[i] != '\0')
	{
		if (!((str[i] >= 'a' && str[i] <= 'z') || (str[i] >= 'A'
					&& str[i] <= 'Z') || (str[i] >= '0' && str[i] <= '9')
				|| str[i] == '_'))
			break ;
		i++;
	}
	if (j == i)
		return (NULL);
	word = malloc(sizeof(char) * (i - j) + 1);
	if (!word)
		return (NULL);
	while (j < i)
		word[k++] = str[j++];
	word[k] = '\0';
	return (word);
}

char	*find_expand(char *str, int i, t_env *env)
{
	t_env	*tmp;
	char	*expand;
	char	*word;

	expand = NULL;
	tmp = env;
	word = get_word(str, i); // le nom de l expand
	while (tmp && ft_strncmp(tmp->key, word, ft_strlen(word)) != 0)
		tmp = tmp->next;
	if (!tmp)
	{
		free(word);
		return (expand);
	}
	expand = ft_strdup(tmp->value);
	free(word);
	if (!expand)
		return (NULL);
	return (expand);
}
char	*change_str2(char *str, char *replace, int i)
{
	int		j;
	int		k;
	char	*new;

	j = 0;
	k = 0;
	new = malloc(sizeof(char) * ft_strlen(str) + ft_strlen(replace) +1);
	if (!new)
		return (NULL);
	while (str[j] != '\0' && str[j] != '$' && j < i)
	{
		new[j] = str[j];
		j++;
	}
	while (replace && replace[k] != '\0')
		new[j++] = replace[k++];
	i = i + 2;
	while (str && str[i] != '\0')
		new[j++] = str[i++];
	new[j] = '\0';
	return (new);
}

char	*special_c(char *new, char *str, char *replace, int i)
{
	int	j;

	j = 0;
	if (str[i + 1] == '?')
	{
		replace = ft_itoa(g_exit_status);
		new = change_str2(str, replace, i); // ne fonctionne pas
		if(new && replace)
			free(replace);
	}
	else if (!(ft_isalpha(str[i + 1])))
	{
		new = malloc(sizeof(char) * ft_strlen(str));
		if (!new)
			return (NULL);
		while (str[j] != '\0' && str[j] != '$' && j < i)
		{
			new[j] = str[j];
			j++;
		}
		i = i + 2;
		while (str && str[i] != '\0')
			new[j++] = str[i++];
		new[j] = '\0';
	}
	return (new);
}
