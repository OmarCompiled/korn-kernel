#ifndef RAM_FS_H
#define RAM_FS_H

void ram_fs_init();
int8_t create(unsigned char* file_name);
int32_t exists(unsigned char* file_name);


#endif
