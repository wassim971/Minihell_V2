/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_line.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: helene <helene@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/25 15:31:35 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/09 16:23:00 by helene           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	check_single(char *line, int single, int i)
{
	while (line[i] != '\0')
	{
		if (line[i] == '\\' && (line[i + 1] == '\'' || line[i + 1] == '"'))
			i = i + 2;
		else if (line[i] == '"')
		{
			i++;
			while (line[i] != '\0' && line[i] != '"')
				i++;
		}
		else if (line[i] == '\'')
		{
			single++;
			i++;
			while (line[i] != '\0' && line[i] != '\'')
				i++;
			if (line[i] == '\'')
				single++;
		}
		if (line[i] != '\0')
			i++;
	}
	return (single);
}

int	check_double(char *line, int double_quote, int i)
{
	while (line[i] != '\0')
	{
		if (line[i] == '\\' && (line[i + 1] == '\'' || line[i + 1] == '"'))
			i = i + 2;
		if (line[i] == '\'')
		{
			i++;
			while (line[i] != '\0' && line[i] != '\'')
				i++;
		}
		else if (line[i] == '"')
		{
			double_quote++;
			i++;
			while (line[i] != '\0' && line[i] != '"')
				i++;
			if (line[i] == '"')
				double_quote++;
		}
		if (line[i] != '\0')
			i++;
	}
	return (double_quote);
}

static char	*check_line2(char *line)
{
	int		i;
	int		single_quote;
	int		double_quote;

	i = 0;
	single_quote = 0;
	double_quote = 0;
	single_quote = check_single(line, single_quote, i);
	double_quote = check_double(line, double_quote, i);
	if (single_quote % 2 == 1 || double_quote % 2 == 1)
	{
		print_error("ERROR SYNTAX : open quote\n");
		return (NULL);
	}
	else if (check_invalid(line) == true || open_pipe(line) == true)
	{
		print_error("ERROR SYNTAX\n");
		return (NULL);
	}
	return (line);
}

char	*check_line(char *line, t_data *data)
{
	char	*new;

	if(!check_line2(line))
		return(NULL);
	new = is_expand(line, data->env); // pour changer les expands
	if (!new)
		return(NULL);
	return (new);
}

// int	main(int ac, char **av)
// {
// 	printf("1: ");
// 	check_line(av[1]);
// printf("2: ");
// check_line("yeee\"eee\"eee");
// printf("3: ");
// check_line("hiii\'heyeeey");
// printf("4: ");
// check_line("woo\"ooodd");
// printf("5: ");
// check_line("noooo\"heee\'fff\"dd \'naa"); // n est pas cense fonctionner
// printf("6: ");
// check_line("whaaa\'aaaaa\"aa\'aa\"aaat");
//}