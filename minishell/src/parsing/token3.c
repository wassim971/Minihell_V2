/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hjiang <hjiang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 13:57:01 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/20 18:56:55 by hjiang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

t_type	search_exec(t_token *token, char **paths)
{
	char	*full_path;
	int		i;

	i = 0;
	while (paths[i])
	{
		full_path = ft_strjoin3(paths[i], "/", token->word);
		if (access(full_path, X_OK) == 0)
		{
			free(full_path);
			free_tab(paths);
			return (CMD);
		}
		free(full_path);
		i++;
	}
	free_tab(paths);
	return (SKIP);
}

t_type	test_exec(t_env *env, t_token *token)
{
	t_env	*tmp;
	char	**paths;
	t_type	result;

	tmp = env;
	while (tmp && ft_strncmp(tmp->key, "PATH", 5) != 0)
		tmp = tmp->next;
	if (!tmp || !tmp->value)
		return (SKIP);
	paths = ft_split(tmp->value, ':');
	if (!paths)
		return (SKIP);
	result = search_exec(token, paths);
	return (result);
}

void	assign_type(t_token *token, t_data *data)
{
	(void)data;
	while (token)
	{
		if (!token->word)
			token->type = SKIP;
		else if (token->word[0] == '>' || token->word[0] == '<')
			token->type = REDIR;
		else if (token->prev == NULL)
			token->type = CMD;
		else if (token->word[0] == '|')
			token->type = OPE;
		else if (token->prev->type == INPUT || token->prev->type == HEREDOC
			|| token->prev->type == TRUNC || token->prev->type == APPEND)
			token->type = ARG;
		else if (token->prev->type == OPE)
			token->type = CMD;
		else if (token->prev->type == CMD || token->prev->type == BLT)
			token->type = ARG;
		else
			// if (token->prev->type == ARG) assigner par defaut ARG aux cas non gere
			token->type = ARG;
		if (token->type == CMD || token->type == REDIR)
			token->type = check_cmd(token);
		// if (token->type == CMD) //je ne gere pas les cmd invalid
		// 	token->type = test_exec(data->env, token);
		token = token->next;
	}
}

t_type	check_cmd(t_token *token)
{
	if (!token || !token->word) // protection
		return (SKIP);
	if (token->type == CMD && ft_strcmp(token->word, "cd") == 0)
		return (BLT);
	else if (token->type == CMD && ft_strcmp(token->word, "echo") == 0)
		return (BLT);
	else if (token->type == CMD && ft_strcmp(token->word, "pwd") == 0)
		return (BLT);
	else if (token->type == CMD && ft_strcmp(token->word, "export") == 0)
		return (BLT);
	else if (token->type == CMD && ft_strcmp(token->word, "unset") == 0)
		return (BLT);
	else if (token->type == CMD && ft_strcmp(token->word, "env") == 0)
		return (BLT);
	else if (token->type == CMD && ft_strcmp(token->word, "exit") == 0)
		return (BLT);
	else if (token->type == REDIR && ft_strcmp(token->word, "<") == 0)
		return (INPUT);
	else if (token->type == REDIR && ft_strcmp(token->word, ">") == 0)
		return (TRUNC);
	else if (token->type == REDIR && ft_strcmp(token->word, "<<") == 0)
		return (HEREDOC);
	else if (token->type == REDIR && ft_strcmp(token->word, ">>") == 0)
		return (APPEND);
	return (token->type);
}
