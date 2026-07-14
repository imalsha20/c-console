#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Maximum limits
#define MAX_STUDENTS 50
#define MAX_NAME 50
#define MAX_COMPLAINT 200
#define STRING_LEN 100

// ---------------------------- STRUCTURES ----------------------------

// Structure 1: Student / Guardian Information
struct Student {
    int studentID;
    char studentName[MAX_NAME];
    char guardianName[MAX_NAME];
    char contact[MAX_NAME];
    char roomNo[10];
};

// Structure 2: Room & Cleaning Management
struct Room {
    int roomNumber;
    char roomType[20];      // "Single", "Double", "Dorm"
    int isCleaned;          // 0 = Not Cleaned, 1 = Cleaned
    char lastCleanDate[20];
};

// Structure 3: Laundry Service & Alerts
struct Laundry {
    int studentID;
    char studentName[MAX_NAME];
    char clothType[30];
    int isCompleted;        // 0 = Pending, 1 = Completed
    char alertMsg[STRING_LEN];
};

// Structure 4: Rent & Billing
struct Billing {
    int studentID;
    char studentName[MAX_NAME];
    float rentAmount;
    float paidAmount;
    float dueAmount;
    char dueDate[20];
};

// Structure 5: Complaint Management
struct Complaint {
    int complaintID;
    int studentID;
    char studentName[MAX_NAME];
    char complaintText[MAX_COMPLAINT];
    char status[20];        // "Pending", "Resolved", "Processing"
};

// ---------------------------- GLOBAL ARRAYS ----------------------------
struct Student students[MAX_STUDENTS];
struct Room rooms[MAX_STUDENTS];
struct Laundry laundry[MAX_STUDENTS];
struct Billing bills[MAX_STUDENTS];
struct Complaint complaints[MAX_STUDENTS];

int studentCount = 0;
int roomCount = 0;
int laundryCount = 0;
int billingCount = 0;
int complaintCount = 0;

// ---------------------------- FUNCTION PROTOTYPES ----------------------------

// Module 1: Student Management (5 functions)
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudentInfo();
void deleteStudent();

// Module 2: Room & Cleaning Management (5 functions)
void addRoom();
void viewRooms();
void updateCleaningStatus();
void searchRoomByNumber();
void deleteRoom();

// Module 3: Laundry Service & Alerts (5 functions)
void requestLaundry();
void viewLaundryRequests();
void completeLaundry();
void generateLaundryAlert();
void deleteLaundryRequest();

// Module 4: Rent & Billing (5 functions)
void addBillingRecord();
void viewBillingRecords();
void payRent();
void searchBillByStudent();
void generateDueAlert();

// Module 5: Complaints (5 functions)
void fileComplaint();
void viewComplaints();
void resolveComplaint();
void searchComplaintByStudent();
void deleteComplaint();

// Helper functions
int validateID(int id);
void clearInputBuffer();
void sortStudentsByName();
void sortRoomsByNumber();
void showMainMenu();

