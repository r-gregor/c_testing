/*
 * filename: sort-ints-by-occurencies-ai-top3-external-file.c
 * 20261203 v1
 * last: 20261203
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/* === GLOBALS == */
const char *fname = "input_day_01.txt";

typedef struct {
	int val;
	int freq;
} Element;

/* === functions definitions === */
uint64_t get_file_lines_num(FILE *fp);
int compareInts(const void *a, const void *b);
int compareFreqDesc(const void *a, const void *b);
void sortByFrequencyDesc(int arr[], int n);

/* === MAIN === */
int main() {
	// int arr[] = {4, 5, 6, 5, 8, 1, 4, 3, 5, 8, 6, 4, 4, 8, 7, 1, 8, 9};
	// int n = sizeof(arr) / sizeof(arr[0]);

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
	// printf("There are %ld lines in file '%s'\n\n", records_num, fname);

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

	sortByFrequencyDesc(numbers, records_num);

	fclose(fp);
	free(numbers);

	return 0;
} // end MAIN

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

// Step 1 comparator: Sort integers in ascending order to group duplicates
int compareInts(const void *a, const void *b) {
	int int_a = *(const int *)a;
	int int_b = *(const int *)b;
	return (int_a > int_b) - (int_a < int_b); // Prevents integer overflow
}

// Step 2 comparator: Sort by frequency (descending), then by value (ascending)
int compareFreqDesc(const void *a, const void *b) {
	Element *elemA = (Element *)a;
	Element *elemB = (Element *)b;

	if (elemA->freq != elemB->freq) {
		return elemB->freq - elemA->freq; // Higher frequency comes first
	}
	return (elemA->val > elemB->val) - (elemA->val < elemB->val); // Tie-breaker
}

void sortByFrequencyDesc(int arr[], int n) {
	if (n <= 1) return;

	// 1. Sort the original array to group identical elements
	qsort(arr, n, sizeof(int), compareInts);

	// 2. Count frequencies and store in an array of structs
	Element *elements = malloc(n * sizeof(Element));
	int uniqueCount = 0;

	for (int i = 0; i < n; i++) {
		if (i == 0 || arr[i] != arr[i - 1]) {
			elements[uniqueCount].val = arr[i];
			elements[uniqueCount].freq = 1;
			uniqueCount++;
		} else {
			elements[uniqueCount - 1].freq++;
		}
	}

	// 3. Sort the unique elements by their frequency
	qsort(elements, uniqueCount, sizeof(Element), compareFreqDesc);

	/*
	// 4. Print unique elements sorted by their frequencies
	printf("Unique elements sorted by their frequencies:\n");
	for (int i=0; i < uniqueCount - 1; i++) {
		printf("(%d: %d), ", elements[i].val, elements[i].freq);
	}
	printf("(%d: %d)\n\n", elements[uniqueCount - 1].val, elements[uniqueCount - 1].freq);
	*/

	// 5. Print top 3 unique elements sorted by their frequencies
	printf("Top 3 unique elements sorted by their frequencies:\n");
	int top3count = 3;
	for (int i=0; i < top3count - 1; i++) {
		printf("(%d: %d), ", elements[i].val, elements[i].freq);
	}
	printf("(%d: %d)\n\n", elements[top3count - 1].val, elements[top3count - 1].freq);

	// 5. product of top 3 unigue integers sorted by frequencies
	printf("product of top 3 unigue integers sorted by frequencies:\n");
	top3count = 3;
	int final_product = 1;
	for (int i=0; i < top3count - 1; i++) {
		printf("%d x ", elements[i].val);
		final_product *= elements[i].val;
	}
	final_product *= elements[top3count - 1].val;
	printf("%d = %d\n\n", elements[top3count - 1].val, final_product);

	free(elements);
}

