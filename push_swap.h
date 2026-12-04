/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/17 10:51:19 by joellin           #+#    #+#             */
/*   Updated: 2026/12/04 13:49:41 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "./src/libft/libft.h"
# include "./src/ft_printf/ft_printf.h"

typedef enum e_strat
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX,
}	t_strat;

typedef struct s_bench
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_bench;

typedef struct s_opts
{
	t_strat			strat;
	int				strat_set;
	int				isshow;
	char			*type_alo;
	int				bench;
	int				count_only;
	float			disorder;
	t_bench			bench_count;
}	t_opts;

int		min_index(t_list *pile);
int		ft_sqrt(int nb);
int		ft_atoi_strict_custom(char *str, int *n);

int		ft_getflag(int argc, char **argv, t_opts *opts);
int		fill_stack(t_list **pil_a, int count, char **argv);
int		is_sort(t_list *pile);

double	avg_unsort(t_list *pil_a);

int		total_op(t_bench opts);
void	show_bench(t_opts *opts);

void	ft_error(t_list **pile_a, t_list **pile_b);
void	free_stack(t_list **pil_a, t_list **pil_b);

void	simple(t_list **pile_a, t_list **pile_b, int isshow,
			t_opts *opts);
void	medium(t_list **pile_a, t_list **pile_b, t_opts *opts);
void	complex(t_list **pile_a, t_list **pile_b, t_opts *opts);

void	sort_algo(t_list **pile_a, t_list **pile_b, t_opts *opts);

void	swap_a(t_list **pile_a, int isshow, t_opts *opts);
void	swap_b(t_list **pile_b, int isshow, t_opts *opts);
void	swap_ab(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts);

void	push_a(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts);
void	push_b(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts);

void	rotate_a(t_list **pile_a, int isshow, t_opts *opts);
void	rotate_b(t_list **pile_b, int isshow, t_opts *opts);
void	rotate_ab(t_list **pile_a, t_list **pile_b, int isshow, t_opts *opts);

void	reverse_rotate_a(t_list **pile_a, int isshow, t_opts *opts);
void	reverse_rotate_b(t_list **pile_b, int isshow, t_opts *opts);
void	reverse_rotate_ab(t_list **pile_a, t_list **pile_b, int isshow,
			t_opts *opts);

int		ft_rank_stack(t_list *pile);
void	ft_sort_tab(int *tab, int size);

int	fill_args(t_list **pil_a, int count, char **argv);

#endif
