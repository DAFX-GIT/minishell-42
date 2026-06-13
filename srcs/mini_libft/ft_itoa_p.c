/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/09 16:34:19 by etessoer          #+#    #+#             */
/*   Updated: 2025/10/09 16:34:19 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "mini_libft.h"

static long	ft_len_int(long n)
{
	long	i;

	i = 0;
	while (n >= 10)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

static char	*ft_utils(int n, long *i)
{
	char	*res;

	if (n < 0)
	{
		res = malloc(sizeof(char) * *(i) + 3);
		if (!res)
			return (NULL);
		*(i) = *(i) + 1;
		res[0] = '-';
	}
	else
	{
		res = malloc(sizeof(char) * *(i) + 2);
		if (!res)
			return (NULL);
	}
	res[*(i) + 1] = '\0';
	return (res);
}

char	*ft_itoa_p(int n, t_ms *ms)
{
	char	*res;
	long	i;
	long	temp;

	temp = n;
	temp = ft_abs(temp);
	i = ft_len_int(temp);
	res = ft_utils(n, &i);
	if (!res)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	if (temp == 0)
		res[i] = 48;
	while (temp >= 1)
	{
		res[i] = temp % 10 + 48;
		temp = temp / 10;
		i--;
	}
	return (res);
}

static unsigned int	nb_len(unsigned long n)
{
	unsigned int	i;

	i = 0;
	if (n == 0)
		return (1);
	while (n != 0)
	{
		n = n / 10;
		i++;
	}
	return (i);
}

char	*ft_ultoa_p(unsigned long n, t_ms *ms)
{
	char			*res;
	unsigned long	len;

	len = nb_len(n);
	res = malloc(sizeof(char) * (len + 1));
	if (!res)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	res[len] = '\0';
	if (n == 0)
		res[0] = '0';
	while (n > 0)
	{
		res[len - 1] = (n % 10) + '0';
		n = n / 10;
		len--;
	}
	return (res);
}
