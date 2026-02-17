/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_philo.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chassani <chassani@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 14:20:04 by ajami             #+#    #+#             */
/*   Updated: 2025/10/22 18:52:28 by chassani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	make_malloc(char **av, t_program *program)
{
	if (ft_atoi(av[1]) <= 0)
		return (printf("No one at the tablev!!\n"), 1);
	else
		program->nb_philos = ft_atoi(av[1]);
	program->philos = malloc(sizeof(t_philo) * program->nb_philos);
	if (!program->philos)
		return (printf("Cannot malloc philo!\n"), 1);
	program->forks = malloc(sizeof(pthread_mutex_t) * program->nb_philos);
	if (!program->forks)
		return (printf("Cannot malloc the forks!\n"), 1);
	return (0);
}

static int	init_philo(char **av, t_program *program, int i)
{
	int	ttd;
	int	tte;
	int	tts;

	program->philos[i].id = i + 1;
	ttd = ft_atoi(av[2]);
	if (ttd < 0)
		return (1);
	program->philos[i].ttd = ttd;
	tte = ft_atoi(av[3]);
	if (tte < 0)
		return (1);
	program->philos[i].tte = tte;
	tts = ft_atoi(av[4]);
	if (tts < 0)
		return (1);
	program->philos[i].tts = tts;
	program->philos[i].meals_eaten = 0;
	program->philos[i].eating = 0;
	program->philos[i].last_meal = 0;
	program->philos[i].program = program;
	program->philos[i].dead_flag = &program->dead_flag;
	program->philos[i].meal_lock = &program->meal_lock;
	return (0);
}

int	init_t(char **av, t_program *program, int ac)
{
	int	i;

	if (make_malloc(av, program))
		return (1);
	i = 0;
	while (i < program->nb_philos)
	{
		if (init_philo(av, program, i))
			return (1);
		program->philos[i].l_fork = &program->forks[i];
		program->philos[i].r_fork = &program->forks[(i + 1)
			% program->nb_philos];
		i++;
	}
	program->max_meal = -1;
	if (ac == 6)
	{
		program->max_meal = ft_atoi(av[5]);
		if (program->max_meal < 0)
			return (1);
	}
	program->dead_flag = 0;
	return (0);
}

static void	create_t(t_program *program)
{
	int	i;

	i = 0;
	while (i < program->nb_philos)
	{
		program->philos[i].start_time = get_time();
		program->philos[i].last_meal = program->philos[i].start_time;
		program->philos[i].write_lock = &program->write_lock;
		program->philos[i].dead_lock = &program->dead_lock;
		i++;
	}
	i = 0;
	while (i < program->nb_philos)
	{
		pthread_create(&program->philos[i].thread, NULL, routine,
			&program->philos[i]);
		i++;
	}
	pthread_create(&program->monitoring, NULL, check_dead, program);
	pthread_join(program->monitoring, NULL);
	i = -1;
	while (++i < program->nb_philos)
		pthread_join(program->philos[i].thread, NULL);
}

void	init_mutex(t_program *program)
{
	int	i;

	i = 0;
	while (i < program->nb_philos)
	{
		pthread_mutex_init(&program->forks[i], NULL);
		i++;
	}
	pthread_mutex_init(&program->write_lock, NULL);
	pthread_mutex_init(&program->dead_lock, NULL);
	pthread_mutex_init(&program->meal_lock, NULL);
	create_t(program);
}
