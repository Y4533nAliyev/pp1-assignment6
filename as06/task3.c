#include <stdio.h>

/* function prototypes are here */
int countDistinctVowels(const char str[]);

int main()
{
	/* You shouldnt need to do any logic in main function. 
	 * Your function must satisfy ALL possible test cases below. 
	 * You may add your own test cases, but do NOT remove my test cases. */

	/* Test Cases: */
	printf("%d\n", countDistinctVowels("Hello Love Earth!")); // 3
	printf("%d\n", countDistinctVowels("Be The Change You Wanna See In The World!")); // 5

	return 0;
}

// You fill in here
int countDistinctVowels(const char str[]){
	int a = 0; // found a
	int e = 0; // found e
	int i = 0; // found i
	int o = 0; // found o
	int u = 0; // found u

	int j = 0;
	while(str[j] != '\0'){
		char index = str[j];

		if(index == 'a' || index == 'A'){
			a = 1;
		} else if(index == 'e' || index == 'E'){
			e = 1;
		}else if(index == 'i' || index == 'I'){
			i = 1;
		}else if(index == 'o' || index == 'O'){
			o = 1;
		}else if(index == 'u' || index == 'U'){
			u = 1;
		}

		j++;
	}

	return a + e + i + o + u;
}