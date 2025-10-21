/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/26 15:49:17 by kyan              #+#    #+#             */
/*   Updated: 2025/08/13 18:01:51 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	find_chr(char c, char const *set)
{
	int	i;

	i = 0;
	while (set[i])
	{
		if (set[i] == c)
			return (1);
		i++;
	}
	return (0);
}

char	*ft_strtrim(char const *str, char const *set)
{
	char	*snew;
	size_t	len;
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	if (!str)
		return (NULL);
	len = ft_strlen(str);
	while (str[i] != '\0' && find_chr(str[i], set))
		i++;
	while (find_chr(str[len - 1], set))
		len--;
	if (i >= len)
		return (ft_strdup(""));
	snew = malloc(sizeof(char) * (len - i + 1));
	if (!snew)
		return (NULL);
	while (i <= len - 1)
		snew[j++] = str[i++];
	snew[j] = '\0';
	return (snew);
}
