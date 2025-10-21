/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hjiang <hjiang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 10:01:47 by kyan              #+#    #+#             */
/*   Updated: 2025/10/20 14:27:02 by hjiang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	free_env(t_env **envp)
{
	t_env	*tmp;
	t_env	*next;

	if (!envp || !(*envp))
		return ;
	tmp = *envp;
	while (tmp)
	{
		next = tmp->next;
		if (tmp->key)
			free(tmp->key);
		if (tmp->value)
			free(tmp->value);
		free(tmp);
		tmp = next;
	}
	*envp = NULL;
}

void	free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		if (tab[i])
			free(tab[i]);
		i++;
	}
	if (tab)
		free(tab);
}

bool	free_cmd_on_error(t_pipe *pipes, int i)
{
	while (i > 0)
	{
		i--;
		free(pipes->cmd[i]);
	}
	return (false);
}
