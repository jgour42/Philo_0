/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:17 by jgourlin          #+#    #+#             */
/*   Updated: 2022/02/01 10:07:17 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_launch(t_master *m)
{
	int	i;
	int	ret;

	i = 0;
	ret = 0;
	while (i < m->nb && m->nb > 1)
	{
		ret = pthread_create(&m->tab_p[i].thread, NULL,
				ft_enter_thread, &m->tab_p[i]);
		if (ret != 0)
		{
			pthread_mutex_unlock(&m->start);
			ft_exit(m);
		}
		i++;
	}
	if (m->nb == 1)
	{
		ret = pthread_create(&m->tab_p[i].thread, NULL, ft_alone, &m->tab_p[i]);
		if (ret != 0)
		{
			pthread_mutex_unlock(&m->start);
			ft_exit(m);
		}
	}
}

int	main(int argc, char **argv)
{
	t_master	master;
	int			i;

	if (argc < 5 || argc > 6 || ft_check_arg(argc, argv))
	{
		printf("Error\n[nb_philo] [time_die] [time_eat]");
		printf("[time_sleep] (nb_philo_must_eat)\n");
		return (0);
	}
	i = ft_init(argc, argv, &master);
	if (i)
		ft_exit_parsing(&master, i);
	pthread_mutex_lock(&master.start);
	ft_launch(&master);
	pthread_mutex_unlock(&master.start);
	while (1)
	{
		if (i == master.nb)
			i = 0;
		ft_check_alive(&master);
		if (ft_check_eat(&master))
			ft_exit(&master);
		i++;
	}
	return (0);
}
