//============================================================
//              BLOOD BANK MANAGEMENT SYSTEM
//============================================================

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define STOCK_FILE "stock.dat"
#define DONOR_FILE "donors.dat"

// STRUCTURES

struct Donor {
  int id;
  char name[50];
  int age;
  char gender[10];
  char bloodGroup[5];
  long long phone;
  char address[100];
};

struct BloodStock {
  char bloodGroup[5];
  int units;
};

//  FUNCTION DECLARATIONS

void addDonor();
void searchDonor();
void displayDonors();
void updateDonor();
void deleteDonor();

void donateBlood();
void requestBlood();
void checkAvailability();
void displayBloodStock();

void generateReport();

void initializeStock();
void updateBloodStock(char blood[], int value);

int isValidBloodGroup(char blood[]);
int isValidAge(int age);
int isValidPhone(long long phone);

int generateID();

//                  VALIDATION FUNCTIONS

int isValidAge(int age) {

  if (age >= 18 && age <= 65)
    return 1;

  return 0;
}

// checks blood group

int isValidBloodGroup(char blood[]) {

  char groups[8][5] = {

      "A+",  "A-", "B+", "B-", "AB+",
      "AB-", "O+", "O-"

  };

  for (int i = 0; i < 8; i++) {

    if (strcmp(groups[i], blood) == 0)
      return 1;
  }

  return 0;
}

// checks phone number

int isValidPhone(long long phone) {

  int digits = 0;

  while (phone != 0) {

    digits++;

    phone /= 10;
  }

  if (digits == 10)
    return 1;

  return 0;
}

//                  GENERATE UNIQUE ID

int generateID() {

  FILE *fp;

  struct Donor d;

  int lastID = 1000;

  fp = fopen(DONOR_FILE, "rb");

  if (fp == NULL) {

    return 1001;
  }

  while (fread(&d, sizeof(d), 1, fp)) {

    lastID = d.id;
  }

  fclose(fp);

  return lastID + 1;
}

//              INITIALIZE BLOOD INVENTORY

void initializeStock() {

  FILE *fp;

  fp = fopen(STOCK_FILE, "rb");

  if (fp != NULL) {

    fclose(fp);
    return;
  }

  fp = fopen(STOCK_FILE, "wb");

  struct BloodStock stock[8] = {

      {"A+", 0},
      {"A-", 0},

      {"B+", 0},
      {"B-", 0},

      {"AB+", 0},
      {"AB-", 0},

      {"O+", 0},
      {"O-", 0}

  };

  fwrite(stock, sizeof(stock), 1, fp);

  fclose(fp);
}
//              DISPLAY BLOOD INVENTORY

void displayBloodStock() {

  FILE *fp;

  struct BloodStock stock;

  fp = fopen(STOCK_FILE, "rb");

  if (fp == NULL) {

    printf("\nInventory Not Found.\n");
    return;
  }

  printf("\n======================================");
  printf("\n        BLOOD INVENTORY");
  printf("\n======================================\n");

  while (fread(&stock, sizeof(stock), 1, fp)) {

    printf("\n%-5s ----> %d Units", stock.bloodGroup, stock.units);
  }

  printf("\n\n======================================\n");

  fclose(fp);
}

//              UPDATE BLOOD INVENTORY

void updateBloodStock(char blood[], int value) {

  FILE *fp;
  FILE *temp;

  struct BloodStock stock;

  fp = fopen(STOCK_FILE, "rb");
  temp = fopen("temp.dat", "wb");

  if (fp == NULL)
    return;

  while (fread(&stock, sizeof(stock), 1, fp)) {

    if (strcmp(stock.bloodGroup, blood) == 0) {

      stock.units += value;

      if (stock.units < 0)
        stock.units = 0;
    }

    fwrite(&stock, sizeof(stock), 1, temp);
  }

  fclose(fp);
  fclose(temp);

  remove(STOCK_FILE);
  rename("temp.dat", STOCK_FILE);
}

//                  ADD NEW DONOR

