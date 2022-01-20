/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 14:48:07 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/20 15:21:26 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*ft_enter_thread(void *d)
{	
	t_philo	*p;

	p = (t_philo *) d;
	while (1)
	{
		ft_eating(p);
		ft_thinking(p);
		ft_sleeping(p);
	}
	return (0);
}
