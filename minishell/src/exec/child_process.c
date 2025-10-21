#include "minishell.h"

// static void	child_close_fd(t_pipe *pipe) // YUZU
// {
// 	if (pipe->pipefd[0] >= 0)
// 		close(pipe->pipefd[0]);
// 	if (pipe->pipefd[1] >= 0)
// 		close(pipe->pipefd[1]);
// 	if (pipe->instd >= 0)
// 		close(pipe->instd);
// 	if (pipe->outstd >= 0)
// 		close(pipe->outstd);
// }

// static bool	setup_child_pipes(t_pipe *pipe) // Yuzu factory
// {
// 	if (pipe->instd >= 0)
// 	{
// 		if (dup2(pipe->instd, STDIN_FILENO) == -1)
// 			return (perror("dup2 instd"), false);
// 		close(pipe->instd);
// 	}
// 	else if (pipe->pipe_transfer >= 0)
// 	{
// 		if (dup2(pipe->pipe_transfer, STDIN_FILENO) == -1)
// 			return (perror("dup2 prev pipe"), false);
// 	}
// 	if (pipe->outstd >= 0)
// 	{
// 		if (dup2(pipe->outstd, STDOUT_FILENO) == -1)
// 			return (perror("dup2 outstd"), false);
// 		close(pipe->outstd);
// 	}
// 	else if (pipe->next && pipe->pipefd[1] >= 0)
// 	{
// 		if (dup2(pipe->pipefd[1], STDOUT_FILENO) == -1)
// 			return (perror("dup2 next pipe"), false);
// 	}
// 	child_close_fd(pipe);
// 	return (true);
// }

void	close_fd_if_valid(int *fd)
{
	if (*fd >= 0)
	{
		close(*fd);
		*fd = -1;
	}
}
void	child_close_fd(t_pipe *pipe)
{
	if (!pipe)
		return ;
	close_fd_if_valid(&pipe->pipefd[0]);
	close_fd_if_valid(&pipe->pipefd[1]);
	close_fd_if_valid(&pipe->instd);
	close_fd_if_valid(&pipe->outstd);
	close_fd_if_valid(&pipe->pipe_transfert);
}

// static bool	dup_in_fd(t_data *data, t_pipe *pipe)
// {
// 	(void)data;
// 	if (pipe->instd >= 0)
// 	{
// 		if (dup2(pipe->instd, STDIN_FILENO) == -1)
// 			return (perror("dup2 instd"), false);
// 		if (pipe->instd != STDIN_FILENO)
// 			close(pipe->instd);
// 	}
// 	else if (pipe->pipe_transfert >= 0 && pipe != data->pipes)
// 	{
// 		if (dup2(pipe->pipe_transfert, STDIN_FILENO) == -1)
// 			return (perror("dup2 prev pipe"), false);
// 		if (pipe->pipe_transfert != STDIN_FILENO)
// 			close(pipe->pipe_transfert);
// 	}
// 	return (true);
// }

static bool	dup_out_fd(t_pipe *pipe)
{
	if (pipe->outstd >= 0)
	{
		if (dup2(pipe->outstd, STDOUT_FILENO) == -1)
			return (perror("dup2 outstd"), false);
		if (pipe->outstd != STDOUT_FILENO)
			close(pipe->outstd);
	}
	else if (pipe->next && pipe->pipefd[1] >= 0)
	{
		if (dup2(pipe->pipefd[1], STDOUT_FILENO) == -1)
			return (perror("dup2 next pipe"), false);
		if (pipe->pipefd[1] != STDOUT_FILENO)
			close(pipe->pipefd[1]);
	}
	return (true);
}

static bool	dup_in_fd(t_data *data, t_pipe *pipe)
{
	(void)data;
	if (pipe->instd >= 0)
	{
		if (dup2(pipe->instd, STDIN_FILENO) == -1)
			return (perror("dup2 instd"), false);
		if (pipe->instd != STDIN_FILENO)
			close(pipe->instd);
	}
	else if (pipe->pipe_transfert >= 0)
	{
		if (dup2(pipe->pipe_transfert, STDIN_FILENO) == -1)
			return (perror("dup2 prev pipe"), false);
		if (pipe->pipe_transfert != STDIN_FILENO)
			close(pipe->pipe_transfert);
	}
	return (true);
}

