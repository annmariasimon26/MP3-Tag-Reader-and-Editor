#include "types.h"

// to check the operation performed wheather it is edit or view or help
OperationType check_operation(char *argv[]);
//read and validation check
Status read_and_validate_view(char *argv[]);
// Do the operation
Status do_view_operation(char *argv[]);
//openfiles in r mode 
Status open_files_view(char *argv[]);
//skip the first 10 bytes(header part of mp3)
Status skip_header_byte(FILE *fptr_src_audio,int pos);
//to print the data
Status print_data(FILE *fptr_src_audio);
// change the data big to little endian and vise versa
void endianess(void *pt, int size);
// used to print the data according to its tag name
Status print(char *tag, char *data);



