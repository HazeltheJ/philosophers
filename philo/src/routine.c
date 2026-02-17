/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajami <ajami@student.s19.be>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 10:30:13 by ajami             #+#    #+#             */
/*   Updated: 2025/10/27 18:06:46 by ajami            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*check_dead(void *arg)
{
	t_program	*program;
	int			i;

	program = (t_program *)arg;
	while (1)
	{
		i = 0;
		while (i < program->nb_philos)
		{
			if (check_philo_death(program, i))
				return (NULL);
			i++;
		}
		if (check_meal(program->philos) == 1)
			break ;
		usleep(500 * program->nb_philos);
	}
	return (NULL);
}

static void	time_to_eat(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->r_fork);
		safe_print(philo, "has taken a fork");
		pthread_mutex_lock(philo->l_fork);
		safe_print(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->l_fork);
		safe_print(philo, "has taken a fork");
		pthread_mutex_lock(philo->r_fork);
		safe_print(philo, "has taken a fork");
	}
	safe_print(philo, "is eating");
	pthread_mutex_lock(philo->meal_lock);
	philo->last_meal = get_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(philo->meal_lock);
	ft_usleep(philo->tte);
	pthread_mutex_unlock(philo->r_fork);
	pthread_mutex_unlock(philo->l_fork);
	return ;
}

static void	time_to_sleep(t_philo *philo)
{
	safe_print(philo, "is sleeping");
	ft_usleep(philo->tts);
}

static void	time_to_think(t_philo *philo)
{
	safe_print(philo, "is thinking");
}

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->program->nb_philos <= 1)
	{
		return (safe_print(philo, "has taken a fork"), NULL);
		ft_usleep(philo->ttd);
	}
	while (1)
	{
		pthread_mutex_lock(philo->dead_lock);
		if (*(philo->dead_flag) == 1)
		{
			pthread_mutex_unlock(philo->dead_lock);
			return (NULL);
		}
		pthread_mutex_unlock(philo->dead_lock);
		if (check_meal(philo) == 1)
			break ;
		time_to_eat(philo);
		time_to_sleep(philo);
		time_to_think(philo);
		usleep(1000);
	}
	return (NULL);
}
