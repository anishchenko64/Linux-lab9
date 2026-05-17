CC = gcc
CFLAGS = -Wall -Wextra

all: task9_1 task9_2 task9_3 task9_4 task9_5 task9_6 task9_var1

task9_1: task9_1.c
	$(CC) $(CFLAGS) task9_1.c -o task9_1

task9_2: task9_2.c
	$(CC) $(CFLAGS) task9_2.c -o task9_2

task9_3: task9_3.c
	$(CC) $(CFLAGS) task9_3.c -o task9_3

task9_4: task9_4.c
	$(CC) $(CFLAGS) task9_4.c -o task9_4

task9_5: task9_5.c
	$(CC) $(CFLAGS) task9_5.c -o task9_5

task9_6: task9_6.c
	$(CC) $(CFLAGS) task9_6.c -o task9_6

task9_var1: task9_var1.c
	$(CC) $(CFLAGS) task9_var1.c -o task9_var1

clean:
	rm -f task9_1 task9_2 task9_3 task9_4 task9_5 task9_6 task9_var1

.PHONY: all clean
