#include "system.h"
#include "memory.h"
#include "ram_fs.h"

#define MAX_FILENAME_SIZE 50
#define MAX_FILE_SIZE 2048
#define MAX_FS_SIZE 128
#define EOF -10

extern unsigned char kbdus[128];
extern void shell();

typedef struct {
	char 					name[MAX_FILENAME_SIZE];
	uint32_t 			size;
	uint32_t 			used;
	unsigned char data[MAX_FILE_SIZE];
} file_t;

file_t files[MAX_FS_SIZE];
int next_index = 0;

void ram_fs_init() {
	memset((uint32_t)files, 0, sizeof(file_t));
	if (create("README") == -1) {
		print("Failed to create test file!\n");
	}
}

int8_t create(unsigned char* file_name) {
	if (next_index >= MAX_FS_SIZE-1) {
		print("File system full\n");
		return -1;
	}
	if (exists(file_name) == -1) { 
		memset((uint32_t)&files[next_index], 0, sizeof(file_t));
		memcpy((uint32_t)&files[next_index].name, (uint32_t)file_name, strlen(file_name));
		files[next_index].size = MAX_FILE_SIZE;
		files[next_index].used = 0;
		next_index++;
		return 0;
	}
	return -1;
}

int8_t write(unsigned char* file_name, unsigned char* data) {

}

int8_t delete(unsigned char* file_name) {
	int8_t status = exists(file_name);
	if (status != -1) {

	}
}

int32_t exists(unsigned char* file_name) {
	for (int i = 0; i < MAX_FS_SIZE; i++) {
		if (streq(files[i].name, file_name)) {
			return i;
		}
	}
	return -1;
}

int8_t read(unsigned char* file_name) {

}

int8_t ls() {
	print("\n");
	for (int i = 0; i < MAX_FS_SIZE; i++) {
		if (files[i].size != 0) {
			print(files[i].name);
			print("\n");
		}
	}
	return 0;
}

unsigned char temp_file_name[MAX_FILENAME_SIZE];
int temp_file_name_len = 0;
void touch(unsigned char ch) {
	if (ch == '\b') {
		if (temp_file_name_len > 0) {
			backspace();
			temp_file_name_len--;
			return;
		}
	} else if (ch != '\n') {
		temp_file_name[temp_file_name_len++] = ch;
		putc(ch);
	} else {
		putc(ch);
		temp_file_name[temp_file_name_len] = '\0';
		temp_file_name_len = 0;
		create(temp_file_name);
		shell();
	}
}
