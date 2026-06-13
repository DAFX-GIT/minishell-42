/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin_free_p.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/02 16:36:16 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/16 17:01:55 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_libft.h"

char	*ft_strjoin_ff_p(char *s1, char const *s2, t_ms *ms)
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
	free(s1);
	return (join);
}

char	*ft_strjoin_fs_p(char *s1, char *s2, t_ms *ms)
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
	free(s2);
	return (join);
}

char	*ft_strjoin_df_p(char *s1, char *s2, t_ms *ms)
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
	return (free(s1), free(s2), join);
}
