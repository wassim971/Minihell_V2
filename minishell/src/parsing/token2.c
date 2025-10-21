/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 13:55:24 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/18 15:22:47 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	add_node(t_token **token, char *line, int i, int size)
{
	t_token	*node;
	t_token	*last;

	node = NULL;
	if (!token)
		return (false);
	node = malloc(sizeof(t_token));
	if (!node)
		return (false);
	node->next = NULL;
	node->quoted = false;
	node->word = add_word(line, size, i, &node->quoted);
	if (!(*token))
	{
		*token = node;
		node->prev = NULL;
	}
	else
	{
		last = tokenlast(*token);
		last->next = node;
		node->prev = last;
	}
	return (true);
}

char	*add_word(char *line, int size, int i, bool *quoted)
{
	char	*word;

	if (line[i] == '"' || line[i] == '\'')
	{
		size -= 2;
		*quoted = true;
	}
	if (size < 0)
		size = 0;
	word = malloc(sizeof(char) * (size + 1));
	if (!word)
		return (NULL);
	word = cpyline(line, size, i, word);
	return (word);
}

static char	*cpyline2(char *line, int t, int i, char *tab)
{
	tab[t++] = line[i++];
	if (line[i])
	{
		tab[t++] = line[i++];
	}
	return (tab);
}

char	*cpyline(char *line, int size, int i, char *tab)
{
	int	t;

	t = 0;
	size = size + i; // ne sert plus pour la longueur mais pour le stop cpy
	if (line[i] == '\'')
	{
		i++;
		while (line[i] != '\0' && line[i] != '\'' && t < size)
			tab[t++] = line[i++];
	}
	else if (line[i] == '"')
	{
		i++;
		while (line[i] != '\0' && line[i] != '"')
			tab[t++] = line[i++];
	}
	else if ((line[i] == '<' && line[i + 1] == '<') || (line[i] == '>' && line[i
			+ 1] == '>'))
		cpyline2(line, t, i, tab);
	else if (line[i] == '|' || line[i] == '<' || line[i] == '>')
		tab[t++] = line[i++];
	while (line[i] != '\0' && line[i] != ' ' && i < size)
		tab[t++] = line[i++];
	tab[t] = '\0';
	return (tab);
}
