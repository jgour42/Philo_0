/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 11:52:12 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/21 19:25:26 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_check_eat(t_master *m)
{
	int	i;
	int	count;

	i = 0;
	//printf("check_eat_1\n");
	count = m->nb;
	//printf("****-------***\nTEST\n**-------*****\n");
	//printf("\nmain   = %p\nthread = %p\n\n", m->tab_p->eat_count, m->tab_p[0].eat_count);

	//printf("MUTEX MAIN = %p\n\n\n*******\n\n", &m->eat_count);
	
	pthread_mutex_lock(m->tab_p->eat_count);
	while (i < m->nb)
	{

	//	printf("check_eat_3\n");
		if (m->tab_p[i].nb_eat >= m->max_eat)
			count--;
		else
			return (0);
		i++;
	}
	pthread_mutex_unlock(m->tab_p->eat_count);
	if (!count)
		return (1);
	//printf("check_eat_5\n");
	return (0);
}
