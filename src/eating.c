/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/19 09:24:59 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/21 18:58:55 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_eating(t_philo *philo)
{
	//printf("temp miam = %d nb eat = %d\n", philo->time_eat, philo->nb_eat);
	//printf("temp miam = %d nb eat = %d\n", philo->time_eat, philo->nb_eat);
//	printf("ft_eatin\n");
	ft_print_philo(philo, 1);
//	printf("ft_eatin_sub\n");
	//printf("timestamp_in_ms %d is eating\n", philo->id);
	usleep(philo->time_eat * 1000);

	//printf("MUTEX THREAD = %p\n\n\n*****************\n\n", philo->eat_count);


	pthread_mutex_lock(philo->eat_count);
	philo->nb_eat++;
	pthread_mutex_unlock(philo->eat_count);
}