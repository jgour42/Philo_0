/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/10 11:18:49 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/25 18:24:20 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

long int    reset_time(void)
{
	t_time		time;
	long int	tmp;

	gettimeofday(&time.now, NULL);
	tmp = ((time.now.tv_sec * 1000000 + time.now.tv_usec) / 1000);
	return (tmp);
}

void	ft_print_philo(t_philo *p, int i)
{
	pthread_mutex_lock(p->aff);
	if (i == 0)
		printf("%2ld %d has taken a fork\n", (reset_time() - p->launch_time), p->id);
	if (i == 1)
		printf("%2ld %d is eating\n", (reset_time() - p->launch_time), p->id);
	if (i == 2)
		printf("%2ld %d is sleeping\n", (reset_time() - p->launch_time), p->id);
	if (i == 3)
		printf("%2ld %d is thinking\n", (reset_time() - p->launch_time), p->id);
	if (i == 4)
		printf("%2ld %d died\n", (reset_time() - p->launch_time), p->id);
	pthread_mutex_unlock(p->aff);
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
