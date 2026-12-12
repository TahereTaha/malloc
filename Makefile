
BIN_DIR		=	bin
SRC_DIR		=	src
INC_DIR		=	inc
TEST_DIR	=	test
SUBMODULE_DIR	=	submodules

RM	=	rm
AR	=	ar
AS	=	nasm
CC	=	cc
CXX	=	c++
LD	=	ld

RMFLAGS		:=	-rf
ARFLAGS		:=	rcs
ASFLAGS		:=	-felf64
CCFLAGS		:=	-Wall -Wextra -Werror -MMD 
CXXFLAGS	:=	-Wall -Wextra -Werror -MMD
LDFLAGS		:=	

LIBFT_DIR	=	$(SUBMODULE_DIR)/libft
LIBFT		=	$(LIBFT_DIR)/libft.a

SUBMODULE	=	$(LIBFT_DIR)
LIBS		=	$(LIBFT)

CINC		:=	-I$(BIN_DIR)
CINC		+=	-I$(INC_DIR)
CINC		+=	-I$(SRC_DIR)
CINC		+=	-I$(LIBFT_DIR)/inc
CXXFLAGS	+=	$(CINC)
CCFLAGS		+=	$(CINC)

CDEBUG		:=	-g #-fsanitize=address #-fsanitize=leak
CXXFLAGS	+=	$(CDEBUG)
CCFLAGS		+=	$(CDEBUG)



ifneq ($(bonus),)
	CCFLAGS		+=	-D BONUS
endif

ifneq ($(bonus_threaded),)
	CCFLAGS		+=	-D BONUS_THREADED
endif

ifneq ($(bonus_debug_log),)
	CCFLAGS		+=	-D BONUS_DEBUG_LOG
endif

ifneq ($(bonus_defragment),)
	CCFLAGS		+=	-D BONUS_DEFRAGMENT
endif

ifneq ($(bonus_history),)
	CCFLAGS		+=	-D BONUS_HISTORY
endif

ifneq ($(bonus_hex_dump),)
	CCFLAGS		+=	-D BONUS_HEX_DUMP
endif



ifeq ($(HOSTTYPE),)
	HOSTTYPE	:=	$(shell uname -m)_$(shell uname -s)
endif

NAME	=	libft_malloc.so

DLIB	=	libft_malloc_$(HOSTTYPE).so

OBJ	:=	malloc.o			\
		free.o				\
		realloc.o			\
		show_alloc_mem.o		\
						\
		zone_type_range.o		\
						\
		get_zone_type.o			\
		get_block_size.o		\
						\
		alloc_tiny_zone.o		\
		alloc_small_zone.o		\
		alloc_large_zone.o		\
						\
		get_block.o			\
		get_zone.o			\
						\
		is_zone_clear.o			\
						\
		get_prev_zone.o			\
		get_last_zone.o			\
						\
		get_first_fit.o			\
						\
		get_zone_count.o		\
		inside_alloc.o			\
		globals.o			\
		get_next_block.o		\
		get_prev_block.o		\
						\
		show_alloc_mem_hex_dump.o	\
		alloc_history.o			\
						\
		ft_print_byte.o			\
		ft_print_dec.o			\
		ft_print_hex.o			\
		ft_ultoa_dec_buff.o		\
		ft_ultoa_hex_buff.o		\

OBJ		:=	$(addprefix $(BIN_DIR)/, $(OBJ))

DEP		:=	$(OBJ:.o=.d)

VPATH	+=	$(SRC_DIR)
VPATH	+=	:$(SRC_DIR)/utils

all:		$(BIN_DIR) $(NAME) Makefile

$(NAME): $(DLIB)
	ln -sf $(DLIB) $@
	
$(DLIB): $(LIBS) $(OBJ) Makefile
	$(CC) $(CCFLAGS) $(OBJ) $(LIBS) -shared -o $@

$(BIN_DIR)/%.o:	%.c Makefile
	$(CC) $(CCFLAGS) -fPIC -fvisibility=hidden -c $< -o $@

$(BIN_DIR):
	@mkdir -p $@

$(LIBFT):
	@if [ ! -f $(LIBFT_DIR)/Makefile ]; then \
		git submodule init ; \
		git submodule update ; \
	fi
	make -C $(LIBFT_DIR)

clean:
	$(RM) $(RMFLAGS) $(BIN_DIR)
	make -C $(LIBFT_DIR) clean

fclean:
	$(RM) $(RMFLAGS) $(BIN_DIR)
	$(RM) $(RMFLAGS) $(NAME)
	$(RM) $(RMFLAGS) $(DLIB)
	$(RM) $(RMFLAGS) $(TEST_DIR)/test.run
	$(RM) $(RMFLAGS) $(TEST_DIR)/test.d
	make -C $(LIBFT_DIR) fclean

re: fclean all

test:$(DLIB)
	$(CC) $(CCFLAGS) $(TEST_DIR)/test.c $(LIBS) -o $(TEST_DIR)/test.run -L./ -lft_malloc
	./run_with_my_malloc.sh $(TEST_DIR)/test.run


-include $(DEP)

.PHONY:	all clean fclean re test
