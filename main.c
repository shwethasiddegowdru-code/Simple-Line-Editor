#include <stdio.h>
#include <string.h>

char lines[100][200];
int count = 0;

void insertLine()
{
    int pos, i;

    printf("Enter line number: ");
    scanf("%d", &pos);
    getchar();

    if (pos < 1 || pos > count + 1)
    {
        printf("Invalid line number!\n");
        return;
    }

    for (i = count; i >= pos; i--)
        strcpy(lines[i], lines[i - 1]);

    printf("Enter text: ");
    fgets(lines[pos - 1], 200, stdin);

    lines[pos - 1][strcspn(lines[pos - 1], "\n")] = '\0';

    count++;

    printf("Line inserted successfully!\n");
}

void displayLines()
{
    int i;

    if (count == 0)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("\n--- DOCUMENT ---\n");

    for (i = 0; i < count; i++)
    {
        printf("%d. %s\n", i + 1, lines[i]);
    }
}

void deleteLine()
{
    int pos, i;

    if (count == 0)
    {
        printf("Document is empty!\n");
        return;
    }

    printf("Enter line number to delete: ");
    scanf("%d", &pos);

    if (pos < 1 || pos > count)
    {
        printf("Invalid line number!\n");
        return;
    }

    for (i = pos - 1; i < count - 1; i++)
        strcpy(lines[i], lines[i + 1]);

    count--;

    printf("Line deleted successfully!\n");
}

void saveFile()
{
    FILE *fp;
    int i;

    fp = fopen("document.txt", "w");

    if (fp == NULL)
    {
        printf("File cannot be saved!\n");
        return;
    }

    for (i = 0; i < count; i++)
        fprintf(fp, "%s\n", lines[i]);

    fclose(fp);

    printf("Document saved successfully!\n");
}

void loadFile()
{
    FILE *fp;

    fp = fopen("document.txt", "r");

    if (fp == NULL)
    {
        printf("File not found!\n");
        return;
    }

    count = 0;

    while (count < 100 &&
           fgets(lines[count], 200, fp) != NULL)
    {
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }

    fclose(fp);

    printf("Document loaded successfully!\n");
}

void wordCount()
{
    int i, j, words = 0;

    for (i = 0; i < count; i++)
    {
        for (j = 0; lines[i][j] != '\0'; j++)
        {
            if (lines[i][j] != ' ' && lines[i][j] != '\t' &&
                (j == 0 || lines[i][j - 1] == ' ' ||
                 lines[i][j - 1] == '\t'))
                words++;
        }
    }

    printf("Total words: %d\n", words);
}

void searchWord()
{
    char word[50];
    int i, found = 0;

    printf("Enter word to search: ");
    scanf("%49s", word);

    for (i = 0; i < count; i++)
    {
        if (strstr(lines[i], word) != NULL)
        {
            printf("Word found in line %d\n", i + 1);
            found = 1;
        }
    }

    if (found == 0)
        printf("Word not found!\n");
}
int main()
{
    int choice;

    while (1)
    {
        printf("\n--- SIMPLE LINE EDITOR ---\n");
        printf("1. Insert Line\n");
        printf("2. Display Document\n");
        printf("3. Delete Line\n");
        printf("4. Save Document\n");
        printf("5. Load Document\n");
        printf("6. Word Count\n");
        printf("7. Search Word\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

    if (choice == 1)
    insertLine();
else if (choice == 2)
    displayLines();
else if (choice == 3)
    deleteLine();
else if (choice == 4)
    saveFile();
else if (choice == 5)
    loadFile();
else if (choice == 6)
    wordCount();
else if (choice == 7)
    searchWord();
else if (choice == 8)
    break;
else
    printf("Invalid choice!\n");
    }

    return 0;
}