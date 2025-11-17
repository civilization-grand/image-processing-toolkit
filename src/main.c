#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT 50

//---------------------------------------------------------------------------

extern void PixelInvert(char *DestBuffer, char *SrcBuffer, int Size);
extern void BrightAdjust(char *DestBuffer, char *SrcBuffer, int Size, int BrightFactor);
extern void ThresholdImg(char *DestBuffer, char *SrcBuffer, int Size, int MaxGray);

//---------------------------------------------------------------------------

char *image_path;

//---------------------------------------------------------------------------

char *read_pgm(char *file_path, char *type, int *height, int *width, int *max_gray)
{
    FILE *file = fopen(file_path, "rb");

    if (file == NULL)
    {
        printf("Error reading the file.\n");
        return NULL;
    }

    fscanf(file, "%s", type);
    fscanf(file, "%d %d", height, width);
    fscanf(file, "%d", max_gray);

    char *image_buffer = aligned_alloc(32, (*height) * (*width));
    fread(image_buffer, sizeof(char), (*height) * (*width), file);

    fclose(file);

    return image_buffer;
}

void write_pgm(char *file_path, char *type, int height, int width, int max_gray, char *buffer)
{
    FILE *file = fopen(file_path, "wb");

    if (file == NULL)
    {
        printf("Error writing the file\n");
        return;
    }

    fprintf(file, "%s\n", type);
    fprintf(file, "%d %d\n", height, width);
    fprintf(file, "%d\n", max_gray);

    fwrite(buffer, sizeof(char), (height * width), file);

    fclose(file);
}

void print_pgm(char *file_path, char *type, int height, int width, int max_gray)
{
    printf("\n--------------------------------\n");
    printf("File path: %s\n", file_path);
    printf("Type     : %s\n", type);
    printf("Height   : %d\n", height);
    printf("Width    : %d\n", width);
    printf("Max gray : %d\n", max_gray);
    printf("--------------------------------\n");
}

//---------------------------------------------------------------------------

void print_menue()
{
    printf("\n**********************************************************\n");
    printf("What is the operation that you wish to be done on the image?\n");
    printf("************************************************************\n");
    printf("1: Brightness adjustment.\n");
    printf("2: Pixle invertion.\n");
    printf("3: Image threshold.\n");
    printf("4: Exit the program.\n");
    printf("************************************************************\n");
}

void operation_choice()
{

    char choice;
    printf(">>");
    choice = fgetc(stdin);
    printf("************************************************************\n");
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;

    char type[4];
    int height;
    int width;
    int max_gray;
    char *buffer;
    char *dest_buffer;
    switch (choice)
    {
    case '1':
    {
        int bright_factor;
        scanf("%d", &bright_factor);
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;

        buffer = read_pgm(image_path, type, &height, &width, &max_gray);
        if (buffer == NULL)
        {
            printf("Undefined file path.\n");
            return;
        }

        dest_buffer = aligned_alloc(32, height * width);
        BrightAdjust(dest_buffer, buffer, height * width, bright_factor);
        free(buffer);
    }
    break;
    case '2':
    {
        buffer = read_pgm(image_path, type, &height, &width, &max_gray);
        if (buffer == NULL)
        {
            printf("Undefined file path.\n");
            return;
        }

        dest_buffer = aligned_alloc(32, height * width);
        PixelInvert(dest_buffer, buffer, height * width);
        free(buffer);
    }
    break;
    case '3':
    {
        buffer = read_pgm(image_path, type, &height, &width, &max_gray);
        if (buffer == NULL)
        {
            printf("Undefined file path.\n");
            return;
        }

        dest_buffer = aligned_alloc(32, height * width);
        ThresholdImg(dest_buffer, buffer, height * width, max_gray);
        free(buffer);
    }
    break;
    case '4':
    {
        system("clear");
        exit(0);
    }
    break;

    default:
    {
        return;
    }
    break;
    }

    print_pgm(image_path, type, height, width, max_gray);

    write_pgm("Result/res.pgm", type, height, width, max_gray, dest_buffer);

    free(dest_buffer);
}
//--------------------------------------------------------------------------
void run_program()
{
    char choice;

    do
    {
        system("clear");

        print_menue();
        operation_choice();

        printf("Do another operation(y/n)?\n");
        choice = fgetc(stdin);
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;

    } while (choice == 'Y' || choice == 'y');
}

int main(int argc, char *argv[])
{
    printf("%s\n", argv[0]);
    image_path = argv[1];
    if (image_path == NULL)
    {
        printf("Enter an image path to be modified\n");
        return 1;
    }

    run_program();
    system("clear");
    return 0;
}