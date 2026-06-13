LIB= libft/libft.a

OBJ_DIR:= objs

CC = cc

CFLAGS = -Wall -g -Wextra -Werror

SRCS_DIR = srcs
SRC_FILES = 	main.c  envll.c\
				exec/exec.c exec/run.c exec/exec_utils.c exec/path.c exec/prep.c exec/redir.c exec/builtin.c exec/builtin_utils.c exec/utils_path.c \
				lexer/lexer_utils.c lexer/lexer_utils2.c lexer/lexer_split.c \
				ast/ast_core.c ast/ast.c ast/command_node.c ast/create_node.c ast/make_redir.c ast/operator_node.c ast/redir.c ast/verif_type.c ast/free_ast.c \
				syntax_check/syntax_check.c syntax_check/syntax_check_ast.c syntax_check/syntax_check_operator.c syntax_check/syntax_check_paren.c syntax_check/syntax_check_redir.c \
				prompt/prompt.c prompt/prompt_utils.c prompt/prompt_utils_2.c prompt/prompt_utils_3.c prompt/prompt_utils_4.c \
				builtin/export.c builtin/export_utils.c builtin/unset.c builtin/cd.c builtin/cd_err.c builtin/echo.c builtin/env.c builtin/exit.c builtin/pwd.c builtin/history.c \
				expand/check_pattern.c expand/inter.c expand/utils_inter.c expand/expand_file.c expand/expand_file_utils.c expand/check_pattern_utils.c\
				expand/expand_heredoc.c expand/expand_heredoc_utils.c expand/expand_tild.c expand/sentinel.c expand/expand_utils_2.c expand/expand_utils_3.c expand/expand_utils_4.c\
				expand/expand.c expand/expand_wildcard.c expand/expand_wildcard_utils.c expand/expand_var.c expand/expand_var_utils.c expand/expand_utils.c \
				history/make_history.c \
				mini_libft/ft_itoa_p.c mini_libft/ft_lstnew_p.c mini_libft/ft_split_p.c mini_libft/ft_split_whitespace_p.c mini_libft/ft_strdup_p.c \
				mini_libft/ft_strndup_p.c mini_libft/ft_strjoin_free_p.c mini_libft/ft_strjoin_p.c \
				heredoc/heredoc.c heredoc/heredoc_utils.c heredoc/heredoc_expand.c \
				free/free.c free/free_utils.c \
				signals/signals.c \
				assignement/assignement.c assignement/set.c \
				shell_gnl/shell_gnl.c shell_gnl/shell_gnl_utils.c \
				ini/ini.c

SOURCES     = $(addprefix $(SRCS_DIR)/, $(SRC_FILES))

OBJECTS = $(SOURCES:$(SRCS_DIR)/%.c=$(OBJ_DIR)/%.o)

NAME= minishell

TOTAL_FILES := $(words $(SOURCES))
CURRENT_FILE = 0

