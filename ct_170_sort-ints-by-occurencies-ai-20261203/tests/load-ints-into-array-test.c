#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

/* === functions definitions === */
uint64_t get_file_lines_num(FILE *fp);

/* === GLOBALS == */
const char *fname = "input_day_01.txt";

/* === MAIN === */
int main(int argc, char **argv) {

	int *numbers         = NULL; /* array of ints */
	FILE *fp             = NULL; /* file pointer */
	uint64_t records_num = 0;    /* file lines count */

	fp = fopen(fname, "r");
	if(!fp) {
		perror("ERROR");
		return EXIT_FAILURE;
	}

	/* get number of lines in a file */
	records_num = get_file_lines_num(fp);
	printf("There are %ld lines in file '%s'\n\n", records_num, fname);

	/* reserve enough memory for array of ints from file it moves cursor to the end of a file
	 * so it needs to be reset to start */
	numbers = malloc(sizeof(int) * (records_num + 2));

	/* reset cursot to the start of the file */
	fseek(fp, 0L, SEEK_SET);
	for (size_t i = 0; i < records_num; i++) {
		if(EOF == fscanf(fp, "%d", numbers + i)) {
			break;
		}
	}

	/* test print of an array of ints */
	for (size_t i = 0; i < records_num; i ++) {
		// printf("Number at position %ld: %d\n", i, *(numbers + i));
		printf("%d\n", *(numbers + i));
	}

	fclose(fp);
	free(numbers);

	return 0;
}

uint64_t get_file_lines_num(FILE *fp) {
	char ch        = 0;
	uint64_t lines = 0;

	while((ch = fgetc(fp)) != EOF) {
		if (ch == '\n') {
			lines++;
		}
	}
	return lines;
}

