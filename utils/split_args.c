/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: clstorre <clstorre@student.42mulhouse.f    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:44:23 by clstorre          #+#    #+#             */
/*   Updated: 2026/12/04 13:49:39 by clstorre         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
 
static void	free_split(char **tab)
{
	int	i;
 
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}
 
static int	fill_one_arg(t_list **pil_a, char *arg)
{
	char	**tab;
	int		count;
	int		ret;
 
	tab = ft_split(arg, ' ');
	if (!tab)
		return (0);
	count = 0;
	while (tab[count])
		count++;
	ret = (count > 0 && fill_stack(pil_a, count, tab));
	free_split(tab);
	return (ret);
}
 
int	fill_args(t_list **pil_a, int count, char **argv)
{
	int	i;
 
	i = 0;
	while (i < count)
	{
		if (!fill_one_arg(pil_a, argv[i]))
			return (0);
		i++;
	}
	return (1);
}
 