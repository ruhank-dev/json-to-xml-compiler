CC     = gcc
CFLAGS = -Wall -Wextra -g
TARGET = json2xml
SRCS   = lex.yy.c parser.tab.c ast.c main.c

.PHONY: all clean

all: $(TARGET)

# generate parser files from grammar
parser.tab.c parser.tab.h: parser.y
	bison -d -Wall parser.y

# generate lexer from scanner rules
lex.yy.c: scanner.l parser.tab.h
	flex scanner.l

# compile everything into the final binary
$(TARGET): $(SRCS) ast.h
	$(CC) $(CFLAGS) -o $@ $(SRCS) -lfl

clean:
	rm -f $(TARGET) lex.yy.c parser.tab.c parser.tab.h parser.output *.o
