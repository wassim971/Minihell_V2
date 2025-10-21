/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/23 11:07:27 by kyan              #+#    #+#             */
/*   Updated: 2025/08/13 18:20:36 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	cpy(char *sub, char const *str, unsigned int start, size_t len)
{
	size_t	i;

	i = 0;
	while (i < len)
	{
		sub[i] = str[start + i];
		i++;
	}
	sub[i] = '\0';
}

char	*ft_substr(const char *str, unsigned int start, size_t len)
{
	char	*sub;

	if (!str)
		return (NULL);
	if (start >= ft_strlen(str))
	{
		sub = malloc(1);
		if (!sub)
			return (NULL);
		return (sub[0] = '\0', sub);
	}
	if (start + len > ft_strlen(str))
		len = ft_strlen(str) - start;
	sub = malloc(sizeof(char) * (len + 1));
	if (!sub)
		return (NULL);
	cpy(sub, str, start, len);
	return (sub);
}
