#include "minishell.h"

void	free_token(t_token *token)
{
	t_token	*tmp;
	t_token	*cur;

	if (!token)
		return ;
	cur = token;
	while (cur)
	{
		tmp = cur->next;
		if (cur->word)
			free(cur->word);
		free(cur);
		cur = tmp;
	}
	token = NULL;
}

void	free_pipes(t_pipe *pipes)
{
	t_pipe	*tmp;
	t_pipe	*cur;

	if (!pipes)
		return ;
	cur = pipes;
	while (cur)
	{
		tmp = cur->next;
		if (cur->cmd)
			free_tab(cur->cmd);
		if (cur->path)
			free_tab(cur->path);
		if (cur->instd >= 0)
			close(pipes->instd);
		if (cur->outstd >= 0)
			close(pipes->outstd);
		free(cur);
		cur = tmp;
	}
	pipes = NULL;
}

void	free_all(t_data *data, int g_exit_status)
// dans le shlvl_loop pour ctrl+d
{
	if (!data)
		exit(g_exit_status);
	if (data->lines)
	{
		free_tab(data->lines);
		data->lines = NULL;
	}
	if (data->env)
		free_env(&data->env);
	if (data->token)
		free_token(data->token);
	if (data->pipes)
		free_pipes(data->pipes);
	free(data);
	rl_clear_history();
	exit(g_exit_status);
}

// Valeurs de retour et leur signification d'exit

// En C (et en shell), les codes de sortie suivent cette convention :

// Code	Signification
// 0	✅ Succès — tout s’est bien passé
// 1	❌ Erreur générale
// 2	Mauvaise utilisation des arguments
// 126	Commande trouvée mais non exécutable
// 127	Commande introuvable
// 130	Ctrl+C (interruption)

// IMPORTANT: PENSER A FERMER LES FD DES FILE.TXT A LA FIN