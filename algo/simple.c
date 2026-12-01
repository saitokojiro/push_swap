/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joellin <joellin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 10:09:31 by joellin           #+#    #+#             */
/*   Updated: 2026/12/01 22:19:57 by joellin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	simple(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts)
{
	int	size;
	int	index;

	size = 0;
	index = 0;
	while (*pile_a)
	{
		size = ft_lstsize(*pile_a);
		index = min_index(*pile_a);
		if (index <= size / 2)
			while (index--)
				rotate_a(pile_a, isshow, opts);
		else
			while (index++ < size)
				reverse_rotate_a(pile_a, isshow, opts);
		push_b(pile_a, pile_b, isshow, opts);
	}
	while (*pile_b)
		push_a(pile_a, pile_b, isshow, opts);
}

void	print_stack(char *name, t_list *stack)
{
	printf("%s : ", name);
	while (stack)
	{
		printf("%d ", *(int *)stack->content);
		stack = stack->next;
	}
	printf("\n");
}
