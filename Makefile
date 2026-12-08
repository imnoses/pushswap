# **************************************************************************** #
#                                                                              #
#                                                        :::      ::::::::     #
#    Makefile                                          :+:      :+:    :+:     #
#                                                    +:+ +:+         +:+       #
#    By: spuschma <spuschma@student.42vienna.com>  #+#  +:+       +#+          #
#                                                +#+#+#+#+#+   +#+             #
#    Created: 2026/10/24 16:22:11 by spuschma         #+#    #+#               #
#    Updated: 2026/12/08 14:54:31 by spuschma        ###   ########.fr         #
#                                                                              #
# **************************************************************************** #

MAKEFLAGS += --no-print-directory
NAME = push_swap
B_NAME = checker

CC = cc

CFLAGS = -Wall -Wextra -Werror -O2
CPPFLAGS = -MMD -MP -I. -Iinclude -I$(LIBFT_DIR)
RM = rm -f

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

OBJ_DIR_ROOT = obj
OBJ_DIR = $(OBJ_DIR_ROOT)/push_swap
B_OBJ_DIR = $(OBJ_DIR_ROOT)/bonus
SRC_DIR = src

SRCS		= $(SRC_DIR)/algos/common/helpers.c \
			  $(SRC_DIR)/algos/medium/ksort.c \
			  $(SRC_DIR)/algos/quicky_dp/chunks.c \
			  $(SRC_DIR)/algos/quicky_dp/dp.c \
			  $(SRC_DIR)/algos/quicky_dp/dp_table.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_bfs.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_bfs_solver.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_codec.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_codec_perm_rank.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_ops.c \
			  $(SRC_DIR)/algos/quicky_dp/locations.c \
			  $(SRC_DIR)/algos/quicky_dp/quicky_dp.c \
			  $(SRC_DIR)/algos/quicky_dp/routes.c \
			  $(SRC_DIR)/algos/selector.c \
			  $(SRC_DIR)/algos/simple/greedy_cost.c \
			  $(SRC_DIR)/algos/simple/greedy_execute.c \
			  $(SRC_DIR)/algos/simple/greedy_insertion.c \
			  $(SRC_DIR)/algos/simple/greedy_small.c \
			  $(SRC_DIR)/algos/simple/greedy_target.c \
			  $(SRC_DIR)/bench/bench.c \
			  $(SRC_DIR)/bench/print_error/printferr.c \
			  $(SRC_DIR)/bench/print_error/printerr_formats.c \
			  $(SRC_DIR)/main.c \
			  $(SRC_DIR)/ops/ops_logic.c \
			  $(SRC_DIR)/ops/ops_table.c \
			  $(SRC_DIR)/optimization/mergepass.c \
			  $(SRC_DIR)/optimization/mergepass_helpers.c \
			  $(SRC_DIR)/ops/push_swap_ops.c \
			  $(SRC_DIR)/ops/push_swap_reverse_rotate_ops.c \
			  $(SRC_DIR)/ops/push_swap_rotate_ops.c \
			  $(SRC_DIR)/parsing/compute_disorder.c \
			  $(SRC_DIR)/parsing/parsing.c \
			  $(SRC_DIR)/parsing/splitws.c \
			  $(SRC_DIR)/stack/stack.c \
			  $(SRC_DIR)/stack/stack_ops.c \
			  $(SRC_DIR)/utils/data.c \
			  $(SRC_DIR)/utils/helpers.c

B_SRCS		= $(SRC_DIR)/algos/common/helpers.c \
			  $(SRC_DIR)/algos/medium/ksort.c \
			  $(SRC_DIR)/algos/quicky_dp/chunks.c \
			  $(SRC_DIR)/algos/quicky_dp/dp.c \
			  $(SRC_DIR)/algos/quicky_dp/dp_table.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_bfs.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_bfs_solver.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_codec.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_codec_perm_rank.c \
			  $(SRC_DIR)/algos/quicky_dp/leaf_ops.c \
			  $(SRC_DIR)/algos/quicky_dp/locations.c \
			  $(SRC_DIR)/algos/quicky_dp/quicky_dp.c \
			  $(SRC_DIR)/algos/quicky_dp/routes.c \
			  $(SRC_DIR)/algos/selector.c \
			  $(SRC_DIR)/algos/simple/greedy_cost.c \
			  $(SRC_DIR)/algos/simple/greedy_execute.c \
			  $(SRC_DIR)/algos/simple/greedy_insertion.c \
			  $(SRC_DIR)/algos/simple/greedy_small.c \
			  $(SRC_DIR)/algos/simple/greedy_target.c \
			  $(SRC_DIR)/bench/bench.c \
			  $(SRC_DIR)/bench/print_error/printferr.c \
			  $(SRC_DIR)/bench/print_error/printerr_formats.c \
			  $(SRC_DIR)/_bonus.c \
			  $(SRC_DIR)/ops/ops_logic.c \
			  $(SRC_DIR)/ops/ops_table.c \
			  $(SRC_DIR)/optimization/mergepass.c \
			  $(SRC_DIR)/optimization/mergepass_helpers.c \
			  $(SRC_DIR)/ops/push_swap_ops.c \
			  $(SRC_DIR)/ops/push_swap_reverse_rotate_ops.c \
			  $(SRC_DIR)/ops/push_swap_rotate_ops.c \
			  $(SRC_DIR)/parsing/compute_disorder.c \
			  $(SRC_DIR)/parsing/parsing.c \
			  $(SRC_DIR)/parsing/splitws.c \
			  $(SRC_DIR)/stack/stack.c \
			  $(SRC_DIR)/stack/stack_ops.c \
			  $(SRC_DIR)/utils/data.c \
			  $(SRC_DIR)/utils/get_next_line_bonus.c \
			  $(SRC_DIR)/utils/helpers.c

OBJS = $(SRCS:%.c=$(OBJ_DIR)/%.o)

B_OBJS = $(B_SRCS:%.c=$(B_OBJ_DIR)/%.o)

DEPS = $(OBJS:.o=.d)

B_DEPS = $(B_OBJS:.o=.d)

all: $(LIBFT) $(NAME)

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(B_NAME)

$(B_NAME): $(LIBFT) $(B_OBJS)
	$(CC) $(B_OBJS) $(LIBFT) -o $(B_NAME)

$(OBJ_DIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(B_OBJ_DIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

$(LIBFT): libft ;

libft:
	@$(MAKE) -C $(LIBFT_DIR)

clean:
	$(RM) -r $(OBJ_DIR)
	$(RM) -r $(B_OBJ_DIR)
	$(RM) -r $(OBJ_DIR_ROOT)
	@$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	$(RM) $(NAME)
	$(RM) $(B_NAME)
	@$(MAKE) -C $(LIBFT_DIR) fclean

re:
	$(MAKE) fclean
	$(MAKE) all

compiledb: fclean
	compiledb -n make

-include $(DEPS)

-include $(B_DEPS)

.PHONY: all clean fclean re compiledb libft bonus
