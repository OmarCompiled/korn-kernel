#include "stdint.h"

bool streq(char* string1, char* string2) {
	int i = 0;
	while (true) {
		if (string1[i] != string2[i]) {
			return 0;
		}

		if (string1[i] == '\0') {
			break;
		}
		i++;
	}
	return 1;
}

uint32_t strlen(char* str) {
	uint32_t len = 0;
	while (*str != '\0') {
		len++;
		str++;
	}
	return len;
}
