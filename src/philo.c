/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:17 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 09:21:41 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_master	master;
	int			i;
	int			ret;

	if (argc < 5 || argc > 6 || ft_check_arg(argc, argv))
	{
		printf("Error\n[nb_philo] [time_die] [time_eat]");
		printf("[time_sleep] (nb_philo_must_eat)\n");
		return (0);
	}
	i = ft_init(argc, argv, &master);
	if (i)
	{
		printf("Error\nargument or malloc error\n");
		ft_exit_parsing(&master, i);
	}
	i = 0;
	ret = 0;
	
printf("precreaton thread\n");
printf("\nmain   = %p\nthread = %p\n\n", &master.aff, master.tab_p[0].aff);
printf("\nmain   = %p\nthread = %p\n\n", &master.eat_count, master.tab_p[0].eat_count);
printf("\nmain   = %p\nthread = %p\n\n", &master.start, master.tab_p[0].start);
printf("\nmain   = %p\nthread = %p\n\n", &master.end, master.tab_p[0].end);
printf("\nmain   = %p\nthread = %p\n\n", &master.la_eat, master.tab_p[0].la_eat);

//printf("\nmain_f   = %p\nthread_f = %p\n\n", &master.tab_f[0].fork, master.tab_p[0].fork_1);
//printf("\nmain_f   = %p\nthread_f = %p\n\n", &master.tab_f[1].fork, master.tab_p[0].fork_2);


	pthread_mutex_lock(&master.start);
	while (i < master.nb && master.nb > 1)
	{
		ret = pthread_create(&master.tab_p[i].thread, NULL, ft_enter_thread, &master.tab_p[i]);
		if (ret != 0)
		{
			pthread_mutex_unlock(&master.start);
			ft_exit(&master);
		}
		i++;
	}
	if (master.nb == 1)
	{
		ret = pthread_create(&master.tab_p[i].thread, NULL, ft_alone, &master.tab_p[i]);
		if (ret != 0)
		{
			pthread_mutex_unlock(&master.start);
			ft_exit(&master);
		}
	}
	pthread_mutex_unlock(&master.start);

	while (1)
	{
		if (i == master.nb)
			i = 0;

		ft_check_alive(&master);
		if (ft_check_eat(&master))
			ft_exit(&master);
		//usleep(10);
		i++;
	}
	return (0);
}
