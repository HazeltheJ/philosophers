/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chassani <chassani@student.s19.be>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/26 01:32:22 by ajami             #+#    #+#             */
/*   Updated: 2025/10/22 19:01:44 by chassani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_program	t_program;
typedef struct s_philo
{
	pthread_t				thread;
	int						id;
	size_t					ttd;
	size_t					tte;
	size_t					tts;
	size_t					last_meal;
	size_t					start_time;
	int						meals_eaten;
	int						eating;
	pthread_mutex_t			*r_fork;
	pthread_mutex_t			*l_fork;
	pthread_mutex_t			*write_lock;
	pthread_mutex_t			*dead_lock;
	pthread_mutex_t			*meal_lock;
	int						*dead_flag;
	t_program				*program;
}							t_philo;

typedef struct s_program
{
	pthread_t				monitoring;
	int						nb_philos;
	int						dead_flag;
	int						max_meal;
	pthread_mutex_t			*forks;
	pthread_mutex_t			write_lock;
	pthread_mutex_t			dead_lock;
	pthread_mutex_t			meal_lock;
	t_philo					*philos;
}							t_program;

int							ft_atoi(const char *str);
int							ft_strlen(const char *str);
void						*ft_memset(void *ptr, int c, size_t n);
int							init_t(char **av, t_program *program, int ac);
void						init_mutex(t_program *program);
size_t						get_time(void);
void						ft_usleep(size_t nb);
void						safe_print(t_philo *philo, char *msg);
void						*routine(void *arg);
void						*check_dead(void *arg);
int							check_meal(t_philo *philo);
void						clean_struct(t_program *program);
int							check_philo_death(t_program *program, int i);

#endif