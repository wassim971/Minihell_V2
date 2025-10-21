/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_echo.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 12:20:42 by kyan              #+#    #+#             */
/*   Updated: 2025/09/06 12:20:43 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static bool	check_option(char *str, char c)
{
	int		i;

	i = 1;
	if (!str || str[0] != '-' || str[1] == '\0')
		return (false);
	while (str[i])
	{
		if (str[i] != c)
			return (false);
		i++;
	}
	return (true);
}

int	builtin_echo(t_pipe *pipe)
{
	int i;
	bool	newline;

	i = 1;
	newline = true;
	while (pipe->cmd[i] && check_option(pipe->cmd[i], 'n') == true)
    {
        newline = false;
        i++;
    }
	while (pipe->cmd[i])
    {
        printf("%s", pipe->cmd[i]);
        if (pipe->cmd[i + 1])
            printf(" ");
        i++;
	}
	if (newline)
		printf("\n");
	return (SUCCESS);
}

// void	free_token(t_tok **token)
// {
// 	t_tok	*tmp;
// 	t_tok	*next;

// 	if (!token || !(*token))
// 		return ;
// 	tmp = *token;
// 	while (tmp)
// 	{
// 		next = tmp->next;
// 		if (tmp->word)
// 			free(tmp->word);
// 		free(tmp);
// 		tmp = next;
// 	}
// 	*token = NULL;
// }

// int	main(void)
// {
// 	t_tok	*echo;
// 	t_tok	*echo2;
// 	t_tok	*echo3;

// 	// echo hello world
// 	echo = new_token("echo");
// 	echo->next = new_token("hello");
// 	echo->next->next = new_token("world");
// 	printf("Test 1: echo hello world\n");
// 	builtin_echo(echo);
// 	free_token(&echo); // -> a mettre dans le main pour no leak
// }
