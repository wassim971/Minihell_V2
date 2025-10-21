#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

void	setup_execution_signals(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL); // Ctrl-C
	signal(SIGQUIT, SIG_DFL); // Ctrl-backslash
}

void	setup_parent_signals(void)
{
	signal(SIGINT, handle_parent_signal);
	signal(SIGQUIT, handle_parent_signal);
}

void	handle_parent_signal(int sig)
{
	if (sig == SIGINT)
		write(1, "\n", 1);
	else if (sig == SIGQUIT)
		write(1, "Quit\n", 5);
}