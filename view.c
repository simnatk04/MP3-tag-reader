#include <stdio.h>
#include <string.h>

#include "mp3.h"

void view_mp3_tags(char *filename)
{
    FILE *fp = fopen(filename, "rb");
    
    if(fp == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }
   
    fseek(fp, 10, SEEK_SET);
   

    for(int i = 0; i < 6; i++)
    {
        char frame_id[5];
        fread(frame_id, 4, 1, fp);
        frame_id[4] = '\0';
    
        unsigned char size[4];
        fread(size, 4, 1, fp);

        int frame_size = (size[0] << 24) | (size[1] << 16) | (size[2] << 8)  | size[3];

        fseek(fp, 2, SEEK_CUR);
  
        if(strcmp(frame_id, "COMM") == 0)
        {
            char description[50];
            char comment[100];

            fseek(fp, 1, SEEK_CUR);  
            char language[4];

            fread(language, 3, 1, fp);
            language[3] = '\0';


            int j = 0;
            char ch;

            while(j < 49)
            {
                fread(&ch, 1, 1, fp);

                if(ch == '\0')
                    break;

                description[j++] = ch;
            }

            description[j] = '\0';


            int comment_size = frame_size - 1 - 3 - (j + 1);

            if(comment_size > 99)
                comment_size = 99;

            fread(comment, 1, comment_size, fp);

            comment[comment_size] = '\0';

            printf("Comment  : [Description: %s] [Lang: %s]\n",
                   description, language);

            printf("          %s\n", comment);
        }


        else
        {
            fseek(fp, 1, SEEK_CUR);  

            char content[100];

            int text_size = frame_size - 1;

            if(text_size > 99)
            text_size = 99;

            fread(content, 1, text_size, fp);
            content[text_size] = '\0';

            if(strcmp(frame_id, "TIT2") == 0) 
            { 
                printf("Title    : %s\n", content); 
            } 
            else if(strcmp(frame_id, "TPE1") == 0) 
            { 
                printf("Artist   : %s\n", content); 
            } 
            else if(strcmp(frame_id, "TALB") == 0) 
            { 
                printf("Album    : %s\n", content); 
            } 
            else if(strcmp(frame_id, "TYER") == 0) 
            { 
                printf("Year     : %s\n", content); 
            } 
            else if(strcmp(frame_id, "TCON") == 0) 
            {
                printf("Genre    : %s\n", content); 
            } 
 
        }
    }
    
    fclose(fp);
}


