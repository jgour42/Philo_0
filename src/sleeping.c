/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sleeping.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/19 09:24:50 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/25 15:56:19 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_sleeping(t_philo *philo)
{
	ft_print_philo(philo, 2);
	//printf("timestamp_in_ms %d is sleeping\n", philo->id);
	usleep(philo->time_sleep * 1000);
}