/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:12:37 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/01 18:18:08 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	max_bits(int n)
{
	int	bits;

	bits = 0;
	while ((n - 1) >> bits)
		bits++;
	return (bits);
}

static void	radix_pass(t_list **pile_a, t_list **pile_b, int bit, int isshow,
	t_opts *opts)
{
	int	size;

	size = ft_lstsize(*pile_a);
	while (size--)
	{
		if ((*(int *)(*pile_a)->content >> bit) & 1)
			rotate_a(pile_a, isshow, opts);
		else
			push_b(pile_a, pile_b, isshow, opts);
	}
	while (*pile_b)
		push_a(pile_a, pile_b, isshow, opts);
}

void	complex(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts)
{
	int	bits;
	int	bit;

	if (!ft_rank_stack(*pile_a))
		ft_error(pile_a, pile_b);
	bits = max_bits(ft_lstsize(*pile_a));
	bit = 0;
	while (bit < bits && !is_sort(*pile_a))
	{
		radix_pass(pile_a, pile_b, bit, isshow, opts);
		bit++;
	}
}
