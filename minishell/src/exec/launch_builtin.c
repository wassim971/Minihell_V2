/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launch_builtin.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wbaali <wbaali@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:37:13 by kyan              #+#    #+#             */
/*   Updated: 2025/10/21 03:00:41 by wbaali           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

bool	is_builtin(char *cmd)
{
	if (!cmd)
		return (false);
	if (!ft_strcmp("cd", cmd) || !ft_strcmp("echo", cmd) || !ft_strcmp("env",
			cmd) || !ft_strcmp("exit", cmd) || !ft_strcmp("export", cmd)
		|| !ft_strcmp("pwd", cmd) || !ft_strcmp("unset", cmd))
		return (true);
	return (false);
}

// static void exec_builtin(t_data *data, t_pipe *pipe)
// {
// 	if (!ft_strcmp("cd", pipe->cmd[0]))
// 		data->exit_code = builtin_cd(data, pipe->cmd);
// 	else if (!ft_strcmp("echo", pipe->cmd[0]))
// 		data->exit_code = builtin_echo(pipe);
// 	else if (!ft_strcmp("env", pipe->cmd[0]))
// 		data->exit_code = builtin_env(data->env);
// 	else if (!ft_strcmp("export", pipe->cmd[0]))
// 		data->exit_code = builtin_export(&(data->env), pipe->cmd);
// 	else if (!ft_strcmp("pwd", pipe->cmd[0]))
// 		data->exit_code = builtin_pwd();
// 	else if (!ft_strcmp("unset", pipe->cmd[0]))
// 		data->exit_code = builtin_unset(&(data->env), pipe->cmd);
// 	else if (!ft_strcmp("exit", pipe->cmd[0]))
// 	{
// 		if (pipe->outstd >= 0)
// 		{
// 			dup2(pipe->pipefd[1], pipe->outstd);
// 			close(pipe->pipefd[1]);
// 		}
// 		builtin_exit(data, pipe->cmd);
// 	}
// }

static void	exec_builtin(t_data *data, t_pipe *pipe)
{
	if (!ft_strcmp("cd", pipe->cmd[0]))
		data->exit_code = builtin_cd(data, pipe->cmd);
	else if (!ft_strcmp("echo", pipe->cmd[0]))
		data->exit_code = builtin_echo(pipe);
	else if (!ft_strcmp("env", pipe->cmd[0]))
		data->exit_code = builtin_env(data->env);
	else if (!ft_strcmp("export", pipe->cmd[0]))
		data->exit_code = builtin_export(&(data->env), pipe->cmd);
	else if (!ft_strcmp("pwd", pipe->cmd[0]))
		data->exit_code = builtin_pwd();
	else if (!ft_strcmp("unset", pipe->cmd[0]))
		data->exit_code = builtin_unset(&(data->env), pipe->cmd);
	else if (!ft_strcmp("exit", pipe->cmd[0]))
		builtin_exit(data, pipe->cmd);
}

bool	launch_builtin(t_data *data, t_pipe *pipe)
{
	int	save_outstd;

	save_outstd = -1;
	if (pipe->outstd >= 0)
	{
		save_outstd = dup(1);
		dup2(pipe->outstd, 1);
		close(pipe->outstd);
	}
	exec_builtin(data, pipe);
	if (pipe->outstd >= 0)
	{
		dup2(save_outstd, 1);
		close(save_outstd);
	}
	return (true);
}
