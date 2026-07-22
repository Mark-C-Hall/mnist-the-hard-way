CC = clang
CFLAGS = -g -Wall -Wextra -pedantic

TARGET = mnist
BINDIR = bin
OBJDIR = obj

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=$(OBJDIR)/%.o)

all: $(BINDIR)/$(TARGET)

$(BINDIR)/$(TARGET): $(OBJ) | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $(OBJ)

$(OBJDIR)/%.o: src/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BINDIR) $(OBJDIR):
	mkdir -p $@

run: $(BINDIR)/$(TARGET)
	./$(BINDIR)/$(TARGET)

clean:
	rm -rf $(BINDIR) $(OBJDIR)

.PHONY: all run clean