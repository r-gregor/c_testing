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

// Step 2 comparator: Sort by frequency (descending), then by value (ascending)
int compareFreq(const void *a, const void *b) {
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
	qsort(elements, uniqueCount, sizeof(Element), compareFreq);

	// 4. Reconstruct the original array
	int index = 0;
	for (int i = 0; i < uniqueCount; i++) {
		for (int j = 0; j < elements[i].freq; j++) {
			arr[index++] = elements[i].val;
		}
	}

	free(elements);
}

int main() {
	int arr[] = {4, 5, 6, 5, 4, 3, 5, 6, 4, 4};
	int n = sizeof(arr) / sizeof(arr[0]);

	sortByFrequency(arr, n);

	printf("Sorted by frequency: ");
	for (int i = 0; i < n; i++) {
		printf("%d ", arr[i]);
	}
	printf("\n");

	return 0;
}

