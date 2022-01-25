/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 09:06:56 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/25 18:12:54 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_exit(t_master *m)
{
	int	i;
	//printf("detach = %d\n", pthread_detach(m->tab_p[0].thread));
	//m->tab_p[0].thread = 0;
//	pthread_mutex_lock(&m->aff);
//	pthread_mutex_lock(&m->eat_count);

	pthread_mutex_lock(&m->end);
	i = 0;
	while (i < m->nb)
	{
		//pthread_detach(m->tab_p[i].thread);
		m->tab_p[i].status = 1;
		i++;
	}
	pthread_mutex_unlock(&m->end);
	i = 0;
	while (i < m->nb)
	{
		pthread_join(m->tab_p[i].thread, NULL);
		i++;
	}

	if (m->tab_p != 0)
		free(m->tab_p);
	if (m->tab_f != 0)
		free(m->tab_f);

	pthread_mutex_destroy(&m->start);
	pthread_mutex_destroy(&m->end);
	pthread_mutex_destroy(&m->aff);
	pthread_mutex_destroy(&m->eat_count);
	
	exit (0);
}
