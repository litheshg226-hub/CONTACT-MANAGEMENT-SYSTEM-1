#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Address {
    char city[30];
    char state[30];
};

struct Contact {
    int id;
    char name[50];
    char phone[15];
    char email[50];
    struct Address address;
};

// Add Contact
void addContact() {
    struct Contact c;
    FILE *fp, *ft;

    printf("\nEnter Contact ID: ");
    scanf("%d", &c.id);

    printf("Enter Name: ");
    scanf(" %49[^\n]", c.name);

    printf("Enter Phone: ");
    scanf(" %14s", c.phone);

    printf("Enter Email: ");
    scanf(" %49s", c.email);

    printf("Enter City: ");
    scanf(" %29[^\n]", c.address.city);

    printf("Enter State: ");
    scanf(" %29[^\n]", c.address.state);

    fp = fopen("contacts.dat", "ab");
    ft = fopen("contacts.txt", "a");

    if (fp == NULL || ft == NULL) {
        printf("File opening error!\n");
        if (fp != NULL) fclose(fp);
        if (ft != NULL) fclose(ft);
        return;
    }

    fwrite(&c, sizeof(c), 1, fp);

    fprintf(ft, "%d | %s | %s | %s | %s | %s\n",
            c.id, c.name, c.phone, c.email,
            c.address.city, c.address.state);

    fclose(fp);
    fclose(ft);

    printf("\nContact Added Successfully!\n");
}

// Display Contacts
void viewContacts() {
    struct Contact c;
    FILE *fp;

    fp = fopen("contacts.dat", "rb");

    if (fp == NULL) {
        printf("\nNo Contacts Found!\n");
        return;
    }

    printf("\n--- CONTACT DETAILS ---\n");

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        printf("\nID    : %d", c.id);
        printf("\nName  : %s", c.name);
        printf("\nPhone : %s", c.phone);
        printf("\nEmail : %s", c.email);
        printf("\nCity  : %s", c.address.city);
        printf("\nState : %s\n", c.address.state);
    }

    fclose(fp);
}

// Search Contact
void searchContact() {
    struct Contact c;
    int id, found = 0;
    FILE *fp;

    printf("\nEnter Contact ID to Search: ");
    scanf("%d", &id);

    fp = fopen("contacts.dat", "rb");

    if (fp == NULL) {
        printf("No Contacts Found!\n");
        return;
    }

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.id == id) {
            printf("\nContact Found!");
            printf("\nName: %s", c.name);
            printf("\nPhone: %s", c.phone);
            printf("\nEmail: %s", c.email);
            printf("\nCity: %s", c.address.city);
            printf("\nState: %s\n", c.address.state);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nContact Not Found!\n");

    fclose(fp);
}

// Update Contact
void updateContact() {
    struct Contact c;
    int id, found = 0;
    FILE *fp, *temp;

    printf("\nEnter Contact ID to Update: ");
    scanf("%d", &id);

    fp = fopen("contacts.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File Error!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.id == id) {
            printf("Enter New Name: ");
            scanf(" %49[^\n]", c.name);

            printf("Enter New Phone: ");
            scanf(" %14s", c.phone);

            printf("Enter New Email: ");
            scanf(" %49s", c.email);

            printf("Enter New City: ");
            scanf(" %29[^\n]", c.address.city);

            printf("Enter New State: ");
            scanf(" %29[^\n]", c.address.state);

            found = 1;
        }

        fwrite(&c, sizeof(c), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("contacts.dat");
        rename("temp.dat", "contacts.dat");
        printf("\nContact Updated Successfully!\n");
    } else {
        remove("temp.dat");
        printf("\nContact Not Found!\n");
    }
}
// Delete Contact
void deleteContact() {
    struct Contact c;
    int id, found = 0;
    FILE *fp, *temp;

    printf("\nEnter Contact ID to Delete: ");
    scanf("%d", &id);

    fp = fopen("contacts.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL || temp == NULL) {
        printf("File Error!\n");
        if (fp != NULL) fclose(fp);
        if (temp != NULL) fclose(temp);
        return;
    }

    while (fread(&c, sizeof(c), 1, fp) == 1) {
        if (c.id == id) {
            found = 1;
        } else {
            fwrite(&c, sizeof(c), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove("contacts.dat");
        rename("temp.dat", "contacts.dat");
        printf("\nContact Deleted Successfully!\n");
    } else {
        remove("temp.dat");
        printf("\nContact Not Found!\n");
    }
}

// Main Function
int main() {
    int choice;

    do {
        printf("\n\n===== CONTACT MANAGEMENT SYSTEM =====");
        printf("\n1. Add Contact");
        printf("\n2. View Contacts");
        printf("\n3. Search Contact");
        printf("\n4. Update Contact");
        printf("\n5. Delete Contact");
        printf("\n6. Exit");

        printf("\nEnter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addContact();
                break;

            case 2:
                viewContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                updateContact();
                break;

            case 5:
                deleteContact();
                break;

            case 6:
                printf("\nThank You!\n");
                break;

            default:
                printf("\nInvalid Choice!\n");
        }

    } while (choice != 6);

    return 0;
}
