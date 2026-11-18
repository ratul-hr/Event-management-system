
#include <stdio.h>

int main() {
    int choice;

    do {
        printf("\n=================================\n");
        printf("      EVENT MANAGEMENT SYSTEM\n");
        printf("=================================\n");

        printf("1. Add New Event\n");
        printf("2. View All Events\n");
        printf("3. Search Event\n");
        printf("4. Update Event\n");
        printf("5. Delete Event\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Add New Event Selected\n");
                break;

            case 2:
                printf("View All Events Selected\n");
                break;

            case 3:
                printf("Search Event Selected\n");
                break;

            case 4:
                printf("Update Event Selected\n");
                break;

            case 5:
                printf("Delete Event Selected\n");
                break;

            case 6:
                printf("Thank you for using Event Management System!\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 6);

    return 0;
}
