/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hjiang <hjiang@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/17 12:27:07 by hjiang            #+#    #+#             */
/*   Updated: 2025/10/20 18:28:07 by hjiang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	sigint_handler(int sig)
{
	(void)sig;
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	g_exit_status = 130; // code pour crtl+c
}

void	init_signals(void)
{
	g_exit_status = 0;               // why
	signal(SIGINT, &sigint_handler); // gerer ctrl+c
	signal(SIGQUIT, SIG_IGN);        // ignorer ctrl+slash
	signal(SIGTSTP, SIG_IGN);        // ignorer ctrl+z
}
// 128 est une valeur spéciale utilisée pour représenter une erreur causée par un signal.
// ctrl + c => 130 (128 +2)
// ctrl + \ => 131 (128 + 3)

// WORKING