/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_time.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajami <ajami@student.s19.be>               +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/18 18:39:49 by ajami             #+#    #+#             */
/*   Updated: 2025/10/27 18:05:34 by ajami            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t	get_time(void)
{
	struct timeval	current_time;

	gettimeofday(&current_time, NULL);
	return ((current_time.tv_sec * 1000 + current_time.tv_usec / 1000));
}

void	ft_usleep(size_t nb)
{
	size_t	start;

	if (nb == 0)
		return ;
	start = get_time();
	while (get_time() - start < nb)
		usleep(500);
}

void	safe_print(t_philo *philo, char *msg)
{
	size_t	time;

	time = get_time() - philo->start_time;
	pthread_mutex_lock(philo->dead_lock);
	if (*(philo->dead_flag))
	{
		pthread_mutex_unlock(philo->dead_lock);
		return ;
	}
	pthread_mutex_unlock(philo->dead_lock);
	pthread_mutex_lock(philo->write_lock);
	printf("%zu %d %s\n", time, philo->id, msg);
	pthread_mutex_unlock(philo->write_lock);
}

int	check_meal(t_philo *philo)
{
	int	meals;

	pthread_mutex_lock(philo->meal_lock);
	meals = philo->meals_eaten;
	pthread_mutex_unlock(philo->meal_lock);
	if (philo->program->max_meal != -1 && meals >= philo->program->max_meal)
		return (1);
	return (0);
}

int	check_philo_death(t_program *program, int i)
{
	size_t	time;
	size_t	last_meal;

	time = get_time();
	pthread_mutex_lock(&program->meal_lock);
	last_meal = program->philos[i].last_meal;
	pthread_mutex_unlock(&program->meal_lock);
	if ((time - last_meal) >= program->philos[i].ttd)
	{
		pthread_mutex_lock(&program->dead_lock);
		program->dead_flag = 1;
		pthread_mutex_unlock(&program->dead_lock);
		pthread_mutex_lock(&program->write_lock);
		time = time - program->philos[i].start_time;
		printf("%zu %d died\n", time, program->philos[i].id);
		pthread_mutex_unlock(&program->write_lock);
		return (1);
	}
	return (0);
}
