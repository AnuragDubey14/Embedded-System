CC = gcc
CFLAGS = -Wall -g
LDFLAGS = -lmodbus

SRC_DIR = src
BUILD_DIR = release

all:
	@echo "Usage: make <filename>"

%:
	mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(SRC_DIR)/$@.c -o $(BUILD_DIR)/$@ $(LDFLAGS)