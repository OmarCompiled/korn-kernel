#include "system.h"
#include "memory.h"
#include "ram_fs.h"

int8_t create(unsigned char* file_name);
int32_t exists(unsigned char* file_name);
int8_t delete(unsigned char* file_name);
void ram_fs_init();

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
		memcpy((uint32_t)&files[next_index].name, (uint32_t)file_name, strlen(file_name)+1);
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


