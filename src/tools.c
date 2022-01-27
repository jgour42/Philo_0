/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/10 11:18:49 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/27 18:10:11 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long int	ft_time(long int launch)
{
	return (ft_reset_time() - launch);
}

long int    ft_reset_time(void)
{
	t_time		time;
	long int	tmp;

	gettimeofday(&time.now, NULL);
	tmp = ((time.now.tv_sec * 1000000 + time.now.tv_usec) / 1000);
	return (tmp);
}

void	ft_lock_death(t_master *m, t_philo *p)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&m->aff);
	pthread_mutex_lock(&m->end);
	i = 0;
	while (i < m->nb)
	{
		m->tab_p[i].status = 1;
		i++;
	}
	pthread_mutex_unlock(&m->end);
	printf("%ld %d died\n", ft_time(p->launch_time), p->id);
	pthread_mutex_unlock(&m->aff);
}

int	ft_print_philo(t_philo *p, int i)
{

	pthread_mutex_lock(p->aff);

	if (ft_check_end(p))
	{
		pthread_mutex_unlock(p->aff);
		return(0);
	}

	if (i == 0)
		printf("%ld %d has taken a fork\n", ft_time(p->launch_time), p->id);
	if (i == 1)
		printf("%ld %d is eating\n", ft_time(p->launch_time), p->id);
	if (i == 2)
		printf("%ld %d is sleeping\n", ft_time(p->launch_time), p->id);
	if (i == 3)
		printf("%ld %d is thinking\n", ft_time(p->launch_time), p->id);
	if (i == 4)
		printf("%ld %d has taken a fork\n", ft_time(p->launch_time), p->id);
		
	pthread_mutex_unlock(p->aff);
	return(0);
}

int	ft_atoi_philo(const char *str)
{
	int	i;
	int	res;
	int	neg;

	res = 0;
	neg = 1;
	i = 0;
	while (str[i] == 32 || (str[i] > 7 && str[i] < 14))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			neg = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - 48) * neg;
		i++;
	}
	while (str[i] == 32 || (str[i] > 7 && str[i] < 14))
		i++;
	if (str[i] != 0)
		return (-1);
	return (res);
}
