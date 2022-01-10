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
	pthread_mutex_t	fork;
	pthread_t		thread;
	struct s_philo	*tab;
}				t_philo;

int	ft_atoi_philo(const char *str);

#endif