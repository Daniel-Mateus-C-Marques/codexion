/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danicamp <danicamp@student.42porto.com>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 14:09:35 by danicamp          #+#    #+#             */
/*   Updated: 2026/12/15 14:11:54 by danicamp         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	req_less(t_request a, t_request b, t_scheduler sched)
{
	if (sched == FIFO)
		return (a.fifo_key < b.fifo_key);
	if (a.edf_key != b.edf_key)
		return (a.edf_key < b.edf_key);
	return (a.coder_id < b.coder_id);
}

static void	sift_up(t_heap *h, int i)
{
	int			parent;
	t_request	tmp;

	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (!req_less(h->items[i], h->items[parent], h->scheduler))
			break;
		tmp = h->items[i];
		h->items[i] = h->items[parent];
		h->items[parent] = tmp;
		i = parent;
	}
}

static void	sift_down(t_heap *h, int i)
{
	int			left;
	int			right;
	int			smallest;
	t_request	tmp;

	while (1)
	{
		smallest = i;
		left = 2 * i + 1;
		right = 2 * i + 2;
		if (left < h->size && req_less(h->items[left], h->items[smallest], h->scheduler))
			smallest = left;
		if (right < h->size && req_less(h->items[right], h->items[smallest], h->scheduler))
			smallest = right;
		if (smallest == i)
			break;
		tmp = h->items[i];
		h->items[i] = h->items[smallest];
		h->items[smallest] = tmp;
		i = smallest;
	}
}