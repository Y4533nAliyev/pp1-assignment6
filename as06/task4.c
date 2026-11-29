#include <stdio.h>
#include <stdbool.h>

/* function prototypes are here */
bool isValidSchoolEmail(const char str[]);
static bool isLetter(char c);
static bool isDigit(char c);
static bool isIdChar(char c);
static bool startsWith(const char *s, const char *p);

int main()
{
	/* You shouldnt need to do any logic in main function. 
	 * Your function must satisfy ALL possible test cases below. 
	 * You may add your own test cases, but do NOT remove my test cases. */
	
	/* Test Cases: */
	printf("%d\n", isValidSchoolEmail("emil@ada.edu.az"));		// true (1)
	printf("%d\n", isValidSchoolEmail("tofig@qu.edu"));			// true (1)
	printf("%d\n", isValidSchoolEmail("gulam@qu.edudd"));		// false (0)
	printf("%d\n", isValidSchoolEmail("to@qu.edu"));			// false (0)
	printf("%d\n", isValidSchoolEmail("to?fig@qu.edu"));		// false (0)
	printf("%d\n", isValidSchoolEmail("eabbasov2019@ada.edu.tr")); // true (1)
	printf("%d\n", isValidSchoolEmail("eabbasov2019ada.edu.tr")); // false (0)

	return 0;
}

// You fill in here
static bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

static bool isDigit(char c) {
    return (c >= '0' && c <= '9');
}

static bool isIdChar(char c) {
    return isLetter(c) || isDigit(c) || c == '_';
}

static bool startsWith(const char *s, const char *p) {
    int k = 0;
    while (p[k] != '\0') {
        if (s[k] != p[k]) {
            return false;
        }
        k++;
    }
    return true;
}

bool isValidSchoolEmail(const char str[]) {
    if (str == NULL) {
        return false;
    }

    int i = 0;

    // 1. Validate ID before '@'
    if (!isLetter(str[i])) {
        return false;
    }

    int id_len = 0;
    while (str[i] != '\0' && str[i] != '@') {
        if (!isIdChar(str[i])) {
            return false;
        }
        id_len++;
        i++;
    }

    if (id_len < 3 || str[i] != '@') {
        return false;
    }

    i++; // move past '@'

    // 2. Scan domain until ".edu"
    int domain_start = i;
    int dot_edu_pos = -1;

    while (str[i] != '\0') {
        if (str[i] == '@' || str[i] == ' ' || str[i] == '\t' || str[i] == '\n') {
            return false;
        }
        if (startsWith(&str[i], ".edu")) {
            dot_edu_pos = i;
            break;
        }
        i++;
    }

    // Must have a non-empty school/subdomain before ".edu" (not starting right at '.')
    if (dot_edu_pos <= domain_start || str[domain_start] == '.') {
        return false;
    }

    // 3. Check ".edu" or ".edu.<2-3 letters>" at the very end
    const char *tail = &str[dot_edu_pos + 4]; // right after ".edu"
    if (tail[0] == '\0') {
        return true; // ends with ".edu"
    }

    if (tail[0] == '.') {
        int cc_len = 0;
        while (tail[1 + cc_len] != '\0') {
            if (!isLetter(tail[1 + cc_len])) {
                return false;
            }
            cc_len++;
            if (cc_len > 3) {
                return false;
            }
        }
        return (cc_len == 2 || cc_len == 3);
    }

    return false;
}
