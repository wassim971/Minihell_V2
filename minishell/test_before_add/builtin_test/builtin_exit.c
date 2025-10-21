#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

typedef enum e_type
{
	CMD,
	BLT, // expres pour ceux qui touche a env
	ARG,
	OPE,
	REDIR,
}					t_type;

typedef struct s_tok
{
	char			*word;
	t_type			type;
	struct s_tok	*next;
	struct s_tok	*prev;
}					t_tok;

// last_status = valeur de retour de la dernière commande ($?)

static int	ft_isspace(char c)
{
	if ((c >= '\t' && c <= '\r') || c == ' ')
		return (1);
	return (0);
}

static int	ft_isdigit2(char c)
{
	if (c >= '0' && c <= '9')
		return (1);
	return (0);
}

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

long long	ft_atol(const char *str)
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

int	builtin_exit(int ac, char **av, int last_status)
{
	long long	code;

	printf("exit\n");
	if (ac == 1)
		exit(last_status); // recuperer le signal
	code = ft_atol(av[1]);
	if (code == LLONG_MAX || code == LLONG_MIN)
	{
		fprintf(stderr, "bash: exit: %s: numeric argument required\n", av[1]);
		exit(255);
	}
	if (ac > 2)
	{
		fprintf(stderr, "bash: exit: too many arguments\n");
		return (1); // ne quitte pas
	}
	exit((unsigned char)code);
}

// int	main(int ac, char **av)
// {
// 	builtin_exit(ac, av, 0);
// 	return (0);
// }
