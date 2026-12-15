/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongles.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danicamp <danicamp@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/05 14:03:03 by danicamp          #+#    #+#             */
/*   Updated: 2026/12/15 14:19:10 by danicamp         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	destroy_dongles(t_sim *program, int count)
{
	while (count > 0)
	{
		count--;
		pthread_mutex_destroy(&program->dongles[count].lock);
		pthread_cond_destroy(&program->dongles[count].cond);
		heap_free(&program->dongles[count].queue);
	}
}

int	init_dongles(t_sim *program)
{
	int	i;

	i = 0;
	while (i < program->config.number_of_coders)
	{
		program->dongles[i].id = i + 1;
		program->dongles[i].in_use = 0;
		program->dongles[i].available_at = 0;
		program->dongles[i].ticket_counter = 0;
		if (pthread_mutex_init(&program->dongles[i].lock, NULL))
			return (destroy_dongles(program, i), -1);
		if (pthread_cond_init(&program->dongles[i].cond, NULL))
			return (pthread_mutex_destroy(&program->dongles[i].lock),
				destroy_dongles(program, i), -1);
		if (heap_init(&program->dongles[i].queue,
				program->config.number_of_coders,
				program->config.scheduler))
			return (pthread_cond_destroy(&program->dongles[i].cond),
				pthread_mutex_destroy(&program->dongles[i].lock),
				destroy_dongles(program, i), -1);
		i++;
	}
	return (0);
}