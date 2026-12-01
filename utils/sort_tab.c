/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_tab.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 18:14:14 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/01 18:18:12 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	sift_down(int *tab, int size, int i)
{
	int	child;
	int	tmp;

	child = 2 * i + 1;
	while (child < size)
	{
		if (child + 1 < size && tab[child + 1] > tab[child])
			child++;
		if (tab[i] >= tab[child])
			return ;
		tmp = tab[i];
		tab[i] = tab[child];
		tab[child] = tmp;
		i = child;
		child = 2 * i + 1;
	}
}

void	ft_sort_tab(int *tab, int size)
{
	int	i;
	int	tmp;

	i = size / 2 - 1;
	while (i >= 0)
	{
		sift_down(tab, size, i);
		i--;
	}
	i = size - 1;
	while (i > 0)
	{
		tmp = tab[0];
		tab[0] = tab[i];
		tab[i] = tmp;
		sift_down(tab, i, 0);
		i--;
	}
}
