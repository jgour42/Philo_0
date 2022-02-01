/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 09:06:56 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 10:07:07 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_exit_parsing(t_master *m, int c)
{
	printf("Error\nargument or malloc error\n");
	if (m->tab_p != 0)
		free(m->tab_p);
	if (m->tab_f != 0)
		free(m->tab_f);
	exit (0);
}

void	ft_exit(t_master *m)
{
	int	i;

	pthread_mutex_lock(&m->end);
	i = -1;
	while (++i < m->nb)
		m->tab_p[i].status = 1;
	pthread_mutex_unlock(&m->end);
	i = -1;
	while (++i < m->nb)
		pthread_join(m->tab_p[i].thread, NULL);
	if (m->tab_p != 0)
		free(m->tab_p);
	pthread_mutex_destroy(&m->start);
	pthread_mutex_destroy(&m->end);
	pthread_mutex_destroy(&m->aff);
	pthread_mutex_destroy(&m->eat_count);
	pthread_mutex_destroy(&m->la_eat);
	i = -1;
	while (++i < m->nb)
		pthread_mutex_destroy(&m->tab_f[i].fork);
	if (m->tab_f != 0)
		free(m->tab_f);
	exit (0);
}
