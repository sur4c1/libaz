/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   azui.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyyyyy <yyyyyy@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 15:31:17 by yyyyyy            #+#    #+#             */
/*   Updated: 2026/07/30 16:13:36 by yyyyyy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdlib.h>

#include "azui.h"
#include "libft.h"
#include "node.h"
#include "size.h"

t_azui init_azui(t_size size, void *canvas,
				 void (*put_pixel)(void *, int, int, t_color, void *),
				 void *ctx)
{
	t_azui azui;

	azui = (t_azui){.size = size,
					.canvas = canvas,
					.put_pixel = put_pixel,
					.ctx = ctx,
					.node_max = 8,
					.nodes = ft_calloc(azui.node_max, sizeof(t_node))};
	return (azui);
}

void tini_azui(t_azui *azui) { free(azui->nodes); }

bool __open_node(t_azui *azui, t_node node)
{
	t_node *newbuf;

	if (azui->node_count >= azui->node_max)
	{
		if (!azui->node_max)
			azui->node_max = 8;
		azui->node_max *= 2;
		newbuf = malloc(sizeof(t_node) * azui->node_max);
		ft_memcpy(newbuf, azui->nodes, sizeof(t_node) * azui->node_count);
		free(azui->nodes);
		azui->nodes = newbuf;
	}
	node.parent_id = azui->target_parent;
	azui->nodes[azui->node_count] = node;
	azui->target_parent = azui->node_count++;
	return (true);
}

bool __close_node(t_azui *azui)
{
	azui->target_parent = azui->nodes[azui->target_parent].parent_id;
	if (azui->target_parent == -1)
		azui->locked = true;
	return (false);
}
