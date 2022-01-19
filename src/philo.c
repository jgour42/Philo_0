/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:17 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/19 11:09:14 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_enter_thread(void *d)
{	
	t_philo	*p;

	*p = *(t_philo*)d;
	(void)d;

	printf("philo numero %i\n", p->id);
	ft_eating(p);
	printf("eat = %d\nsleep = %i\n", p->time_eat, p->time_sleep);
//	printf("die = %d\nlast_eat = %d\n\n", p.time_die, p.nb_eat);
	return (0);
}

int	ft_init(int argc, char **argv, t_master *m)
{
	int	i;

	m->nb = ft_atoi_philo(argv[1]);
	m->tab_p = 0;
	if (m->nb <= 0)
		return (1);
	m->tab_p = malloc(sizeof(t_philo) * m->nb);
	if (m->tab_p == 0)
		return (1);
	i = 0;
	while (i < m->nb)
	{
		m->tab_p[i].id = i;
		m->tab_p[i].nb_eat = 0;
		m->tab_p[i].time_die = ft_atoi_philo(argv[2]);
		m->tab_p[i].time_eat = ft_atoi_philo(argv[3]);
		m->tab_p[i].time_sleep = ft_atoi_philo(argv[4]);
		if (m->tab_p[i].time_die < 0 || m->tab_p[i].time_eat < 0)
			return (1);
		if (m->tab_p[i].time_sleep < 0)
			return (1);
		i++;
	}
	if (argc == 6)
	{
		m->max_eat = ft_atoi_philo(argv[5]);
		if (m->max_eat < 0)
			return (1);
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_master	master;
	int		ret;

	if (argc < 5 || argc > 6)
	{
		printf("Error\nnb_philo time_die time_eat");
		printf("time_sleep [nb_philo_must_eat]\n");
		return (0);
	}
	if (ft_init(argc, argv, &master) == 1)
	{
		printf("Error\nargument or malloc error\n");
		if (master.tab_p != 0)
			free(master.tab_p);
		return (0);
	}
	int i = 0;
	while (i < master.nb)
	{
		ret = pthread_create(&master.tab_p[i].thread, NULL, ft_enter_thread, &master.tab_p[i]);
		printf("i = %d ret = %d\n", i, ret);
		i++;
	}
	i = 0;
	while (i < master.nb)
	{
		pthread_join(master.tab_p[i].thread, NULL);
		i++;
	}
	//pthread_join(master.tab_p[i].thread, NULL);
/*	start rout = quelle est la fonction ou demarre le thread?
	arg = argument de la fonc start rout ?
*/
	printf("end\n");
	free(master.tab_p);
	return (0);
}
