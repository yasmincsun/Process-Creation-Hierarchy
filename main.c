// Yasmin Zubair
// COMP 322 Section 16676 - Fall 2024
// September 26, 2024
// Project One: Process Creation Hierarchy

#include <stdio.h>
#include <stdlib.h>

// Data Struct
typedef struct process {
  int parent;
  int firstChild;
  int youngerSibling;
} process;

// Global Variables
process *table = NULL;
int tableSize = 0;

// Function Prototypes
void printTable();
void createProcess();
void destroyProcess();
void destroyProcessRecursively(int currentIndex);

int main() {
  int i;
  int option = 0;

  printf("Enter the table size: \n");
  scanf("%d", &tableSize);

  if (tableSize <= 0) {
    printf("Invalid Table Size\n");
    return 0;
  }

  table = (process *)malloc(tableSize * sizeof(process));

  for (i = 0; i < tableSize; i++) {
    table[i].parent = -1;
    table[i].firstChild = -1;
    table[i].youngerSibling = -1;
  }
  // Initialize the first process in the table
  table[0].parent = 0;

  // Main Loop
  while (option != 4) {
    printf("\n");
    printf("1) Print the table\n");
    printf("2) Create a child process\n");
    printf("3) Destroy all descendants of a process\n");
    printf("4) Quit the program\n");
    printf("Enter selection: \n");
    scanf("%d", &option);

    switch (option) {
    case 1:
      printTable();
      break;
    case 2:
      createProcess();
      break;
    case 3:
      destroyProcess();
      break;
    case 4:
      printf("Goodbye.\n");
      break;
    default:
      printf("Invalid Option. Try again.\n");
    }

  } // End of Main Loop

  free(table);
  return 0;
} // End of Main Function

void printTable() {
  /* The formatting is different with every IDE I tried, 
  so I formatted the printing to work best with the Online C Compiler 
  that was provided on the Project Assignment Page.
   */
  int i;
  printf("Index\t\tParent\t\tFirst Child\t\tYounger Sibling\n");
  for (i = 0; i < tableSize; i++) {
    if (table[i].parent != -1) {
      printf("%d\t\t  %d", i, table[i].parent);
      if (table[i].firstChild != -1) {
        printf("\t\t    %d", table[i].firstChild);
      } else { // Fixing printing format issue
        printf("\t\t     ");
      }
      // printf("\t");
      if (table[i].youngerSibling != -1) {
        printf("\t\t\t       %d", table[i].youngerSibling);
      }
      printf("\n");
    }
  }
} // End of printTable Function

void createProcess() {
  int parentIndex;
  int childIndex;
  printf("Enter the parent process index for the child process: \n");
  scanf("%d", &parentIndex);

  if (parentIndex < 0 || parentIndex >= tableSize) {
    printf("Invalid process index. \n");
    return;
  }
  if (table[parentIndex].parent == -1) {
    printf("Process index is not active. \n");
    return;
  }

  childIndex = 0;
  while (childIndex < tableSize && table[childIndex].parent != -1) {
    childIndex++;
  }

  if (childIndex == tableSize) {
    printf("Unable to assign an index for the child process. \n");
    return;
  }

  table[childIndex].parent = parentIndex;

  if (table[parentIndex].firstChild == -1) {
    table[parentIndex].firstChild = childIndex;
  } else {
    int youngestIndex = table[parentIndex].firstChild;
    while (table[youngestIndex].youngerSibling != -1) {
      youngestIndex = table[youngestIndex].youngerSibling;
    }
    table[youngestIndex].youngerSibling = childIndex;
  }

  printf("Process %d was created as a child of process %d.\n", childIndex,
         parentIndex);
}

void destroyProcess() {
  int parentIndex;

  printf("Enter the index of the process whose descendants are to be "
         "destroyed: \n");
  scanf("%d", &parentIndex);

  if (parentIndex < 0 || parentIndex >= tableSize) {
    printf("Invalid process index. \n");
    return;
  }

  if (table[parentIndex].parent == -1) {
    printf("Process index is not active. \n");
    return;
  }
  destroyProcessRecursively(table[parentIndex].firstChild);
  table[parentIndex].firstChild = -1;

  printf("All descendants of process %d were destroyed.\n", parentIndex);

  return;

} // End of destroyProcess Function

void destroyProcessRecursively(int currentIndex) {

  if (currentIndex == -1) {
    return;
  }

  else {
    destroyProcessRecursively(table[currentIndex].youngerSibling);
    destroyProcessRecursively(table[currentIndex].firstChild);
    table[currentIndex].parent = -1;
    table[currentIndex].firstChild = -1;
    table[currentIndex].youngerSibling = -1;
  }

  return;

} // End of destroyProcessRecursively Function