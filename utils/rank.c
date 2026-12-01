/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:40:12 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/01 18:18:11 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	index_of(int *tab, int size, int value)
{
	int	low;
	int	high;
	int	mid;

	low = 0;
	high = size - 1;
	while (low < high)
	{
		mid = (low + high) / 2;
		if (tab[mid] < value)
			low = mid + 1;
		else
			high = mid;
	}
	return (low);
}

static void	fill_tab(int *tab, t_list *pile)
{
	int	i;

	i = 0;
	while (pile)
	{
		tab[i] = *(int *)pile->content;
		i++;
		pile = pile->next;
	}
}

int	ft_rank_stack(t_list *pile)
{
	int		*tab;
	int		size;
	t_list	*cur;

	size = ft_lstsize(pile);
	tab = malloc(sizeof(int) * size);
	if (!tab)
		return (0);
	fill_tab(tab, pile);
	ft_sort_tab(tab, size);
	cur = pile;
	while (cur)
	{
		*(int *)cur->content = index_of(tab, size, *(int *)cur->content);
		cur = cur->next;
	}
	free(tab);
	return (1);
}
