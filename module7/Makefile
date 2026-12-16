CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lgdbm -lpthread

OBJS = main.o billing.o storage.o net.o
TARGET = billing_app

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) *.gdbm *.csv *.log
