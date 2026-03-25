#include "types.h"

//arguments req for edit
typedef struct _Edit
{
    //to store the tag title
    char edit_op[5]; ///stores edit operation like -t,-A 
    //to store new data
    char new_data[50]; //new title to be stored
    //audiofile
    char *audio_file_name; //set argv[4]
     FILE  *fptr_audio; //Used for reading existing tags.

    char *temp_file_name; // to copy content in orginal filename  to temp
    FILE *fptr_temp;

}Edit;

// to check the operation performed wheather it is edit or view or help
OperationType check_operation(char *argv[]);
//read and validation check
Status read_and_validate_edit(char *argv[],Edit *E);
// Do the operation
Status do_edit_operation(Edit *E);
//open the source file in r mode  and temp file in w
Status open_files_edit(Edit *E);
//copy the header bytes
Status copy_header_file(Edit *E,int size);
//to overwrite the data by new data
Status edit_new_data(Edit *E);