#include <stdio.h>
#include <string.h>


int main(int argc, char **argv) {

	char *sequence = "aeiou";
	int s_len = strlen(sequence);

	int count = 0;
	while (count < 20) {
		printf("char %02d: %c\n", count, sequence[count % s_len]);
		count++;
	}

	return 0;
}

