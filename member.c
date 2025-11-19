#include <stdio.h>
#include <string.h>
#include <time.h>

struct Member
{
    int id;
    char name[50];
    int age;
    char plan[20];
    char expiryDate[20];
    int active;
};

struct Member members[100];
int memberCount = 0;
const char *memberFile = "members.txt";

void addMember()
{
    if (memberCount >= 100)
    {
        printf("Maximum member capacity reached!\n");
        return;
    }

    struct Member newMember;
    printf("Enter Member ID: ");
    scanf("%d", &newMember.id);
    printf("Enter Name: ");
    scanf(" %[^\n]s", newMember.name);
    printf("Enter Age: ");
    scanf("%d", &newMember.age);
    printf("Enter Plan (Monthly/Annual): ");
    scanf("%s", newMember.plan);
    printf("Enter Expiry Date (DD-MM-YYYY): ");
    scanf("%s", newMember.expiryDate);

    members[memberCount++] = newMember;
    printf("Member added successfully!\n");
}

void updateMember()
{
    int id, found = 0;
    printf("Enter Member ID to update: ");
    scanf("%d", &id);

    for (int i = 0; i < memberCount; i++)
    {
        if (members[i].id == id)
        {
            printf("Enter new Name: ");
            scanf(" %[^\n]s", members[i].name);
            printf("Enter new Age: ");
            scanf("%d", &members[i].age);
            printf("Enter new Plan: ");
            scanf("%s", members[i].plan);
            printf("Enter new Expiry Date: ");
            scanf("%s", members[i].expiryDate);
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Member not found!\n");
}

void deleteMember()
{
    int id, found = 0;
    printf("Enter Member ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < memberCount; i++)
    {
        if (members[i].id == id)
        {
            for (int j = i; j < memberCount - 1; j++)
            {
                members[j] = members[j + 1];
            }
            memberCount--;
            found = 1;
            break;
        }
    }
    if (!found)
        printf("Member not found!\n");
}

void loadMembers()
{
    FILE *fp = fopen(memberFile, "r");
    if (fp == NULL)
        return;

    char line[200];
    while (fgets(line, sizeof(line), fp))
    {
        struct Member m;
        sscanf(line, "%d,%[^,],%d,%[^,],%s", &m.id, m.name, &m.age, m.plan, m.expiryDate);
        members[memberCount++] = m;
    }
    fclose(fp);
}

void saveMembers()
{
    FILE *fp = fopen(memberFile, "w");
    if (fp == NULL)
    {
        printf("Error saving members!\n");
        return;
    }

    for (int i = 0; i < memberCount; i++)
    {
        fprintf(fp, "%d,%s,%d,%s,%s\n", members[i].id, members[i].name, members[i].age, members[i].plan, members[i].expiryDate);
    }
    fclose(fp);
}

void searchByName()
{
    char name[50];
    printf("Enter name to search: ");
    scanf(" %[^\n]s", name);

    for (int i = 0; i < memberCount; i++)
    {
        if (strstr(members[i].name, name) != NULL)
        {
            printf("ID: %d, Name: %s, Plan: %s\n", members[i].id, members[i].name, members[i].plan);
        }
    }
}

void sortByAge()
{
    for (int i = 0; i < memberCount - 1; i++)
    {
        for (int j = 0; j < memberCount - i - 1; j++)
        {
            if (members[j].age > members[j + 1].age)
            {
                struct Member temp = members[j];
                members[j] = members[j + 1];
                members[j + 1] = temp;
            }
        }
    }
    printf("Members sorted by age.\n");
}

void generateMemberReport()
{
    printf("\n--- Member Report ---\n");
    for (int i = 0; i < memberCount; i++)
    {
        printf("ID: %d | Name: %s | Plan: %s | Expiry: %s\n",
               members[i].id, members[i].name, members[i].plan, members[i].expiryDate);
    }
}

void checkExpiry()
{
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    char current_date[11];

    sprintf(current_date, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);

    printf("\n--- Membership Status Report ---\n");
    printf("ID\tName\t\tExpiry Date\tStatus\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < memberCount; i++)
    {
        if (strcmp(members[i].expiryDate, current_date) < 0)
        {
            if (members[i].active)
            {
                printf("%d\t%s\t%s\tEXPIRED (Marked Inactive)\n",
                       members[i].id,
                       members[i].name,
                       members[i].expiryDate);
                members[i].active = 0;
            }
            else
            {
                printf("%d\t%s\t%s\tEXPIRED\n",
                       members[i].id,
                       members[i].name,
                       members[i].expiryDate);
            }
        }
        else
        {
            printf("%d\t%s\t%s\tACTIVE\n",
                   members[i].id,
                   members[i].name,
                   members[i].expiryDate);
        }
    }
}
