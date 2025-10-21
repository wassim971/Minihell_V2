/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/02 11:01:36 by kyan              #+#    #+#             */
/*   Updated: 2025/08/14 16:18:07 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(const char *s, char (*f)(unsigned int, char))
{
	char	*snew;
	size_t	i;

	i = 0;
	if (!s || !f)
		return (NULL);
	snew = malloc((sizeof(char)) * (ft_strlen(s) + 1));
	if (!snew)
		return (NULL);
	while (s[i] && i < ft_strlen(s))
	{
		snew[i] = (*f)(i, s[i]);
		i++;
	}
	snew[i] = '\0';
	return (snew);
}
