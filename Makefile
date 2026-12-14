EXEC = simulateur
CC = gcc
CFLAGS = -Wall -g
SRCS = main.c $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

all : $(EXEC)

$(EXEC) : $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o : %.c
	$(CC) $(CFLAGS) -o $@ -c $<

clean :
	rm -f $(OBJS)

fclean : clean
	rm -f $(EXEC)

re : fclean all