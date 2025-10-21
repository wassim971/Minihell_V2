/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wbaali <wbaali@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 14:02:10 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/21 04:24:21 by wbaali           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	heredoc_signal(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	exit(130);
}
static void	exit_child(int fd, char *line, int code)
{
	if (line)
		free(line);
	if (fd >= 0)
		close(fd);
	exit(code);
}

int	heredoc_child(t_data *data, int fd, char *delim, bool quoted)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (!line)
			exit_child(fd, NULL, 0);
		if (ft_strcmp(delim, line) == 0)
			exit_child(fd, line, 0);
		if (quoted == false)
		{
			line = is_expand(line, data->env);
			if (!line)
				exit_child(fd, NULL, 1);
		}
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	close(fd);
	exit(0);
}

int	heredoc_handle(t_data *data, int fd, char *delim, bool quoted)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid < 0)
	{
		close(fd);
		return (-1);
	}
	if (pid == 0)
	{
		signal(SIGINT, heredoc_signal);
		signal(SIGQUIT, SIG_IGN);
		heredoc_child(data, fd, delim, quoted);
	}
	close(fd);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	return (status);
}

int	here_doc(t_data *data, bool quoted, char *delim)
{
	int	fd;
	int	status;

	fd = open(".heredoc.tmp", O_CREAT | O_WRONLY | O_TRUNC, 0644);
	if (fd < 0)
		return (-1);
	status = heredoc_handle(data, fd, delim, quoted);
	if (status != 0) // si status != 0 erreur dans l enfant
	{
		unlink(".heredoc.tmp");
		init_signals();
		return (-1);
	}
	fd = open(".heredoc.tmp", O_RDONLY);
	if (fd >= 0)
		unlink(".heredoc.tmp");
	init_signals();
	return (fd);
}

// On ne doit pas exécuter le pipeline/commande après le heredoc.
// On retourne simplement au prompt.
// On nettoie .heredoc.tmp et on ne passe pas de fd à la suite.