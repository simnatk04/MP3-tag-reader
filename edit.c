#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "mp3.h"

void edit_mp3_tags(char *filename, char *id, char *new_text)
{
    FILE *fp1 = fopen(filename, "rb");

    if(fp1 == NULL)
    {
        printf("Unable to open file.\n");
        return;
    }

    FILE *fp2 = fopen("temp.mp3", "wb");

    if(fp2 == NULL)
    {
        printf("Unable to create temporary file.\n");
        fclose(fp1);
        return;
    }

    if(strcmp(id, "-t") == 0)
        id = "TIT2";

    if(strcmp(id, "-A") == 0)
        id = "TPE1";

    if(strcmp(id, "-a") == 0)
        id = "TALB";

    if(strcmp(id, "-y") == 0)
        id = "TYER";

    if(strcmp(id, "-c") == 0)
        id = "TCON";

    if(strcmp(id, "-C") == 0)
        id = "COMM";


    char header[10];

    fread(header, 10, 1, fp1);
    fwrite(header, 10, 1, fp2);

    for(int i = 0; i < 6; i++)
    {
        char frame_id[5];
        unsigned char size[4];
        unsigned int old_frame_size;
        unsigned char flag[2];
        unsigned char enc;

        fread(frame_id, 4, 1, fp1);
        frame_id[4] = '\0';


        fread(size, 4, 1, fp1);

        old_frame_size = (size[0] << 24) | (size[1] << 16) | (size[2] << 8)  | size[3];


        fread(flag, 2, 1, fp1);
        fread(&enc, 1, 1, fp1);

        if(strcmp(frame_id, id) == 0 && strcmp(frame_id, "COMM") == 0)
        {
            unsigned int new_frame_size;

            char language[3] = {'e', 'n', 'g'};
            char description = '\0';

            new_frame_size = 5 + strlen(new_text);

            size[0] = (new_frame_size >> 24) & 0xFF;
            size[1] = (new_frame_size >> 16) & 0xFF;
            size[2] = (new_frame_size >> 8)  & 0xFF;
            size[3] = new_frame_size & 0xFF;

            fwrite(frame_id, 4, 1, fp2);
            fwrite(size, 4, 1, fp2);
            fwrite(flag, 2, 1, fp2);
            fwrite(&enc, 1, 1, fp2);
            fwrite(language, 3, 1, fp2);
            fwrite(&description, 1, 1, fp2);
            fwrite(new_text, strlen(new_text), 1, fp2);

            fseek(fp1, old_frame_size - 1, SEEK_CUR);
        }

        else if(strcmp(frame_id, id) == 0)
        {
            unsigned int new_frame_size;


            new_frame_size = strlen(new_text) + 1;

            size[0] = (new_frame_size >> 24) & 0xFF;
            size[1] = (new_frame_size >> 16) & 0xFF;
            size[2] = (new_frame_size >> 8)  & 0xFF;
            size[3] = new_frame_size & 0xFF;

            fwrite(frame_id, 4, 1, fp2);
            fwrite(size, 4, 1, fp2);
            fwrite(flag, 2, 1, fp2);
            fwrite(&enc, 1, 1, fp2);
            fwrite(new_text, strlen(new_text), 1, fp2);

            fseek(fp1, old_frame_size - 1, SEEK_CUR);
        }


        else
        {
            fwrite(frame_id, 4, 1, fp2);
            fwrite(size, 4, 1, fp2);
            fwrite(flag, 2, 1, fp2);
            fwrite(&enc, 1, 1, fp2);

            char *content = malloc(old_frame_size - 1);

            if(content == NULL)
            {
                printf("Memory allocation failed.\n");

                fclose(fp1);
                fclose(fp2);

                return;
            }


            fread(content, old_frame_size - 1, 1, fp1);

            fwrite(content, old_frame_size - 1, 1, fp2);

            free(content);
        }
    }


    char buffer[1024];
    size_t bytes;

    while((bytes = fread(buffer, 1, sizeof(buffer), fp1)) > 0)
    {
        fwrite(buffer, 1, bytes, fp2);
    }


    fclose(fp1);
    fclose(fp2);

    rename("temp.mp3", filename);

    printf("Tag edited successfully.\n");
}



