/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joellin <joellin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 21:21:26 by joellin           #+#    #+#             */
/*   Updated: 2026/12/02 11:24:19 by joellin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	total_op(t_bench opts)
{
	int	total;

	total = 0;
	total += opts.sa + opts.sb + opts.ss;
	total += opts.rr + opts.ra + opts.rb;
	total += opts.rra + opts.rrb + opts.rrr;
	total += opts.pa + opts.pb;
	return (total);
}

void	show_bench(t_opts *opts)
{
	t_bench	count;
	int		disorder_value;

	count = opts->bench_count;
	disorder_value = (int)(opts->disorder * 10000 + 0.5);
	ft_printf("[bench] disorder : %d.", disorder_value / 100);
	if (disorder_value % 100 < 10)
		ft_printf("0");
	ft_printf("%d%%\n", disorder_value % 100);
	if (opts->strat == 1)
		ft_printf(" [bench] strategy : %s\n", "Simple / O(n2)");
	if (opts->strat == 2)
		ft_printf("[bench] strategy : %s\n", "Medium / O(n√n)");
	if (opts->strat == 3)
		ft_printf("[bench] strategy : %s\n", "Complex / (O(n log n))");
	if (opts->strat == 0)
		ft_printf("[bench] strategy : %s\n", opts->type_alo);
	ft_printf("[bench] total_ops : %d\n", total_op(count));
	ft_printf("[bench] sa: %d sb: %d ss: %d pa: %d pb: %d\n",
		count.sa, count.sb, count.ss, count.pa, count.pb);
	ft_printf("[bench] ra: %d rb: %d rr: %d rra: %d rrb: %d rrr: %d\n",
		count.ra, count.rb, count.rr, count.rra, count.rrb, count.rrr);
}
