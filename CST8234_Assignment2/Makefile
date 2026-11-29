#*******************************************************************************
# Description: Build configuration for CST8234 Assignment 2 using ANSI C flags
#              (-ansi -pedantic -Wall) and clean target for build artifacts.
#*******************************************************************************

CC = gcc
CFLAGS = -ansi -pedantic -Wall
TARGET = bank_system_Emmanuel_Fofeyin
OBJS = main.o account_create.o transactions.o display_account.o search_account.o

# Default target: build executable
all: $(TARGET)

# Link object files into final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile main module
main.o: main.c bank_system.h
	$(CC) $(CFLAGS) -c main.c

# Compile account creation module
account_create.o: account_create.c bank_system.h
	$(CC) $(CFLAGS) -c account_create.c

# Compile deposit and withdrawal module
transactions.o: transactions.c bank_system.h
	$(CC) $(CFLAGS) -c transactions.c

# Compile display module
display_account.o: display_account.c bank_system.h
	$(CC) $(CFLAGS) -c display_account.c

# Compile search module
search_account.o: search_account.c bank_system.h
	$(CC) $(CFLAGS) -c search_account.c

# Remove compiled object files and executable
clean:
	rm -f $(OBJS) $(TARGET)