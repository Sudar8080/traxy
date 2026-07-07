CC = gcc

CFLAGS = -Wall -Wextra -std=c11
LDLIBS = -lncurses -ltinfo

OBJS = init.o home.o templates_configurator.o choice.o lists_win/VLESS_temp.o

TARGET = traxy

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDLIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o $(TARGET)
	rm -f lists_win/*.o
