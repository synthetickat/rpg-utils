#ifndef DICE_H
#define DICE_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Some useful dice rolling functions

int roll(int sides);
int dice(int num, int sides);
void dice_array(int *res, int num, int sides);
//sugar for standard dice set
int d2();
int d3();
int d4();
int d6();
int d8();
int d12();
int d20();
int d100();

//basic dice roller
int roll(int sides) {
	return rand() % sides + 1;
}

//multi dice roller
int dice(int num, int sides) {
	int res = 0;
	int i;
	for (i = 0; i < num; i++) {
		res += roll(sides);
	}
	return res;
}

//dice array
//fills an array with dice results
void dice_array(int *res, int num, int sides) {
	int i;
	for (i = 0; i < num; i++) {
		res[i] = roll(sides);
	}
}

//syntactic sugar for common dice rolls
int d2() {
	return roll(2);
}
int d3() {
	return roll(3);
}
int d4() {
	return roll(4);
}
int d6() {
	return roll(6);
}
int d8() {
	return roll(8);
}
int d10() {
	return roll(10);
}
int d12() {
	return roll(12);
}
int d20() {
	return roll(20);
}
int d100() {
	return roll(100);
}


#endif
