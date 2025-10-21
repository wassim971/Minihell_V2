#include "minishell.h"

static int	export_malloc_error(char *key_name, char *value, const char *msg)
{
	perror(msg);
	free(key_name);
	free(value);
	return (ERROR);
}

static int	create_or_update_var(t_env **env, char *key, char *value)
{
	if (search_in_env(key, value, *env) == UNEXIST)
		create_var(key, value, env);
	else
		free(key);
	return (SUCCESS);
}

static int    handle_single_export(t_env **env, char *arg)
{
    char    *key_name;
    char    *value;

    if (check_char_var(arg, '=') == ERROR)
    {
        printf("export: '%s': not a valid identifier\n", arg);
        return (SUCCESS);
    }
    key_name = get_key(arg);
    if (!key_name)
        return (ERROR);
    value = get_value(arg);
    if (ft_strchr(arg, '=') && !value)
    {
        value = ft_strdup("");
        if (!value)
			return (export_malloc_error(key_name, NULL,
                    "malloc failed for value"));
    }
    create_or_update_var(env, key_name, value);
    return (SUCCESS);
}

int    builtin_export(t_env **env, char **args)
{
    int    i;

    i = 1;
    if (!args || !args[i])
    {
        print_env(env);
        return (SUCCESS);
    }
    while (args[i])
    {
        if (handle_single_export(env, args[i]) == ERROR)
            return (ERROR);
        i++;
    }
    return (SUCCESS);
}

