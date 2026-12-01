/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joellin <joellin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/14 15:28:27 by joellin           #+#    #+#             */
/*   Updated: 2026/12/01 22:26:23 by joellin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap_a(t_list **pile_a, int isshow, t_opts *opts)
{
	void	*tmp;

	if (!pile_a || !*pile_a || !(*pile_a)->next)
		return ;
	tmp = (*pile_a)->content;
	(*pile_a)->content = (*pile_a)->next->content;
	(*pile_a)->next->content = tmp;
	if (opts != NULL)
		opts->bench_count.sa++;
	if (isshow)
		ft_putstr_fd("sa\n", 1);
}

void	swap_b(t_list **pile_b, int isshow, t_opts *opts)
{
	void	*tmp;

	if (!pile_b || !*pile_b || !(*pile_b)->next)
		return ;
	tmp = (*pile_b)->content;
	(*pile_b)->content = (*pile_b)->next->content;
	(*pile_b)->next->content = tmp;
	if (opts != NULL)
		opts->bench_count.sb++;
	if (isshow)
		ft_putstr_fd("sb\n", 1);
}

void	swap_ab(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts)
{
	if (!pile_a || !*pile_a || !pile_b || !*pile_b
		|| !(*pile_a)->next || !(*pile_b)->next)
		return ;
	swap_a(pile_a, 0, NULL);
	swap_b(pile_b, 0, NULL);
	opts->bench_count.ss++;
	if (isshow)
		ft_putstr_fd("ss\n", 1);
}
