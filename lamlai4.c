#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ======================= STRUCT ==========================
// Cấu trúc lưu thông tin nhân viên
typedef struct {
    char id[20];
    char name[50];
    char position[15];
    double baseSalary;
    int workDays;  // số ngày làm việc
} Employee;

// Cấu trúc lưu thông tin chấm công
typedef struct {
    int logId;
    char empId[20];
    char date[20];
    char status[10]; // đi làm / nghỉ
} Timesheet;

int calculatePageCount(float number);
int getIntInput(char label[], int min, int max);
double getDoubleInput(char label[], double min, double max);

int main() {
    
    int choice;
    // ví dụ 
    int currentCount = 13;
    Employee employeeList[100] = {
        {"E001","Nguyen Van A","Manager",5000,0},
        {"E002","Tran Thi B","Staff",3000,0},
        {"E003","Le Van C","Staff",3200,0},
        {"E004","Pham Thi D","Staff",3100,0},
        {"E005","Hoang Van E","Staff",3050,0},
        {"E006","Nguyen Thi F","Manager",5200,0},
        {"E007","Tran Van G","Staff",3300,0},
        {"E008","Le Thi H","Staff",3000,0},
        {"E009","Pham Van I","Staff",3400,0},
        {"E010","Hoang Thi J","Staff",3150,0},
        {"E011","Nguyen Van K","Staff",3100,0},
        {"E012","Tran Thi L","Manager",5500,0},
        {"E013","Le Van M","Staff",3200,0}
    };
    
    Timesheet timesheetList[1000];
    int tsCount = 0;

    do {
        showMenu();
        choice = getIntInput("Nhap lua chon (1-8)", 1, 8);

        switch (choice) {
            case 1: 
                createNewEmployee(employeeList, &currentCount); 
            break;
            case 2: 
                updateEmployeeInfo(employeeList, &currentCount); 
            break;
            case 3: 
                removeEmployee(employeeList, &currentCount); 
            break;
            case 4: 
                displayEmployeeList(employeeList, currentCount); 
            break;
            case 5: 
                searchEmployeeByName(employeeList, currentCount); 
            break;
            case 6: 
                sortEmployees(employeeList, currentCount); 
            break;
            case 7: 
                timeKeeping(employeeList, currentCount, timesheetList, &tsCount); 
            break;
            case 8: 
                viewPersonalTimeSheet(employeeList, currentCount, timesheetList, tsCount); 
            break;
        }
    } while (1);

    return 0;
}



// ======================= SUPPORT FUNC ======================
// Tính số trang (dùng cho phân trang danh sách)
int calculatePageCount(float number) {
    int i = number;
    if (number > i) return i + 1;
    return i;
}
//------------------------------------------------------------
// Hàm nhập số nguyên có kiểm tra min-max
int getIntInput(char label[], int min, int max) {
    char buffer[100];
    int number;
    char *endptr;

    do {
        printf("\n%s: ", label);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("Loi khi nhap!\n");
            continue;
        }

        buffer[strcspn(buffer, "\n")] = '\0';
        if (strlen(buffer) == 0) {
            printf("Khong duoc de trong!\n");
            continue;
        }

        number = strtol(buffer, &endptr, 10);
        if (*endptr != '\0') {
            printf("Vui long nhap so hop le!\n");
            continue;
        }

        if (number < min || number > max) {
            printf("Nhap trong khoang %d - %d\n", min, max);
        } else break;
    } while (1);

    return number;
}
//------------------------------------------------------------------
// Hàm nhập số thực có giới hạn min, max
double getDoubleInput(char label[], double min, double max) {
    double number;
    do {
        printf("\n%s: ", label);
        scanf("%lf", &number);
        while (getchar() != '\n'); // clear buffer

        if (number < min || number > max) {
            printf("Nhap trong khoang %.0lf - %.0lf\n", min, max);
        } else break;

    } while (1);

    return number;
}
//----------------------------------------------------------------------
// Hàm nhập chuỗi có kiểm tra độ dài
void getStringInput(char *str, const char label[], int size, int minLen, int maxLen) {
    if (maxLen >= size) maxLen = size - 1;

    do {
        printf("\n%s: ", label);
        fgets(str, size, stdin);

        // Nếu người dùng nhập quá dài -> xóa phần dư
        if (strchr(str, '\n') == NULL) {
            int ch; while ((ch = getchar()) != '\n' && ch != EOF);
        } else str[strcspn(str, "\n")] = '\0';

        int len = strlen(str);
        if (len < minLen || len > maxLen) {
            printf("Nhap tu %d - %d ky tu!\n", minLen, maxLen);
        } else break;

    } while (1);
}