// ---------------------------- MAIN MENU ----------------------------
int main() {
    int choice;
    do {
        showMainMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch(choice) {
            case 1:  // Student Management
                {
                    int subChoice;
                    do {
                        printf("\n===== STUDENT MANAGEMENT =====\n");
                        printf("1. Add Student\n");
                        printf("2. View All Students\n");
                        printf("3. Search Student\n");
                        printf("4. Update Student Info\n");
                        printf("5. Delete Student\n");
                        printf("6. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &subChoice);
                        clearInputBuffer();
                        switch(subChoice) {
                            case 1: addStudent(); break;
                            case 2: viewAllStudents(); break;
                            case 3: searchStudent(); break;
                            case 4: updateStudentInfo(); break;
                            case 5: deleteStudent(); break;
                            case 6: break;
                            default: printf("Invalid choice!\n");
                        }
                    } while(subChoice != 6);
                }
                break;
            case 2:  // Room Management
                {
                    int subChoice;
                    do {
                        printf("\n===== ROOM & CLEANING MANAGEMENT =====\n");
                        printf("1. Add Room\n");
                        printf("2. View All Rooms\n");
                        printf("3. Update Cleaning Status\n");
                        printf("4. Search Room by Number\n");
                        printf("5. Delete Room\n");
                        printf("6. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &subChoice);
                        clearInputBuffer();
                        switch(subChoice) {
                            case 1: addRoom(); break;
                            case 2: viewRooms(); break;
                            case 3: updateCleaningStatus(); break;
                            case 4: searchRoomByNumber(); break;
                            case 5: deleteRoom(); break;
                            case 6: break;
                            default: printf("Invalid choice!\n");
                        }
                    } while(subChoice != 6);
                }
                break;
            case 3:  // Laundry Management
                {
                    int subChoice;
                    do {
                        printf("\n===== LAUNDRY SERVICE & ALERTS =====\n");
                        printf("1. Request Laundry\n");
                        printf("2. View Laundry Requests\n");
                        printf("3. Complete Laundry\n");
                        printf("4. Generate Laundry Alert\n");
                        printf("5. Delete Laundry Request\n");
                        printf("6. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &subChoice);
                        clearInputBuffer();
                        switch(subChoice) {
                            case 1: requestLaundry(); break;
                            case 2: viewLaundryRequests(); break;
                            case 3: completeLaundry(); break;
                            case 4: generateLaundryAlert(); break;
                            case 5: deleteLaundryRequest(); break;
                            case 6: break;
                            default: printf("Invalid choice!\n");
                        }
                    } while(subChoice != 6);
                }
                break;
            case 4:  // Rent & Billing
                {
                    int subChoice;
                    do {
                        printf("\n===== RENT & BILLING =====\n");
                        printf("1. Add Billing Record\n");
                        printf("2. View Billing Records\n");
                        printf("3. Pay Rent\n");
                        printf("4. Search Bill by Student\n");
                        printf("5. Generate Due Alert\n");
                        printf("6. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &subChoice);
                        clearInputBuffer();
                        switch(subChoice) {
                            case 1: addBillingRecord(); break;
                            case 2: viewBillingRecords(); break;
                            case 3: payRent(); break;
                            case 4: searchBillByStudent(); break;
                            case 5: generateDueAlert(); break;
                            case 6: break;
                            default: printf("Invalid choice!\n");
                        }
                    } while(subChoice != 6);
                }
                break;
            case 5:  // Complaints
                {
                    int subChoice;
                    do {
                        printf("\n===== COMPLAINTS MANAGEMENT =====\n");
                        printf("1. File Complaint\n");
                        printf("2. View All Complaints\n");
                        printf("3. Resolve Complaint\n");
                        printf("4. Search Complaint by Student\n");
                        printf("5. Delete Complaint\n");
                        printf("6. Back to Main Menu\n");
                        printf("Enter choice: ");
                        scanf("%d", &subChoice);
                        clearInputBuffer();
                        switch(subChoice) {
                            case 1: fileComplaint(); break;
                            case 2: viewComplaints(); break;
                            case 3: resolveComplaint(); break;
                            case 4: searchComplaintByStudent(); break;
                            case 5: deleteComplaint(); break;
                            case 6: break;
                            default: printf("Invalid choice!\n");
                        }
                    } while(subChoice != 6);
                }
                break;
            case 6:
                printf("Exiting System. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please enter 1-6.\n");
        }
    } while(choice != 6);
    return 0;
}

// ---------------------------- MODULE 1: STUDENT MANAGEMENT (5 functions) ----------------------------

void addStudent() {
    if(studentCount >= MAX_STUDENTS) {
        printf("Limit reached! Cannot add more students.\n");
        return;
    }
    struct Student newStudent;
    printf("Enter Student ID: ");
    scanf("%d", &newStudent.studentID);
    clearInputBuffer();

    // Input validation for duplicate ID
    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == newStudent.studentID) {
            printf("Student ID already exists!\n");
            return;
        }
    }

    printf("Enter Student Name: ");
    fgets(newStudent.studentName, MAX_NAME, stdin);
    newStudent.studentName[strcspn(newStudent.studentName, "\n")] = '\0';

    printf("Enter Guardian Name: ");
    fgets(newStudent.guardianName, MAX_NAME, stdin);
    newStudent.guardianName[strcspn(newStudent.guardianName, "\n")] = '\0';

    printf("Enter Contact Number: ");
    fgets(newStudent.contact, MAX_NAME, stdin);
    newStudent.contact[strcspn(newStudent.contact, "\n")] = '\0';

    printf("Enter Room Number: ");
    fgets(newStudent.roomNo, 10, stdin);
    newStudent.roomNo[strcspn(newStudent.roomNo, "\n")] = '\0';

    students[studentCount] = newStudent;
    studentCount++;
    printf("Student added successfully!\n");
}

void viewAllStudents() {
    if(studentCount == 0) {
        printf("No students found!\n");
        return;
    }
    sortStudentsByName();  // Sorting using nested structure array
    printf("\n%-10s %-20s %-20s %-15s %-10s\n", "ID", "Student Name", "Guardian Name", "Contact", "Room No");
    printf("----------------------------------------------------------------------------\n");
    for(int i = 0; i < studentCount; i++) {
        printf("%-10d %-20s %-20s %-15s %-10s\n",
               students[i].studentID, students[i].studentName,
               students[i].guardianName, students[i].contact, students[i].roomNo);
    }
}

void searchStudent() {
    int id;
    printf("Enter Student ID to search: ");
    scanf("%d", &id);
    clearInputBuffer();

    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == id) {
            printf("\nStudent Found:\n");
            printf("ID: %d\nName: %s\nGuardian: %s\nContact: %s\nRoom: %s\n",
                   students[i].studentID, students[i].studentName,
                   students[i].guardianName, students[i].contact, students[i].roomNo);
            return;
        }
    }
    printf("Student not found!\n");
}

