#include <stdio.h>
#include <stdlib.h>

#include "auth.c"
#include "member.c"
#include "reprt.c"
#include "search.c"

void adminMenu()
{
    int choice;
    do
    {
        printf("\n--- ADMIN MENU ---\n");
        printf("1. Add Member\n2. Update Member\n3. Delete Member\n");
        printf("4. Search by Name\n5. Sort by Age\n6. Generate Reports\n7. Check Expiry\n8. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addMember();
            break;
        case 2:
            updateMember();
            break;
        case 3:
            deleteMember();
            break;
        case 4:
            searchByName();
            break;
        case 5:
            sortByAge();
            break;
        case 6:
            generateMemberReport();
            break;
        case 7:
            checkExpiry();
            break;
        case 8:

            printf("Logging out...");
            saveMembers();
            return;  // Exit adminMenu to logout
            break;
        default:
            printf("Invalid choice!\n");
        }
        saveMembers();
    } while (1);
}

int main()
{
    loadMembers();
    if (login())
        adminMenu();
    saveMembers();
    return 0;
}
