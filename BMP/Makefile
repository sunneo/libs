# Project: BMP
# Makefile created by Dev-C++ 4.9.9.2

CC   = gcc
OBJ  = obj/bmp.o obj/main.o
LINKOBJ  = obj/bmp.o lib/Queue/obj/queue.o
INCS =  -I"/usr/include"  -I"include"  -I"lib/Queue/include"
BIN  = bin/libBMP.a
CFLAGS = $(INCS)   -ansi -fexpensive-optimizations -O3
RM = rm -f

.PHONY: all all-before all-after clean clean-custom

all:	all-before $(BIN) all-after
	

clean: clean-custom
	${RM} $(OBJ) $(BIN)

lib/Queue/obj/queue.o: lib/Queue/src/queue.c
	$(MAKE) -C lib/Queue

$(BIN): $(OBJ) lib/Queue/obj/queue.o
	ar rcs $(BIN) ${LINKOBJ}

obj/bmp.o: src/bmp.c
	$(CC) -c src/bmp.c -o obj/bmp.o $(CFLAGS)

obj/main.o: src/main.c
	$(CC) -c src/main.c -o obj/main.o $(CFLAGS)
