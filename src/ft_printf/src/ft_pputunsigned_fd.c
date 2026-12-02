/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_pputunsigned_fd.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: joellin <joellin@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 23:10:00 by joellin           #+#    #+#             */
/*   Updated: 2026/12/01 23:10:00 by joellin          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_pputunsigned_fd(unsigned int n, int fd)
{
	int	count;
	int	ret;

	count = 0;
	if (n >= 10)
	{
		ret = ft_pputunsigned_fd(n / 10, fd);
		if (ret == -1)
			return (-1);
		count += ret;
	}
	ret = ft_pputchar_fd((n % 10) + '0', fd);
	if (ret == -1)
		return (-1);
	count += ret;
	return (count);
}
