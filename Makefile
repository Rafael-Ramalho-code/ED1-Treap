CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

treap: main.c treap.c treap.h
	$(CC) $(CFLAGS) main.c treap.c -o treap

# os testes rodam com AddressSanitizer pra pegar vazamento e acesso inválido de memória
testes: testes.c treap.c treap.h
	$(CC) -Wall -Wextra -std=c11 -g -fsanitize=address,undefined testes.c treap.c -o testes

test: testes
	./testes

exemplo: treap
	./treap < exemplo.txt

clean:
	rm -f treap testes

.PHONY: test exemplo clean
