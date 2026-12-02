/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:12:37 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/02 14:01:02 by clstorre         ###   ########.fr       */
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
 
static void	radix_pass(t_list **pile_a, t_list **pile_b, int bit, int isshow)
{
	int	size;
 
	size = ft_lstsize(*pile_a);
	while (size--)
	{
		if ((*(int *)(*pile_a)->content >> bit) & 1)
			rotate_a(pile_a, isshow);
		else
			push_b(pile_a, pile_b, isshow);
	}
	while (*pile_b)
		push_a(pile_a, pile_b, isshow);
}
 
void	complex(t_list **pile_a, t_list **pile_b, int isshow)
{
	int	bits;
	int	bit;
 
	if (!ft_rank_stack(*pile_a))
		ft_error(pile_a, pile_b);
	bits = max_bits(ft_lstsize(*pile_a));
	bit = 0;
	while (bit < bits && !is_sort(*pile_a))
	{
		radix_pass(pile_a, pile_b, bit, isshow);
		bit++;
	}
}