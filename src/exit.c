/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 09:06:56 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/26 17:38:38 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_exit_parsing(t_master *m, int c)
{
	if (m->tab_p != 0)
		free(m->tab_p);
	if (m->tab_f != 0)
		free(m->tab_f);
	if (c >= 2 && c != 1)
		pthread_mutex_destroy(&m->aff);
	if (c >= 3 && c != 1)
		pthread_mutex_destroy(&m->eat_count);
	if (c >= 4 && c != 1)
		pthread_mutex_destroy(&m->end);
	if (c >= 5 && c != 1)
		pthread_mutex_destroy(&m->start);
	if (c >= 6 && c != 1)
		pthread_mutex_destroy(&m->la_eat);
	exit (0);
	
}

void	ft_exit(t_master *m)
{
	int	i;

	pthread_mutex_lock(&m->end);
	i = 0;
	while (i < m->nb)
	{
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
	pthread_mutex_destroy(&m->la_eat);
	
	exit (0);
}
