/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 14:48:07 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/28 18:11:29 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_enter_thread(void *d)
{	
	t_philo	*p;

	p = (t_philo *) d;
	pthread_mutex_lock(p->start);
	pthread_mutex_unlock(p->start);
	p->launch_time = ft_reset_time();
	pthread_mutex_lock(p->la_eat);
	p->last_eat = p->launch_time;
	pthread_mutex_unlock(p->la_eat);
	if (p->id %2 == 0)
		usleep(50);
	while (1)
	{
		if (ft_check_end(p))
			return(0);
		ft_taking(p);
		if (ft_check_end(p))
		{
			pthread_mutex_unlock(p->fork_1);
			pthread_mutex_unlock(p->fork_2);
			return(0);
		}
		ft_eating(p);
		if (ft_check_end(p))
			return(0);
		ft_sleeping(p);
		if (ft_check_end(p))
			return(0);
		ft_thinking(p);
	}
	return (0);
}
