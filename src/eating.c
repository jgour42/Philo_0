/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/19 09:24:59 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 09:33:07 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_eating(t_philo *philo)
{
	ft_print_philo(philo, 1);
	usleep(philo->time_eat * 1000);
	pthread_mutex_lock(philo->eat_count);
	philo->nb_eat++;
	pthread_mutex_lock(philo->la_eat);
	philo->last_eat = ft_reset_time();
	pthread_mutex_unlock(philo->la_eat);
	pthread_mutex_unlock(philo->eat_count);

	pthread_mutex_unlock(philo->fork_1);
	pthread_mutex_unlock(philo->fork_2);
	usleep(150);
}
