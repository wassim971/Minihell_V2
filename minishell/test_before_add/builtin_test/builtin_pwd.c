#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // Pour getcwd()

#define SUCCESS 0
#define ERROR 1

int	buildin_pwd(char **envp)
{
	char	*cwd;

	cwd = malloc(sizeof(char));
	if (!cwd)
		return (ERROR);
	cwd = getcwd(NULL, 0);
	if (!cwd)
	{
		perror("getcwd");
		return (ERROR);
	}
	printf("%s\n", cwd);
	free(cwd);
	return (SUCCESS);
}

/*int	main(int ac, char **av, char **envp)
{
	buildin_pwd(envp);
	return (0);
}*/
