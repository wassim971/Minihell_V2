/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hjiang <hjiang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 17:00:07 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/20 14:50:23 by hjiang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	parsing(char *line, t_data *data)
{
	char	*new;
	t_token	*token;
	t_pipe	*pipes;

	new = check_line(line, data); // changement  d expand
	if (new == NULL)
	{
		free(line);
		write(1, "fail init new\n", 15);
		return (0);
	}
	token = NULL;
	token = init_token(new);
	if (!token)
		return (0);
	assign_type(token, data);
	data->token = token;
	pipes = init_pipes(data, token);
	if (!pipes)
		return (0);
	data->pipes = pipes;
	return (1);
}