// bool	setup_child_pipes(t_data *data, t_pipe *pipe)
// {
// 	if (!pipe)
// 		return (false);
// 	if (!dup_in_fd(data, pipe))
// 		return (false);
// 	if (!dup_out_fd(pipe))
// 		return (false);
// 	if (!setup_child_pipes(data, pipe))
// 	{
// 		perror("setup pipes failed");
// 		free_all(data, 1);
// 	}
// 	child_close_fd(pipe);
// 	return (true);
// }

// void	child_process(t_data *data, t_pipe *pipe)
// {
// 	char	*cmd_path;
// 	char	**envp;

// 	cmd_path = NULL;
// 	if (pipe->skip_cmd)
// 	{
// 		free_all(data, 1);
// 		return ;
// 	}
// 	if (!setup_child_pipes(data, pipe))
// 		free_all(data, 1);
// 	if (is_builtin(pipe->cmd[0]))
// 		launch_builtin(data, pipe);
// 	else
// 	{
// 		cmd_path = get_cmd_path(data, pipe->cmd[0]);
// 		envp = lst_to_arr(data->env);
// 		if (!cmd_path || !envp)
// 			free_all(data, 127);
// 		if (execve(cmd_path, pipe->cmd, envp) == -1)
// 			perror(cmd_path);
// 		free(cmd_path);
// 		free_tab(envp);
// 	}
// 	free_all(data, 127);
// }

// bool	setup_child_pipes(t_data *data, t_pipe *pipe)
// {
// 	if (!pipe)
// 		return (false);
// 	if (!dup_in_fd(data, pipe))
// 		return (false);
// 	if (!dup_out_fd(pipe))
// 		return (false); // ✅ Supprimé l'appel récursif qui causait l'infini
// 	child_close_fd(pipe);
// 	return (true);
// }

// void	child_process(t_data *data, t_pipe *pipe)
// {
// 	char	*cmd_path;
// 	char	**envp;

// 	cmd_path = NULL;
// 	if (pipe->skip_cmd)
// 	{
// 		free_all(data, 1);
// 		return ;
// 	}
// 	if (!setup_child_pipes(data, pipe))
// 		free_all(data, 1);
// 	if (is_builtin(pipe->cmd[0]))
// 		launch_builtin(data, pipe);
// 	else
// 	{
// 		cmd_path = get_cmd_path(data, pipe->cmd[0]);
// 		envp = lst_to_arr(data->env);
// 		if (!cmd_path || !envp)
// 			free_all(data, 127);
// 		if (execve(cmd_path, pipe->cmd, envp) == -1)
// 			perror(cmd_path);
// 		free(cmd_path);
// 		free_tab(envp);
// 	}
// 	free_all(data, 127);
// }

bool	setup_child_pipes(t_data *data, t_pipe *pipe)
{
	if (!pipe)
		return (false);
	if (!dup_in_fd(data, pipe))
		return (false);
	if (!dup_out_fd(pipe))
		return (false); // ✅ Supprimé l'appel récursif qui causait l'infini
	child_close_fd(pipe);
	return (true);
}

void	child_process(t_data *data, t_pipe *pipe)
{
	char	*cmd_path;
	char	**envp;

	cmd_path = NULL;
	if (pipe->skip_cmd || !pipe->cmd || !pipe->cmd[0])
	{
		free_all(data, 1);
		return ;
	}
	if (!setup_child_pipes(data, pipe))
		free_all(data, 1);
	if (is_builtin(pipe->cmd[0]))
		launch_builtin(data, pipe);
	else
	{
		cmd_path = get_cmd_path(data, pipe->cmd[0]);
		envp = lst_to_arr(data->env);
		if (!cmd_path || !envp)
			free_all(data, 127);
		if (execve(cmd_path, pipe->cmd, envp) == -1)
			perror(cmd_path);
		free(cmd_path);
		free_tab(envp);
	}
	free_all(data, 127);
}
