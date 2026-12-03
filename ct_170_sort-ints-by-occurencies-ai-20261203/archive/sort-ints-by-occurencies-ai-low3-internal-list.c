/*
 * filename: sort-ints-by-occurencies-ai-low3-internal-list.c
 * 20261203 v1
 * last: 20261203
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int val;
	int freq;
} Element;

// Step 1 comparator: Sort integers in ascending order to group duplicates
int compareInts(const void *a, const void *b) {
	int int_a = *(const int *)a;
	int int_b = *(const int *)b;
	return (int_a > int_b) - (int_a < int_b); // Prevents integer overflow
}

// Step 2 comparator: Sort by frequency (ascending), then by value (ascending) --> swap a and b
int compareFreqAsc(const void *b, const void *a) {
	Element *elemA = (Element *)a;
	Element *elemB = (Element *)b;

	if (elemA->freq != elemB->freq) {
		return elemB->freq - elemA->freq; // Higher frequency comes first
	}
	return (elemA->val > elemB->val) - (elemA->val < elemB->val); // Tie-breaker
}

void sortByFrequency(int arr[], int n) {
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
	qsort(elements, uniqueCount, sizeof(Element), compareFreqAsc);

	// 4. Print unique elements sorted by their frequencies
	printf("Unique elements sorted by their frequencies:\n");
	for (int i=0; i < uniqueCount - 1; i++) {
		printf("(%d: %d), ", elements[i].val, elements[i].freq);
	}
	printf("(%d: %d)\n\n", elements[uniqueCount - 1].val, elements[uniqueCount - 1].freq);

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

int main() {
	int arr[] = {4, 5, 6, 5, 8, 1, 4, 3, 5, 8, 6, 4, 4, 8, 7, 1, 8, 9};
	int n = sizeof(arr) / sizeof(arr[0]);
	sortByFrequency(arr, n);

	return 0;
}

