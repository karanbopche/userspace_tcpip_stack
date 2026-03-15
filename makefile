flags=-std=c11 -Wall -Wextra -Werror -g -O0
includes= -Isource -Isource/mem_pool -Isource/tcp_ip_stack -Isource/tuntap
c_files=$(shell find source -name "*.c")
cpp_files=$(shell find source -name "*.cpp")


all:
	gcc $(flags) $(includes) $(c_files) -o main