/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strndup_p.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 15:43:42 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 18:23:58 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_libft.h"

char	*ft_strndup_p(const char *s1, size_t n, t_ms *ms)
{
	size_t	i;
	char	*copy;

	i = 0;
	while (s1[i] != '\0' && i < n)
		i++;
	copy = malloc((i + 1) * sizeof(char));
	if (!copy)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	i = 0;
	while (s1[i] != '\0' && i < n)
	{
		copy[i] = s1[i];
		i++;
	}
	copy[i] = '\0';
	return (copy);
}
