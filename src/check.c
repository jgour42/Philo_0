/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 11:52:12 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/20 15:21:23 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_check_eat(t_master *m)
{
	int	i;
	int	count;

	i = 0;
	count = m->nb;
	pthread_mutex_lock(m->muted.eat_count);
	while (i < m->nb)
	{
		if (m->tab_p[i].nb_eat >= m->max_eat)
			count--;
		else
			return (0);
		i++;
	}
	pthread_mutex_unlock(m->muted.eat_count);
	if (!count)
		return (1);
	return (0);
}
