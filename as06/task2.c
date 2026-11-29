#include <stdio.h>

#define N 1000 // enough length for testing

/* function prototypes are here */
void extractText(char dst[], const char src[]);

int main()
{
	char result [N];

	/* You shouldnt need to do any logic in main function. 
	 * Your function must satisfy ALL possible test cases below. 
	 * You may add your own test cases, but do NOT remove my test cases. */

	/* Test Cases: */
	extractText(result, "He had 3 friends back in 2012.");
	printf("%s\n", result); //He had friends back in.

	extractText(result, "4 Friends + 4 enemies equals at least 5 Friends");
	printf("%s\n", result); //Friends + enemies equals at least Friends

	return 0;
}

// You fill in here
void extractText(char dst[], const char src[]) {
	int i = 0; // index for src
	int j = 0; // index for dst
	int need_space = 0; // it would be equal to 1 if we need to put a space before the next word

	while (src[i] != '\0') {
		char c = src[i];

		// Skip digits
		if (c >= '0' && c <= '9') {
			i++;
			continue;
		}

		// mark the whitespace 
		if (c == ' ' || c == '\t' || c == '\n') {
			if (j > 0) {
				need_space = 1;
			}
		} else {
			// no space right before punctuation
			if (c == '.' || c == ',' || c == '!' || c == '?' || c == ';' || c == ':') {
				need_space = 0;
			}

			// add a single space before this character if needed
			if (need_space == 1) {
				dst[j] = ' ';
				j++;
				need_space = 0;
			}
			dst[j] = c;
			j++;
		}

		i++;
	}

	dst[j] = '\0'; // end the string
}
