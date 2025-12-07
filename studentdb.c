#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#pragma pack(1)   // Prevents structure padding

typedef struct student {
    char name[20];
    float marks;
    int rollno;
} STUDENT;


// ================= FUNCTION DECLARATIONS =================
void addRecord();
void printRecords();
void deleteRecord();
void updateRecord();
void sortRecords();


// ======================= MAIN ============================
int main()
{
    int choice;

    while(1)
    {
        printf("\n==============================");
        printf("\n   📚 STUDENT DATABASE MENU");
        printf("\n==============================");
        printf("\n1. Add Record");
        printf("\n2. Print Records");
        printf("\n3. Delete Record");
        printf("\n4. Update Record");
        printf("\n5. Sort Records");
        printf("\n6. Exit");
        printf("\n\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: addRecord(); break;
            case 2: printRecords(); break;
            case 3: deleteRecord(); break;
            case 4: updateRecord(); break;
            case 5: sortRecords(); break;
            case 6: printf("\nExiting program...\n"); return 0;
            default: printf("\n❌ Invalid choice! Try again.\n");
        }
    }
}



// =================== FUNCTIONS ===========================


// ---------- 1️⃣ ADD RECORD ----------
void addRecord()
{
    FILE *fp;
    STUDENT s;

    fp = fopen("STUDENT.DAT", "ab");
    if(fp == NULL) return;

    printf("\nEnter Student name: ");
    scanf(" %[^\n]", s.name);

    printf("Enter Roll number: ");
    scanf("%d", &s.rollno);

    printf("Enter marks: ");
    scanf("%f", &s.marks);

    fwrite(&s, sizeof(STUDENT), 1, fp);
    fclose(fp);

    printf("\n✔ Record Added Successfully!\n");
}



// ---------- 2️⃣ PRINT ALL RECORDS ----------
void printRecords()
{
    FILE *fp;
    STUDENT s;
    int count = 0;

    fp = fopen("STUDENT.DAT", "rb");
    if(fp == NULL)
    {
        printf("\n⚠ No records found.\n");
        return;
    }

    printf("\n========================================");
    printf("\n         📚 STUDENT RECORDS");
    printf("\n========================================\n");

    printf("\n%-5s  %-20s %-10s %-6s\n","S.No","Name","Roll No","Marks");
    printf("-----------------------------------------------------\n");

    while(fread(&s, sizeof(STUDENT), 1, fp) == 1)
    {
        printf("%-5d  %-20s %-10d %-6.2f\n", ++count, s.name, s.rollno, s.marks);
    }

    printf("\n-----------------------------------------------------");
    printf("\nTotal Records: %d", count);
    printf("\n========================================\n");

    fclose(fp);
}



// ---------- 3️⃣ DELETE RECORD ----------
void deleteRecord()
{
    FILE *fp, *temp;
    STUDENT s;
    int roll, found = 0;

    printf("\nEnter roll number to delete: ");
    scanf("%d", &roll);

    fp = fopen("STUDENT.DAT", "rb");
    if(fp == NULL)
    {
        printf("\n⚠ No records exist.\n");
        return;
    }

    temp = fopen("TEMP.DAT", "wb");

    while(fread(&s, sizeof(STUDENT),1,fp)==1)
    {
        if(s.rollno == roll)
        {
            found = 1;
            continue;
        }
        fwrite(&s, sizeof(STUDENT), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if(found)
    {
        remove("STUDENT.DAT");
        rename("TEMP.DAT","STUDENT.DAT");
        printf("\n✔ Record Deleted Successfully!\n");
    }
    else
    {
        remove("TEMP.DAT");
        printf("\n⚠ Record Not Found.\n");
    }
}



// ---------- 4️⃣ UPDATE RECORD ----------
void updateRecord()
{
    FILE *fp, *temp;
    STUDENT s;
    int roll, found = 0;
    char choice;

    printf("\nEnter roll number to update: ");
    scanf("%d", &roll);

    fp = fopen("STUDENT.DAT", "rb");
    if(fp == NULL)
    {
        printf("\n⚠ No records found.\n");
        return;
    }

    temp = fopen("TEMP.DAT","wb");

    while(fread(&s,sizeof(STUDENT),1,fp)==1)
    {
        if(s.rollno == roll)
        {
            found = 1;
            printf("\nRecord found! Choose field to update:");
            printf("\n n → Name");
            printf("\n m → Marks");
            printf("\n b → Both");
            printf("\nEnter choice: ");
            scanf(" %c",&choice);

            if(choice=='n' || choice=='b')
            {
                printf("Enter new name: ");
                scanf(" %[^\n]", s.name);
            }

            if(choice=='m' || choice=='b')
            {
                printf("Enter new marks: ");
                scanf("%f", &s.marks);
            }
        }

        fwrite(&s,sizeof(STUDENT),1,temp);
    }

    fclose(fp);
    fclose(temp);

    if(found)
    {
        remove("STUDENT.DAT");
        rename("TEMP.DAT","STUDENT.DAT");
        printf("\n✔ Record Updated Successfully!\n");
    }
    else
    {
        remove("TEMP.DAT");
        printf("\n⚠ Record Not Found.\n");
    }
}



// ---------- 5️⃣ SORT RECORDS ----------
void sortRecords()
{
    FILE *fp;
    STUDENT *arr, temp;
    int i, j, count, swapped;

    fp = fopen("STUDENT.DAT","rb+");
    if(fp == NULL)
    {
        printf("\n⚠ No records found.\n");
        return;
    }

    fseek(fp,0,SEEK_END);
    count = ftell(fp) / sizeof(STUDENT);
    rewind(fp);

    arr = (STUDENT *)calloc(count,sizeof(STUDENT));
    fread(arr,sizeof(STUDENT),count,fp);

    for(i=0;i<count-1;i++)
    {
        swapped = 0;
        for(j=0;j<count-i-1;j++)
        {
            if(arr[j].rollno > arr[j+1].rollno)
            {
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                swapped = 1;
            }
        }
        if(!swapped) break;
    }

    rewind(fp);
    fwrite(arr,sizeof(STUDENT),count,fp);
    fclose(fp);
    free(arr);

    printf("\n✔ Records Sorted by Roll Number Successfully!\n");
}

