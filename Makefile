all:
	gcc -Wall -o arvore main.c binary_tree.c

clean:
	rm -f arvore arvore.exe
