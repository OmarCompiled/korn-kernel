#include "system.h"

#define MAX_FILENAME_SIZE 50
#define MAX_FILE_SIZE 2048
#define MAX_FS_SIZE 128
#define EOF -10

typedef struct {
	char 						name[MAX_FILENAME_SIZE];
	uint32_t 				size;
	unsigned char* 	data[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_FS_SIZE] = {};

int8_t create(unsigned char* file_name) {
		
}

int8_t write(unsigned char* file_name, unsigned char* data) {
	
}

int8_t delete(unsigned char* file_name) {

}

int8_t read(unsigned char* file_name) {
	
}
