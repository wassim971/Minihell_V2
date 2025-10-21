#include "minishell.h"

void	parent_process(t_data *data, t_pipe *pipe)
{
	(void)data;
	if (!pipe)
		return ;
	if (pipe->pipefd[0] >= 0 && pipe->skip_cmd == false && pipe->next)
		pipe->next->pipe_transfert = pipe->pipefd[0];
	else
		close_fd_if_valid(&pipe->pipefd[0]);
	close_fd_if_valid(&pipe->pipefd[1]);
	close_fd_if_valid(&pipe->instd);
	close_fd_if_valid(&pipe->outstd);
	close_fd_if_valid(&pipe->pipe_transfert);
}

// void	parent_process(t_data *data, t_pipe *pipe)
// {
// 	(void)data;

// 	if (pipe->pipefd[0] >= 0 && pipe->skip_cmd == false)
// 		pipe->next->pipe_transfert = pipe->pipefd[0];
// 	else
// 		close(pipe->pipefd[0]);
// 	if (pipe->instd >= 0)
// 		close(pipe->instd);
// 	if (pipe->outstd >= 0)
// 		close(pipe->outstd);
// 	if (pipe->pipefd[1] >= 0)
// 		close(pipe->pipefd[1]);
// 	// if (pipe->pipe_transfert >= 0)
// 	// {
//     //     close(pipe->pipe_transfert);
// 	// 	pipe->pipe_transfert = -1;
// 	// }
// }

// avec votre parent_process, mes testes ne fonctionnent pas
// du coup j'ai laissé en brouillon juste en bas la 1er ver. qui fonctionne pour le coup/

// void	parent_process(t_data *data, t_pipe *pipe) //Yuzu
// {
// 	(void)data;

// 	if (pipe->pipefd[0] >= 0)
// 	{
// 		close(pipe->pipefd[0]);
// 		pipe->pipefd[0] = -1;
// 	}
// 	if (pipe->pipefd[1] >= 0)
// 	{
// 		close(pipe->pipefd[1]);
// 		pipe->pipefd[1] = -1;
// 	}
// }

// void	parent_process(t_data *data, t_pipe *pipe) //Lyris
// {
// 	(void)data;

// 	if (pipe->pipefd[1] >= 0)
// 	{
// 		close(pipe->pipefd[1]);
// 		pipe->pipefd[1] = -1;
// 	}
// 	// if (pipe->prev && pipe->prev->pipefd[0] >= 0)
// 	// {
// 	// 	close(pipe->prev->pipefd[0]);
// 	// 	pipe->prev->pipefd[0] = -1;
// 	// }
// }

// fermeture des fd inutiles pour éviter les fuites par le parent
// Si une commande suivante existe, elle récupère ce pipe comme entrée.

bool	exec_cmd(t_data *data, t_pipe *pipe)
{
	pid_t	pid;

	if (!data || !pipe || !pipe->cmd)
	{
		print_error("bash : exec_cmd: no cmd to execute\n");
		return (false);
	}
	set_signals_parent(); // le parent ignore les signaux
	pid = fork();
	if (pid == -1)
	{
		perror("minishell: fork failed");
		free_all(data, 1);
		return (false);
	}
	if (pid == 0)
	{
		setup_child_signals();     // setup des signaux pour le child
		child_process(data, pipe); // lancer le child
		set_signals_shell();
	}
	pipe->pid = pid;
	parent_process(data, pipe); // fermer les fd inutiles
	return (true);
}

// static void	wait_all(t_data *data) // Yuzu
// {
// 	int status;
// 	int last_status;
// 	t_pipe *tmp;

// 	tmp = data->pipes;
// 	last_status = 0;
// 	while (tmp)
// 	{
// 		waitpid(tmp->pid, &status, 0);
// 		if (tmp->pid > 0)
// 		{
// 			// waitpid(tmp->pid, &status, 0);
// 			if (!tmp->next) // dernier de la pipeline
// 			{
// 				if (WIFEXITED(status))
// 					data->exit_code = WEXITSTATUS(status);
// 				else if (WIFSIGNALED(status))
// 				{
// 					last_status = 128 + WTERMSIG(status);
// 					if (WTERMSIG(status) == SIGQUIT)
// 						ft_putstr_fd("Quit (core dumped)\n", 2);
// 					else if (WTERMSIG(status) == SIGINT)
// 						ft_putchar_fd('\n', 2);
// 				}
// 			}
// 		}
// 		tmp = tmp->next;
// 	}
// 	data->exit_code = last_status;
// }

static void	wait_all(t_data *data)
{
	int		status;
	int		last_status;
	t_pipe	*tmp;

	tmp = data->pipes;
	last_status = 0;
	while (tmp)
	{
		if (tmp->pid > 0)
		{
			waitpid(tmp->pid, &status, 0);
			if (!tmp->next) // dernier de la pipeline
			{
				if (WIFEXITED(status))
					last_status = WEXITSTATUS(status);
				else if (WIFSIGNALED(status))
				{
					last_status = 128 + WTERMSIG(status);
					if (WTERMSIG(status) == SIGQUIT)
						ft_putstr_fd("Quit (core dumped)\n", 2);
					else if (WTERMSIG(status) == SIGINT)
						ft_putchar_fd('\n', 2);
				}
			}
		}
		tmp = tmp->next;
	}
	data->exit_code = last_status;
	g_exit_status = last_status; // ✅ Synchroniser les deux variables
}

// static void	wait_all(t_data *data) //Lyris
// {
// 	int		status;
// 	pid_t	pid;
// 	int		last_status;

// 	last_status = 0;
// 	while (1)
// 	{
// 		pid = waitpid(-1, &status, 0);
// 		if (pid == -1)
// 			break ;
// 		if (WIFEXITED(status))
// 			last_status = WEXITSTATUS(status);
// 		else if (WIFSIGNALED(status))
// 		{
// 			last_status = 128 + WTERMSIG(status);
// 			if (WTERMSIG(status) == SIGQUIT)
// 				ft_putstr_fd("Quit (core dumped)\n", 2);
// 			else if (WTERMSIG(status) == SIGINT)
// 				ft_putchar_fd('\n', 2);
// 		}
// 	}
// 	data->exit_code = last_status;
// }

bool	exec(t_data *data)
{
	t_pipe	*tmp;

	tmp = data->pipes;
	if (tmp && tmp->skip_cmd == false && tmp->next == NULL && tmp->cmd[0]
		&& is_builtin(tmp->cmd[0]))
		return (launch_builtin(data, tmp));
	if (!tmp->next)
	{
		if (!exec_cmd(data, tmp))
			return (false);
		wait_all(data);
		set_signals_shell();
		return (true);
	}
	while (tmp)
	{
		if (tmp->next && pipe(tmp->pipefd) == -1)
			return (perror("pipe"), false);
		if (!exec_cmd(data, tmp))
			return (false);
		tmp = tmp->next;
	}
	wait_all(data);
	set_signals_shell();
	return (true);
}
