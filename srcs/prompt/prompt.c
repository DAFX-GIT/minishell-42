/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prompt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 15:12:28 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/13 14:06:39 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "prompt.h"

char	*ft_prompt(t_ms *ms)
{
	char	*prompt;

	prompt = ft_make_prompt_core(ms->prompt_i++);
	printf("\033[?25h");
	return (prompt);
}

char	*ft_make_prompt_core(int i)
{
	if (i % 18 == 0)
		return (ft_make_prompt_0());
	else if (i % 18 == 1)
		return (ft_make_prompt_1());
	else if (i % 18 == 2)
		return (ft_make_prompt_2());
	else if (i % 18 == 3)
		return (ft_make_prompt_3());
	else if (i % 18 == 4)
		return (ft_make_prompt_4());
	else if (i % 18 == 5)
		return (ft_make_prompt_5());
	else if (i % 18 == 6)
		return (ft_make_prompt_6());
	else if (i % 18 == 7)
		return (ft_make_prompt_7());
	else if (i % 18 == 8)
		return (ft_make_prompt_8());
	else if (i % 18 == 9)
		return (ft_make_prompt_9());
	else if (i % 18 == 10)
		return (ft_make_prompt_10());
	else
		return (ft_make_prompt_core_2(i));
}

char	*ft_make_prompt_core_2(int i)
{
	if (i % 18 == 11)
		return (ft_make_prompt_11());
	else if (i % 18 == 12)
		return (ft_make_prompt_12());
	else if (i % 18 == 13)
		return (ft_make_prompt_13());
	else if (i % 18 == 14)
		return (ft_make_prompt_14());
	else if (i % 18 == 15)
		return (ft_make_prompt_15());
	else if (i % 18 == 16)
		return (ft_make_prompt_16());
	else
		return (ft_make_prompt_17());
}
