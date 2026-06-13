/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_wildcard.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 12:47:50 by etessoer          #+#    #+#             */
/*   Updated: 2026/02/17 16:27:54 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "expand.h"

void	ft_backtracking_ouuu(char *path, char **pattern, int i,
	t_info_wild info)
{
	DIR				*dir;
	struct dirent	*entry;
	t_back_var		var;
	t_pattern		pat;

	pat = ft_setup_pattern();
	if (pattern[i] == NULL)
		return (ft_lstadd_back(info.new_list,
				ft_lstnew_p(ft_strdup_p(path, info.ms), info.ms)));
	dir = opendir(path);
	if (!dir)
		return ;
	entry = readdir(dir);
	var.hide = ft_set_hide(pattern, i);
	while (entry != NULL)
	{
		var.tmp = ft_strjoin_p(path, "/", info.ms);
		var.next_path = ft_strjoin_p(var.tmp, entry->d_name, info.ms);
		if (entry && !(var.hide == 0 && !ft_strncmp(entry->d_name, ".", 1))
			&& ft_check_pattern(entry->d_name, pattern[i], pat, info.ms))
			ft_backtracking_ouuu(var.next_path, pattern, i + 1, info);
		entry = readdir(dir);
		(free(var.next_path), free(var.tmp));
	}
	closedir(dir);
}

void	ft_expand_wild_back(char *arg, t_list **new_list, t_ms *ms)
{
	char		*path;
	int			do_it;
	char		**pattern;
	t_list		*file_list;
	t_info_wild	info;

	do_it = 1;
	info.ms = ms;
	if (arg[0] == '.' && arg[1] == '/')
		do_it = 0;
	file_list = NULL;
	info.new_list = &file_list;
	path = ft_make_first_path(arg, ms);
	pattern = ft_make_all_pattern(arg, ms);
	ft_backtracking_ouuu(path, pattern, 0, info);
	ft_sort_files_lst(&file_list);
	if (do_it)
		ft_kill_path(&file_list, ms);
	if (!file_list)
		ft_lstadd_back(new_list, ft_lstnew_p(ft_strdup_p(arg, ms), ms));
	ft_addlst_tolst(new_list, &file_list, ms);
	free(path);
	ft_lstclear(&file_list, free);
	ft_free_tab(pattern);
}

char	**ft_make_all_pattern(char *arg, t_ms *ms)
{
	char	**pattern;
	int		last_slash;
	int		i;
	int		index_pat;

	i = 0;
	last_slash = 0;
	index_pat = 0;
	pattern = malloc(sizeof(char *) * ((ft_nb_pattern(arg) + 1)));
	if (!pattern)
		return (ms->l_e_s = 1, free_all_exit(ms), NULL);
	while (arg[i])
	{
		if (arg[i] == '/')
			last_slash = i;
		if (ft_is_wildcard(arg[i]) && (i == 0 || (arg[i - 1] != B_S
					|| arg[i - 1] != '\\')))
			pattern[index_pat++] = ft_make_this_pattern(arg,
					last_slash, &i, ms);
		else
			i++;
	}
	pattern[index_pat] = NULL;
	return (pattern);
}

char	*ft_make_this_pattern(char *arg, int start, int *i, t_ms *ms)
{
	int	j;
	int	len;

	if (start != 0 || arg[start] == '/')
		start = start + 1;
	j = start;
	*i = start;
	len = 0;
	while (arg[j] && arg[j] != '/')
	{
		j++;
		len++;
		(*i) = (*i) + 1;
	}
	return (ft_strndup_p(arg + start, len, ms));
}

char	*ft_make_first_path(char *arg, t_ms *ms)
{
	char	*path;
	int		i;
	int		last_slash;

	last_slash = 0;
	i = 0;
	while (arg[i])
	{
		if (arg[i] == '/')
			last_slash = i;
		if (ft_is_wildcard(arg[i]))
			break ;
		i++;
	}
	if (arg[0] == '/')
		return (ft_strdup_p("/", ms));
	if (last_slash == 0)
		return (ft_strdup_p(".", ms));
	path = ft_strndup_p(arg, last_slash, ms);
	return (path);
}
