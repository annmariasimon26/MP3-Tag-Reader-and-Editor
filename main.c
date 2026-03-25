
#include<stdio.h>
#include "view.h"
#include "edit.h"
#include "types.h"
#include <string.h>
// to collect command line arguments
int main(int argc, char *argv[])
{
    
    if(argv[1] == NULL)
    {
        printf("Invalid arguments\n");
        //Usage
        printf("To view-->./a.out -v <filename.mp3>\n");
        printf("To edit-->./a.out -e <OPERATOR> <NEW DATA>(changing text) <filename.mp3>\n");
        printf("To help-->./a.out -h\n");
        return 0;
    }
    //for view option


if(check_operation(argv) == e_view)
{
    //do validation checking for view operation
    printf("View operation is selected\n");
    if(read_and_validate_view(argv)== e_success)// if it return sucess
    {
        printf("Read and validation succcessful\n");   
        if(do_view_operation(argv) ==e_success)
        {
            printf("View operation is done\n");
            return e_success;
        }     
        else
        {
            printf("Failed to execute do operation\n");
            return e_failure;
        }
    }
    else
    {
        printf("Read and validation is failed\n");
        return e_failure;
    }
}
    else if(check_operation(argv) == e_edit)
    {
        printf("Edit operation is selected\n");
        Edit E;
        if(read_and_validate_edit(argv, &E) == e_success)
        {
            printf("Read and validate for edit option is successful\n");
            if(do_edit_operation(&E) == e_success)
            {
                printf("Done edit operation\n");
                return e_success;
            }
            else
            {
                return e_failure;
            }

        }
        else
        {
            printf("Read and validate for edit is unsuccessful\n");
            return e_failure;
        }
    }
    else if(check_operation(argv) == e_help)
    {
        printf("To view-->./a.out -v <filename.mp3>\n");
        printf("To edit-->./a.out -e <OPERATOR> <NEW DATA>(changing text) <filename.mp3>\n");
        printf("---------------------------------------------------------------------------\n");
        printf("Operations to perform in edit option\n");
        printf("---------------------------------------------------------------------------\n");
        printf(" -t : To edit Title of song\n");
        printf(" -y : To edit Year of published\n");
        printf(" -a : To edit Album name\n");
        printf(" -A : To edit Artist name\n");
        printf(" -c : To edit Comment\n");
        printf(" -g : To edit Genre\n");

        return e_success;
        
    }
    else
    {
        printf("Invalid arguments\n");
        printf("To View --->./a.out -v <filename.mp3>\n");
        printf("To Edit --->./a.out -e <filename.mp3>\n");
    }

}

OperationType check_operation(char *argv[])
{ 
if(strcmp(argv[1],"-v") == 0)
{
    return e_view;
}
else if(strcmp(argv[1],"-e") == 0)
{
    return e_edit;
}

else if(strcmp(argv[1],"-h") == 0)
{
    return e_help;
}
}
