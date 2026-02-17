/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajami <ajami@student.s19.be>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 00:47:09 by ajami             #+#    #+#             */
/*   Updated: 2025/10/24 13:12:41 by ajami            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_isdigit(int c)
{
	if (c >= 48 && c <= 57)
		return (1);
	else
		return (0);
}

int	ft_atoi(const char *str)
{
	int		i;
	int		sign;
	long	result;

	i = 0;
	sign = 1;
	result = 0;
	while ((str[i] >= 9 && str[i] <= 13) || str[i] == 32)
		i++;
	if (str[i] == 43 || str[i] == 45)
		if (str[i++] == 45)
			sign *= -1;
	if (sign == -1)
		return (printf("Please use only positive numbers\n"), -1);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (printf("Please use only numbers\n"), -1);
		if (result > 2147483648)
			return (printf("this one is too big\n"), -1);
		result *= 10;
		result += str[i++] - '0';
	}
	return (result * sign);
}

int	ft_strlen(const char *str)
{
	int	i;

	i = 0;
	while (*str)
	{
		str++;
		i++;
	}
	return (i);
}

void	*ft_memset(void *ptr, int c, size_t n)
{
	unsigned char	*p;
	unsigned char	cc;

	p = (unsigned char *)ptr;
	cc = (char)c;
	while (n-- > 0)
	{
		*p++ = cc;
	}
	return (ptr);
}
