/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jgourlin <jgourlin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2022/01/20 09:06:56 by jgourlin          #+#    #+#             */
/*   Updated: 2022/01/21 18:14:02 by jgourlin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	ft_exit(t_master *m)
{
	//printf("detach = %d\n", pthread_detach(m->tab_p[0].thread));
	//m->tab_p[0].thread = 0;
	if (m->tab_p != 0)
		free(m->tab_p);
	if (m->tab_f != 0)
		free(m->tab_f);
	//detach les pthreads
	pthread_mutex_destroy(&m->aff);
	pthread_mutex_destroy(&m->eat_count);
	
	exit (0);
}
