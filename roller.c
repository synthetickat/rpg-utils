#include "dice.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>

#define DICE 20

int main(int argc, char *argv[]) {
	srand(time(NULL));
	int i;
	int array = 0;
	int d = DICE;
	int r = 1;

	for (i = 1; i < argc; i++) {
		if (strcmp(argv[i], "-a") == 0) {
			array = 1;
		}	else if (strcmp(argv[i], "-d") == 0) {
				if (i + 1 < argc) {
					d = atoi(argv[i + 1]);
					i++;
				}
		}	else if (strcmp(argv[i], "-r") == 0) {
				if (i + 1 < argc) {
					r = atoi(argv[i + 1]);
					i++;
				}
		} else {
				fprintf(stderr, "usage: %s [-d] sides [-r] number of dice [-a] show array\n", argv[0]);
				exit(1);
		}
	}
	if (array == 1) {
		int res_array[r];
		dice_array(res_array, r, d);
		int i;
		for (i = 0; i < r; i++) {
			printf("%d ", res_array[i]);
		}
		printf("\n");
	}	else {
		int res;
		res = dice(r, d);
		printf("%d\n", res);
	}
	return 0;
}
