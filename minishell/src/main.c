/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hjiang <hjiang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/16 13:37:28 by kyan              #+#    #+#             */
/*   Updated: 2025/10/20 18:52:54 by hjiang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int			g_exit_status = 0;

static bool	update_shlvl(t_data *data)
{
	t_env	*tmp;
	int		level;

	tmp = data->env;
	while (tmp)
	{
		if (ft_strncmp(tmp->key, "SHLVL", 6) == 0)
		{
			level = ft_atoi(tmp->value) + 1;
			free(tmp->value);
			tmp->value = ft_itoa(level);
			if (!tmp->value)
			{
				g_exit_status = 1;
				free(data);
				return (false);
			}
			return (true);
		}
		tmp = tmp->next;
	}
	// if (!update_shlvl2(data)) retirer pcq shlvl existe deja
	//     return (false);
	return (true);
}

// static bool	is_empty_line(char *line)
// {
// 	int	i;

// 	i = 0;
// 	while (line[i] && (line[i] == 32 || line[i] == 9))
// 		i++;
// 	if (line[i] == '\0')
// 		return (true);
// 	return (false);
// }
// static void clean_up(t_data *data)
// {
// 	t_pipe	*tmp;

// 	tmp = data->pipes;
// 	while (tmp)
// 	{
// 		// Fermer les FDs si ouverts
// 		if (tmp->pipefd[0] >= 0)
// 		{
// 			close(tmp->pipefd[0]);
// 			tmp->pipefd[0] = -1;
// 		}
// 		if (tmp->pipefd[1] >= 0)
// 		{
// 			close(tmp->pipefd[1]);
// 			tmp->pipefd[1] = -1;
// 		}
// 		if (tmp->instd >= 0)
// 		{
// 			close(tmp->instd);
// 			tmp->instd = -1;
// 		}
// 		if (tmp->outstd >= 0)
// 		{
// 			close(tmp->outstd);
// 			tmp->outstd = -1;
// 		}
// 		tmp = tmp->next;
// 	}
// 	if (data->token)
// 		free_token(data->token);
// 	if (data->pipes)
// 		free_pipes(data->pipes);
// }
// creer un free_data pour les lignes pour les perror et exit(1)
static bool	parsing_exec(char *line, t_data *data)
{
	int		i;
	char	**lines;

	i = 0;
	lines = ft_split(line, '\n'); // ou une fonction similaire
	if (!lines)
		return (false);
	data->lines = lines;
	free(line);
	i = 0;
	while (lines[i])
	{
		if (lines[i][0] != '\0')
		{
			if (!parsing(lines[i], data) || !exec(data))
			{
				i++;
				continue ; // on continue même si parsing ou exec échoue
			}
		}
		i++;
	}
	free_tab(data->lines);
	return (true);
}

static int	what_a(int ac, char **av)
{
	(void)ac;
	(void)av;
	if (!isatty(STDOUT_FILENO))
	{
		write(STDERR_FILENO, "Have mercy on us, please\n", 26);
		return (1);
	}
	return (0);
}

static void	shell_loop(t_data *data)
{
	char	*line;

	// data->o_stdin = dup(STDIN_FILENO);
	// if (data->o_stdin < 0)
	// {
	// 	perror("dup");
	// 	exit(1);
	// }
	while (1)
	{
		line = readline("minihell> ");
		if (!line) // pour crtl+d
		{
			printf("exit\n");
			free_all(data, 0); // free data et env
			exit(0);
		}
		if (line[0] == '\0')
		{
			free(line);
			continue ;
		}
		add_history(line);
		parsing_exec(line, data);
		// clean_up(data);
	}
}

int	main(int ac, char **av, char **envp)
{
	t_data	*data;
	bool	empty_env;

	(void)ac;
	(void)av;
	if (what_a(ac, av))
		return (1);
	data = malloc(sizeof(t_data));
	if (!data)
		return (ERROR);
	init_datasig(data);
	empty_env = false;
	if (envp[0] == NULL)
		empty_env = true;
	data->env = get_env(data, envp);
	if (!data->env && empty_env == false)
	{
		perror("");
		return (ERROR);
	}
	if (update_shlvl(data) == false)
		return (ERROR); // free data dans update_shlvl
	shell_loop(data);   // quels sont les infos a envoyer pour la suite
	rl_clear_history(); // effacer l historique de commande
	return (0);
}
// pdt le test, j'ai eu un access denied, a retravailler plus tard
