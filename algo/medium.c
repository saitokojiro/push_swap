/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:10:02 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/02 14:22:57 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	ft_isqrt(int n)
{
	int	i;

	i = 1;
	while (i <= n / i)
		i++;
	return (i - 1);
}
 
static int	pos_of(t_list *pile, int value)
{
	int	i;
 
	i = 0;
	while (pile)
	{
		if (*(int *)pile->content == value)
			return (i);
		pile = pile->next;
		i++;
	}
	return (-1);
}
 
static void	send_to_b(t_list **pile_a, t_list **pile_b, int chunk, int show)
{
	int	sent;
	int	rank;
 
	sent = 0;
	while (*pile_a)
	{
		rank = *(int *)(*pile_a)->content;
		if (rank <= sent + chunk)
		{
			push_b(pile_a, pile_b, show);
			if (rank <= sent)
				rotate_b(pile_b, show);
			sent++;
		}
		else
			rotate_a(pile_a, show);
	}
}
 
static void	bring_back(t_list **pile_a, t_list **pile_b, int show)
{
	int	size;
	int	pos;
 
	while (*pile_b)
	{
		size = ft_lstsize(*pile_b);
		pos = pos_of(*pile_b, size - 1);
		if (pos <= size / 2)
			while (pos--)
				rotate_b(pile_b, show);
		else
			while (pos++ < size)
				reverse_rotate_b(pile_b, show);
		push_a(pile_a, pile_b, show);
	}
}
 
void	medium(t_list **pile_a, t_list **pile_b, int isshow)
{
	if (!ft_rank_stack(*pile_a))
		ft_error(pile_a, pile_b);
	send_to_b(pile_a, pile_b, ft_isqrt(ft_lstsize(*pile_a)), isshow);
	bring_back(pile_a, pile_b, isshow);
}

