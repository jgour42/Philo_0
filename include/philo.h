/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:18 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 09:20:49 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>
# include <sys/time.h>

typedef struct s_fork
{
	pthread_mutex_t	fork;
}				t_fork;

typedef struct s_time
{
	struct timeval	now;
}				t_time;

typedef struct s_muted
{
	pthread_mutex_t	aff;
	pthread_mutex_t	eat_count;

}				t_muted;

typedef struct s_philo
{
	long int	last_eat;
	long int 		launch_time;
	int				status;
	int				time_eat;
	int				time_die;
	int				time_sleep;
	int				id;
	int				nb_eat;
	pthread_mutex_t	*fork_1;
	pthread_mutex_t	*fork_2;
	pthread_mutex_t	*aff;
	pthread_mutex_t	*eat_count;
	pthread_mutex_t	*end;
	pthread_mutex_t	*start;
	pthread_mutex_t	*la_eat;
	pthread_t		thread;
}				t_philo;

typedef struct s_master
{
	int				max_eat;
	int				nb;
	t_philo			*tab_p;
	t_fork			*tab_f;
	pthread_mutex_t	aff;
	pthread_mutex_t	eat_count;
	pthread_mutex_t	end;
	pthread_mutex_t	start;
	pthread_mutex_t	la_eat;
	//remplacer les pthread_mutex par :
	t_muted	muted;
}				t_master;

long	ft_atoi_philo(const char *str);
int	ft_check_alive(t_master *m);
int	ft_check_arg(int argc, char **argv);
int	ft_check_eat(t_master *m);
int	ft_check_end(t_philo *p);
int	ft_eating_mute(t_philo *p, t_master *m, pthread_mutex_t	*eat_count);
int	ft_init(int argc, char **argv, t_master *m);
int	ft_print_philo(t_philo *p, int i);
void	*ft_alone(void *d);
void	ft_eating(t_philo *philo);
void	ft_exit(t_master *m);
void	ft_exit_parsing(t_master *m, int c);
void	ft_lock_death(t_master *m, t_philo *p);
void	ft_sleeping(t_philo *philo);
void	ft_taking(t_philo *p);
void	ft_thinking(t_philo *philo);
void	*ft_enter_thread(void *d);
long int	ft_time(long int launch);
long int	ft_reset_time(void);

#endif