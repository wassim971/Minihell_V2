/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/06 12:19:06 by kyan              #+#    #+#             */
/*   Updated: 2025/09/06 12:19:08 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static long long	ft_convert_digits(const char *str, int sign, size_t *i)
{
	long long	result;

	result = 0;
	while (ft_isdigit2(str[*i]))
	{
		if (result > (LLONG_MAX - (str[*i] - '0')) / 10)
		// protection contre l'overflow
		{
			if (sign == 1)
				return (LLONG_MAX);
			else
				return (LLONG_MIN);
		}
		result = (result * 10) + (str[*i] - '0');
		*i = *i + 1;
	}
	return (result);
}

static long long	ft_atol(const char *str)
{
	size_t		i;
	int			sign;
	long long	result;

	i = 0;
	sign = 1;
	result = 0;
	if (!str)
		return (LLONG_MAX);
	while (ft_isspace(str[i]))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	if (!ft_isdigit2(str[i]))
		return (LLONG_MAX);
	result = ft_convert_digits(str, sign, &i);
	if (str[i] != '\0')
		return (LLONG_MAX);
	return (result * sign);
}

void    builtin_exit(t_data *data, char **args)
{
    long long    ret;
    int            err;

    err = 0;
    write(1, "exit\n", 5);
    if (args[1])
    {
        ret = ft_atol(args[1]);
        if (err)
        {
            print_error("bash : exit: numeric argument required\n");
            free_all(data, 2);
        }
        if (args[2])
        {
            print_error("bash : exit: too many arguments\n");
            data->exit_code = 1;
            return ;
        }
        free_all(data, (unsigned char)ret);
    }
    else
        free_all(data, data->exit_code);
}

// int	main(int i, char **av)
// {
// 	builtin_exit(i, av, 0);
// 	return (0);
// }
