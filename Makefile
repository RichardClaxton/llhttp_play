# Variables - easier to change later
CC = gcc
CFLAGS = -I. -Wall -O2
TARGET = play
SRCS = play.c llhttp.c http.c api.c
OBJS = $(SRCS:.c=.o)

# The default rule (runs when you just type 'make')
all: $(TARGET)

# Link the object files to create the executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Compile .c files into .o files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build files
clean:
	rm -f $(OBJS) $(TARGET)