void addDonor() {

  struct Donor d, temp;

  FILE *fp;

  d.id = generateID();

  printf("\nEnter Name : ");
  getchar();
  fgets(d.name, sizeof(d.name), stdin);

  d.name[strcspn(d.name, "\n")] = 0;

  do {

    printf("Enter Age : ");
    scanf("%d", &d.age);

    if (!isValidAge(d.age))
      printf("Invalid Age (18-65 Allowed)\n");

  } while (!isValidAge(d.age));

  printf("Enter Gender : ");
  scanf("%s", d.gender);

  do {

    printf("Enter Blood Group : ");
    scanf("%s", d.bloodGroup);

    if (!isValidBloodGroup(d.bloodGroup))
      printf("Invalid Blood Group.\n");

  } while (!isValidBloodGroup(d.bloodGroup));

  do {

    printf("Enter Phone Number : ");
    scanf("%lld", &d.phone);

    if (!isValidPhone(d.phone))
      printf("Invalid Phone Number.\n");

  } while (!isValidPhone(d.phone));

  getchar();

  printf("Enter Address : ");
  fgets(d.address, sizeof(d.address), stdin);

  d.address[strcspn(d.address, "\n")] = 0;

  // duplicate detection

  fp = fopen(DONOR_FILE, "rb");

  if (fp != NULL) {

    while (fread(&temp, sizeof(temp), 1, fp)) {

      if (temp.phone == d.phone) {

        printf("\nDonor Already Exists.\n");

        fclose(fp);

        return;
      }
    }

    fclose(fp);
  }

  fp = fopen(DONOR_FILE, "ab");

  fwrite(&d, sizeof(d), 1, fp);

  fclose(fp);

  printf("\n--------------------------------");
  printf("\nDonor Added Successfully.");
  printf("\nGenerated ID : %d", d.id);
  printf("\n--------------------------------\n");
}

//                  SEARCH DONOR
void searchDonor() {
  FILE *fp;
  struct Donor d;
  int id, found = 0;

  printf("\nEnter Donor ID to search: ");
  scanf("%d", &id);

  fp = fopen(DONOR_FILE, "rb");
  if (fp == NULL) {
    printf("\nNo donor records found.\n");
    return;
  }

  while (fread(&d, sizeof(d), 1, fp)) {
    if (d.id == id) {
      found = 1;
      printf("\n======================================");
      printf("\n        DONOR DETAILS");
      printf("\n======================================");
      printf("\nID          : %d", d.id);
      printf("\nName        : %s", d.name);
      printf("\nAge         : %d", d.age);
      printf("\nGender      : %s", d.gender);
      printf("\nBlood Group : %s", d.bloodGroup);
      printf("\nPhone       : %lld", d.phone);
      printf("\nAddress     : %s", d.address);
      printf("\n======================================\n");
      break;
    }
  }
  fclose(fp);

  if (!found) {
    printf("\nDonor with ID %d not found.\n", id);
  }
}

//                  DISPLAY ALL DONORS
void displayDonors() {
  FILE *fp;
  struct Donor d;
  int count = 0;

  fp = fopen(DONOR_FILE, "rb");
  if (fp == NULL) {
    printf("\nNo donor records found.\n");
    return;
  }

  printf("\n=================================================================================================\n");
  printf("%-6s | %-20s | %-3s | %-6s | %-6s | %-12s | %-20s\n", "ID", "Name", "Age", "Gender", "Blood", "Phone", "Address");
  printf("=================================================================================================\n");

  while (fread(&d, sizeof(d), 1, fp)) {
    printf("%-6d | %-20.20s | %-3d | %-6.6s | %-6.5s | %-12lld | %-20.20s\n", 
           d.id, d.name, d.age, d.gender, d.bloodGroup, d.phone, d.address);
    count++;
  }
  fclose(fp);

  printf("=================================================================================================\n");
  printf("Total Donors: %d\n", count);
}

