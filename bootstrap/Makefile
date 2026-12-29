COMPILER := clang
FILES := src/main.c src/lexer.c src/shared.c
INCLUDES :=
FLAGS := 
PROD_FLAGS := -O3
DEBUG_FLAGS := -Wall -Wextra -Werror -O0
OUTPUT := ./bin/nhk.exe


ALL_FLAGS := $(COMPILER) $(FILES) $(INCLUDES) $(FLAGS)


all: debug

debug:
	$(ALL_FLAGS) $(DEBUG_FLAGS) -o $(OUTPUT)

prod:
	$(ALL_FLAGS) $(PROD_FLAGS) -o $(OUTPUT)