void updateStudentInfo() {
    int id;
    printf("Enter Student ID to update: ");
    scanf("%d", &id);
    clearInputBuffer();

    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == id) {
            printf("Updating details for %s:\n", students[i].studentName);
            printf("Enter new Guardian Name: ");
            fgets(students[i].guardianName, MAX_NAME, stdin);
            students[i].guardianName[strcspn(students[i].guardianName, "\n")] = '\0';

            printf("Enter new Contact: ");
            fgets(students[i].contact, MAX_NAME, stdin);
            students[i].contact[strcspn(students[i].contact, "\n")] = '\0';

            printf("Student info updated!\n");
            return;
        }
    }
    printf("Student not found!\n");
}

void deleteStudent() {
    int id;
    printf("Enter Student ID to delete: ");
    scanf("%d", &id);
    clearInputBuffer();

    int index = -1;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == id) {
            index = i;
            break;
        }
    }
    if(index == -1) {
        printf("Student not found!\n");
        return;
    }
    for(int i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }
    studentCount--;
    printf("Student deleted successfully!\n");
}

// ---------------------------- MODULE 2: ROOM & CLEANING (5 functions) ----------------------------

void addRoom() {
    if(roomCount >= MAX_STUDENTS) {
        printf("Room limit reached!\n");
        return;
    }
    struct Room newRoom;
    printf("Enter Room Number: ");
    scanf("%d", &newRoom.roomNumber);
    clearInputBuffer();

    printf("Enter Room Type (Single/Double/Dorm): ");
    fgets(newRoom.roomType, 20, stdin);
    newRoom.roomType[strcspn(newRoom.roomType, "\n")] = '\0';

    newRoom.isCleaned = 0;  // Not cleaned by default
    strcpy(newRoom.lastCleanDate, "Not cleaned yet");

    rooms[roomCount] = newRoom;
    roomCount++;
    printf("Room added successfully!\n");
}

void viewRooms() {
    if(roomCount == 0) {
        printf("No rooms found!\n");
        return;
    }
    sortRoomsByNumber();  // Sorting rooms
    printf("\n%-10s %-15s %-15s %-15s\n", "Room No", "Type", "Cleaned Status", "Last Clean Date");
    printf("----------------------------------------------------------------\n");
    for(int i = 0; i < roomCount; i++) {
        printf("%-10d %-15s %-15s %-15s\n",
               rooms[i].roomNumber, rooms[i].roomType,
               rooms[i].isCleaned ? "Cleaned" : "Not Cleaned",
               rooms[i].lastCleanDate);
    }
}

void updateCleaningStatus() {
    int roomNo;
    printf("Enter Room Number to update cleaning status: ");
    scanf("%d", &roomNo);
    clearInputBuffer();

    for(int i = 0; i < roomCount; i++) {
        if(rooms[i].roomNumber == roomNo) {
            rooms[i].isCleaned = 1;
            printf("Enter today's date (DD/MM/YYYY): ");
            fgets(rooms[i].lastCleanDate, 20, stdin);
            rooms[i].lastCleanDate[strcspn(rooms[i].lastCleanDate, "\n")] = '\0';
            printf("Room cleaning status updated to Cleaned!\n");
            return;
        }
    }
    printf("Room not found!\n");
}

