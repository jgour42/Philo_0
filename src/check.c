/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 11:52:12 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/25 18:05:34 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_check_end(t_philo *p)
{
	int	res;

	res = 0;
	pthread_mutex_lock(p->end);
	if (p->status)
		res = 1;
	pthread_mutex_unlock(p->end);
	return (res);
}

int	ft_check_eat(t_master *m)
{
	int	i;
	int	count;

	i = 0;
	count = m->nb;
	//printf("****-------***\nTEST\n**-------*****\n");
	//printf("\nmain   = %p\nthread = %p\n\n", m->tab_p->eat_count, m->tab_p[0].eat_count);

	//printf("MUTEX MAIN = %p\n\n\n*******\n\n", &m->eat_count);
	
	//return (ft_eating_mute(NULL, m));
	pthread_mutex_lock(m->tab_p->eat_count);
	while (i < m->nb)
	{

	//	printf("check_eat_3\n");
		if (m->tab_p[i].nb_eat >= m->max_eat)
			count--;
		else
			i = m->nb;
			//return (0);
		i++;
	}
	pthread_mutex_unlock(m->tab_p->eat_count);
	if (!count)
		ft_exit(m);
	//printf("check_eat_5\n");
	return (0);
}
