/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pputptr_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joellin <joellin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 23:09:42 by joellin           #+#    #+#             */
/*   Updated: 2026/12/01 23:09:42 by joellin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_pputptr_fd(unsigned long long ptr, int fd)
{
	int	count;
	int	ret;

	count = 0;
	ret = 0;
	if (!ptr)
		return (ft_pputstr_fd("(nil)", fd));
	ret = ft_pputstr_fd("0x", fd);
	if (ret == -1)
		return (-1);
	count += ret;
	ret = ft_pputhex_fd(ptr, 'x', fd);
	if (ret == -1)
		return (-1);
	count += ret;
	return (count);
}
