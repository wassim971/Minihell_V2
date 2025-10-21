/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kyan <kyan@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/30 15:19:15 by kyan              #+#    #+#             */
/*   Updated: 2025/08/13 15:55:25 by kyan             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_chr(long nb)
{
	size_t	i;

	i = 0;
	if (nb < 0)
	{
		nb = nb * (-1);
		i = 1;
	}
	if (nb == 0)
		i = 1;
	while (nb > 0)
	{
		nb = (nb / 10);
		i++;
	}
	return (i);
}

char	*ft_itoa(int n)
{
	char	*str;
	long	nb;
	size_t	len;
	size_t	space;

	nb = (long)n;
	len = count_chr(nb);
	str = malloc(sizeof(char) * (len + 1));
	if (!str)
		return (NULL);
	space = 0;
	if (n < 0)
	{
		str[0] = '-';
		nb = nb * (-1);
		space = 1;
	}
	str[len] = '\0';
	while (len > space)
	{
		str[len - 1] = nb % 10 + '0';
		nb = nb / 10;
		len--;
	}
	return (str);
}
