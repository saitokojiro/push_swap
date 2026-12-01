/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_algo.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 20:30:02 by joellin           #+#    #+#             */
/*   Updated: 2026/12/01 18:18:13 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	avg_unsort(t_list *pil_a)
{
	t_list	*current;
	t_list	*next;
	int		miss;
	int		pair;

	miss = 0;
	pair = 0;
	current = pil_a;
	while (current)
	{
		next = current->next;
		while (next)
		{
			pair++;
			if (*(int *)current->content > *(int *)next->content)
				miss++;
			next = next->next;
		}
		current = current->next;
	}
	if (pair == 0)
		return (0.0);
	return ((double) miss / pair);
}

static void	adaptive(t_list **pil_a, t_list **pil_b, int isshow, t_opts *opts)
{
	double	avg_miss;

	avg_miss = avg_unsort(*pil_a);
	opts->disorder = avg_miss;
	if (avg_miss < 0.2)
	{
		opts->type_alo = "Adaptive / O(n2)";
		simple(pil_a, pil_b, isshow, opts);
	}
	else if (avg_miss < 0.5)
	{
		opts->type_alo = "Adaptive / O(n√n)";
		medium(pil_a, pil_b, isshow, opts);
	}
	else
	{
		opts->type_alo = "Adaptive / (O(n log n)";
		complex(pil_a, pil_b, isshow, opts);
	}
}

void	sort_algo(t_list **pile_a, t_list **pile_b, t_opts *opts)
{
	if (opts->strat == STRAT_SIMPLE)
		simple(pile_a, pile_b, 1, opts);
	else if (opts->strat == STRAT_MEDIUM)
		medium(pile_a, pile_b, 1, opts);
	else if (opts->strat == STRAT_COMPLEX)
		complex(pile_a, pile_b, 1, opts);
	else
		adaptive(pile_a, pile_b, 1, opts);
}
