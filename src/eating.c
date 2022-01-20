/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   eating.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/19 09:24:59 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/20 15:21:29 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_eating(t_philo *philo)
{
	//printf("temp miam = %d nb eat = %d\n", philo->time_eat, philo->nb_eat);
	printf("temp miam = %d nb eat = %d\n", philo->time_eat, philo->nb_eat);


	printf("timestamp_in_ms %d is eating\n", philo->id);
	usleep(philo->time_eat * 1000);
	philo->nb_eat++;
}