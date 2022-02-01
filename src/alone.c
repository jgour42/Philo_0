/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alone.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/02/01 09:20:05 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 09:31:26 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_alone(void *d)
{	
	t_philo	*p;

	p = (t_philo *) d;
	pthread_mutex_lock(p->start);
	pthread_mutex_unlock(p->start);
	p->launch_time = ft_reset_time();
	pthread_mutex_lock(p->la_eat);
	p->last_eat = p->launch_time;
	pthread_mutex_unlock(p->la_eat);	
	pthread_mutex_lock(p->fork_1);
	ft_print_philo(p, 4);
	usleep(p->time_die * 1000);
	pthread_mutex_unlock(p->fork_1);
	return (0);
}
