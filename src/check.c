/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 11:52:12 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 09:49:45 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

size_t	ft_strlen(char *s)
{
	size_t	t;

	t = 0;
	while (s[t])
		t++;
	return (t);
}

int	ft_check_arg(int argc, char **argv)
{
	int	i;

	i = 0;
	while (++i < argc)
	{
		if (ft_strlen(argv[i]) > 10)
			return (1);
		if (ft_atoi_philo(argv[i]) <= 0 || ft_atoi_philo(argv[i]) > 2147483647)
			return (1);
	}
	return (0);
}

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

int	ft_check_alive(t_master *m)
{
	int	i;
	int	res;

	i = 0;
	res = 0;
	pthread_mutex_lock(&m->la_eat);
	while (i < m->nb)
	{
		if (m->tab_p[i].last_eat)
		{
			if (ft_reset_time() - m->tab_p[i].last_eat > m->tab_p[i].time_die)
			{
				pthread_mutex_unlock(&m->la_eat);
				ft_lock_death(m, &m->tab_p[i]);
				ft_exit(m);
			}
		}
		i++;
	}
	pthread_mutex_unlock(&m->la_eat);
	return (0);
}

int	ft_check_eat(t_master *m)
{
	int	i;
	int	count;

	i = 0;
	count = m->nb;
	pthread_mutex_lock(m->tab_p->eat_count);
	while (i < m->nb && m->max_eat != -1)
	{
		if (m->tab_p[i].nb_eat >= m->max_eat)
			count--;
		else
			i = m->nb;
		i++;
	}
	pthread_mutex_unlock(m->tab_p->eat_count);
	if (!count)
		ft_exit(m);
	return (0);
}
