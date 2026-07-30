/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   azui.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyyyyy <yyyyyy@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 14:42:02 by yyyyyy            #+#    #+#             */
/*   Updated: 2026/07/30 16:13:45 by yyyyyy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

typedef struct s_azui t_azui;

#pragma once

#include <stdbool.h>
#include <sys/types.h>

#include "node.h"

typedef u_int32_t t_color;

typedef struct s_azui
{
	bool	  locked;
	t_node	 *nodes;
	size_t	  node_count;
	size_t	  node_max;
	t_node_id target_parent;
	void	 *canvas;
	t_size	  size;
	void (*put_pixel)(void *, int, int, t_color, void *);
	void *ctx;
} t_azui;

/**
 * @brief Initialize the azui environnement.
 * @param size The size of the canvas, in pixel
 * @param canvas A pointer to your canvas data
 * @param put_pixel A pointer to your put_pixel wrapper, the arguments will be
 * given in the order canvas, x coordinate (left to right), y coordinate (up to
 * bottom) and the context you provided
 * @param ctx A pointer to the context. It should hold any data you want to
 * access from callbacks that is not the canvas.
 * @return The initialized azui environnement.
 * @note Allocate data on the heap, free'd by `tini_azui`.
 */
t_azui init_azui(t_size size, void *canvas,
				 void (*put_pixel)(void *, int, int, t_color, void *),
				 void *ctx);

/**
 * @brief Free the allocated data from the azui environnement.
 */
void tini_azui(t_azui *azui);

/**
 * @note Refrain to use outside of the `AZUI` macros
 */
bool __open_node(t_azui *azui, t_node node);

/**
 * @note Refrain to use outside of the `AZUI` macros
 */
bool __close_node(t_azui *azui);

#define AZUI(azui, node)                                                       \
	for (bool _ = __open_node(azui, node); _; _ = __close_node(azui))
