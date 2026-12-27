#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include "names.h"

char firstname[16];
char lastname[16];

int main(int argc, char *argv[]) {
	srand(time(NULL));
	int i;

	for (i = 1; i< argc; i++) {
		if (strcmp(argv[i], "-h") == 0) {
			fprintf(stderr, "usage: %s [first_name_file] [last_name_file] [-h]", argv[0]);
			exit(1);
		}
	}
	const char *first_name_file = (argc > 1) ? argv[1] : "firstnames.txt";
	const char *last_name_file = (argc > 2) ? argv[2] : "lastnames.txt";
	get_name(firstname, sizeof(firstname), first_name_file);
//	firstname[strcspn(firstname, "\r\n")] = '\0';
	get_name(lastname, sizeof(lastname), last_name_file);
//	lastname[strcspn(lastname, "\r\n")] = '\0';
	printf("%s %s", firstname, lastname);
	return 0;
}
