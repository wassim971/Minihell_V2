#include "minishell.h"

static void	sigquit_handler(int sig)
{
	(void)sig; // ne rien faire → ignore SIGQUIT
}

/*
 * set_signals_shell :
 * Active la gestion des signaux quand le shell attend une commande.
 * - SIGINT (Ctrl+C) : affiche une nouvelle ligne + réaffiche le prompt.
 * - SIGQUIT (Ctrl+\) : ignoré.
 */

void	set_signals_shell(void)
{
	signal(SIGINT, sigint_handler);
	signal(SIGQUIT, sigquit_handler);
}

void	set_signals_parent(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}
/*
 * set_signals_parent :
 * Le parent ignore les signaux pendant qu’un enfant s’exécute.
 * Cela empêche le shell de se fermer si l’utilisateur tape Ctrl+C.
 *
 * Pendant que ton shell attend que le child termine (dans wait_all()),
 * le parent ignore Ctrl+C et Ctrl+\, pour ne pas mourir avec le fils.
 * Dès que l’enfant se termine,
	on réactive set_signals_shell() pour revenir au comportement normal.
 */

void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL);  // Ctrl-C
	signal(SIGQUIT, SIG_DFL); // Ctrl-backslash
}