void searchRoomByNumber() {
    int roomNo;
    printf("Enter Room Number to search: ");
    scanf("%d", &roomNo);
    clearInputBuffer();

    for(int i = 0; i < roomCount; i++) {
        if(rooms[i].roomNumber == roomNo) {
            printf("\nRoom Found:\n");
            printf("Room No: %d\nType: %s\nCleaned: %s\nLast Clean: %s\n",
                   rooms[i].roomNumber, rooms[i].roomType,
                   rooms[i].isCleaned ? "Yes" : "No", rooms[i].lastCleanDate);
            return;
        }
    }
    printf("Room not found!\n");
}

void deleteRoom() {
    int roomNo;
    printf("Enter Room Number to delete: ");
    scanf("%d", &roomNo);
    clearInputBuffer();

    int index = -1;
    for(int i = 0; i < roomCount; i++) {
        if(rooms[i].roomNumber == roomNo) {
            index = i;
            break;
        }
    }
    if(index == -1) {
        printf("Room not found!\n");
        return;
    }
    for(int i = index; i < roomCount - 1; i++) {
        rooms[i] = rooms[i + 1];
    }
    roomCount--;
    printf("Room deleted successfully!\n");
}

// ---------------------------- MODULE 3: LAUNDRY SERVICE & ALERTS (5 functions) ----------------------------

void requestLaundry() {
    if(laundryCount >= MAX_STUDENTS) {
        printf("Laundry request limit reached!\n");
        return;
    }
    struct Laundry newRequest;
    printf("Enter Student ID: ");
    scanf("%d", &newRequest.studentID);
    clearInputBuffer();

    // Find student name
    int found = 0;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == newRequest.studentID) {
            strcpy(newRequest.studentName, students[i].studentName);
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("Student not found!\n");
        return;
    }

    printf("Enter Cloth Type (e.g., Uniform, BedSheet): ");
    fgets(newRequest.clothType, 30, stdin);
    newRequest.clothType[strcspn(newRequest.clothType, "\n")] = '\0';

    newRequest.isCompleted = 0;
    strcpy(newRequest.alertMsg, "Laundry request submitted");

    laundry[laundryCount] = newRequest;
    laundryCount++;
    printf("Laundry request submitted successfully!\n");
}

void viewLaundryRequests() {
    if(laundryCount == 0) {
        printf("No laundry requests!\n");
        return;
    }
    printf("\n%-10s %-20s %-20s %-15s %-20s\n", "Student ID", "Student Name", "Cloth Type", "Status", "Alert");
    printf("--------------------------------------------------------------------------------------------\n");
    for(int i = 0; i < laundryCount; i++) {
        printf("%-10d %-20s %-20s %-15s %-20s\n",
               laundry[i].studentID, laundry[i].studentName, laundry[i].clothType,
               laundry[i].isCompleted ? "Completed" : "Pending",
               laundry[i].alertMsg);
    }
}

void completeLaundry() {
    int studentID;
    printf("Enter Student ID to mark laundry as completed: ");
    scanf("%d", &studentID);
    clearInputBuffer();

    for(int i = 0; i < laundryCount; i++) {
        if(laundry[i].studentID == studentID && !laundry[i].isCompleted) {
            laundry[i].isCompleted = 1;
            strcpy(laundry[i].alertMsg, "Laundry completed! Ready for pickup.");
            printf("Laundry marked as completed for %s\n", laundry[i].studentName);
            return;
        }
    }
    printf("Pending laundry request not found for this student!\n");
}

void generateLaundryAlert() {
    int pendingCount = 0;
    printf("\n===== LAUNDRY ALERTS =====\n");
    for(int i = 0; i < laundryCount; i++) {
        if(!laundry[i].isCompleted) {
            printf("ALERT: %s - Pending laundry for %s (Cloth: %s)\n",
                   laundry[i].alertMsg, laundry[i].studentName, laundry[i].clothType);
            pendingCount++;
        }
    }
    if(pendingCount == 0) {
        printf("No pending laundry requests!\n");
    }
}

