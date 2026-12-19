#ifndef RAM_FS_H
#define RAM_FS_H

#define MAX_FILENAME_SIZE 50
#define MAX_FILE_SIZE 2048
#define MAX_FS_SIZE 128
#define EOF -10

typedef struct {
	char 					name[MAX_FILENAME_SIZE];
	uint32_t 			size;
	uint32_t 			used;
	unsigned char data[MAX_FILE_SIZE];
} file_t;

#endif
