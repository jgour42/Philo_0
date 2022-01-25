/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:17 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/21 19:10:46 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_init_mutex(t_master *m)
{
	int	i;
	printf("alplha\n\n");
	if (pthread_mutex_init(&m->aff, NULL))
		return (1);
	if (pthread_mutex_init(&m->eat_count, NULL))
		return (1);
	printf("BRAVO\n\n");
	i = 0;
	while (i < m->nb)
	{
		m->tab_p[i].aff = &m->aff;
		m->tab_p[i].eat_count = &m->eat_count;
		i++;
	}
	printf("main = %p\nthread = %p\n", &m->aff, m->tab_p[0].aff);
	return (0);
}

int	ft_init_fork(t_master *m)
{
	m->tab_f = malloc(sizeof(t_fork) * m->nb);
	if (m->tab_f == 0)
		return (1);
	return (0);
}

int	ft_init_philo(char **argv, t_philo *p, int i, t_fork *f)
{
	p->nb_eat = 0;
	p->id = i;
	p->time_die = ft_atoi_philo(argv[2]);
	p->time_eat = ft_atoi_philo(argv[3]);
	p->time_sleep = ft_atoi_philo(argv[4]);
	p->tab_f = f;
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

int	main(int argc, char **argv)
{
	t_master	master;
	int			i;
	int			ret;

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
			ft_exit(&master);
	}
	i = 0;
	ret = 0;
printf("precreaton thread\n");
printf("\nmain   = %p\nthread = %p\n\n", &master.aff, master.tab_p[0].aff);
	while (i < master.nb)
	{
		ret = pthread_create(&master.tab_p[i].thread, NULL, ft_enter_thread, &master.tab_p[i]);
 //	printf("i = %d ret = %d\n", i, ret);
 //	printf("main p = %p\n", &master.tab_p[i]);
		if (ret != 0)
			ft_exit(&master);
		i++;
	}
//printf("subcreaton thread\n");
/*	i = 0;
	while (i < master.nb)
	{
//printf("id == %d\n", master.tab_p[i].id);
		if (pthread_join(master.tab_p[i].thread, NULL) != 0)
			ft_exit(&master);
		i++;
	}
	i = 0;*/
	while (1)
	{
		if (i == master.nb)
			i = 0;
		//if (master.tab_p[i].last_eat - master.begin > master.tab_p[i].time_die)
		//{
		//	printf("philo %d est mort\n", i);
		//	ft_exit(&master);
		//}

		//ft_check_alive

		if (ft_check_eat(&master))
			ft_exit(&master);
		i++;
		//printf("boucle main\n");
	}
	
	//pthread_join(master.tab_p[i].thread, NULL);
/*	start rout = quelle est la fonction ou demarre le thread?
	arg = argument de la fonc start rout ?
*/
//	printf("end\n");
//	printf("sub free\n");
	return (0);
}
