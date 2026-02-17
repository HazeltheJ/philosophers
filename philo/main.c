/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajami <ajami@student.s19.be>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 01:25:41 by ajami             #+#    #+#             */
/*   Updated: 2025/10/24 13:17:20 by ajami            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int ac, char **av)
{
	t_program	t1;

	if (ac != 6 && ac != 5)
		return (printf("Error wrong args!\n"), 1);
	ft_memset(&t1, 0, sizeof(t_program));
	if (init_t(av, &t1, ac))
	{
		free(t1.forks);
		free(t1.philos);
		return (1);
	}
	init_mutex(&t1);
	clean_struct(&t1);
	return (0);
}
