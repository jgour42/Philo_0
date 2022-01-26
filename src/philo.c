/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:17 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/26 17:41:26 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	main(int argc, char **argv)
{
	t_master	master;
	int			i;
	int			ret;

	if (argc < 5 || argc > 6)
	{
		printf("Error\n[nb_philo] [time_die] [time_eat]");
		printf("[time_sleep] (nb_philo_must_eat)\n");
		return (0);
	}
	i = ft_init(argc, argv, &master);
	printf("i = %d\n", i);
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


	pthread_mutex_lock(&master.start);
	while (i < master.nb)
	{
		ret = pthread_create(&master.tab_p[i].thread, NULL, ft_enter_thread, &master.tab_p[i]);
		if (ret != 0)
		{
			printf("\n\nrip\n\n");
			pthread_mutex_unlock(&master.start);
			ft_exit(&master);
		}
		i++;
	}
	pthread_mutex_unlock(&master.start);

	while (1)
	{
		if (i == master.nb)
			i = 0;

		ft_check_alive(&master))
		if (ft_check_eat(&master))
			ft_exit(&master);
		//usleep(10);
		i++;
	}
	return (0);
}
