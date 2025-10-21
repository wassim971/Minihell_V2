/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wbaali <wbaali@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 11:26:22 by kyan              #+#    #+#             */
/*   Updated: 2025/10/21 02:53:07 by wbaali           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*find_path_from_env(t_data *data)
{
	t_env	*tmp;

	tmp = data->env;
	while (tmp)
	{
		if ((ft_strcmp(tmp->key, "PATH") == 0))
			return (&(tmp->value[0]));
		tmp = tmp->next;
	}
	return (NULL);
}

static char	*cmd_not_found(char *cmd)
{
	write(2, cmd, ft_strlen(cmd));
	write(2, " : command not found\n", 21);
	return (NULL);
}

char	**get_paths(t_data *data)
{
	char	*path;
	char	**env_path;

	path = find_path_from_env(data); // on a la valeur de PATH
	if (!path)
		return (NULL);
	env_path = ft_split(path, ':'); // on split la valeur de PATH
	if (!env_path)
		return (NULL);
	return (env_path);
}
static char	*if_valid_access(char **paths, char *cmd_name)
{
	int		i;
	char	*cmd_path;

	cmd_path = NULL;
	if (cmd_name[0] == '/' || (cmd_name[0] == '.' && cmd_name[1] == '/'))
	{
		if (access(cmd_name, X_OK) == 0)
			return (ft_strdup(cmd_name));
		else
			return (NULL);
	}
	i = 0;
	while (paths[i])
	{
		cmd_path = ft_strjoin3(paths[i], "/", cmd_name);
		if (!cmd_path)
		{
			perror("malloc"); // or create a error msg function
			return (NULL);
		}
		if (access(cmd_path, X_OK) == 0)
		{
			return (cmd_path);
		}
		free(cmd_path);
		i++;
	}
	return (NULL);
}

char	*get_cmd_path(t_data *data, char *cmd_name)
{
	char	**env_paths;
	char	*cmd;
	char	*cmd_path;

	cmd = NULL;
	if (!cmd_name)
		return (NULL);
	env_paths = get_paths(data);
	if (env_paths)
	{
		cmd = ft_strjoin("/", cmd_name);
		if (!cmd)
		{
			free_tab(env_paths);
			return (NULL);
		}
	}
	cmd_path = if_valid_access(env_paths, cmd_name);
	if (!cmd_path)
		cmd_not_found(cmd_name);
	free(cmd);
	free_tab(env_paths);
	return (cmd_path);
}
