/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirection.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wbaali <wbaali@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 15:24:37 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/21 03:46:02 by wbaali           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	valid_next(t_token *tmp)
{
	if (!tmp || ft_strcmp(tmp->word, ">") == 0 || ft_strcmp(tmp->word,
			">>") == 0 || ft_strcmp(tmp->word, ">>") == 0
		|| ft_strcmp(tmp->word, "<<") == 0 || ft_strcmp(tmp->word, "<") == 0)
		return (false);
	if (tmp->type != ARG)
		return (false);
	if (tmp->word && (tmp->word[0] == '\n' || tmp->word[0] == '|'))
		return (false);
	return (true);
}

int	open_fd(t_data *data, t_token *token) // etapes qui vient apres le tri
{
	t_token *tmp;
	int fd;

	fd = -2;
	tmp = token;
	if (valid_next(tmp->next) == false) // verif valide arg for REDIr
	{
		write(2, "ERROR SYNTAX : unexpected token\n", 33);
		return (-1);
	}
	if (token->type == INPUT)
		fd = open(token->next->word, O_RDONLY, 0644);
	else if (token->type == HEREDOC)
		fd = here_doc(data, token->next->quoted, token->next->word);
	else if (token->type == APPEND)
		fd = open(token->next->word, O_CREAT | O_WRONLY | O_APPEND, 0644);
	else if (token->type == TRUNC)
		fd = open(token->next->word, O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (token->type != HEREDOC && fd < 0)
	{
		perror(token->next->word);
		return (-1);
	}
	return (fd);
}

bool	redir_infile(t_data *data, t_token *token, t_pipe *pipes)
{
	if (pipes->instd >= 0)
		close(pipes->instd);
	pipes->instd = open_fd(data, token);
	if (pipes->instd == -1)
	{
		pipes->skip_cmd = true;
		return (false);
	}
	return (true);
}
bool	redir_outfile(t_data *data, t_token *token, t_pipe *pipes)
{
	if (pipes->outstd >= 0)
		close(pipes->outstd);
	pipes->outstd = open_fd(data, token);
	if (pipes->outstd == -1)
	{
		pipes->skip_cmd = true;
		return (false);
	}
	return (true);
}

bool	redir_std(t_data *data, t_token *token, t_pipe *pipes)
{
	if (token->type == INPUT || token->type == HEREDOC)
	{
		if (redir_infile(data, token, pipes) == false)
		{
			pipes->skip_cmd = true;
			// pas sur car doit qd mm lancer la cmd valide
			return (false);
		}
	}
	else if (token->type == APPEND || token->type == TRUNC)
	{
		if (redir_outfile(data, token, pipes) == false)
		{
			pipes->skip_cmd = true;
			return (false);
		}
	}
	return (true);
}
// 	n’effectues pas les dup2 avant l’exécution de la commande: doit se faire avant execve() ou avant l’exécution du builtin.
// 	if (pipes->instd >= 0)
// 	dup2(pipes->instd, STDIN_FILENO);
// if (pipes->outstd >= 0)
// 	dup2(pipes->outstd, STDOUT_FILENO);
// 	if (!pipes->skip_cmd)
// {
// 	if (pipes->instd >= 0)
// 	{
// 		dup2(pipes->instd, STDIN_FILENO);
// 		close(pipes->instd);
// 	}
// 	if (pipes->outstd >= 0)
// 	{
// 		dup2(pipes->outstd, STDOUT_FILENO);
// 		close(pipes->outstd);
// 	}
// 	exec_cmd(...);
// }
