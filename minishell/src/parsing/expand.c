/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helene <helene@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 18:32:15 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/19 22:28:42 by helene           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	reduce_size(char *str, int i)
{
	int	size;

	size = 1;
	i++;
	while (str[i] != '\0' && (ft_isalnum(str[i]) || str[i] == '_'))
	{
		i++;
		size++;
	}
	return (size);
}

char	*change_str(char *str, char *replace, int i)
{
	int		j;
	int		k;
	int		minus;
	char	*new;

	j = 0;
	k = 0;
	if (!replace)
        replace = "";
	minus = reduce_size(str, i);
	new = malloc(sizeof(char) * ft_strlen(str) - minus + ft_strlen(replace)
			+ 1);
	if (!new)
		return (NULL);
	while (str[j] != '\0' && str[j] != '$' && j < i)
	{
		new[j] = str[j];
		j++;
	}
	while (replace && replace[k] != '\0')
		new[j++] = replace[k++];
	i = i + minus;
	while (str && str[i] != '\0')
		new[j++] = str[i++];
	new[j] = '\0';
	return (new);
}

char	*expand_type(char *line, t_env *envp, int i)
{
	char	*new;
	char	*replace;

	new = NULL;
	replace = NULL;
	if (line[i] == '$' && (line[i + 1] == '?' || line[i + 1] == '!' || line[i + 1] == '$'))
		new = special_c(new, line, replace, i);
	else if (line[i] == '$' && (line[i + 1] >= '0' && line[i + 1] <= '9'))
		new = change_str(line, replace, i);
	else if (line[i] == '$' && ((line[i + 1] >= 'a' && line[i + 1] <= 'z') || (line[i + 1] >= 'A'
			&& line[i + 1] <= 'Z') || (line[i + 1] == '_'))) //remplacer par isalpha?
	{
		replace = find_expand(line, i, envp);
		if (!replace)
		{
			while ((line[i] >= 'a' && line[i] <= 'z') || (line[i] >= 'A'
					&& line[i] <= 'Z') || (line[i] == '_'))
				i++;
		}
		new = change_str(line, replace, i);
		if(replace)
			free(replace); // si repalce == NULL > ERROR
	}
	return (new);
}

static char *is_expand2(char *line, t_env *envp, int i)
{
    char *result;

    result = expand_type(line, envp, i);
    if (result)
    {
        free(line);               // on peut free l'ancienne ligne si elle vient de ft_split
        return (result);
    }
    return (line); // aucune expansion, on retourne str inchangée
}


char	*is_expand(char *line, t_env *envp)
{
	int		i;

	i = -1;
	while (++i < (int)ft_strlen(line))
	{
		if (line[i] == '\'')
			while (++i < (int)ft_strlen(line) && line[i] != '\'')
				;
		else if (line[i] == '"')
		{
			while (++i < (int)ft_strlen(line) && line[i] != '"')
			{
				if (line[i] == '$')
					line = is_expand2(line, envp, i);
			}
		}
		else if (line[i] == '$')
			line = is_expand2(line, envp, i);
	}
	return (line);
}
