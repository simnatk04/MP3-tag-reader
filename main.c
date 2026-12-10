#include <stdio.h>
#include <string.h>

#include "mp3.h"

int validate(char *filename);

int main(int argc, char *argv[])
{

    printf("    MP3 TAG READER AND EDITOR\n");
    printf("  --------------------------------\n");


    if(argc < 2)
    {
        printf("Error: No arguments passed\n");
        return 1;
    }

    
    if(validate(argv[2]))
    {
        printf("Invalid file!\n");
        return 1;
    }

    char new_text[100] = "";


    if(strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "-help") == 0)
    {
        printf("%-24s : Help\n", "-h / -help");
        printf("%-24s : View MP3 tags\n", "-v filename");
        printf("%-24s : Edit Title\n", "-e filename -t text");
        printf("%-24s : Edit Artist\n", "-e filename -A text");
        printf("%-24s : Edit Album\n", "-e filename -a text");
        printf("%-24s : Edit Year\n", "-e filename -y text");
        printf("%-24s : Edit Genre\n", "-e filename -c text");
        printf("%-24s : Edit Comment\n", "-e filename -C text");

        return 0;
    }


    else if(strcmp("-v", argv[1]) == 0)
    {
        if(argc != 3)
        {
            printf("Usage: ./a.out -v filename\n"); 
            return 1;
        }

        view_mp3_tags(argv[2]);
    }

    
    else if(strcmp("-e", argv[1]) == 0)
    {
        if(argc < 5) 
        { 
            printf("Usage: ./a.out -e filename option text\n"); 
            return 1; 
        }

        if(strcmp(argv[3], "-t") != 0 && 
           strcmp(argv[3], "-A") != 0 && 
           strcmp(argv[3], "-a") != 0 && 
           strcmp(argv[3], "-y") != 0 && 
           strcmp(argv[3], "-c") != 0 && 
           strcmp(argv[3], "-C") != 0) 
        { 
            printf("Invalid edit option.\n"); 
            return 1; 
        }

        for(int i = 4; i < argc; i++) 
        { 
            if(i > 4) 
            { 
                strcat(new_text, " "); 
            } 
            
            strcat(new_text, argv[i]); 
        }

        edit_mp3_tags(argv[2], argv[3], new_text);
    }

    else
    {
        printf("Invalid argument.\n");
        return 1;
    }

    return 0;

}



int validate(char *filename)
{
    char *dot = strrchr(filename, '.');

    if(dot == NULL || strcmp(dot, ".mp3") != 0)
    {
        printf("Invalid extension.\n");
        return 1;
    }

    FILE *fp = fopen(filename, "rb");
    
    if(fp == NULL)
    {
        printf("Error : Unable to open file.\n");
        return 1;
    }


    fseek(fp,0,SEEK_END);

    if(ftell(fp) == 0)
    {
        printf("Error : file is empty\n");
        fclose(fp);
        return 1;
    }


    rewind(fp);

    char str[4];
    fread(str, 3, 1, fp);
    str[3] = '\0';

    if(strcmp(str,"ID3") != 0)
    {
        printf("Invalid MP3 file: ID3 header not found.\n");
        fclose(fp);
        return 1;
    }

    char version[2];
    fread(version, 2, 1, fp);
   
    if(version[0] != 0x03 || version[1] != 0x00)
    {
        printf("Invalid ID3 version.\n");
        fclose(fp);
        return 1;
    }
 

    fclose(fp);

    return 0;
}










    

    

    

    