// Tìm vị trí nhân viên theo ID
int findEmployeeIndexById(Employee *list, int count, char *inputId) {
    for (int i = 0; i < count; i++) {
        if (strcmp(list[i].id, inputId) == 0)
            return i;
    }
    return -1;
}


// --------------------------------------------------------------------
// Kiểm tra định dạng ngày dd/mm/yyyy
int isValidDateFormat(char *date) {
    int d, m, y;

    if (sscanf(date, "%d/%d/%d", &d, &m, &y) != 3) return 0;
    if (d < 1 || d > 31) return 0;
    if (m < 1 || m > 12) return 0;
    if (y < 1900 || y > 2100) return 0;
    return 1;
}

// Kiểm tra trùng ngày chấm công
int isDuplicateTimeSheet(Timesheet *tsList, int tsCount, char *empId, char *date) {
    for (int i = 0; i < tsCount; i++) {
        if (strcmp(tsList[i].empId, empId) == 0 &&
            strcmp(tsList[i].date, date) == 0)
            return 1;
    }
    return 0;
}


//---------------------------------------------------------------
// Thêm mới nhân viên
void createNewEmployee(Employee *list, int *count) {
    int quantity = getIntInput("Nhap so luong", 1, 10);
    int old = *count;
    *count += quantity;

    for (int i = old; i < old + quantity; i++) {
        printf("\n----- Nhan vien thu %d -----\n", i + 1);

        // Nhập ID + kiểm tra trùng
        while (1) {
            getStringInput(list[i].id,"Nhap ID (toi da 20 ky tu)",sizeof(list[i].id), 1, 20);

            if (findEmployeeIndexById(list, i, list[i].id) >= 0)
                printf("ID da ton tai! Nhap lai!\n");
            else break;
        }

        // Nhập các thông tin còn lại
        getStringInput(list[i].name, "Nhap ten", sizeof(list[i].name), 1, 50);
        getStringInput(list[i].position, "Nhap chuc vu", sizeof(list[i].position), 1, 15);
        list[i].baseSalary = getDoubleInput("Nhap luong", 1000, 200000000);
        list[i].workDays = 0; // Mặc định chưa có ngày làm
    }
}

//-----------------------------------------------------------
// Chỉnh sửa thông tin nhân viên
void updateEmployeeInfo(Employee *list, int *count) {
    char id[20];
    getStringInput(id, "Nhap ID can sua", sizeof(id), 1, 20);

    int index = findEmployeeIndexById(list, *count, id);
    if (index < 0) {
        printf("Khong tim thay nhan vien!\n");
        return;
    }

    printf("\nSua thong tin nhan vien:\n");
    getStringInput(list[index].position, "Nhap chuc vu moi", sizeof(list[index].position), 1, 15);
    list[index].baseSalary = getDoubleInput("Nhap luong moi", 1000, 200000000);

    printf("Cap nhat thanh cong!\n");
}

//----------------------------------------------------------------
// Xóa nhân viên
void removeEmployee(Employee *list, int *count) {
    char id[20];
    getStringInput(id, "Nhap ID muon xoa", sizeof(id), 1, 20);

    int index = findEmployeeIndexById(list, *count, id);
    if (index < 0) {
        printf("Khong tim thay nhan vien!\n");
        return;
    }

    int confirm = getIntInput("Xac nhan xoa? (1 = dong y)", 0, 1);
    if (!confirm) 
    return;

    // Dồn dữ liệu lùi 1 vị trí
    for (int i = index; i < *count - 1; i++)
        list[i] = list[i + 1];

    (*count)--;
    printf("Xoa thanh cong!\n");
}


// ----------------------------------------------------------------
// Hiển thị danh sách có phân trang
void displayEmployeeList(Employee *list, int count) {
    int page = 1;
    int perPage = 5;
    int total = calculatePageCount((float)count / perPage);

    if (count == 0) {
        printf("Khong co nhan vien!\n");
        return;
    }

    do {
        printf("\n0: Thoat | 1-%d: Xem trang\n", total);
        page = getIntInput("Nhap lua chon", 0, total);

        if (!page) break;

        int start = (page - 1) * perPage;
        int end = start + perPage - 1;
        if (end >= count) end = count - 1;

        // In danh sách theo trang
        printf("\n---------------- Trang %d/%d -----------------\n", page, total);
        for (int i = start; i <= end; i++) {
            printf("ID: %s | Ten: %s | Chuc vu: %s | Luong: %.0lf | Ngay: %d\n",
                list[i].id, list[i].name, list[i].position,
                list[i].baseSalary, list[i].workDays);
        }
        printf("----------------------------------------------\n");
    } while (page != 0);
}


