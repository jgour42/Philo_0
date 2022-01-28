/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   taking.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/27 14:54:43 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/28 18:20:51 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_taking(t_philo *p)
{
	if (p->id % 2 == 0)
		pthread_mutex_lock(p->fork_1);
	else
		pthread_mutex_lock(p->fork_2);
	ft_print_philo(p, 4);
	if (p->id % 2 == 0)
		pthread_mutex_lock(p->fork_2);
	else
		pthread_mutex_lock(p->fork_1);
	ft_print_philo(p, 4);
}
