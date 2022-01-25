/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tools.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/10 11:18:49 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/21 18:59:07 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_print_philo(t_philo *p, int i)
{
//	printf("print-0 %p\n", p->aff);
	pthread_mutex_lock(p->aff);
	//printf("print-0\n");
	if (i == 0)
		printf("timestamp_in_ms %d has taken a fork\n", p->id);
	if (i == 1)
		printf("timestamp_in_ms %d is eating\n", p->id);
	if (i == 2)
		printf("timestamp_in_ms %d is sleeping\n", p->id);
	if (i == 3)
		printf("timestamp_in_ms %d is thinking\n", p->id);
	if (i == 4)
		printf("timestamp_in_ms %d died\n", p->id);
	//printf("print-2\n");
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
