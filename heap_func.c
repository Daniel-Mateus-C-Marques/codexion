/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_moves.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danicamp <danicamp@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:16:36 by danicamp          #+#    #+#             */
/*   Updated: 2026/12/15 14:16:59 by danicamp         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	heap_init(t_heap *h, int capacity, t_scheduler sched)
{
	h->items = malloc(sizeof(t_request) * capacity);
	if (!h->items)
		return (-1);
	h->size = 0;
	h->capacity = capacity;
	h->scheduler = sched;
	return (0);
}

void	heap_free(t_heap *h)
{
	free(h->items);
	h->items = NULL;
	h->size = 0;
}

void	heap_push(t_heap *h, t_request req)
{
	h->items[h->size] = req;
	h->size++;
	sift_up(h, h->size - 1);
}

t_request	heap_pop_min(t_heap *h)
{
	t_request	min;

	min = h->items[0];
	h->size--;
	if (h->size > 0)
	{
		h->items[0] = h->items[h->size];
		sift_down(h, 0);
	}
	return (min);
}

t_request	heap_peek_min(t_heap *h)
{
	return (h->items[0]);
}