//                  UPDATE DONOR DETAILS
void updateDonor() {
  FILE *fp;
  struct Donor d;
  int id, found = 0;
  long pos;

  printf("\nEnter Donor ID to update: ");
  scanf("%d", &id);

  fp = fopen(DONOR_FILE, "r+b");
  if (fp == NULL) {
    printf("\nNo donor records found.\n");
    return;
  }

  while (fread(&d, sizeof(d), 1, fp)) {
    if (d.id == id) {
      found = 1;
      pos = ftell(fp) - sizeof(d);

      printf("\nCurrent Details:\n");
      printf("Name: %s | Age: %d | Blood Group: %s | Phone: %lld\n", d.name, d.age, d.bloodGroup, d.phone);
      
      printf("\nEnter New Name: ");
      getchar();
      fgets(d.name, sizeof(d.name), stdin);
      d.name[strcspn(d.name, "\n")] = 0;

      do {
        printf("Enter New Age: ");
        scanf("%d", &d.age);
        if (!isValidAge(d.age))
          printf("Invalid Age (18-65 Allowed)\n");
      } while (!isValidAge(d.age));

      printf("Enter New Gender: ");
      scanf("%s", d.gender);

      do {
        printf("Enter New Blood Group: ");
        scanf("%s", d.bloodGroup);
        if (!isValidBloodGroup(d.bloodGroup))
          printf("Invalid Blood Group.\n");
      } while (!isValidBloodGroup(d.bloodGroup));

      long long newPhone;
      do {
        printf("Enter New Phone Number: ");
        scanf("%lld", &newPhone);
        if (!isValidPhone(newPhone)) {
          printf("Invalid Phone Number.\n");
          continue;
        }
        FILE *dupFp = fopen(DONOR_FILE, "rb");
        int dup = 0;
        if (dupFp != NULL) {
          struct Donor temp;
          while (fread(&temp, sizeof(temp), 1, dupFp)) {
            if (temp.phone == newPhone && temp.id != id) {
              dup = 1;
              break;
            }
          }
          fclose(dupFp);
        }
        if (dup) {
          printf("Phone number already registered to another donor.\n");
          continue;
        }
        d.phone = newPhone;
        break;
      } while (1);

      getchar();
      printf("Enter New Address: ");
      fgets(d.address, sizeof(d.address), stdin);
      d.address[strcspn(d.address, "\n")] = 0;

      fseek(fp, pos, SEEK_SET);
      fwrite(&d, sizeof(d), 1, fp);
      printf("\nDonor Details Updated Successfully!\n");
      break;
    }
  }
  fclose(fp);

  if (!found) {
    printf("\nDonor with ID %d not found.\n", id);
  }
}

//                  DELETE DONOR RECORD
void deleteDonor() {
  FILE *fp, *temp;
  struct Donor d;
  int id, found = 0;

  printf("\nEnter Donor ID to delete: ");
  scanf("%d", &id);

  fp = fopen(DONOR_FILE, "rb");
  if (fp == NULL) {
    printf("\nNo donor records found.\n");
    return;
  }

  temp = fopen("temp_donors.dat", "wb");
  if (temp == NULL) {
    printf("\nError opening temporary file.\n");
    fclose(fp);
    return;
  }

  while (fread(&d, sizeof(d), 1, fp)) {
    if (d.id == id) {
      found = 1;
      printf("\nDonor ID %d (%s) deleted.\n", d.id, d.name);
    } else {
      fwrite(&d, sizeof(d), 1, temp);
    }
  }

  fclose(fp);
  fclose(temp);

  remove(DONOR_FILE);
  rename("temp_donors.dat", DONOR_FILE);

  if (!found) {
    printf("\nDonor with ID %d not found.\n", id);
  }
}

//                  DONATE BLOOD
void donateBlood() {
  FILE *fp;
  struct Donor d;
  int id, found = 0;
  int units;

  printf("\nEnter Donor ID to donate blood: ");
  scanf("%d", &id);

  fp = fopen(DONOR_FILE, "rb");
  if (fp == NULL) {
    printf("\nNo donor records found.\n");
    return;
  }

  while (fread(&d, sizeof(d), 1, fp)) {
    if (d.id == id) {
      found = 1;
      printf("\nDonor found: %s (Blood Group: %s)", d.name, d.bloodGroup);
      
      do {
        printf("\nEnter Units of Blood to Donate: ");
        scanf("%d", &units);
        if (units <= 0) {
          printf("Please enter a valid amount (> 0).\n");
        }
      } while (units <= 0);

      updateBloodStock(d.bloodGroup, units);
      printf("\nSuccess: %d units of %s blood added to inventory.\n", units, d.bloodGroup);
      break;
    }
  }
  fclose(fp);

  if (!found) {
    printf("\nDonor with ID %d not found. Please register the donor first.\n", id);
  }
}

//                  REQUEST/DISPENSE BLOOD
void requestBlood() {
  char bloodGroup[5];
  int units;

  do {
    printf("\nEnter Blood Group requested: ");
    scanf("%s", bloodGroup);
    if (!isValidBloodGroup(bloodGroup)) {
      printf("Invalid Blood Group.\n");
    }
  } while (!isValidBloodGroup(bloodGroup));

  do {
    printf("Enter Units needed: ");
    scanf("%d", &units);
    if (units <= 0) {
      printf("Units must be positive.\n");
    }
  } while (units <= 0);

  FILE *fp = fopen(STOCK_FILE, "rb");
  if (fp == NULL) {
    printf("\nError: Blood stock not initialized.\n");
    return;
  }

  struct BloodStock stock;
  int available = 0;

  while (fread(&stock, sizeof(stock), 1, fp)) {
    if (strcmp(stock.bloodGroup, bloodGroup) == 0) {
      available = stock.units;
      break;
    }
  }
  fclose(fp);

  if (available >= units) {
    updateBloodStock(bloodGroup, -units);
    printf("\nSuccess: Dispensed %d units of %s. Stock updated.\n", units, bloodGroup);
  } else {
    printf("\nWarning: Insufficient stock. Requested %d units of %s, but only %d units are available.\n", units, bloodGroup, available);
  }
}

