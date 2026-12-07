#!/usr/bin/env bash


export LD_LIBRARY_PATH=.

if ls libft_malloc.so 1> /dev/null 2> /dev/null; then
	export LD_PRELOAD=./libft_malloc_x86_64_Linux.so;
else
	echo $'\033[31;1mNO FILE NAMED \033[0m"libft_malloc.so"';
	echo $'\033[31;1mPLEASE BUILD BEFORE RUNING AGAIN THIS COMMAND\033[0m';
	exit 1;
fi

#echo $LD_LIBRARY_PATH
#echo $LD_PRELOAD

exec $@