// ======================= SEARCH ======================
// Tìm nhân viên theo tên (không phân biệt hoa thường)
void searchEmployeeByName(Employee *list, int count) {
    char name[50];
    getStringInput(name, "Nhap ten", sizeof(name), 1, 50);

    int found = 0;

    for (int i = 0; i < count; i++) {
        if (strstr(list[i].name, name)) {
            printf("ID: %s | Ten: %s | Chuc vu: %s | Luong: %.0lf | Ngay: %d\n",
                list[i].id, list[i].name, list[i].position,
                list[i].baseSalary, list[i].workDays);
            found = 1;
        }
    }

    if (!found)
        printf("Khong tim thay nhan vien nay !\n");
}


// ======================= SORT ======================
// Sắp xếp nhân viên theo tên hoặc lương
void sortEmployees(Employee *list, int count) {
    int mode = getIntInput("1. Sap xep theo ten\n2. Sap xep theo luong\nLua chon", 1, 2);
    int order = getIntInput("1. Tang dan\n2. Giam dan\nLua chon", 1, 2);

    // Dùng bubble sort
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            int cmp = 0;

            if (mode == 1) {                     // So sánh theo tên
                cmp = strcmp(list[j].name, list[j + 1].name);
            } else {                             // So sánh theo lương
                if (list[j].baseSalary > list[j + 1].baseSalary) cmp = 1;
                else if (list[j].baseSalary < list[j + 1].baseSalary) cmp = -1;
                else cmp = 0;
            }

            // Đảo vị trí nếu không đúng thứ tự
            if ((order == 1 && cmp > 0) || (order == 2 && cmp < 0)) {
                Employee tmp = list[j];
                list[j] = list[j + 1];
                list[j + 1] = tmp;
            }
        }
    }

    printf("Sap xep thanh cong!\n");
}


// ======================= TIMEKEEPING ======================
// Chấm công
void timeKeeping(Employee *empList, int empCount, Timesheet *tsList, int *tsCount) {
    char id[20];
    char date[20];

    getStringInput(id, "Nhap ma nhan vien", sizeof(id), 1, 20);

    int index = findEmployeeIndexById(empList, empCount, id);
    if (index < 0) {
        printf("Nhan vien khong ton tai!\n");
        return;
    }

    getStringInput(date, "Nhap ngay cham cong (dd/mm/yyyy)", sizeof(date), 1, 20);

    if (!isValidDateFormat(date)) {
        printf("Dinh dang ngay sai!\n");
        return;
    }

    if (isDuplicateTimeSheet(tsList, *tsCount, id, date)) {
        printf("Ngay nay da cham cong roi!\n");
        return;
    }

    // Tăng số ngày làm (mặc định = 1)
    empList[index].workDays++;

    // Lưu lịch sử chấm công
    int maxId = 0;// tìm kiếm id cuối cùng 
    for (int i = 0; i < *tsCount; i++) {
        if (tsList[i].logId > maxId) {
            maxId = tsList[i].logId;
        }
    }
tsList[*tsCount].logId = maxId + 1;
    strcpy(tsList[*tsCount].empId, id);
    strcpy(tsList[*tsCount].date, date);
    strcpy(tsList[*tsCount].status, "di lam");

    (*tsCount)++;

    printf("Cham cong thanh cong!\n");
}


// ------------------------------------------------------------------
// Xem bảng công cá nhân
void viewPersonalTimeSheet(Employee *empList, int empCount, Timesheet *tsList, int tsCount) {
    char id[20];
    getStringInput(id, "Nhap ma nhan vien", sizeof(id), 1, 20);

    if (findEmployeeIndexById(empList, empCount, id) < 0) {
        printf("Khong tim thay nhan vien!\n");
        return;
    }

    printf("\nBang cham cong cua %s:\n", id);
    printf("LogID | Ngay        | Trang thai\n");
    printf("-------------------------------------\n");

    int found = 0;
    for (int i = 0; i < tsCount; i++) {
        if (strcmp(tsList[i].empId, id) == 0) {
            printf("%-5d | %-10s | %-10s\n",
                tsList[i].logId, tsList[i].date, tsList[i].status);
            found = 1;
        }
    }

    if (!found)
        printf("Khong co cham cong nao!\n");
}


// ----------------------------------------------------------
// In menu chức năng
void showMenu() {
    printf("--------- MENU QUAN LY NHAN VIEN -----------\n");
    printf("| 1. them nhan vien                        |\n");
    printf("| 2. cap nhat ho so                        |\n");
    printf("| 3. sa thai nhan vien                     |\n");
    printf("| 4. hien thi danh sach                    |\n");
    printf("| 5. tim kiem nhan vien theo ma nhan vien  |\n");
    printf("| 6. sap xep danh sach                     |\n");
    printf("| 7. cham cong theo ngay                   |\n");
    printf("| 8. xem bang cong                         |\n");
    printf("--------------------------------------------\n");
}


