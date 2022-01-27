/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   taking.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/27 14:54:43 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/27 18:16:46 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_taking(t_philo *p)
{
	pthread_mutex_lock(&p->tab[0].fork);
	ft_print_philo(p, 4);
	pthread_mutex_lock(&p->tab[1].fork);
	ft_print_philo(p, 4);
//	pthread_mutex_unlock(&p->tab[0].fork);
//	pthread_mutex_unlock(&p->tab[1].fork);
}