void deleteLaundryRequest() {
    int studentID;
    printf("Enter Student ID to delete laundry request: ");
    scanf("%d", &studentID);
    clearInputBuffer();

    int index = -1;
    for(int i = 0; i < laundryCount; i++) {
        if(laundry[i].studentID == studentID) {
            index = i;
            break;
        }
    }
    if(index == -1) {
        printf("Laundry request not found!\n");
        return;
    }
    for(int i = index; i < laundryCount - 1; i++) {
        laundry[i] = laundry[i + 1];
    }
    laundryCount--;
    printf("Laundry request deleted!\n");
}

// ---------------------------- MODULE 4: RENT & BILLING (5 functions) ----------------------------

void addBillingRecord() {
    if(billingCount >= MAX_STUDENTS) {
        printf("Billing limit reached!\n");
        return;
    }
    struct Billing newBill;
    printf("Enter Student ID: ");
    scanf("%d", &newBill.studentID);
    clearInputBuffer();

    int found = 0;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == newBill.studentID) {
            strcpy(newBill.studentName, students[i].studentName);
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("Student not found!\n");
        return;
    }

    printf("Enter Monthly Rent Amount: ");
    scanf("%f", &newBill.rentAmount);
    newBill.paidAmount = 0;
    newBill.dueAmount = newBill.rentAmount;

    printf("Enter Due Date (DD/MM/YYYY): ");
    clearInputBuffer();
    fgets(newBill.dueDate, 20, stdin);
    newBill.dueDate[strcspn(newBill.dueDate, "\n")] = '\0';

    bills[billingCount] = newBill;
    billingCount++;
    printf("Billing record added successfully!\n");
}

void viewBillingRecords() {
    if(billingCount == 0) {
        printf("No billing records!\n");
        return;
    }
    printf("\n%-10s %-20s %-10s %-10s %-10s %-15s\n",
           "Student ID", "Student Name", "Rent", "Paid", "Due", "Due Date");
    printf("--------------------------------------------------------------------------------\n");
    for(int i = 0; i < billingCount; i++) {
        printf("%-10d %-20s %-10.2f %-10.2f %-10.2f %-15s\n",
               bills[i].studentID, bills[i].studentName,
               bills[i].rentAmount, bills[i].paidAmount, bills[i].dueAmount, bills[i].dueDate);
    }
}

void payRent() {
    int studentID;
    float payment;
    printf("Enter Student ID: ");
    scanf("%d", &studentID);
    printf("Enter Payment Amount: ");
    scanf("%f", &payment);
    clearInputBuffer();

    for(int i = 0; i < billingCount; i++) {
        if(bills[i].studentID == studentID) {
            if(payment <= bills[i].dueAmount) {
                bills[i].paidAmount += payment;
                bills[i].dueAmount -= payment;
                printf("Payment successful! Remaining due: %.2f\n", bills[i].dueAmount);
            } else {
                printf("Payment amount exceeds due amount!\n");
            }
            return;
        }
    }
    printf("Billing record not found!\n");
}

void searchBillByStudent() {
    int id;
    printf("Enter Student ID to search bill: ");
    scanf("%d", &id);
    clearInputBuffer();

    for(int i = 0; i < billingCount; i++) {
        if(bills[i].studentID == id) {
            printf("\nBilling Details:\n");
            printf("Student: %s\nRent: %.2f\nPaid: %.2f\nDue: %.2f\nDue Date: %s\n",
                   bills[i].studentName, bills[i].rentAmount,
                   bills[i].paidAmount, bills[i].dueAmount, bills[i].dueDate);
            return;
        }
    }
    printf("Billing record not found!\n");
}

void generateDueAlert() {
    printf("\n===== RENT DUE ALERTS =====\n");
    int dueCount = 0;
    for(int i = 0; i < billingCount; i++) {
        if(bills[i].dueAmount > 0) {
            printf("ALERT: %s (ID: %d) has pending rent of %.2f due by %s\n",
                   bills[i].studentName, bills[i].studentID, bills[i].dueAmount, bills[i].dueDate);
            dueCount++;
        }
    }
    if(dueCount == 0) {
        printf("No pending dues!\n");
    }
}

// ---------------------------- MODULE 5: COMPLAINTS (5 functions) ----------------------------

