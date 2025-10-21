/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_env.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 12:21:33 by kyan              #+#    #+#             */
/*   Updated: 2025/09/06 12:21:34 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	builtin_env(t_env *env)
{
	t_env	*tmp;

	if (!env)
		return (0); // rien a afficher
	tmp = env;
	while (tmp)
	{
		if (tmp->key && tmp->value)
		{
			printf("%s=", tmp->key);
			if (tmp->value)
				printf("%s", tmp->value);
			printf("\n");
		}
		tmp = tmp->next;
	}
	return (SUCCESS);
}
