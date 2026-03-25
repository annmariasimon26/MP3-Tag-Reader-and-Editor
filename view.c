#include <stdio.h>
#include "types.h"
#include "view.h"
#include <stdlib.h>
#include <string.h>

//source audio filename
char src_audio_fname[100];
FILE *fptr_src_audio;

/*----------------READ AND VALIDATE--------------*/
Status read_and_validate_view(char *argv[])
{
    //argv[2] == filename
    if(argv[2] == NULL)
    {
        return e_failure;
    }
    if(strstr(argv[2],".mp3") != NULL)
    {
        //if present store it in audiofile
        printf("The File is present\n");
        strcpy(src_audio_fname,argv[2]);
    }
    else
    {
        printf("File is not present\n");
        return e_failure;
    }
    //after check all operation
    return e_success;
}

/*----------------DO VIEW OPERATION--------------*/
Status do_view_operation(char *argv[])
{
    //open the file
    if(open_files_view(argv) == e_success)
    {
        printf("Files are opened\n");
    }
    else
    {
        printf("Failure to open the files\n");
        return e_failure;
    }
    //check version-    ID3 

    char buffer[4];
    fread(buffer,3,1,fptr_src_audio);
    buffer[3]='\0';
    printf("The version is %s\n",buffer);
    //bring back to starting adress
    fseek(fptr_src_audio,0,SEEK_SET);
    //skips (10 bytes ) header byte
    if(skip_header_byte(fptr_src_audio,10) == e_success)
    {
    printf("Succesfully skiped the header bytes\n");
    }
    else
    {
    printf("Failed to skip the header bytes\n");
    return e_failure;
    }

    // print the data
    if(print_data(fptr_src_audio)== e_success)
    {
        printf("Completed view operation\n");
    }
    else
    {
        return e_failure;
    }
    fclose(fptr_src_audio);
    return e_success;
}
/*----------------DO VIEW OPERATION--------------*/
Status open_files_view(char *argv[])
{
  fptr_src_audio = fopen(src_audio_fname,"r");// open the file in the read mode to perform view operation
  //error check

  if(src_audio_fname == NULL)
  {
    return e_failure;
  } 
  return e_success;
}
/*----------------SKIP HEADER BYTES--------------*/
Status skip_header_byte(FILE *fptr_src_audio,int pos)
{
    fseek(fptr_src_audio, pos, SEEK_SET);
    return e_success;
}
/*----------------PRINT_DATA--------------*/
Status print_data(FILE *fptr_src_audio)
{


//read the tag and print
//tag - eg:TIT2 //5 byes
/*
ID3v2 stores the frame size in BIG ENDIAN format
but your computer uses LITTLE-ENDIAN
*/
int i =0;
while(i<6)
{
  char tag[5];
  int size =0;

  fread(tag,4,1,fptr_src_audio);
  tag[4] ='\0';
  //next 4 bytes are size

  fread(&size,4,1,fptr_src_audio);//size indicates how many bytes of text to read for this tag
  /*
  convert big endian 00 00 00 14
  little endian      14 00 00 00
  if u dont convet size become 335544320 (WRONG!) instead of 20
  //call endiness function

  */ 
 endianess(&size,4);//change big to little endian
 //skip next 3 bytes which are flag frames
 fseek(fptr_src_audio, 3, SEEK_CUR);
  char *data = malloc(size);        // to store the data
        fread(data, size-1, 1, fptr_src_audio); // read and store data to a variable
        data[size-1]='\0';
        if(print(tag, data) == e_success) // print the required data only
        {
            i++;
        }
        free(data); // free the memory
    }
    return e_success;
}

void endianess(void *pt, int size)
{
    char *ptr = (char*)pt;
    for(int i=0 ; i<size/2 ; i++)
    {
        char temp = ptr[i];
        ptr[i] = ptr[size-1-i];
        ptr[size-1-i] = temp;
    }
    return ;
}


Status print(char *tag, char *data)
{
    if(strcmp(tag, "TIT2")==0)
    {
        printf("TITLE   : %s\n",data);
        return e_success;
    }
        
    else if(strcmp(tag, "TYER")==0)
    {
        printf("YEAR    : %s\n",data);
        return e_success;
    }
        
    else if(strcmp(tag, "TALB")==0)
    {
        printf("ALBUM   : %s\n",data);
        return e_success;
    }
        
    else if(strcmp(tag, "TPE1")==0)
    {
        printf("ARTIST  : %s\n",data);
        return e_success;
    }
    else if(strcmp(tag, "COMM") == 0)
    {
        printf("COMMENT : %s\n",data);
        return e_success;
    }
        
    else if(strcmp(tag, "TCON")==0)
    {
        printf("GENRE   : %s\n",data);
        return e_success;
    } 
    return e_failure;
}


