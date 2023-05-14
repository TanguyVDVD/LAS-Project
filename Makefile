CFLAGS =-std=c11 -pedantic -Wall -Wvla -Werror -D_DEFAULT_SOURCE
ALL = zombie labo controller

all: $(ALL)

zombie: header.h  utils_v2.o zombie.o
	cc $(CFLAGS) -o zombie utils_v2.o zombie.o


zombie.o: utils_v2.h zombie.c
	cc $(CFLAGS) -c zombie.c

labo: header.h  utils_v2.o labo.o
	cc $(CFLAGS) -o labo utils_v2.o labo.o

labo.o: utils_v2.h labo.c
	cc $(CFLAGS) -c labo.c

controller : header.h controller.o utils_v2.o
	$(CC) $(CCFLAGS) -o controller controller.o utils_v2.o

controller.o: controller.c utils_v2.h
	$(CC) $(CCFLAGS) -c controller.c


utils_v2.o: utils_v2.c utils_v2.h
	cc $(CFLAGS) -c utils_v2.c 

clean:
	rm -f *.o
	rm -f $(ALL)

# for dev purpose
clear:
	clear
	
dev: clear clean zombie 
	./zombie
