/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/27 14:43:41 by kyan              #+#    #+#             */
/*   Updated: 2025/10/18 14:55:57 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_free(char **split, unsigned int n)
{
	unsigned int	i;

	i = 0;
	if (!split)
		return ;
	while (i < n)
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
		while (str[i] && str[i] == c)
			i++;
		if (str[i] && str[i] != c)
		{
			count++;
			while (str[i] && str[i] != c)
				i++;
		}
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
	while (str[len] && str[len] != c)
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
	while (str[i] && j < count)
	{
		while (str[i] && str[i] == c)
			i++;
		word[j] = write_word(&str[i], c);
		if (!word[j])
			return (ft_free(word, j), NULL);
		i = i + ft_strlen(word[j]);
		j++;
	}
	word[j] = 0;
	return (word);
}
