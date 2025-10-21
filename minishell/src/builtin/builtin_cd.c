#include "minishell.h"

static void    update_oldpwd(t_env *env)
{
    char    *old_pwd;
    char    *key;

    old_pwd = get_env_value(env, "PWD");
    if (!old_pwd)
        return ;
    key = ft_strdup("OLDPWD");
    if (!key)
    {
        perror("malloc failed");
        return ;
    }
    if (search_in_env(key, ft_strdup(old_pwd), env) == UNEXIST)
        create_var(key, ft_strdup(old_pwd), &env);
    // else
    // {
    //     free(old_pwd);
    //     free(key);
    // }
}
static void    update_pwd(t_env *env)
{
    char    cwd[PATH_MAX];
    char    *new_pwd;
    char    *key;

    if (!getcwd(cwd, PATH_MAX))
    {
        perror("cd: getcwd");
        return ;
    }
    key = ft_strdup("PWD");
    new_pwd = ft_strdup(cwd);
    if (!key || !new_pwd)
    {
        perror("malloc failed");
        free(key);
        free(new_pwd);
        return ;
    }
    if (search_in_env(key, new_pwd, env) == UNEXIST)
        create_var(key, new_pwd, &env);
    else
        free(key);
}

int	builtin_cd(t_data *data, char **args)
{
	int		ret;
	char	*target;

	if (!args[1]) // pas d'argument → HOME
    {
        target = get_env_value(data->env, "HOME");
        if (!target)
        {
            print_error("bash : cd: HOME not set\n");
            return (ERROR);
        }
        ret = chdir(target);
    }
    else
        ret = chdir(args[1]);
    if (ret == -1)
    {
        perror("cd");
        return (ERROR);
    }
    update_oldpwd(data->env);
    update_pwd(data->env);
    return (SUCCESS);
}
