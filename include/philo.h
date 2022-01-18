/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:18 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/10 12:35:03 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>
# include <pthread.h>

typedef struct s_philo
{
	int				time_eat;
	int				time_die;
	int				time_sleep;
	int				eating;
	pthread_t		thread;
}				t_philo;

typedef	struct s_fork
{
	pthread_mutex_t	fork;
}				t_fork;


typedef struct s_master
{
	t_philo	*tab_p;
	t_fork	*tab_f;
}				t_master;

int	ft_atoi_philo(const char *str);

#endif