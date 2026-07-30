/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   size.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yyyyyy <yyyyyy@42.fr>                      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/28 17:15:10 by yyyyyy            #+#    #+#             */
/*   Updated: 2026/07/28 17:31:29 by yyyyyy           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#define SIZE_TYPE_MASK 0xf

typedef enum e_size_type
{
	SIZE_AUTO,
	SIZE_MINIMAL,
	SIZE_MAXIMAL,
	SIZE_SPECIFIED,
} t_size_type;

typedef struct s_size
{
	t_size_type type;
	int width;
	int height;
} t_size;

static inline t_size_type size_type_make(t_size_type rule_x, t_size_type rule_y)
{
	return ((t_size_type)(rule_x & SIZE_TYPE_MASK | rule_y << 4 & SIZE_TYPE_MASK));
}

static inline t_size_type size_type_getx(t_size_type type)
{
	return ((t_size_type)(type & SIZE_TYPE_MASK));
}

static inline t_size_type size_type_gety(t_size_type type)
{
	return ((t_size_type)(type << 4 & SIZE_TYPE_MASK));
}
