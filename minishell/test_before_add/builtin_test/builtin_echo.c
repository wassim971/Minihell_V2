#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SUCCESS 0
#define ERROR 1

#define EXIST 0
#define UNEXIST 1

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

/*---------_libft_----------*/
// t_type	check_cmd(t_tok *token)
// {
// 	if (ft_strcmp(token->word, "cd") == 0)
// 		return (BLT);
// 	if (ft_strcmp(token->word, "echo") == 0)
// 		return (BLT);
// 	if (ft_strcmp(token->word, "pwd") == 0)
// 		return (BLT);
// 	if (ft_strcmp(token->word, "export") == 0)
// 		return (BLT);
// 	if (ft_strcmp(token->word, "unset") == 0)
// 		return (BLT);
// 	if (ft_strcmp(token->word, "env") == 0)
// 		return (BLT);
// 	if (ft_strcmp(token->word, "exit") == 0)
// 		return (BLT);
// 	return (CMD);
// }

t_tok	*new_token(char *word)
{
	t_tok	*tok;

	tok = malloc(sizeof(t_tok));
	tok->word = strdup(word);
	tok->type = 0;
	tok->next = NULL;
	return (tok);
}
bool	check_option(t_tok *token, char c)
{
	char	*str;
	int		i;

	i = 1;
	str = token->word;
	if (str[0] != '-' || str[1] == '\0')
		return (false);
	while (str[i] != '\0')
	{
		if (str[i] != 'n')
			return (false);
		i++;
	}
	return (true);
}

void	builtin_echo(t_tok *token)
{
	t_tok	*tmp;
	bool	newline;

	newline = true;
	tmp = token->next;
	// on commence direct au 2e token car on sait que le 1er c'est echo
	while (check_option(tmp, 'n') == true)
	{
		if (tmp->next == NULL)
			return ;
		tmp = tmp->next;
	}
	while (tmp)
	{
		printf("%s", tmp->word);
		if (tmp->next)
			printf(" ");
		tmp = tmp->next;
	}
	if (newline)
		printf("\n");
}

void	free_token(t_tok **token)
{
	t_tok	*tmp;
	t_tok	*next;

	if (!token || !(*token))
		return ;
	tmp = *token;
	while (tmp)
	{
		next = tmp->next;
		if (tmp->word)
			free(tmp->word);
		free(tmp);
		tmp = next;
	}
	*token = NULL;
}
int	main(void)
{
	t_tok	*echo;
	t_tok	*echo2;
	t_tok	*echo3;

	// echo hello world
	echo = new_token("echo");
	echo->next = new_token("hello");
	echo->next->next = new_token("world");
	printf("Test 1: echo hello world\n");
	builtin_echo(echo);
	free_token(&echo);
	// echo -n hello
	echo2 = new_token("echo");
	echo2->next = new_token("-n");
	echo2->next->next = new_token("hello");
	printf("Test 2: echo -n hello\n");
	builtin_echo(echo2);
	free_token(&echo2);
	// echo -n -n bonjour
	echo3 = new_token("echo");
	echo3->next = new_token("-n");
	echo3->next->next = new_token("-n");
	echo3->next->next->next = new_token("bonjour");
	printf("Test 3: echo -n -n bonjour\n");
	builtin_echo(echo3);
	free_token(&echo3);
	return (0);
}
