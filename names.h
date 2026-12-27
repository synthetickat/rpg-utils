#ifndef NAMES_H
#define NAMES_H

#include <stdlib.h>
#include <time.h>
#include <string.h>

//Some useful functions related to name generation
int get_file_size(FILE *fp);
void get_name(char *string, size_t string_size, const char *filename);

//get random name from text file

void get_name(char *string, size_t string_size, const char *filename) {
	FILE *fp = fopen(filename, "r");
	int length = get_file_size(fp);
	char c;
	fseek(fp, (rand() % length), SEEK_SET);
	while (ftell(fp)  != 0 && (c = fgetc(fp)) != '\n') {
		fseek(fp, -2, SEEK_CUR);
	}
	fgets(string, string_size, fp);
	string[strcspn(string, "\r\n")] = '\0';
	fclose(fp);
}
//helper function to check file size

int get_file_size(FILE *fp) {
	int length = 0;
	fseek(fp, 0, SEEK_END);
	length = ftell(fp);
	return length;
}
#endif
