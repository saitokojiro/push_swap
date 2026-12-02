/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joellin <joellin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:10:02 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/02 11:42:57 by joellin          ###   ########.fr       */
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

static void	push_chunks(t_list **pile_a, t_list **pile_b, int chunk,
	t_opts *opts)
{
	int	pushed;
	int	val;

	pushed = 0;
	while (*pile_a)
	{
		val = *(int *)(*pile_a)->content;
		if (val <= pushed + chunk)
		{
			push_b(pile_a, pile_b, opts->isshow, opts);
			if (val <= pushed)
				rotate_b(pile_b, opts->isshow, opts);
			pushed++;
		}
		else
			rotate_a(pile_a, opts->isshow, opts);
	}
}

static void	pull_back(t_list **pile_a, t_list **pile_b, int n, t_opts *opts)
{
	int	size;
	int	pos;

	while (*pile_b)
	{
		n--;
		size = ft_lstsize(*pile_b);
		pos = pos_of(*pile_b, n);
		if (pos <= size / 2)
			while (pos--)
				rotate_b(pile_b, opts->isshow, opts);
		else
			while (pos++ < size)
				reverse_rotate_b(pile_b, opts->isshow, opts);
		push_a(pile_a, pile_b, opts->isshow, opts);
	}
}

void	medium(t_list **pile_a, t_list **pile_b, t_opts *opts)
{
	int	n;

	n = ft_lstsize(*pile_a);
	if (!ft_rank_stack(*pile_a))
		ft_error(pile_a, pile_b);
	push_chunks(pile_a, pile_b, ft_isqrt(n), opts);
	pull_back(pile_a, pile_b, n, opts);
}
