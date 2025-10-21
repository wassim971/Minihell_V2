/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wbaali <wbaali@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 16:09:00 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/21 04:22:48 by wbaali           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

// bool	add_cmd(t_data *data, t_pipe *pipes, t_token *tmp, int size)
// {
// 	int	i;

// 	i = 0;
// 	while (tmp && ft_strcmp(tmp->word, "|") != 0 && i < size)
// 	{
// 		if (tmp->type == APPEND || tmp->type == HEREDOC || tmp->type == TRUNC
// 			|| tmp->type == INPUT) // pour sauter les redir et file
// 		{
//             redir_std(data, tmp, pipes);
//             if (tmp->next)
//                 tmp = tmp->next->next;
//             else
//                 break ;
//             continue ;
//         }
// 		pipes->cmd[i] = ft_strdup(tmp->word);
// 		if (!pipes->cmd[i])
// 			return(free_cmd_on_error(pipes, i));
// 		tmp = tmp->next;
// 		i++;
// 	}
// 	pipes->cmd[i] = NULL;
// 	return (true);
// }

// bool	add_cmd(t_data *data, t_pipe *pipes, t_token *tmp, int size)
// {
// 	int	i;

// 	i = 0;
// 	while (tmp && ft_strcmp(tmp->word, "|") != 0 && i < size)
// 	{
// 		if (tmp->type == APPEND || tmp->type == HEREDOC || tmp->type == TRUNC
// 			|| tmp->type == INPUT)
// 		{
// 			redir_std(data, tmp, pipes);
// 			if (tmp->next)
// 				tmp = tmp->next->next;
// 			else
// 			{
// 				pipes->skip_cmd = true; // redirection incomplète
// 				tmp = NULL;
// 			}
// 		}
// 		else
// 		{
// 			pipes->cmd[i] = ft_strdup(tmp->word);
// 			if (!pipes->cmd[i])
// 				return (free_cmd_on_error(pipes, i));
// 			tmp = tmp->next;
// 			i++;
// 		}
// 	}
// 	pipes->cmd[i] = NULL;
// 	return (true);
// }

bool	add_cmd(t_data *data, t_pipe *pipes, t_token *tmp, int size)
{
	int	i;

	i = 0;
	(void)size; // On ne l'utilise plus comme condition de boucle
	while (tmp && ft_strcmp(tmp->word, "|") != 0) // ✅ Enlevez "&& i < size"
	{
		if (tmp->type == APPEND || tmp->type == HEREDOC || tmp->type == TRUNC
			|| tmp->type == INPUT)
		{
			if (!redir_std(data, tmp, pipes)) // ✅ Vérifier le retour
			{
				pipes->skip_cmd = true;
			}
			if (tmp->next && tmp->next->next)
				tmp = tmp->next->next; // Sauter REDIR + FILE
			else if (tmp->next)
			{
				pipes->skip_cmd = true; // Redirection sans fichier
				tmp = tmp->next;
			}
			else
				break ; // Fin de la liste
		}
		else
		{
			pipes->cmd[i] = ft_strdup(tmp->word);
			if (!pipes->cmd[i])
				return (free_cmd_on_error(pipes, i));
			tmp = tmp->next;
			i++;
		}
	}
	pipes->cmd[i] = NULL;
	return (true);
}

static t_pipe	*new_pipe(void)
{
	t_pipe	*pipe;

	pipe = malloc(sizeof(t_pipe));
	if (!pipe)
		return (NULL);
	pipe->cmd = NULL;
	pipe->path = NULL;
	pipe->skip_cmd = false;
	pipe->instd = -1;
	pipe->outstd = -1;
	pipe->pipefd[0] = -1;
	pipe->pipefd[1] = -1;
	pipe->pipe_transfert = -1;
	pipe->next = NULL;
	pipe->prev = NULL;
	return (pipe);
}

bool	add_pipe(t_data *data, t_token *token, int size, t_pipe **pipes)
{
	t_pipe	*node;

	if (!token)
		return (false);
	node = new_pipe();
	if (!node)
		return (false);
	size = size - count_redir(token);
	if (size < 0)
		size = 0;
	node->cmd = ft_calloc(size + 1, sizeof(char *));
	if (!node->cmd || !add_cmd(data, node, token, size))
	{
		if (node->cmd)
			free(node->cmd);
		free(node);
		return (false);
	}
	add_pipe2(pipes, node);
	return (true);
}

void	add_pipe2(t_pipe **pipes, t_pipe *node)
{
	if (!(*pipes))
	{
		*pipes = node;
		node->prev = NULL;
	}
	else
	{
		node->prev = last_pipe(*pipes);
		node->prev->next = node;
	}
}

// t_pipe	*init_pipes(t_data *data, t_token *token)
// {
// 	int		word;
// 	t_pipe	*pipes;
// 	t_token	*tmp;
// 	t_token	*start;

// 	pipes = NULL;
// 	tmp = token;
// 	while (tmp)
// 	{
// 		start = tmp;
// 		word = 0;
// 		while (tmp && ft_strcmp(tmp->word, "|") != 0)
// 		{
// 			word++;
// 			tmp = tmp->next;
// 		}
// 		if (!add_pipe(data, start, word, &pipes))
// 		{
// 			free_pipes(pipes); // ou free all ?
// 			return (NULL);
// 		} // besoin de free
// 		if (tmp && ft_strcmp(tmp->word, "|") == 0)
// 			tmp = tmp->next; // sauter |
// 	}
// 	return (pipes);
// }

t_pipe	*init_pipes(t_data *data, t_token *token)
{
	int		word;
	int		redir_count;
	t_pipe	*pipes;
	t_token	*tmp;
	t_token	*start;

	pipes = NULL;
	tmp = token;
	while (tmp)
	{
		start = tmp;
		word = 0;
		while (tmp && ft_strcmp(tmp->word, "|") != 0)
		{
			word++;
			tmp = tmp->next;
		}
		redir_count = count_redir(start);
		word = word - (redir_count * 2);
		if (word < 0)
			word = 0;
		if (!add_pipe(data, start, word, &pipes))
		{
			free_pipes(pipes);
			return (NULL);
		}
		if (tmp && ft_strcmp(tmp->word, "|") == 0)
			tmp = tmp->next;
	}
	return (pipes);
}
