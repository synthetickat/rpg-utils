#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "dice.h"
#include "names.h"

/* a naive and poorly optimized attempe to generate a dnd npc */
void char_gen();

int main(int argc, char *argv[]) {
	srand(time(NULL));
	int number = 1;
	int i;
	for (i = 1; i < argc; i++) {
		if (atoi(argv[i]) < 1) {
			fprintf(stderr, "usage: %s [number of characters to generate]", argv[0]);
			exit(1);
		}
		else number = atoi(argv[i]);
	}
	for (i = 0; i < number; i++) {
		char_gen();
	}
	return 0;
}

void char_gen() {

	char firstname[16];
	char lastname[16];

	int strength = dice(3, 6);
	int constitution = dice(3, 6);
	int dexterity = dice(3, 6);
	int wisdom = dice(3, 6);
	int intelligence = dice(3, 6);
	int charisma = dice(3, 6);

	get_name(firstname, sizeof(firstname), "firstnames.txt");
	get_name(lastname, sizeof(lastname), "lastnames.txt");

	printf("%s %s\n", firstname, lastname);
	printf("str: %d dex: %d con: %d int: %d wis: %d cha: %d\n", strength, dexterity, constitution, wisdom, intelligence, charisma);

}

