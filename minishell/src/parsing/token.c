/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helene <helene@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 13:44:19 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/10 18:59:31 by helene           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_token	*init_token(char *line)
{
	int		size;
	int		i;
	t_token	*token;

	i = 0;
	token = NULL;
	while (line[i] != '\0')
	{
		size = word_size(line, i);
		if (!add_node(&token, line, i, size))
			break ;
		i += size;
		if (open_quote(line, i) == 1) // ajouter pour retirer quote
			i += 2;
		while (line[i] == ' ')
			i++;
	}
	return (token);
}

static int word_size2(char *line, int i, int len)
{
	char quote;
	
	quote = line[i++];
        len++; // on compte la quote ouvrante
        while (line[i] && line[i] != quote)
        {
            len++;
            i++;
        }
        if (line[i] == quote) // quote fermante
        {
            len++;
            i++;
        }
	return(len);
}

int word_size(char *line, int i)
{
    int len = 0;

    if (line[i] == '\'' || line[i] == '"')
    {
        len = word_size2(line, i, len);
        return (len);
    }
    else if ((line[i] == '<' && line[i + 1] == '<')
          || (line[i] == '>' && line[i + 1] == '>'))
        return (2);
    else if (line[i] == '|' || line[i] == '<' || line[i] == '>')
        return (1);
    while (line[i] && line[i] != ' ' && line[i] != '|' 
        && line[i] != '<' && line[i] != '>')
    {
        len++;
        i++;
    }
    return (len);
}

int	open_quote(char *line, int stop)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (i < stop)
	{
		if (line[i] == '\'')
		{
			count++;
			while (++i < stop && line[i] != '\'')
				;
		}
		else if (line[i] == '"')
		{
			count++;
			while (++i < stop && line[i] != '"')
				;
		}
		if (line[i] == '\'' || line[i] == '"')
			count++;
		i++;
	}
	return (count % 2);
}


///////LYRIS

// char *add_word(char *line, int size, int i, bool *quoted)
// {
//     char *word;
//     char quote; 
	
// 	quote = 0;
//     if (line[i] == '\'' || line[i] == '"')
//     {
//         quote = line[i]; // quote devient soit ' soit "
//         *quoted = true;
//         size -= 2;
//     }
//     if (size < 0)
//         size = 0;

//     word = malloc(sizeof(char) * (size + 1));
//     if (!word)
//         return NULL;
//     word = cpyline(line, size, i, word, quote);
//     return word;
// }

// // static char	*cpyline2(char *line, int t, int i, char *tab)
// // {
// // 	tab[t++] = line[i++];
// //     if(line[i])
// // 	{
// //         tab[t++] = line[i++];
// // 	}
// // 	return (tab);
// // }


// char *cpyline(char *line, int size, int i, char *tab, char quote)
// {
//     int t = 0;

//     if (quote)
//     {
//         i++;
//         while (line[i] && line[i] != quote && t < size)
//             tab[t++] = line[i++];
//         if (line[i] == quote)
//             i++; 
//     }
//     else if ((line[i] == '<' && line[i + 1] == '<') || (line[i] == '>' && line[i + 1] == '>'))
//     {
//         tab[t++] = line[i++];
//         tab[t++] = line[i++];
//     }
//     else if (line[i] == '|' || line[i] == '<' || line[i] == '>')
//         tab[t++] = line[i++];
//     else
//     {
//         while (line[i] && line[i] != ' ' && t < size)
//             tab[t++] = line[i++];
//     }
//     tab[t] = '\0';
//     return tab;
// }
