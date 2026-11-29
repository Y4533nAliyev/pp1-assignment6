#include <stdio.h>


/* function prototypes are here */
void convertToHumanTime(const char str[]);

int main()
{
	/* You shouldnt need to do any logic in main function. 
	* Your function must satisfy ALL possible test cases below. 
	* You may add your own test cases, but do NOT remove my test cases. */

	/* Test Cases: */
	convertToHumanTime("13:00");	//  It is 1 o�clock.
	convertToHumanTime("1:00");		//  It is 1 o�clock.
	convertToHumanTime("00:00");	//  It is midnight.
	convertToHumanTime("00:25");	//  It is 25 past midnight.
	convertToHumanTime("23:55");	//  It is 5 to midnight.
	convertToHumanTime("12:00");	//  It is noon.
	convertToHumanTime("14:30");	//  It is half past 2.
	convertToHumanTime("4:10");		//  It is 10 past 4.
	convertToHumanTime("4:40");		//  It is 20 to 5.
	convertToHumanTime("12:15");	//  It is quarter past noon.
	convertToHumanTime("11:45");	//  It is quarter to noon.

	return 0;
}

// You fill in here
void convertToHumanTime(const char str[]){
	int index = 0;
	int hour = 0;
	int minute = 0;

	// Build hour
	while (str[index] != ':') {
		hour = hour * 10 + (str[index] - '0');
		index++;
	}

	index++;
	minute = (str[index] - '0') * 10 + (str[index + 1] - '0'); 

	if(minute == 0){
if (minute == 15) {
			printf("quarter past ");
		} else if (minute == 30) {
			printf("half past ");
		} else {
			printf("%d past ", minute);
		}

		if (hour == 0) {
			printf("midnight.\n");
		} else if (hour == 12) {
			printf("noon.\n");
		} else {
			int h12 = hour % 12;
			if (h12 == 0) {
				h12 = 12;
			}
			printf("%d.\n", h12);
		}
	} else {
		int rem = 60 - minute;
		int nextHour = (hour + 1) % 24;

		if (rem == 15) {
			printf("quarter to ");
		} else {
			printf("%d to ", rem);
		}

		if (nextHour == 0) {
			printf("midnight.\n");
		} else if (nextHour == 12) {
			printf("noon.\n");
		} else {
			int h12 = nextHour % 12;
			if (h12 == 0) {
				h12 = 12;
			}
			printf("%d.\n", h12);
		}
	}
}  