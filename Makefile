CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude
COMMON_SRCS = src/avl.c src/trie.c src/stack_queue.c src/graph.c src/sort_search.c src/csv_io.c src/benchmark.c
CLI_TARGET = kutuphane
GUI_TARGET = kutuphane_gui

all: cli gui

cli:
	$(CC) $(CFLAGS) src/main.c $(COMMON_SRCS) -o $(CLI_TARGET)

gui:
	$(CC) $(CFLAGS) src/gui_main.c $(COMMON_SRCS) -o $(GUI_TARGET) -lgdi32 -lcomctl32 -lm -mwindows

clean:
	rm -f $(CLI_TARGET) $(CLI_TARGET).exe $(GUI_TARGET) $(GUI_TARGET).exe