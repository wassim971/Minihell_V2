#include "minishell.h"

int	check_invalid(char *line)
{
	int	i;

	i = 0;
	while (line[i] != '\0')
	{
		if (line[i] == '\'')
		{
			i++;
			while (line[i] != '\'' && line[i] != '\0')
				i++;
		}
		else if (line[i] == '"')
		{
			i++;
			while (line[i] != '"' && line[i] != '\0')
				i++;
		}
		else if (line[i] == ';')
			return (true);
		if (line[i] != '\0')
			i++;
	}
	return (false);
}

static bool pipe_start(char *line)
{
    int i;
    
    i = 0;
    while (line[i] == ' ' || line[i] == '\t')
        i++;
    if (line[i] == '|')
    {
        write(2, "ERROR SYNTAX: pipe en debut\n", 28);
        return (true);
    }
    return (false);
}

bool	open_pipe(char *line)
{
	int	i;

	i = 0;
	if (!line)
		return (false);
	if(pipe_start(line) == true)
        return(true);
	while (line[i] != '\0')
	{
		if (line[i] == '|')
		{
			i++;
			while (line[i] == ' ' || line[i] == '\t')
				i++;
			if (line[i] == '\0')
			{
				write(2, "ERROR SYNTAX : open pipe\n", 26);
				return (true);
			}
		}
		else
			i++;
	}
	return (false);
}
