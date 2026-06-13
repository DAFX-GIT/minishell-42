/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strisalnum.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/07 17:57:08 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/12 17:59:34 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libc.h"

int	ft_strisalnum(char *str)
{
	if (!ft_strisalpha(str) || !ft_strisdigit(str))
		return (1);
	return (0);
}
