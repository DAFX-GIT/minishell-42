/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/25 21:19:44 by etessoer          #+#    #+#             */
/*   Updated: 2025/09/25 21:19:44 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_libft.h"

char	*ft_strjoin_p(char const *s1, char const *s2, t_ms *ms)
{
	size_t	i;
	size_t	j;
	size_t	total_len;
	char	*join;

	i = 0;
	total_len = ft_strlen(s1) + ft_strlen(s2);
	join = malloc(total_len + 1);
	if (!join)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (s1 && s1[i] != '\0')
	{
		join[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2 && s2[j] != '\0')
	{
		join[i] = s2[j];
		i++;
		j++;
	}
	join[i] = '\0';
	return (join);
}