void fileComplaint() {
    if(complaintCount >= MAX_STUDENTS) {
        printf("Complaint limit reached!\n");
        return;
    }
    struct Complaint newComp;
    newComp.complaintID = complaintCount + 1;

    printf("Enter Student ID: ");
    scanf("%d", &newComp.studentID);
    clearInputBuffer();

    int found = 0;
    for(int i = 0; i < studentCount; i++) {
        if(students[i].studentID == newComp.studentID) {
            strcpy(newComp.studentName, students[i].studentName);
            found = 1;
            break;
        }
    }
    if(!found) {
        printf("Student not found!\n");
        return;
    }

    printf("Enter Complaint: ");
    fgets(newComp.complaintText, MAX_COMPLAINT, stdin);
    newComp.complaintText[strcspn(newComp.complaintText, "\n")] = '\0';

    strcpy(newComp.status, "Pending");

    complaints[complaintCount] = newComp;
    complaintCount++;
    printf("Complaint filed successfully! Complaint ID: %d\n", newComp.complaintID);
}

void viewComplaints() {
    if(complaintCount == 0) {
        printf("No complaints!\n");
        return;
    }
    printf("\n%-10s %-10s %-20s %-30s %-15s\n",
           "Comp ID", "Student ID", "Student Name", "Complaint", "Status");
    printf("--------------------------------------------------------------------------------\n");
    for(int i = 0; i < complaintCount; i++) {
        printf("%-10d %-10d %-20s %-30s %-15s\n",
               complaints[i].complaintID, complaints[i].studentID,
               complaints[i].studentName, complaints[i].complaintText, complaints[i].status);
    }
}

void resolveComplaint() {
    int compID;
    printf("Enter Complaint ID to resolve: ");
    scanf("%d", &compID);
    clearInputBuffer();

    for(int i = 0; i < complaintCount; i++) {
        if(complaints[i].complaintID == compID) {
            strcpy(complaints[i].status, "Resolved");
            printf("Complaint #%d marked as Resolved.\n", compID);
            return;
        }
    }
    printf("Complaint not found!\n");
}

void searchComplaintByStudent() {
    int studentID;
    printf("Enter Student ID to search complaints: ");
    scanf("%d", &studentID);
    clearInputBuffer();

    int found = 0;
    printf("\nComplaints for Student ID %d:\n", studentID);
    for(int i = 0; i < complaintCount; i++) {
        if(complaints[i].studentID == studentID) {
            printf("ID: %d | Complaint: %s | Status: %s\n",
                   complaints[i].complaintID, complaints[i].complaintText, complaints[i].status);
            found = 1;
        }
    }
    if(!found) {
        printf("No complaints found for this student.\n");
    }
}

void deleteComplaint() {
    int compID;
    printf("Enter Complaint ID to delete: ");
    scanf("%d", &compID);
    clearInputBuffer();

    int index = -1;
    for(int i = 0; i < complaintCount; i++) {
        if(complaints[i].complaintID == compID) {
            index = i;
            break;
        }
    }
    if(index == -1) {
        printf("Complaint not found!\n");
        return;
    }
    for(int i = index; i < complaintCount - 1; i++) {
        complaints[i] = complaints[i + 1];
    }
    complaintCount--;
    printf("Complaint deleted!\n");
}

// ---------------------------- HELPER FUNCTIONS ----------------------------

int validateID(int id) {
    return id > 0 && id < 10000;
}

void clearInputBuffer() {
    while(getchar() != '\n');
}

void sortStudentsByName() {
    struct Student temp;
    for(int i = 0; i < studentCount - 1; i++) {
        for(int j = i + 1; j < studentCount; j++) {
            if(strcmp(students[i].studentName, students[j].studentName) > 0) {
                temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

void sortRoomsByNumber() {
    struct Room temp;
    for(int i = 0; i < roomCount - 1; i++) {
        for(int j = i + 1; j < roomCount; j++) {
            if(rooms[i].roomNumber > rooms[j].roomNumber) {
                temp = rooms[i];
                rooms[i] = rooms[j];
                rooms[j] = temp;
            }
        }
    }
}

void showMainMenu() {
    printf("\n========== BOARDING MANAGEMENT SYSTEM ==========\n");
    printf("1. Student Management (Owner/Guardian)\n");
    printf("2. Room & Cleaning Management\n");
    printf("3. Laundry Service & Alerts\n");
    printf("4. Rent & Billing\n");
    printf("5. Complaints\n");
    printf("6. Exit\n");
    printf("================================================\n");
}
