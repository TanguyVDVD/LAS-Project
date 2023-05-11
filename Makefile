CFLAGS =-std=c11 -pedantic -Wall -Wvla -Werror -D_DEFAULT_SOURCE
ALL = zombie 

all: $(ALL)

zombie: header.h  utils_v2.o zombie.o
	cc $(CFLAGS) -o zombie utils_v2.o zombie.o


zombie.o: utils_v2.h zombie.c
	cc $(CFLAGS) -c zombie.c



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
