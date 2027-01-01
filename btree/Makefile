#1: pth
#2: plain
#3: cuda
#4: cuda
# the CUDA search is used only where nvcc is installed; otherwise the plain one
ifneq ($(shell which nvcc 2>/dev/null),)
FND_VERSION?=4
CUDA_OBJS=bpt_cu.o
CUDA_LIBS=-L/usr/local/cuda/lib -lcudart
else
FND_VERSION?=2
CUDA_OBJS=
CUDA_LIBS=
endif
TEST=test

OBJS=bpt.o $(CUDA_OBJS) bpt_pth.o

all: libbpt.so test

clean:
	rm -f libbpt.so $(OBJS)
cleanobj:
	rm -f $(OBJS)

remake:
	make clean
	make all

#test: bpt_test.c libbpt.so
#	gcc -o test bpt_test.c -L./ -lbpt 
#
test: bpt_test.c $(OBJS)
	gcc -o test bpt_test.c $(OBJS) $(CUDA_LIBS) -lpthread

libbpt.so: $(OBJS)
	gcc -shared -fPIC $(OBJS) -o libbpt.so -lpthread $(CUDA_LIBS)

bpt_cu.o: bpt_cu.cu
	nvcc -c bpt_cu.cu -o bpt_cu.o -O3

bpt_pth.o: bpt_pth.c
	gcc -fPIC -c bpt_pth.c -o bpt_pth.o

bpt.o: bpt.c
	gcc -fPIC -c bpt.c -o bpt.o -DFIND_VERSION=$(FND_VERSION)
