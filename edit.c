#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "edit.h"
#include "types.h"
#include "view.h"

// read and validate
Status read_and_validate_edit(char *argv[], Edit *E) //why passing E as a pointer otherwise updated value never sees
{
    if(argv[2] == NULL)
    {
        printf("Usage:\n");
        printf("To Edit  ---> ./a.out -e <operation> <new_data> <filename.mp3>\n");
        printf("-t : To edit Title\n");
        printf("-y : To edit Year\n");
        printf("-a : To edit Album\n");
        printf("-A : To edit Artist\n");
        printf("-c : To edit Comment\n");
        printf("-g : To edit Genre\n");
        return e_failure;
    }
    //store the tag to a variable
if(strcmp(argv[2] , "-t") == 0) // comparison between both chracter pointer
{
    strcpy(E->edit_op,"TIT2");
}
else if(strcmp(argv[2] , "-y") == 0) // comparison between both chracter pointer
{
    strcpy(E->edit_op,"TYER");
}
else if(strcmp(argv[2] , "-a") == 0) // comparison between both chracter pointer
{
    strcpy(E->edit_op,"TALB");
}
else if(strcmp(argv[2] , "-A") == 0) // comparison between both chracter pointer
{
    strcpy(E->edit_op,"TPE1");
}
else if(strcmp(argv[2] , "-c") == 0) // comparison between both chracter pointer
{
    strcpy(E->edit_op,"COMM");
}
else if(strcmp(argv[2] , "-g") == 0) // comparison between both chracter pointer
{
    strcpy(E->edit_op,"TCON");
}
if(argv[3] == NULL||(strstr(argv[3],".mp3")) != NULL)
{
    printf("New data is not present\n");
    return e_failure;
}
else
{
    strcpy(E->new_data,argv[3]);
}
if(argv[4] == NULL)
{
    printf("Audio file is not ptresent\n");
    return e_failure;
}
else if(strstr(argv[4],".mp3") != NULL)
{
    printf("Audio file is present\n");
    E->audio_file_name = argv[4];
}
else
{
    printf("Mp3 file is not present\n");
    return e_failure;
}
return e_success;

}

Status do_edit_operation(Edit *E)
{
    if(open_files_edit(E) == e_success)
    {
        printf("Files are opened successfully\n");
    }
    else
    {
        printf("Failed to open the files\n");
        return e_failure;
    }
    if(copy_header_file(E,10) == e_success)
    {
        printf("Sucessfully copied 10 bytes of header\n");

    }
    else
    {
        printf("Failed to copy header\n");
        return e_failure;
    }

    if(edit_new_data(E) == e_success)
    {
        printf("Sucessfully completed editing operation\n");
    }
    return e_success;

}

Status open_files_edit(Edit *E)
{
  E->fptr_audio = fopen(E->audio_file_name,"r");
  //check for error
  if(E->audio_file_name == NULL)
  {
    printf("Failed to open the file\n");
    return e_failure;
  }
    // now store the tempmp3 to tempfilename

    E->temp_file_name = "temp.mp3";
    E->fptr_temp = fopen(E->temp_file_name,"w");
    /*
    E->temp_file_name  →  "temp.mp3"
E->fptr_temp       →  a FILE* pointing to temp.mp3 (opened for writing)
temp.mp3 is now an empty file waiting to receive modified data.
    */
    if (E->fptr_temp == NULL)
    {
        printf(RED"Temp file opening  failed\n"RESET);
        return e_failure;
    }
    return e_success;
   }
  

//copy data from orginal file to temp file
Status copy_header_file(Edit *E, int size)
{
    char buffer[size];
    fread(buffer, size, 1, E->fptr_audio);
    fwrite(buffer, size, 1, E->fptr_temp);

    return e_success;
}

Status edit_new_data(Edit *E)
{
    char tag[5]; // to store the tag
    int size;       // to store the size
    char flag[3];   // to store the flag

    while(1)
    {
        fread(tag, 4, 1, E->fptr_audio);
        tag[4] = '\0';
        int original_size;
        fread(&original_size, 4, 1, E->fptr_audio);
        size = original_size;
        endianess(&size, 4);
        char *data = malloc(size);
        if(data == NULL) {
            printf(RED"Memory allocation failed\n"RESET);
            return e_failure;
        }
        fread(flag, 3, 1, E->fptr_audio);   
        fread(data, (size - 1), 1, E->fptr_audio);
        data[size-1] = '\0';
        if(strcmp(tag, E->edit_op) == 0)
        {
            fwrite(tag, 4, 1, E->fptr_temp);
            int new_size = strlen(E->new_data) + 1;
            int new_size_be = new_size;
            endianess(&new_size_be, 4); 
            fwrite(&new_size_be, 4, 1, E->fptr_temp);
            fwrite(flag, 3, 1, E->fptr_temp);
            fwrite(E->new_data, new_size - 1, 1, E->fptr_temp);
            free(data);
            break;
        }
        else
        {
            fwrite(tag, 4, 1, E->fptr_temp);
            fwrite(&original_size, 4, 1, E->fptr_temp);
            fwrite(flag, 3, 1, E->fptr_temp);
            fwrite(data, size - 1, 1, E->fptr_temp);
            free(data);
        }
    }
    char buff[1];
    while(fread(buff, 1, 1, E->fptr_audio) == 1)
    {
        fwrite(buff, 1, 1, E->fptr_temp);
    }

    fclose(E->fptr_temp);
    fclose(E->fptr_audio);

    
    remove(E->audio_file_name);
    rename("temp.mp3", E->audio_file_name);
    return e_success;
}