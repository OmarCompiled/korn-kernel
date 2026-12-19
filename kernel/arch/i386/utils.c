#include "system.h"
#include "ram_fs.h"

extern file_t files[128];
extern int8_t create(unsigned char* file_name);

int8_t echo(int argc, char** argv) {
	if (argc < 2) {
		print("usage: echo <str>\n");
		return -1;
	}
	
	for (int i = 1; i < argc; i++) {
		print(argv[i]);
		putc(' ');
	}
	putc('\n');
	return 0;
}

int8_t ls(int argc, char** argv) {
	// arguments not yet implemented
	print("\n");
	for (int i = 0; i < MAX_FS_SIZE; i++) {
		if (files[i].size != 0) {
			print(files[i].name);
			print("\n");
		}
	}
	print("\n");
	return 0;
}

int8_t touch(int argc, char** argv) {
	if (argc < 2) {
		print("usage: touch <file 1> <file 2> ...\n");
		return -1;
	}

	for (int i = 1; i < argc; i++) {
		create(argv[i]);
	}
	return 0;
}


