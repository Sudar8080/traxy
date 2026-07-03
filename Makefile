CC = gcc 
CFLAGS =  -lncurses -ltinfo

TARGET = traxy

all: $(TARGET)

$(TARGET): main.o window.o
	$(CC) main.o window.o -o $(TARGET) $(CFLAGS)

main.o: main.c window.h
	$(CC) $(CFLAGS) -c main.c

window.o: window.c window.h
	$(CC) $(CFLAGS) -c window.c

clean:
	rm -f *.o $(TARGET)
