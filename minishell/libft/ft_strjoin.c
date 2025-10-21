/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/26 13:44:47 by kyan              #+#    #+#             */
/*   Updated: 2025/08/13 17:52:48 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(const char *s1, const char *s2)
{
	char	*snew;
	size_t	i;
	size_t	j;

	if (!s1 || !s2)
		return (NULL);
	snew = malloc((sizeof(char) * (ft_strlen(s1) + ft_strlen(s2) + 1)));
	if (!snew)
		return (NULL);
	i = 0;
	while (s1[i] != '\0')
	{
		snew[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j] != '\0')
	{
		snew[i + j] = s2[j];
		j++;
	}
	snew[i + j] = '\0';
	return (snew);
}