GREEN= \033[0;32m
YELLOW= \033[1;33m
BLUE= \033[0;34m
RED= \033[0;31m
RESET= \033[0m

GEAR= ⚙
TRASH= 🗑

define progress_bar
	@if [ $(CURRENT_FILE) -eq 0 ]; then echo "$(BLUE)$(GEAR)  Compiling $(NAME) :$(RESET)"; fi
	@$(eval CURRENT_FILE=$(shell echo $$(( $(CURRENT_FILE) + 1 ))))
	@FILLED=$$(( $(CURRENT_FILE) * 20 / $(TOTAL_FILES) )); \
	EMPTY=$$(( 20 - FILLED )); \
	if [ $(CURRENT_FILE) -eq $(TOTAL_FILES) ]; then \
		COLOR="$(GREEN)"; \
	else \
		COLOR="$(YELLOW)"; \
	fi; \
	printf "\r$${COLOR}["; \
	i=0; while [ $$i -lt $$FILLED ]; do printf "♥"; i=$$((i+1)); done; \
	i=0; while [ $$i -lt $$EMPTY ]; do printf " "; i=$$((i+1)); done;
	printf "] %3d%% $(RESET)" $$(( $(CURRENT_FILE) * 100 / $(TOTAL_FILES) ))
endef

SPEED = 0.05

define launch_rocket
	@printf "\033[?25l"

	#Frame 1
	@printf "\033[20A|  |  /\  |----------------------|     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 2
	@printf "\033[20A|  |  /\  |--------------------- |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 3
	@printf "\033[20A|  |  /\  |--------------------  |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 4
	@printf "\033[20A|  |  /\  |-------------------   |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 5
	@printf "\033[20A|  |  /\  |------------------    |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 6
	@printf "\033[20A|  |  /\  |-----------------     |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 7
	@printf "\033[20A|  |  /\  |----------------      |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 8
	@printf "\033[20A|  |  /\  |---------------       |     /\     |                      |\n"
	@printf "\033[19B"
	@sleep $(SPEED)

	#Frame 9
	@printf "\033[20A|  |  /\  |--------------        |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|-------------- |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |-------------- |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 10
	@printf "\033[20A|  |  /\  |-------------         |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|-------------  |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |-------------  |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 11
	@printf "\033[20A|  |  /\  |------------          |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|------------   |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |------------   |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 12
	@printf "\033[20A|  |  /\  |-----------           |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|-----------    |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |-----------    |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 13
	@printf "\033[20A|  |  /\  |----------            |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|----------     |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |----------     |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 14
	@printf "\033[20A|  |  /\  |---------             |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|---------      |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |---------      |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 15
	@printf "\033[20A|  |  /\  |--------              |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|--------       |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |--------       |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 16
	@printf "\033[20A|  |  /\  |-------               |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|-------        |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |-------        |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 17
	@printf "\033[20A|  |  /\  |------                |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|------         |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |------         |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 18
	@printf "\033[20A|  |  /\  |-----                 |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|-----          |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |-----          |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 19
	@printf "\033[20A|  |  /\  |----                  |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|----           |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |----           |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 20
	@printf "\033[20A|  |  /\  |---                   |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|---            |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |---            |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 21
	@printf "\033[20A|  |  /\  |--                    |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|--             |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |--             |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 22
	@printf "\033[20A|  |  /\  |-                     |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|-              |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |-              |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 23
	@printf "\033[20A|  |  /\  |                      |     /\     |                      |\n"
	@printf "\033[7B|  |/    \|               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033[3B|  |  /\  |               |/        |   .  |        \|               |\n"
	@printf "\033[7B"
	@sleep $(SPEED)

	#Frame 24
	@printf "\033[24A|                                      __                            |\n"
	@printf "\033||   /\/\/\                            /  \                           |\n"
	@printf "\033||  | \  / |                         /      \                         |\n"
	@printf "\033||  |  \/  |                       /          \                       |\n"
	@printf "\033||  |  /\  |                      |     /\     |                      |\n"
	@printf "\033||  | /  \ |                      |    /  \    |                      |\n"
	@printf "\033||  |/    \|                      |   /    \   |                      |\n"
	@printf "\033||  |\    /|                      |  | (  ) |  |                      |\n"
	@printf "\033||  | \  / |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |  \/  |                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  |  /\  |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  | /  \ |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |/    \|               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |\    /|               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  | \  / |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |  \/  |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |  /\  |               |/        |   .  |        \|               |\n"
	@printf "\033||  | /  \ |              /          |   .  |          \              |\n"
	@printf "\033||  |/    \|              (          |      |           )             |\n"
	@printf "\033||  |/\/\/\|               |    | |--|      |--| |    |               |\n"
	@printf "\033||  ------------------------/  \-----/  \/  \-----/  \----------------|\n"
	@printf "\033||                          \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||                           \/       \/  \/       \/                 |\n"
	@printf "\033||                           🔥       🔥  🔥     @Noctigne (etessoer) |\n"
	@sleep $(SPEED)

	#Frame 25
	@printf "\033[24A|                                     /  \                           |\n"
	@printf "\033||   /\/\/\                          /      \                         |\n"
	@printf "\033||  | \  / |                       /          \                       |\n"
	@printf "\033||  |  \/  |                      |     /\     |                      |\n"
	@printf "\033||  |  /\  |                      |    /  \    |                      |\n"
	@printf "\033||  | /  \ |                      |   /    \   |                      |\n"
	@printf "\033||  |/    \|                      |  | (  ) |  |                      |\n"
	@printf "\033||  |\    /|                      |  | (  ) |  |                      |\n"
	@printf "\033||  | \  / |                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  |  \/  |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  |  /\  |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  | /  \ |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |/    \|               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |\    /|               |    /    |   .  |    \    |               |\n"
	@printf "\033||  | \  / |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |  \/  |               |/        |   .  |        \|               |\n"
	@printf "\033||  |  /\  |              /          |   .  |          \              |\n"
	@printf "\033||  | /  \ |              (          |      |           )             |\n"
	@printf "\033||  |/    \|               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |/\/\/\|                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  ------------------------\\\\\\//-----\\\\\\//\\\\\\//-----\\\\\\//----------------|\n"
	@printf "\033||                           \/       \/  \/       \/                 |\n"
	@printf "\033||                           🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[1B"
	@sleep $(SPEED)

	#Frame 26
	@printf "\033[24A|                                   /      \                         |\n"
	@printf "\033||   /\/\/\                        /          \                       |\n"
	@printf "\033||  | \  / |                      |     /\     |                      |\n"
	@printf "\033||  |  \/  |                      |    /  \    |                      |\n"
	@printf "\033||  |  /\  |                      |   /    \   |                      |\n"
	@printf "\033||  | /  \ |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |/    \|                      |  | (  ) |  |                      |\n"
	@printf "\033||  |\    /|                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  | \  / |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  |  \/  |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |  /\  |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  | /  \ |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |/    \|               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |\    /|               |  /      |   .  |      \  |               |\n"
	@printf "\033||  | \  / |               |/        |   .  |        \|               |\n"
	@printf "\033||  |  \/  |              /          |   .  |          \              |\n"
	@printf "\033||  |  /\  |              (          |      |           )             |\n"
	@printf "\033||  | /  \ |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |/    \|                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |/\/\/\|                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  -------------------------\/-------\/--\/-------\/-----------------|\n"
	@printf "\033||                           🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B"
	@sleep $(SPEED)

	#Frame 27
	@printf "\033[24A|                                 /          \                       |\n"
	@printf "\033||   /\/\/\                       |     /\     |                      |\n"
	@printf "\033||  | \  / |                      |    /  \    |                      |\n"
	@printf "\033||  |  \/  |                      |   /    \   |                      |\n"
	@printf "\033||  |  /\  |                      |  | (  ) |  |                      |\n"
	@printf "\033||  | /  \ |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |/    \|                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  |\    /|                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  | \  / |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |  \/  |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |  /\  |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  | /  \ |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |/    \|               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |\    /|               |/        |   .  |        \|               |\n"
	@printf "\033||  | \  / |              /          |   .  |          \              |\n"
	@printf "\033||  |  \/  |              (          |      |           )             |\n"
	@printf "\033||  |  /\  |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  | /  \ |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |/    \|                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |/\/\/\|                 \/       \/  \/       \/                 |\n"
	@printf "\033||  -------------------------🔥-------🔥--🔥-------🔥-----------------|\n"
	@printf "\033[2B|                                               @Noctigne (etessoer) |\n"
	@sleep $(SPEED)

	#Frame 28
	@printf "\033[24A|                                |     /\     |                      |\n"
	@printf "\033||   /\/\/\                       |    /  \    |                      |\n"
	@printf "\033||  | \  / |                      |   /    \   |                      |\n"
	@printf "\033||  |  \/  |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |  /\  |                      |  | (  ) |  |                      |\n"
	@printf "\033||  | /  \ |                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  |/    \|                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  |\    /|               |----| |  |      |  | |----|               |\n"
	@printf "\033||  | \  / |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |  \/  |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |  /\  |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  | /  \ |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |/    \|               |/        |   .  |        \|               |\n"
	@printf "\033||  |\    /|              /          |   .  |          \              |\n"
	@printf "\033||  | \  / |              (          |      |           )             |\n"
	@printf "\033||  |  \/  |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |  /\  |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  | /  \ |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |/    \|                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |/\/\/\|                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|                                                                    |\n"
	@printf "\033[1B"
	@sleep $(SPEED)

	#Frame 29
	@printf "\033[24A|                                |    /  \    |                      |\n"
	@printf "\033||   /\/\/\                       |   /    \   |                      |\n"
	@printf "\033||  | \  / |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |  \/  |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |  /\  |                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  | /  \ |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  |/    \|               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |\    /|               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  | \  / |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |  \/  |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |  /\  |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  | /  \ |               |/        |   .  |        \|               |\n"
	@printf "\033||  |/    \|              /          |   .  |          \              |\n"
	@printf "\033||  |\    /|              (          |      |           )             |\n"
	@printf "\033||  | \  / |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |  \/  |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |  /\  |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  | /  \ |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |/    \|                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|                                                                    |\n"
	@printf "\033[2B"
	@sleep $(SPEED)

	#Frame 30
	@printf "\033[24A|                                |   /    \   |                      |\n"
	@printf "\033||   /\/\/\                       |  | (  ) |  |                      |\n"
	@printf "\033||  | \  / |                      |  | (  ) |  |                      |\n"
	@printf "\033||  |  \/  |                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  |  /\  |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  | /  \ |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |/    \|               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |\    /|               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  | \  / |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |  \/  |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |  /\  |               |/        |   .  |        \|               |\n"
	@printf "\033||  | /  \ |              /          |   .  |          \              |\n"
	@printf "\033||  |/    \|              (          |      |           )             |\n"
	@printf "\033||  |\    /|               |    | |--|      |--| |    |               |\n"
	@printf "\033||  | \  / |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |  \/  |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |  /\  |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  | /  \ |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  ------------------------------------------------------------------|\n"
	@printf "\033[3B"
	@sleep $(SPEED)

	#Frame 31
	@printf "\033[24A|                                |  | (  ) |  |                      |\n"
	@printf "\033||   /\/\/\                       |  | (  ) |  |                      |\n"
	@printf "\033||  | \  / |                 /\   |  |      |  |   /\                 |\n"
	@printf "\033||  |  \/  |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  |  /\  |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  | /  \ |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |/    \|               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |\    /|               |    /    |   .  |    \    |               |\n"
	@printf "\033||  | \  / |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |  \/  |               |/        |   .  |        \|               |\n"
	@printf "\033||  |  /\  |              /          |   .  |          \              |\n"
	@printf "\033||  | /  \ |              (          |      |           )             |\n"
	@printf "\033||  |/    \|               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |\    /|                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  | \  / |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |  \/  |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |  /\  |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |/\/\/\|                                                          |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 32
	@printf "\033[24A|                                |  | (  ) |  |                      |\n"
	@printf "\033||   /\/\/\                  /\   |  |      |  |   /\                 |\n"
	@printf "\033||  | \  / |                /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  |  \/  |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |  /\  |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  | /  \ |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |/    \|               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |\    /|               |  /      |   .  |      \  |               |\n"
	@printf "\033||  | \  / |               |/        |   .  |        \|               |\n"
	@printf "\033||  |  \/  |              /          |   .  |          \              |\n"
	@printf "\033||  |  /\  |              (          |      |           )             |\n"
	@printf "\033||  | /  \ |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |/    \|                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |\    /|                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  | \  / |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |  \/  |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |/    \|                                                          |\n"
	@printf "\033||  |/\/\/\|                 @@       @@  @@       @@                 |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 33
	@printf "\033[24A|                           /\   |  |      |  |   /\                 |\n"
	@printf "\033||   /\/\/\                 /  \  |  |      |  |  /  \                |\n"
	@printf "\033||  | \  / |               |----| |  |      |  | |----|               |\n"
	@printf "\033||  |  \/  |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |  /\  |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  | /  \ |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |/    \|               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |\    /|               |/        |   .  |        \|               |\n"
	@printf "\033||  | \  / |              /          |   .  |          \              |\n"
	@printf "\033||  |  \/  |              (          |      |           )             |\n"
	@printf "\033||  |  /\  |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  | /  \ |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |/    \|                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |\    /|                 \/       \/  \/       \/                 |\n"
	@printf "\033||  | \  / |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  | /  \ |                                                          |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/\/\/\|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 34
	@printf "\033[24A|                          /  \  |  |      |  |  /  \                |\n"
	@printf "\033||   /\/\/\                |----| |  |      |  | |----|               |\n"
	@printf "\033||  | \  / |               |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  |  \/  |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |  /\  |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  | /  \ |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |/    \|               |/        |   .  |        \|               |\n"
	@printf "\033||  |\    /|              /          |   .  |          \              |\n"
	@printf "\033||  | \  / |              (          |      |           )             |\n"
	@printf "\033||  |  \/  |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |  /\  |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  | /  \ |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |/    \|                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |\    /|                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |  /\  |                                                          |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/\/\/\|               @@@@@@   @@@@@@@@@@   @@@@@@               |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 35
	@printf "\033[24A|                         |----| |  |      |  | |----|               |\n"
	@printf "\033||   /\/\/\                |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||  | \  / |               |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  |  \/  |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |  /\  |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  | /  \ |               |/        |   .  |        \|               |\n"
	@printf "\033||  |/    \|              /          |   .  |          \              |\n"
	@printf "\033||  |\    /|              (          |      |           )             |\n"
	@printf "\033||  | \  / |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |  \/  |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |  /\  |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  | /  \ |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |/    \|                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |  \/  |                                                          |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|               @@@@@@   @@@@@@@@@@   @@@@@@               |\n"
	@printf "\033||  |/\/\/\|              @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@              |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 36
	@printf "\033[24A|                         |    | | /|   .  |\ | |    |               |\n"
	@printf "\033||   /\/\/\                |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||  | \  / |               |    /    |   .  |    \    |               |\n"
	@printf "\033||  |  \/  |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |  /\  |               |/        |   .  |        \|               |\n"
	@printf "\033||  | /  \ |              /          |   .  |          \              |\n"
	@printf "\033||  |/    \|              (          |      |           )             |\n"
	@printf "\033||  |\    /|               |    | |--|      |--| |    |               |\n"
	@printf "\033||  | \  / |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |  \/  |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |  /\  |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  | /  \ |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  | \  / |                                                          |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|            @@@@@@@@@  @@@@@@@@@@@@  @@@@@@@@@            |\n"
	@printf "\033||  |/\/\/\|           @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@           |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 37
	@printf "\033[24A|                         |    | /  |   .  |  \ |    |               |\n"
	@printf "\033||   /\/\/\                |    /    |   .  |    \    |               |\n"
	@printf "\033||  | \  / |               |  /      |   .  |      \  |               |\n"
	@printf "\033||  |  \/  |               |/        |   .  |        \|               |\n"
	@printf "\033||  |  /\  |              /          |   .  |          \              |\n"
	@printf "\033||  | /  \ |              (          |      |           )             |\n"
	@printf "\033||  |/    \|               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |\    /|                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  | \  / |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |  \/  |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |  /\  |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |\    /|                                                          |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                @@@@    @@@@@@@@@@    @@@@                |\n"
	@printf "\033||  |/    \|            @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@            |\n"
	@printf "\033||  |/\/\/\|           @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@           |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 38
	@printf "\033[24A|                         |    /    |   .  |    \    |               |\n"
	@printf "\033||   /\/\/\                |  /      |   .  |      \  |               |\n"
	@printf "\033||  | \  / |               |/        |   .  |        \|               |\n"
	@printf "\033||  |  \/  |              /          |   .  |          \              |\n"
	@printf "\033||  |  /\  |              (          |      |           )             |\n"
	@printf "\033||  | /  \ |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |/    \|                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |\    /|                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  | \  / |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |  \/  |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |/    \|                                                          |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@    @@@@@@@@@@    @@@@                |\n"
	@printf "\033||  |/    \|           @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@           |\n"
	@printf "\033||  |/\/\/\|          @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@          |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 39
	@printf "\033[24A|                         |  /      |   .  |      \  |               |\n"
	@printf "\033||   /\/\/\                |/        |   .  |        \|               |\n"
	@printf "\033||  | \  / |              /          |   .  |          \              |\n"
	@printf "\033||  |  \/  |              (          |      |           )             |\n"
	@printf "\033||  |  /\  |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  | /  \ |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |/    \|                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |\    /|                 \/       \/  \/       \/                 |\n"
	@printf "\033||  | \  / |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  | /  \ |                                                          |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |               @@@@@@   @@@@@@@@@@   @@@@@@               |\n"
	@printf "\033||  |/    \|          @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@          |\n"
	@printf "\033||  |/\/\/\|         @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@         |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 40
	@printf "\033[24A|                         |/        |   .  |        \|               |\n"
	@printf "\033||   /\/\/\               /          |   .  |          \              |\n"
	@printf "\033||  | \  / |              (          |      |           )             |\n"
	@printf "\033||  |  \/  |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |  /\  |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  | /  \ |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |/    \|                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |\    /|                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |  /\  |                                                          |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  |/    \|        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@        |\n"
	@printf "\033||  |/\/\/\|       @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@       |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 41
	@printf "\033[24A|                        /          |   .  |          \              |\n"
	@printf "\033||   /\/\/\               (          |      |           )             |\n"
	@printf "\033||  | \  / |               |    | |--|      |--| |    |               |\n"
	@printf "\033||  |  \/  |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |  /\  |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  | /  \ |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |/    \|                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |  \/  |                                                          |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  | /  \ |            @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@            |\n"
	@printf "\033||  |/    \|      @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@      |\n"
	@printf "\033||  |/\/\/\|     @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@     |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 42
	@printf "\033[24A|                        (          |      |           )             |\n"
	@printf "\033||   /\/\/\                |    | |--|      |--| |    |               |\n"
	@printf "\033||  | \  / |                /  \     /  \/  \     /  \                |\n"
	@printf "\033||  |  \/  |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |  /\  |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  | /  \ |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  | \  / |                                                          |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  |  /\  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  | /  \ |            @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@            |\n"
	@printf "\033||  |/    \|    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    |\n"
	@printf "\033||  |/\/\/\|  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 43
	@printf "\033[24A|                         |    | |--|      |--| |    |               |\n"
	@printf "\033||   /\/\/\                 /  \     /  \/  \     /  \                |\n"
	@printf "\033||  | \  / |                \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  |  \/  |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |  /\  |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |\    /|                                                          |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  |  \/  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  |  /\  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  | /  \ |            @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@            |\n"
	@printf "\033||  |/    \| @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ |\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 44
	@printf "\033[24A|                          /  \     /  \/  \     /  \                |\n"
	@printf "\033||   /\/\/\                 \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||  | \  / |                 \/       \/  \/       \/                 |\n"
	@printf "\033||  |  \/  |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |/    \|                                                          |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  /\  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|               @@@@@@    @@@@@@@@    @@@@@@               |\n"
	@printf "\033||  | \  / |               @@@@@@   @@@@@@@@@@   @@@@@@               |\n"
	@printf "\033||  |  \/  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  |  /\  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  | /  \ |            @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@            |\n"
	@printf "\033||  |/    \| @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ |\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 45
	@printf "\033[24A|                          \\\\\\//     \\\\\\//\\\\\\//     \\\\\\//                |\n"
	@printf "\033||   /\/\/\                  \/       \/  \/       \/                 |\n"
	@printf "\033||  | \  / |                 🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  | /  \ |                                                          |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  /\  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|               @@@@@@    @@@@@@@@    @@@@@@               |\n"
	@printf "\033||  | \  / |               @@@@@@   @@@@@@@@@@   @@@@@@               |\n"
	@printf "\033||  |  \/  |              @@@@@@@@  @@@@@@@@@@  @@@@@@@@              |\n"
	@printf "\033||  |  /\  |@             @@@@@@@@  @@@@@@@@@@  @@@@@@@@             @|\n"
	@printf "\033||  | /  \ |@@          @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@          @@|\n"
	@printf "\033||  |/    \|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 46
	@printf "\033[24A|                           \/       \/  \/       \/                 |\n"
	@printf "\033||   /\/\/\                  🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |  /\  |                                                          |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  /\  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|               @@@@@@    @@@@@@@@    @@@@@@               |\n"
	@printf "\033||  | \  / |@              @@@@@@   @@@@@@@@@@   @@@@@@              @|\n"
	@printf "\033||  |  \/  |@@            @@@@@@@@  @@@@@@@@@@  @@@@@@@@            @@|\n"
	@printf "\033||  |  /\  |@@            @@@@@@@@  @@@@@@@@@@  @@@@@@@@            @@|\n"
	@printf "\033||  | /  \ |@@@         @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@         @@@|\n"
	@printf "\033||  |/    \|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 47
	@printf "\033[24A|                           🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[2B|  |  \/  |                                                          |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  \/  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@              @@@@@@    @@@@@@@@    @@@@@@              @|\n"
	@printf "\033||  | \  / |@@             @@@@@@   @@@@@@@@@@   @@@@@@             @@|\n"
	@printf "\033||  |  \/  |@@@           @@@@@@@@  @@@@@@@@@@  @@@@@@@@           @@@|\n"
	@printf "\033||  |  /\  |@@@           @@@@@@@@  @@@@@@@@@@  @@@@@@@@           @@@|\n"
	@printf "\033||  | /  \ |@@@@        @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@        @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 48
	@printf "\033[24A|                           🔥       🔥  🔥       🔥                 |\n"
	@printf "\033[1B|  | \  / |                                                          |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  \/  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@              @@@@@@    @@@@@@@@    @@@@@@              @|\n"
	@printf "\033||  | \  / |@@             @@@@@@   @@@@@@@@@@   @@@@@@             @@|\n"
	@printf "\033||  |  \/  |@@@           @@@@@@@@  @@@@@@@@@@  @@@@@@@@           @@@|\n"
	@printf "\033||  |  /\  |@@@           @@@@@@@@  @@@@@@@@@@  @@@@@@@@           @@@|\n"
	@printf "\033||  | /  \ |@@@@         @@@@@@@@@  @@@@@@@@@@  @@@@@@@@@         @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  @@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 49
	@printf "\033[24A|                           🔥       🔥  🔥       🔥                 |\n"
	@printf "\033||   /\/\/\                                                           |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |\    /|                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  | \  / |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@              @@@@@@    @@@@@@@@    @@@@@@              @|\n"
	@printf "\033||  | \  / |@@             @@@@@@    @@@@@@@@    @@@@@@             @@|\n"
	@printf "\033||  |  \/  |@@@            @@@@@@   @@@@@@@@@@   @@@@@@            @@@|\n"
	@printf "\033||  |  /\  |@@@           @@@@@@@@  @@@@@@@@@@  @@@@@@@@           @@@|\n"
	@printf "\033||  | /  \ |@@@@         @@@@@@@@@  @@@@@@@@@@  @@@@@@@@@         @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  @@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 50
	@printf "\033[24A|                           @@       @@  @@       @@                 |\n"
	@printf "\033||   /\/\/\                  @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |/    \|                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |\    /|                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@     @@@@@@@@     @@@@               @|\n"
	@printf "\033||  | \  / |@@             @@@@@@    @@@@@@@@    @@@@@@             @@|\n"
	@printf "\033||  |  \/  |@@@            @@@@@@    @@@@@@@@    @@@@@@            @@@|\n"
	@printf "\033||  |  /\  |@@@            @@@@@@   @@@@@@@@@@   @@@@@@            @@@|\n"
	@printf "\033||  | /  \ |@@@@          @@@@@@@@  @@@@@@@@@@  @@@@@@@@          @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@   @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@   @@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 51
	@printf "\033[24A|                           @@       @@  @@       @@                 |\n"
	@printf "\033||   /\/\/\                  @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  | /  \ |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |/    \|                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@     @@@@@@@@     @@@@               @|\n"
	@printf "\033||  | \  / |@@              @@@@     @@@@@@@@     @@@@              @@|\n"
	@printf "\033||  |  \/  |@@@            @@@@@@    @@@@@@@@    @@@@@@            @@@|\n"
	@printf "\033||  |  /\  |@@@            @@@@@@    @@@@@@@@    @@@@@@            @@@|\n"
	@printf "\033||  | /  \ |@@@@          @@@@@@@@  @@@@@@@@@@  @@@@@@@@          @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@    @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@    @@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 52
	@printf "\033[24A|                           @@       @@  @@       @@                 |\n"
	@printf "\033||   /\/\/\                  @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  | /  \ |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@     @@@@@@@@     @@@@               @|\n"
	@printf "\033||  | \  / |@@              @@@@     @@@@@@@@     @@@@              @@|\n"
	@printf "\033||  |  \/  |@@@             @@@@     @@@@@@@@     @@@@             @@@|\n"
	@printf "\033||  |  /\  |@@@            @@@@@@    @@@@@@@@    @@@@@@            @@@|\n"
	@printf "\033||  | /  \ |@@@@           @@@@@@   @@@@@@@@@@   @@@@@@           @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@     @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@     @@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@  @@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 53
	@printf "\033[24A|                           @@       @@  @@       @@                 |\n"
	@printf "\033||   /\/\/\                  @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@       @@  @@       @@                 |\n"
	@printf "\033||  |  \/  |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  /\  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@     @@@@@@@@     @@@@               @|\n"
	@printf "\033||  | \  / |@@              @@@@     @@@@@@@@     @@@@              @@|\n"
	@printf "\033||  |  \/  |@@@             @@@@     @@@@@@@@     @@@@             @@@|\n"
	@printf "\033||  |  /\  |@@@             @@@@     @@@@@@@@     @@@@             @@@|\n"
	@printf "\033||  | /  \ |@@@@           @@@@@@    @@@@@@@@    @@@@@@           @@@@|\n"
	@printf "\033||  |/    \|@@@@@@@      @@@@@@@@@  @@@@@@@@@@  @@@@@@@@@      @@@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@@   @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@   @@@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 54
	@printf "\033[24A|                           @@       @@  @@       @@                 |\n"
	@printf "\033||   /\/\/\                  @@       @@  @@       @@                 |\n"
	@printf "\033||  | \  / |                 @@      @@@  @@@      @@                 |\n"
	@printf "\033||  |  \/  |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@     @@@@@@@@     @@@@               @|\n"
	@printf "\033||  | \  / |@@              @@@@     @@@@@@@@     @@@@              @@|\n"
	@printf "\033||  |  \/  |@@@             @@@@      @@@@@@      @@@@             @@@|\n"
	@printf "\033||  |  /\  |@@@             @@@@      @@@@@@      @@@@             @@@|\n"
	@printf "\033||  | /  \ |@@@@            @@@@     @@@@@@@@     @@@@            @@@@|\n"
	@printf "\033||  |/    \|@@@@@@        @@@@@@@    @@@@@@@@    @@@@@@@        @@@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@@     @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@     @@@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 55
	@printf "\033[24A|                           @@       @@  @@       @@                 |\n"
	@printf "\033||   /\/\/\                  @@      @@@  @@@      @@                 |\n"
	@printf "\033||  | \  / |                @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@     @@@@@@@@     @@@@               @|\n"
	@printf "\033||  | \  / |@@              @@@@      @@@@@@      @@@@              @@|\n"
	@printf "\033||  |  \/  |@@@              @@       @@@@@@       @@              @@@|\n"
	@printf "\033||  |  /\  |@@@              @@       @@@@@@       @@              @@@|\n"
	@printf "\033||  | /  \ |@@@@            @@@@      @@@@@@      @@@@            @@@@|\n"
	@printf "\033||  |/    \|@@@@@          @@@@@@    @@@@@@@@    @@@@@@          @@@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@@       @@@@@@@@@  @@@@@@@@@@  @@@@@@@@        @@@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 56
	@printf "\033[24A|                           @@      @@@  @@@      @@                 |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|@               @@@@      @@@@@@      @@@@               @|\n"
	@printf "\033||  | \  / |@@               @@       @@@@@@       @@               @@|\n"
	@printf "\033||  |  \/  |@@               @@        @@@@        @@               @@|\n"
	@printf "\033||  |  /\  |@@@              @@        @@@@        @@              @@@|\n"
	@printf "\033||  | /  \ |@@@              @@       @@@@@@       @@              @@@|\n"
	@printf "\033||  |/    \|@@@@            @@@@     @@@@@@@@     @@@@            @@@@|\n"
	@printf "\033||  |/\/\/\|@@@@@          @@@@@@    @@@@@@@@    @@@@@@          @@@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 57
	@printf "\033[24A|                          @@@@     @@@  @@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  |\    /|@                @@       @@@@@@       @@                @|\n"
	@printf "\033||  | \  / |@@               @@        @@@@        @@               @@|\n"
	@printf "\033||  |  \/  |@@                          @@                          @@|\n"
	@printf "\033||  |  /\  |@@                          @@                          @@|\n"
	@printf "\033||  | /  \ |@@@              @@        @@@@        @@              @@@|\n"
	@printf "\033||  |/    \|@@@              @@       @@@@@@       @@              @@@|\n"
	@printf "\033||  |/\/\/\|@@@@            @@@@     @@@@@@@@     @@@@            @@@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 58
	@printf "\033[24A|                          @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  |\    /|@                @@       @@@@@@       @@                @|\n"
	@printf "\033||  | \  / |@                @@        @@@@        @@                @|\n"
	@printf "\033||  |  \/  |@@                          @@                          @@|\n"
	@printf "\033||  |  /\  |@@                          @@                          @@|\n"
	@printf "\033||  | /  \ |@@               @@        @@@@        @@               @@|\n"
	@printf "\033||  |/    \|@@@              @@       @@@@@@       @@              @@@|\n"
	@printf "\033||  |/\/\/\|@@@             @@@@     @@@@@@@@     @@@@             @@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 59
	@printf "\033[24A|                          @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  | /  \ |                 @@       @@@@@@       @@                 |\n"
	@printf "\033||  |/    \|                 @@        @@@@        @@                 |\n"
	@printf "\033||  |\    /|@                @@        @@@@        @@                @|\n"
	@printf "\033||  | \  / |@                           @@                           @|\n"
	@printf "\033||  |  \/  |@@                                                      @@|\n"
	@printf "\033||  |  /\  |@@                                                      @@|\n"
	@printf "\033||  | /  \ |@@                          @@                          @@|\n"
	@printf "\033||  |/    \|@@@              @@        @@@@        @@              @@@|\n"
	@printf "\033||  |/\/\/\|@@@              @@       @@@@@@       @@              @@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 60
	@printf "\033[24A|                          @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |\    /|                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  |  \/  |                 @@       @@@@@@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@        @@@@        @@                 |\n"
	@printf "\033||  | /  \ |                 @@        @@@@        @@                 |\n"
	@printf "\033||  |/    \|                            @@                            |\n"
	@printf "\033||  |\    /|                            @@                            |\n"
	@printf "\033||  | \  / |@                                                        @|\n"
	@printf "\033||  |  \/  |@                                                        @|\n"
	@printf "\033||  |  /\  |@@                                                      @@|\n"
	@printf "\033||  | /  \ |@@                                                      @@|\n"
	@printf "\033||  |/    \|@@                          @@                          @@|\n"
	@printf "\033||  |/\/\/\|@@@              @@        @@@@        @@              @@@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 61
	@printf "\033[24A|                          @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | /  \ |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |/    \|                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  |\    /|                 @@       @@@@@@       @@                 |\n"
	@printf "\033||  | \  / |                 @@        @@@@        @@                 |\n"
	@printf "\033||  |  \/  |                 @@        @@@@        @@                 |\n"
	@printf "\033||  |  /\  |                            @@                            |\n"
	@printf "\033||  | /  \ |                            @@                            |\n"
	@printf "\033||  |/    \|                                                          |\n"
	@printf "\033||  |\    /|                                                          |\n"
	@printf "\033||  | \  / |                                                          |\n"
	@printf "\033||  |  \/  |@                                                        @|\n"
	@printf "\033||  |  /\  |@                                                        @|\n"
	@printf "\033||  | /  \ |@@                                                      @@|\n"
	@printf "\033||  |/    \|@@                                                      @@|\n"
	@printf "\033||  |/\/\/\|@@                          @@                          @@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 62
	@printf "\033[24A|                          @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  \/  |                @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  |  /\  |                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  | /  \ |                 @@       @@@@@@       @@                 |\n"
	@printf "\033||  |/    \|                 @@        @@@@        @@                 |\n"
	@printf "\033||  |\    /|                 @@        @@@@        @@                 |\n"
	@printf "\033||  | \  / |                            @@                            |\n"
	@printf "\033||  |  \/  |                            @@                            |\n"
	@printf "\033||  |  /\  |                                                          |\n"
	@printf "\033||  | /  \ |                                                          |\n"
	@printf "\033[3B|  |  \/  |                                                          |\n"
	@printf "\033||  |  /\  |@                                                        @|\n"
	@printf "\033||  | /  \ |@                                                        @|\n"
	@printf "\033||  |/    \|@@                                                      @@|\n"
	@printf "\033||  |/\/\/\|@@                                                      @@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 63
	@printf "\033[24A|                          @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||   /\/\/\                 @@@@     @@@@@@@@     @@@@                |\n"
	@printf "\033||  | \  / |                @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||  |  \/  |                 @@       @@@@@@       @@                 |\n"
	@printf "\033||  |  /\  |                 @@        @@@@        @@                 |\n"
	@printf "\033||  | /  \ |                 @@        @@@@        @@                 |\n"
	@printf "\033||  |/    \|                            @@                            |\n"
	@printf "\033||  |\    /|                            @@                            |\n"
	@printf "\033||  | \  / |                                                          |\n"
	@printf "\033||  |  \/  |                                                          |\n"
	@printf "\033[6B|  |  /\  |                                                          |\n"
	@printf "\033||  | /  \ |@                                                        @|\n"
	@printf "\033||  |/    \|@                                                        @|\n"
	@printf "\033||  |/\/\/\|@@                                                      @@|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 64
	@printf "\033[24A|                          @@@@      @@@@@@      @@@@                |\n"
	@printf "\033||   /\/\/\                  @@       @@@@@@       @@                 |\n"
	@printf "\033||  | \  / |                 @@        @@@@        @@                 |\n"
	@printf "\033||  |  \/  |                 @@        @@@@        @@                 |\n"
	@printf "\033||  |  /\  |                            @@                            |\n"
	@printf "\033||  | /  \ |                            @@                            |\n"
	@printf "\033||  |/    \|                                                          |\n"
	@printf "\033||  |\    /|                                                          |\n"
	@printf "\033[9B|  | /  \ |                                                          |\n"
	@printf "\033||  |/    \|@                                                        @|\n"
	@printf "\033||  |/\/\/\|@                                                        @|\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 65
	@printf "\033[24A|                           @@        @@@@        @@                 |\n"
	@printf "\033||   /\/\/\                  @@        @@@@        @@                 |\n"
	@printf "\033||  | \  / |                            @@                            |\n"
	@printf "\033||  |  \/  |                            @@                            |\n"
	@printf "\033||  |  /\  |                                                          |\n"
	@printf "\033||  | /  \ |                                                          |\n"
	@printf "\033[12B|  |/    \|                                                          |\n"
	@printf "\033||  |/\/\/\|                                                          |\n"
	@printf "\033[4B"
	@sleep $(SPEED)

	#Frame 66
	@printf "\033[24A|                                      @@                            |\n"
	@printf "\033||   /\/\/\                             @@                            |\n"
	@printf "\033||  | \  / |                                                          |\n"
	@printf "\033||  |  \/  |                                                          |\n"
	@printf "\033[20B"
	@sleep $(SPEED)

	#Frame 67
	@printf "\033[24A|                                                                    |\n"
	@printf "\033||   /\/\/\                                                           |\n"
	@printf "\033[22B"
	@sleep $(SPEED)
	@printf "\033[?25h"
	@cat <<'EOF'
EOF
endef

define rocket
	@printf "\n"
	@cat <<'EOF'
	|                                      __                            |
	|   /\/\/\                            /  \                           |
	|  | \  / |                         /      \                         |
	|  |  \/  |                       /          \                       |
	|  |  /\  |----------------------|     /\     |                      |
	|  | /  \ |                      |    /  \    |                      |
	|  |/    \|                      |   /    \   |                      |
	|  |\    /|                      |  | (  ) |  |                      |
	|  | \  / |                      |  | (  ) |  |                      |
	|  |  \/  |                 /\   |  |      |  |   /\                 |
	|  |  /\  |                /  \  |  |      |  |  /  \                |
	|  | /  \ |               |----| |  |      |  | |----|               |
	|  |/    \|---------------|    | | /|   .  |\ | |    |               |
	|  |\    /|               |    | /  |   .  |  \ |    |               |
	|  | \  / |               |    /    |   .  |    \    |               |
	|  |  \/  |               |  /      |   .  |      \  |               |
	|  |  /\  |---------------|/        |   .  |        \|               |
	|  | /  \ |              /          |   .  |          \              |
	|  |/    \|              (          |      |           )             |
	|  |/\/\/\|               |    | |--|      |--| |    |               |
	|  ------------------------/  \-----/  \/  \-----/  \----------------|
	|                          \\//     \\//\\//     \\//                |
	|                           \/       \/  \/       \/                 |
	|                                               @Noctigne (etessoer) |
EOF
endef

all:
	@$(MAKE) --no-print-directory $(NAME)

$(LIB):
	@$(MAKE) --no-print-directory -C libft

$(OBJ_DIR)/%.o: $(SRCS_DIR)/%.c
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -I includes -I libft -c $< -o $@
	$(call progress_bar)

$(NAME): $(LIB) $(OBJECTS)
	@printf "\n"
	@$(CC) $(CFLAGS) $(OBJECTS) -Llibft -lft -o $(NAME) -lreadline

rocket: re
	$(call rocket)
	$(call launch_rocket)

clean:
	@$(eval CURRENT_FILE=0)
	@echo "$(RED)$(TRASH)  Removing objects ($(NAME))$(RESET)"
	@rm -rf $(OBJECTS)
	@$(MAKE) --no-print-directory -C libft clean

fclean:
	@echo "$(RED)$(TRASH)  Removing objects ($(NAME))$(RESET)"
	@rm -rf $(OBJECTS)
	@echo "$(RED)$(TRASH)  Removing binary  ($(NAME))$(RESET)"
	@rm -rf $(NAME) $(OBJ_DIR)
	@$(MAKE) --no-print-directory -C libft fclean

re: fclean all

.PHONY : all clean fclean re rocket e ee er r E
.ONESHELL: