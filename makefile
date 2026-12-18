
blackjack: main.o cards.o
	gcc main.o cards.o -o blackjack

main.o: main.c cards.h
	gcc -c main.c

cards.o: cards.c cards.h
	gcc -c cards.c

clean:
	rm -f *.o blackjack
