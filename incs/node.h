/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   node.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyyyyy <yyyyyy@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 14:56:38 by yyyyyy            #+#    #+#             */
/*   Updated: 2026/07/28 18:10:53 by yyyyyy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

typedef struct s_node t_node;

#pragma once

#include <sys/types.h>

#include "node_types_include.def"

#include "position.h"
#include "size.h"
#include "style_sheet.h"

typedef ssize_t t_node_id;

typedef enum e_node_type
{
#define X(NAME, name) NAME,
#include "node_types.def"
#undef X
	_NODE_TYPES_COUNT
} t_node_type;

typedef union e_node_data
{
#define X(NAME, name) t_##name##_data name;
#include "node_types.def"
#undef X
} t_node_data;

typedef struct s_node
{
	t_node_type type;
	bool		is_drawn;
	// t_style_sheet *style;
	t_node_id	parent_id;
	t_size		size;
	t_node_data data;
	// t_pos position;
} t_node;
