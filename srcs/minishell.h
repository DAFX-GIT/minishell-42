/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: etessoer <etessoer@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 15:09:34 by adastugu          #+#    #+#             */
/*   Updated: 2026/02/17 14:56:25 by etessoer         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define _XOPEN_SOURCE 700

# include "../libft/libft.h"
# include "ini/ini.h"
# include "assignement/assignement.h"
# include "ast/ast.h"
# include "builtin/builtin.h"
# include "errno.h"
# include "exec/exec.h"
# include "expand/expand.h"
# include "free/free.h"
# include "mini_libft/mini_libft.h"
# include "heredoc/heredoc.h"
# include "history/history.h"
# include "lexer/lexer.h"
# include "prompt/prompt.h"
# include "shell_gnl/shell_gnl.h"
# include "signals/signals.h"
# include "syntax_check/syntax_check.h"
# include <dirent.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdarg.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/wait.h>
# include <unistd.h>

extern volatile sig_atomic_t	g_status;
typedef struct s_ast_node		t_ast_node;

# define GENERAL 0
# define SQUOTE 1
# define DQUOTE 2
# define ESCAPE 3

# define WORD 1
# define PIPE 2
# define AND 3
# define OR 4
# define R_OUT 5 // >
# define R_IN 6 // <
# define R_APPEND 7 // >>
# define R_HD 8 // <<
# define R_HD_NO 11
# define L_PAREN 9
# define R_PAREN 10

# define NODE_CMD 1
# define NODE_PIPE 2
# define NODE_AND 3
# define NODE_OR 4
# define NODE_PAREN 5

# define INTER_NORMAL 1
# define INTER_INTER 2
# define INTER_N_NORMAL 3
# define INTER_N_INTER 4

# define STATE_PROMPT 1
# define STATE_HEREDOC 2

typedef struct s_token
{
	int		type;
	char	*content;
	int		quote;
}	t_token;

typedef struct s_redir
{
	int				type;
	char			*file;
	struct s_redir	*next;
}	t_redir;

typedef struct s_ast_node
{
	int			type;
	char		**args;
	t_redir		*redir;
	t_ast_node	*left;
	t_ast_node	*right;
}	t_ast_node;

typedef struct s_envll
{
	char			*key;
	char			*content;
	int				export;
	struct s_envll	*next;
}	t_envll;

typedef struct s_all_list
{
	t_list	*current;
	t_list	*head;
	t_list	*mid_list;
	t_list	*new_list;
}	t_all_list;

typedef struct s_ms
{
	t_ast_node	*node;
	t_envll		*envll;
	int			in_tmp_env;
	t_envll		*tmp;
	t_token		**tokens;
	t_all_list	all_list;
	char		*prog_name;
	int			prompt_i;
	char		*input;
	char		*cmd;
	int			cmd_nb;
	char		*line;
	char		*path;
	char		**envp;
	int			l_e_s;
	int			is_in_pipe;
	int			is_in_fork;
	int			pipe_fd[2];
	int			prev_fd;
	int			i_fd;
	int			o_fd;
	int			hd_nb;
	int			hd_line;
	int			non_interactive;
	int			getting_hd;
	int			expand_file_err;
	int			bk_fd[2];
}	t_ms;

void	set_err_code(t_ms *ms);
t_envll	*new_node(char *item, char *key, int export, t_ms *ms);
t_envll	*get_envll(char **envp, t_ms *ms);
void	ft_free_env(t_envll *env);
t_envll	*insert_end(t_ms *ms, char *item, char *key, int export);
void	free_all_exit(t_ms *ms);
void	handle_signal(int sig);
void	init_signal(void);
void	ft_set_shlvl(t_ms *ms);

#endif