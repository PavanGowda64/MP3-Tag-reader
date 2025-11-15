#ifndef FUNCTIONS_H
#define FUNCTIONS_H

int bytes_to_int(unsigned char *bytes);
void view(const char *filename);
void edit(const char *filename, const char *frame, const char *new_value);
void int_to_bytes(int value, unsigned char *bytes);
#endif
