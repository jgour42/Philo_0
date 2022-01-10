/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2021/12/17 16:41:17 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/10 12:35:03 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_enter_thread(void *d)
{	
	(void)d;

	printf("coucou\n");
	return (0);
}

int	ft_init(int argc, char **argv, t_philo *p)
{
	int	i;
	int	nb;

	nb = ft_atoi_philo(argv[1]);
	if (nb <= 0)
		return (1);
	p->tab = malloc(sizeof(t_philo) * nb);
	if (p->tab == 0)
		return (1);
	i = 0;
	while (i < nb)
	{
		p->tab[i].time_die = ft_atoi_philo(argv[2]);
		p->tab[i].time_eat = ft_atoi_philo(argv[3]);
		p->tab[i].time_sleep = ft_atoi_philo(argv[4]);
		if (p->tab[i].time_die < 0 || p->tab[i].time_eat < 0)
			return (1);
		if (p->tab[i].time_sleep < 0)
			return (1);
		if (argc == 6)
		{
			p->tab[i].eating = ft_atoi_philo(argv[5]);
			if (p->tab[i].eating < 0)
				return (1);
		}
		i++;
	}
	return (0);
}

int	main(int argc, char **argv)
{
	t_philo	philo;
	int		nb;
	int		ret;

	if (argc < 5 || argc > 6)
	{
		printf("Error\nnb_philo time_die time_eat");
		printf("time_sleep [nb_philo_must_eat]\n");
		return (0);
	}
	if (ft_init(argc, argv, &philo) == 1)
	{
		printf("Error\nargument or malloc error\n");
		if (philo.tab != 0)
			free(philo.tab);
		return (0);
	}

	ret = pthread_create(&philo.thread, NULL, ft_enter_thread, NULL);
	printf("p = %d\n", ret);
	pthread_join(philo, NULL);
/*	start rout = quelle est la fonction ou demarre le thread?
	arg = argument de la fonc start rout ?
*/
	printf("test\n");
	free(philo.tab);
	return (0);
}
