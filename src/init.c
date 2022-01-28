/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/26 17:35:05 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/28 18:22:24 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_init_mutex(t_master *m)
{
	int	i;
	
	if (pthread_mutex_init(&m->aff, NULL))
		return (2);
	if (pthread_mutex_init(&m->eat_count, NULL))
		return (3);
	if (pthread_mutex_init(&m->end, NULL))
		return (4);
	if (pthread_mutex_init(&m->start, NULL))
		return (5);
	if (pthread_mutex_init(&m->la_eat, NULL))
		return (6);
	i = 0;
	while (i < m->nb)
	{
		m->tab_p[i].aff = &m->aff;
		m->tab_p[i].eat_count = &m->eat_count;
		m->tab_p[i].end = &m->end;
		m->tab_p[i].start = &m->start;
		m->tab_p[i].la_eat = &m->la_eat;		
		i++;
	}
	return (0);
}

int	ft_init_fork(t_master *m)
{
	int	i;

	i = 0;
	m->tab_f = malloc(sizeof(t_fork) * m->nb);
	if (m->tab_f == 0)
		return (1);
	while (i < m->nb)
	{
		if (pthread_mutex_init(&m->tab_f[i].fork, NULL))
			return (1);
		i++;
	}
	i = 0;
	while (i < m->nb)
	{
		if (i == m->nb - 1)
		{
	//		printf("last= %d\n", i);
			m->tab_p[i].fork_1 = &m->tab_f[i].fork;
			m->tab_p[i].fork_2 = &m->tab_f[0].fork;
	//		printf("main_f = %p\nphil_f = %p\n", &m->tab_f[i].fork, m->tab_p[i].fork_1);
	//		printf("main_f = %p\nphil_f = %p\n", &m->tab_f[0].fork, m->tab_p[i].fork_2);

		}
		else
		{
	//		printf("autre = %d\n", i);
			m->tab_p[i].fork_1 = &m->tab_f[i].fork;
			m->tab_p[i].fork_2 = &m->tab_f[i + 1].fork;
	//		printf("main_f = %p\nphil_f = %p\n", &m->tab_f[i].fork, m->tab_p[i].fork_1);
	//		printf("main_f = %p\nphil_f = %p\n", &m->tab_f[i + 1].fork, m->tab_p[i].fork_2);
		}
		i++;
	}
	return (0);
}

int	ft_init_philo(char **argv, t_philo *p, int i, t_fork *f)
{
	p->nb_eat = 0;
	p->id = i + 1;
	p->status = 0;
	p->time_die = ft_atoi_philo(argv[2]);
	p->time_eat = ft_atoi_philo(argv[3]);
	p->time_sleep = ft_atoi_philo(argv[4]);
	p->last_eat = 0;
	if (p->time_die < 0 || p->time_eat < 0)
		return (1);
	if (p->time_sleep < 0)
		return (1);
	return (0);
}

int	ft_init(int argc, char **argv, t_master *m)
{
	int	i;

	i = -1;
	m->nb = ft_atoi_philo(argv[1]);
	m->tab_p = 0;
	m->tab_f = 0;

	printf("alpha\n");
	printf("pre %p\n", &m->aff);

	if (m->nb <= 0)
		return (1);
	m->tab_p = malloc(sizeof(t_philo) * m->nb);
	if (m->tab_p == 0 || ft_init_fork(m))
		return (1);
	while (++i < m->nb)
		if (ft_init_philo(argv, &m->tab_p[i], i, m->tab_f) == 1)
			return (1);
	if (argc == 6)
	{
		m->max_eat = ft_atoi_philo(argv[5]);
		if (m->max_eat < 0)
			return (1);
	}
	else
		m->max_eat = -1;
	return (ft_init_mutex(m));
}