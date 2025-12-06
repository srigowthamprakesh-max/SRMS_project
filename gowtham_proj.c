#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "students.txt"
#define CREDENTIAL_FILE "credentials.txt"

struct Student {
  int roll;
  char name[50];
  float marks;
};

char currentUser[20];
char currentRole[10];

/* Function prototypes */
int loginSystem(void);
void mainMenu(void);
void adminMenu(void);
void staffMenu(void);
void guestMenu(void);

void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

/* ======================= LOGIN SYSTEM ======================= */

int loginSystem(void) {
  char username[20], password[20];
  char fileUser[20], filePass[20], fileRole[10];
  FILE *fp;

  printf("=========== LOGIN SCREEN ===========\n");
  printf("Username: ");
  scanf("%s", username);
  printf("Password: ");
  scanf("%s", password);

  fp = fopen(CREDENTIAL_FILE, "r");
  if (!fp) {
    printf("Error: %s not found!\n", CREDENTIAL_FILE);
    return 0;
  }

  while (fscanf(fp, "%s %s %s", fileUser, filePass, fileRole) == 3) {
    if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {

      strcpy(currentUser, fileUser);
      strcpy(currentRole, fileRole);
      fclose(fp);
      return 1; // login success
    }
  }

  fclose(fp);
  return 0; // login failed
}

/* ======================= CRUD FUNCTIONS ======================= */

void addStudent(void) {
  FILE *fp = fopen(STUDENT_FILE, "a");
  struct Student st;

  if (!fp) {
    printf("Error opening student file!\n");
    return;
  }

  printf("Enter Roll: ");
  scanf("%d", &st.roll);
  printf("Enter Name: ");
  scanf("%s", st.name);
  printf("Enter Marks: ");
  scanf("%f", &st.marks);

  fprintf(fp, "%d %s %.2f\n", st.roll, st.name, st.marks);
  fclose(fp);

  printf("Student Added Successfully!\n");
}

void displayStudents(void) {
  FILE *fp = fopen(STUDENT_FILE, "r");
  struct Student st;

  if (!fp) {
    printf("No student data available.\n");
    return;
  }

  printf("\n---------- STUDENT LIST ----------\n");

  while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
    printf("Roll: %d | Name: %s | Marks: %.2f\n", st.roll, st.name, st.marks);
  }

  fclose(fp);
}

void searchStudent(void) {
  FILE *fp = fopen(STUDENT_FILE, "r");
  struct Student st;
  int roll, found = 0;

  if (!fp) {
    printf("No data found.\n");
    return;
  }

  printf("Enter Roll Number to Search: ");
  scanf("%d", &roll);

  while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
    if (st.roll == roll) {
      printf("Student Found!\n");
      printf("Roll: %d | Name: %s | Marks: %.2f\n", st.roll, st.name, st.marks);
      found = 1;
      break;
    }
  }

  if (!found)
    printf("Student Not Found!\n");

  fclose(fp);
}

void updateStudent(void) {
  FILE *fp = fopen(STUDENT_FILE, "r");
  FILE *temp = fopen("temp.txt", "w");
  struct Student st;
  int roll, found = 0;

  if (!fp || !temp) {
    printf("Error opening file!\n");
    if (fp)
      fclose(fp);
    if (temp)
      fclose(temp);
    return;
  }

  printf("Enter Roll to Update: ");
  scanf("%d", &roll);

  while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
    if (st.roll == roll) {
      printf("Enter New Name: ");
      scanf("%s", st.name);
      printf("Enter New Marks: ");
      scanf("%f", &st.marks);
      found = 1;
    }
    fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
  }

  fclose(fp);
  fclose(temp);

  remove(STUDENT_FILE);
  rename("temp.txt", STUDENT_FILE);

  if (found)
    printf("Update Successful!\n");
  else
    printf("Roll number not found.\n");
}

void deleteStudent(void) {
  FILE *fp = fopen(STUDENT_FILE, "r");
  FILE *temp = fopen("temp.txt", "w");
  struct Student st;
  int roll, found = 0;

  if (!fp || !temp) {
    printf("Error opening file!\n");
    if (fp)
      fclose(fp);
    if (temp)
      fclose(temp);
    return;
  }

  printf("Enter Roll to Delete: ");
  scanf("%d", &roll);

  while (fscanf(fp, "%d %s %f", &st.roll, st.name, &st.marks) == 3) {
    if (st.roll == roll) {
      found = 1; // skip writing this record
      continue;
    }
    fprintf(temp, "%d %s %.2f\n", st.roll, st.name, st.marks);
  }

  fclose(fp);
  fclose(temp);

  remove(STUDENT_FILE);
  rename("temp.txt", STUDENT_FILE);

  if (found)
    printf("Deleted Successfully!\n");
  else
    printf("Roll number not found.\n");
}

/* ======================= MENUS ======================= */

void adminMenu(void) {
  int choice;
  do {
    printf("\n====== ADMIN MENU ======\n");
    printf("1. Add Student\n");
    printf("2. Display Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Logout\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      addStudent();
      break;
    case 2:
      displayStudents();
      break;
    case 3:
      searchStudent();
      break;
    case 4:
      updateStudent();
      break;
    case 5:
      deleteStudent();
      break;
    case 6:
      return;
    default:
      printf("Invalid choice!\n");
    }
  } while (1);
}

void staffMenu(void) {
  int choice;
  do {
    printf("\n====== STAFF MENU ======\n");
    printf("1. Display Students\n");
    printf("2. Search Student\n");
    printf("3. Logout\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      displayStudents();
      break;
    case 2:
      searchStudent();
      break;
    case 3:
      return;
    default:
      printf("Invalid choice!\n");
    }
  } while (1);
}

void guestMenu(void) {
  int choice;
  do {
    printf("\n====== GUEST MENU ======\n");
    printf("1. Display Students\n");
    printf("2. Logout\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
    case 1:
      displayStudents();
      break;
    case 2:
      return;
    default:
      printf("Invalid choice!\n");
    }
  } while (1);
}

void mainMenu(void) {
  if (strcmp(currentRole, "ADMIN") == 0)
    adminMenu();
  else if (strcmp(currentRole, "STAFF") == 0)
    staffMenu();
  else
    guestMenu();
}

/* ======================= MAIN ======================= */

int main(void) {
  if (loginSystem()) {
    printf("\nLogin Successful! Welcome %s (%s)\n", currentUser, currentRole);
    mainMenu();
  } else {
    printf("\nLogin failed. Exiting...\n");
  }

  return 0;
}