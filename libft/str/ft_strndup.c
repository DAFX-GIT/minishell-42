/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strndup.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adastugu <adastugu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 15:43:42 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/12 17:23:17 by adastugu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "str.h"

char	*ft_strndup(const char *s1, size_t n)
{
	size_t	i;
	char	*copy;

	i = 0;
	while (s1[i] != '\0' && i < n)
		i++;
	copy = malloc((i + 1) * sizeof(char));
	if (copy)
	{
		i = 0;
		while (s1[i] != '\0' && i < n)
		{
			copy[i] = s1[i];
			i++;
		}
		copy[i] = '\0';
		return (copy);
	}
	else
		return (0);
}
