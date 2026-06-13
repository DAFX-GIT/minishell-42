/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_utils_4.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/13 18:11:12 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/16 16:54:01 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

t_all_list	ft_setup_list(void)
{
	t_all_list	all_list;

	all_list.head = NULL;
	all_list.mid_list = NULL;
	all_list.new_list = NULL;
	return (all_list);
}
