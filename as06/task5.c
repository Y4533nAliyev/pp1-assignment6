#include <stdio.h>

/* function prototypes are here */
bool isValidTime(const char str[]);
static bool isDigit(char c);
static char tolowercase(char c);

int main()
{
	/* You shouldnt need to do any logic in main function. 
	* Your function must satisfy ALL possible test cases below. 
	* You may add your own test cases, but do NOT remove my test cases. */

	/* Test Cases: */
	printf("%d\n", isValidTime("13:45"));		// true
	printf("%d\n", isValidTime("1:45 PM"));		// true
	printf("%d\n", isValidTime("01:45 pm"));	// true
	printf("%d\n", isValidTime("03:40"));		// true
	printf("%d\n", isValidTime("3:40"));		// true
	printf("%d\n", isValidTime("6:20 Am"));		// true
	printf("%d\n", isValidTime("00:00"));		// true
	printf("%d\n", isValidTime("12:00"));		// true

	printf("%d\n", isValidTime("24:00"));		// false
	printf("%d\n", isValidTime("43:45"));		// false
	printf("%d\n", isValidTime("13:30 am"));	// false
	printf("%d\n", isValidTime("1:75 PM"));		// false
	printf("%d\n", isValidTime("1:45 PS"));		// false
	printf("%d\n", isValidTime("111:45 pm"));	// false
	printf("%d\n", isValidTime("03-40"));		// false
	printf("%d\n", isValidTime("3::30"));		// false
	printf("%d\n", isValidTime("6:y0 Am"));		// false
	printf("%d\n", isValidTime("3:30am"));		// false
	printf("%d\n", isValidTime("3:30    am"));	// false
	printf("%d\n", isValidTime("3:30 a  m"));	// false
	printf("%d\n", isValidTime("03:60"));		// false

	return 0;
}

// You fill in here
static bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

static char tolowercase(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    }
    return c;
}
bool isValidTime(const char str[]) {
    if (str == NULL) {
        return false;
    }

    int i = 0;

    // 1. Parse 1 or 2 hour digits
    if (!isDigit(str[i])) {
        return false;
    }

    int hour = str[i] - '0';
    int hour_digits = 1;
    i++;

    if (isDigit(str[i])) {
        hour = hour * 10 + (str[i] - '0');
        hour_digits = 2;
        i++;
    }

    // Reject 3+ digit hours (like "111:45 pm")
    if (hour_digits < 1 || hour_digits > 2 || isDigit(str[i])) {
        return false;
    }

    // 2. Expect ':'
    if (str[i] != ':') {
        return false;
    }
    i++;

    // 3. Parse strictly 2 minute digits (00..59)
    if (!isDigit(str[i]) || !isDigit(str[i + 1])) {
        return false;
    }

    int minute = (str[i] - '0') * 10 + (str[i + 1] - '0');
    if (minute < 0 || minute > 59) {
        return false;
    }
    i += 2;

    // 4. Case A: 24-hour format ("hh:mm")
    if (str[i] == '\0') {
        return (hour >= 0 && hour <= 23);
    }

    // 5. Case B: 12-hour format ("hh:mm AM/PM" with single space)
    if (str[i] != ' ') {
        return false;
    }
    i++;

    char c1 = tolowercase(str[i]);
    char c2 = tolowercase(str[i + 1]);

    if (!((c1 == 'a' || c1 == 'p') && c2 == 'm')) {
        return false;
    }

    // Must end right after "am"/"pm"
    if (str[i + 2] != '\0') {
        return false;
    }

    return (hour >= 1 && hour <= 12);
}
