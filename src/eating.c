/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/19 09:24:59 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/25 15:56:32 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"
/*
int	ft_eating_mute(t_philo *p, t_master *m, pthread_mutex_t	*eat_count)
{
	int	i;
	int	count;

	i = 0;
	count = m->nb;
	pthread_mutex_lock(p->eat_count);
	if (p)
	{
		p->nb_eat++;
	}
	if (m)
	{
		while (i < m->nb)
		{
		//	printf("check_eat_3\n");
			if (m->tab_p[i].nb_eat >= m->max_eat)
				count--;
			else
				return (0);
			i++;
		}
		if (!count)
		return (1);
	}
	pthread_mutex_unlock(m->tab_p->eat_count);

	return (0);
}*/

void	ft_eating(t_philo *philo)
{
	//printf("temp miam = %d nb eat = %d\n", philo->time_eat, philo->nb_eat);
	//printf("temp miam = %d nb eat = %d\n", philo->time_eat, philo->nb_eat);
	ft_print_philo(philo, 1);
	usleep(philo->time_eat * 1000);
	pthread_mutex_lock(philo->eat_count);
	philo->nb_eat++;
	pthread_mutex_unlock(philo->eat_count);
}