//                  CHECK BLOOD AVAILABILITY
void checkAvailability() {
  char bloodGroup[5];

  do {
    printf("\nEnter Blood Group to check: ");
    scanf("%s", bloodGroup);
    if (!isValidBloodGroup(bloodGroup)) {
      printf("Invalid Blood Group.\n");
    }
  } while (!isValidBloodGroup(bloodGroup));

  FILE *fp = fopen(STOCK_FILE, "rb");
  if (fp == NULL) {
    printf("\nError: Blood stock not initialized.\n");
    return;
  }

  struct BloodStock stock;
  int units = 0;
  int found = 0;

  while (fread(&stock, sizeof(stock), 1, fp)) {
    if (strcmp(stock.bloodGroup, bloodGroup) == 0) {
      units = stock.units;
      found = 1;
      break;
    }
  }
  fclose(fp);

  if (found) {
    printf("\nBlood Group %s: %d Units available.\n", bloodGroup, units);
  } else {
    printf("\nBlood Group %s not found in stock.\n", bloodGroup);
  }
}

//                  GENERATE REPORT
void generateReport() {
  FILE *fp;
  struct Donor d;
  struct BloodStock stock;
  int totalDonors = 0;
  int totalUnits = 0;

  printf("\n======================================================\n");
  printf("             BLOOD BANK SUMMARY REPORT\n");
  printf("======================================================\n");

  fp = fopen(DONOR_FILE, "rb");
  if (fp != NULL) {
    while (fread(&d, sizeof(d), 1, fp)) {
      totalDonors++;
    }
    fclose(fp);
  }
  printf("Total Registered Donors: %d\n", totalDonors);

  printf("\nCurrent Stock Levels:\n");
  printf("-----------------------------------\n");
  printf("  Group  |  Units  |  Status\n");
  printf("-----------------------------------\n");

  fp = fopen(STOCK_FILE, "rb");
  if (fp != NULL) {
    while (fread(&stock, sizeof(stock), 1, fp)) {
      totalUnits += stock.units;
      char status[20] = "Normal";
      if (stock.units == 0) {
        strcpy(status, "OUT OF STOCK");
      } else if (stock.units < 5) {
        strcpy(status, "LOW STOCK");
      }
      printf("  %-5s  |  %-5d  |  %s\n", stock.bloodGroup, stock.units, status);
    }
    fclose(fp);
  } else {
    printf("  Blood stock database not found or initialized.\n");
  }
  printf("-----------------------------------\n");
  printf("Total Units in Stock: %d\n", totalUnits);
  printf("======================================================\n");
}

//                  MAIN MENU LOOP
int main() {
  int choice;

  initializeStock();

  while (1) {
    printf("\n==================================================");
    printf("\n           BLOOD BANK MANAGEMENT SYSTEM");
    printf("\n==================================================");
    printf("\n1.  Register New Donor");
    printf("\n2.  Search Donor Details");
    printf("\n3.  Display All Donors");
    printf("\n4.  Update Donor Details");
    printf("\n5.  Delete Donor Record");
    printf("\n6.  Donate Blood");
    printf("\n7.  Request/Dispense Blood");
    printf("\n8.  Check Blood Availability");
    printf("\n9.  Display Inventory Stock");
    printf("\n10. Generate Summary Report");
    printf("\n11. Exit Program");
    printf("\n==================================================");
    printf("\nEnter your choice (1-11): ");
    
    if (scanf("%d", &choice) != 1) {
      printf("\nInvalid selection. Please enter a number.\n");
      while (getchar() != '\n');
      continue;
    }

    switch (choice) {
      case 1:
        addDonor();
        break;
      case 2:
        searchDonor();
        break;
      case 3:
        displayDonors();
        break;
      case 4:
        updateDonor();
        break;
      case 5:
        deleteDonor();
        break;
      case 6:
        donateBlood();
        break;
      case 7:
        requestBlood();
        break;
      case 8:
        checkAvailability();
        break;
      case 9:
        displayBloodStock();
        break;
      case 10:
        generateReport();
        break;
      case 11:
        printf("\nExiting program. Thank you for using Blood Bank Management System!\n");
        exit(0);
      default:
        printf("\nInvalid selection. Choose between 1 and 11.\n");
    }
  }

  return 0;
}