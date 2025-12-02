#include <stdio.h>
#include <string.h>

struct Product {
    char productId[10];
    char name[50];
    char unit[10];
    int qty;
    int status;
};

struct Transaction {
    char transId[20];
    char productId[10];
    char type[5];
    int amount;
    char date[15];
};

struct Product productList[100];
int productCount = 0;

struct Transaction transactionList[500];
int transactionCount = 0;

int chuaSo(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            return 1;
        }
    }
    return 0;
}

void toLowerCase(char *dest, const char *src) {
    int len = strlen(src);
    for (int i = 0; i < len; i++) {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32;
        } else {
            dest[i] = src[i];
        }
    }
    dest[len] = '\0';
}
int inputNumber() {
    char buffer[100];

    while (1) {
        printf("Nhap so: ");
        fgets(buffer, sizeof(buffer), stdin);

        
        buffer[strcspn(buffer, "\n")] = '\0';

      
        int allSpace = 1;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] != ' ' && buffer[i] != '\t') {
                allSpace = 0;
                break;
            }
        }

        if (strlen(buffer) == 0 || allSpace) {
            printf("Loi: Khong duoc de trong hoac nhap toan khoang trang!\n");
            continue;
        }

        int num;
        if (sscanf(buffer, "%d", &num) != 1) {
            printf("Loi: Vui long nhap so hop le!\n");
            continue;
        }

        return num;
    }
}

void f01_AddProduct() {
    if (productCount >= 100) {
        printf("Kho hang da day!\n");
        return;
    }

    struct Product p;
    char numStr[50]; 

    sprintf(p.productId, "P%03d", productCount + 1);
    printf("\n--- THEM SAN PHAM MOI (Ma: %s) ---\n", p.productId);

    while (1) {
        printf("Nhap ten san pham: ");
        fflush(stdin);
        fgets(p.name, sizeof(p.name), stdin);
        p.name[strcspn(p.name, "\n")] = '\0';

        if (strlen(p.name) == 0 || p.name[0] == ' '||p.name[0]=='\n') {
            printf("Loi: Ten khong hop le!\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap don vi tinh: ");
        fgets(p.unit, sizeof(p.unit), stdin);
        p.unit[strcspn(p.unit, "\n")] = '\0';

        if (strlen(p.unit) == 0 || p.unit[0] == ' ') {
            printf("Loi: Don vi khong hop le!\n");
        } else if (chuaSo(p.unit) == 1) {
            printf("Loi: Don vi tinh khong duoc chua so! Nhap lai.\n");
        } else {
            break;
        }
    }

    while (1) {
        printf("Nhap so luong ton kho (>0): ");
        fgets(numStr, sizeof(numStr), stdin);
        numStr[strcspn(numStr, "\n")] = '\0';

        int temp = 0;
        int check = sscanf(numStr, "%d", &temp);

        if (check != 1) {
            printf("Loi: Vui long nhap so hop le!\n");
        } else if (temp <= 0) {
            printf("Loi: So luong phai > 0!\n");
        } else {
            p.qty = temp;
            break;
        }
    }

    p.status = 1;
    productList[productCount] = p;
    productCount++;

    printf("=> THEM MOI HANG HOA THANH CONG!\n");
}

void f02_UpdateProduct() {
    char idSearch[10];
    char numStr[50];

    printf("\n--- CAP NHAT THONG TIN ---\n");
    printf("Nhap Ma SP muon sua: ");
    scanf("%s", idSearch);
        while (1) {
        printf("Nhap Ma SP can xoa: ");
        fflush(stdin);
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0 || idSearch[0] == ' ') {
            printf("Loi: Ma san pham khong hop le!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: Khong tim thay ma san pham nay!\n");
    } else {
        printf("Dang sua thong tin cho san pham: %s\n", productList[foundIndex].name);

        while (1) {
            printf("Nhap Ten moi: ");
            fflush(stdin); 
            fgets(productList[foundIndex].name, 50, stdin);
            productList[foundIndex].name[strcspn(productList[foundIndex].name, "\n")] = '\0';

            if (strlen(productList[foundIndex].name) == 0 || productList[foundIndex].name[0] == ' ') {
                printf("Loi: Ten khong hop le!\n");
            } else {
                break;
            }
        }

        while (1) {
            printf("Nhap Don vi moi: ");
            fgets(productList[foundIndex].unit, 10, stdin);
            productList[foundIndex].unit[strcspn(productList[foundIndex].unit, "\n")] = '\0';

            if (strlen(productList[foundIndex].unit) == 0 || productList[foundIndex].unit[0] == ' ') {
                printf("Loi: Don vi khong hop le!\n");
            } else if (chuaSo(productList[foundIndex].unit) == 1) {
                printf("Loi: Don vi tinh khong duoc chua so!\n");
            } else {
                break;
            }
        }

        while (1) {
            printf("Nhap So luong moi (>=0): ");
            fgets(numStr, sizeof(numStr), stdin);
            numStr[strcspn(numStr, "\n")] = '\0';

            int temp = 0;
            int check = sscanf(numStr, "%d", &temp);

            if (check != 1) {
                printf("Loi: Vui long nhap so hop le!\n");
            } else if (temp < 0) {
                printf("Loi: So luong phai >= 0!\n");
            } else {
                productList[foundIndex].qty = temp;
                break;
            }
        }

        printf("=> CAP NHAT HANG HOA %s THANH CONG!\n", productList[foundIndex].name);
    }
}

void f03_SoftDelete() {
    char idSearch[10];
    printf("\n--- XOA MEM (KHOA SAN PHAM) ---\n");

    while (1) {
        printf("Nhap Ma SP can xoa: ");
        fflush(stdin);
        fgets(idSearch, sizeof(idSearch), stdin);
        idSearch[strcspn(idSearch, "\n")] = '\0';

        if (strlen(idSearch) == 0 || idSearch[0] == ' ') {
            printf("Loi: Ma san pham khong hop le!\n");
        } else {
            break;
        }
    }

    int foundIndex = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, idSearch) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Loi: Khong tim thay ma san pham nay!\n");
    } else {
        if (productList[foundIndex].status == 0) {
            printf("Thong bao: San pham nay da bi khoa truoc do roi!\n");
        } else {
            productList[foundIndex].status = 0;
            printf("=> Doi trang thai hang hoa THANH CONG!\n");
        }
    }
}

void f04_SearchProduct() {
    char keyword[50];
    char keywordLower[50];
    char nameLower[50];
    char idLower[20]; 

    printf("\n--- TIM KIEM SAN PHAM ---\n");

    while (1) {
        printf("Nhap ID hoac Ten can tim: ");
        fflush(stdin);
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = '\0';

        if (strlen(keyword) == 0 || keyword[0] == ' ') {
            printf("Loi: Tu khoa tim kiem khong hop le!\n");
        } else {
            break;
        }
    }

    toLowerCase(keywordLower, keyword);

    printf("\nDANH SACH HANG HOA DUOC TIM THAY:\n");
    printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
    printf("---------------------------------------------------------------------\n");

    int countFound = 0;
    for (int i = 0; i < productCount; i++) {
        toLowerCase(nameLower, productList[i].name);
        toLowerCase(idLower, productList[i].productId); 

        if (strstr(nameLower, keywordLower) != NULL || strstr(idLower, keywordLower) != NULL) {

            char statusStr[20];
            if (productList[i].status == 1) strcpy(statusStr, "Dang ban");
            else strcpy(statusStr, "Ngung ban");

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   statusStr);
            countFound++;
        }
    }

    if (countFound == 0) {
        printf("Khong tim thay thong tin nao!\n");
    }
}
void f05_DisplayList() {
    if (productCount == 0) {
        printf("\nKho hang dang trong!\n");
        return;
    }

    int presentPage = 1;
    int qtyPerPage = 3;
    int sumPage;

    if (productCount % qtyPerPage == 0) {
        sumPage = productCount / qtyPerPage ;
    } else {
        sumPage = (productCount /qtyPerPage ) + 1;
    }

    char choice_01;

    while (1) {
        int start = (presentPage - 1) * qtyPerPage;
        int end = start + qtyPerPage;
        if (end > productCount) {
            end = productCount;
        }

        printf("\n=== DANH SACH HANG HOA (Trang %d / %d) ===\n",presentPage ,sumPage);
        printf("%-10s %-20s %-10s %-10s %-15s\n", "MA SP", "TEN SP", "DON VI", "SL", "TRANG THAI");
        printf("---------------------------------------------------------------------\n");

        for (int i = start; i < end; i++) {
            char status[20];
            if (productList[i].status == 1) {
                strcpy(status, "Dang ban");
            } else {
                strcpy(status, "Ngung ban");
            }

            printf("%-10s %-20s %-10s %-10d %-15s\n", 
                   productList[i].productId, 
                   productList[i].name, 
                   productList[i].unit, 
                   productList[i].qty, 
                   status);
        }

        printf("---------------------------------------------------------------------\n");
        printf("Dieu khien: [n] Trang sau | [p] Trang truoc | [0] Thoat\n");
        printf("Nhap lua chon: ");
        scanf(" %c", &choice_01);

        if (choice_01 == 'n' || choice_01 == 'N') {
            if (presentPage < sumPage) {
                presentPage++;
            } else {
                printf("=> Day la trang cuoi cung roi!\n");
            }
        } 
        else if (choice_01 == 'p' || choice_01 == 'P') {
            if (presentPage > 1) {
                presentPage--;
            } else {
                printf("=> Day la trang dau tien roi!\n");
            }
        } 
        else if (choice_01 == '0') {
            break;
        }
        else {
            printf("Loi: Lua chon khong hop le!\n");
        }
    }
}
void f06_Arrange() {
    if (productCount == 0) {
        printf("\nKho hang trong, khong co gi de sap xep!\n");
        return;
    }

    int typeArrange;
    printf("\n--- CHON KIEU SAP XEP ---\n");
    printf("1. Sap xep theo TEN (A-Z)\n");
    printf("2. Sap xep theo SO LUONG (Tang dan)\n");
    printf("Chon (1 hoac 2): ");
    scanf("%d", &typeArrange);
    getchar(); 

    for (int i = 0; i < productCount - 1; i++) {
        for (int j = i + 1; j < productCount; j++) {
            int shouldSwap = 0; 

            if (typeArrange == 1) {
                if (strcmp(productList[i].name, productList[j].name) > 0) {
                    shouldSwap = 1;
                }
            } else if (typeArrange == 2) {
                if (productList[i].qty > productList[j].qty) {
                    shouldSwap = 1;
                }
            }

            if (shouldSwap == 1) {
                struct Product temp = productList[i]; 
                productList[i] = productList[j];     
                productList[j] = temp;                
            }
        }
    }

    printf("=> DA SAP XEP XONG! Moi ban chon chuc nang Hien thi (5) de xem ket qua.\n");
}

void f07_Transaction() {
    char id[10], type[5];
    int qty_01;

    printf("\n=== GIAO DICH NHAP/XUAT ===\n");
    printf("Nhap Ma SP giao dich: ");
    scanf("%s", id);

    int idx = -1;
    for (int i = 0; i < productCount; i++) {
        if (strcmp(productList[i].productId, id) == 0) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        printf("Loi: Khong tim thay ma san pham!\n");
        return;
    }
    if (productList[idx].status == 0) {
        printf("Loi: San pham nay da Ngung ban, khong the giao dich!\n");
        return;
    }

    printf("Loai giao dich (Nhap 'IN' de nhap hang, 'OUT' de xuat hang): ");
    scanf("%s", type);
    printf("Nhap so luong: ");
    scanf("%d", &qty_01);

    if (qty_01 <= 0) {
        printf("Loi: So luong phai lon hon 0!\n");
        return;
    }

    if (strcmp(type, "IN") == 0) {
        productList[idx].qty += qty_01; 
        printf("=> NHAP HANG THANH CONG! Ton kho moi: %d\n", productList[idx].qty);
    } 
    else if (strcmp(type, "OUT") == 0) {
        if (qty_01 > productList[idx].qty) {
            printf("Loi: So luong xuat (%d) lon hon so luong ton kho (%d)!\n", qty_01, productList[idx].qty);
            return;
        }
        productList[idx].qty -= qty_01; 
        printf("=> XUAT HANG THANH CONG! Ton kho con lai: %d\n", productList[idx].qty);
    } 
    else {
        printf("Loi: Loai giao dich khong hop le (phai la IN hoac OUT)!\n");
        return;
    }

    struct Transaction t;
    sprintf(t.transId, "T%04d", transactionCount + 1); 
    strcpy(t.productId, id);
    strcpy(t.type, type);
    t.amount = qty_01;
    strcpy(t.date, "26/11/2025"); 

    transactionList[transactionCount] = t;
    transactionCount++;
}

void f08_DisplayHistory() {
    char id[10];
    printf("\n=== XEM LICH SU GIAO DICH ===\n");
    printf("Nhap Ma SP can xem: ");
    scanf("%s", id);

    printf("\nLich su cua san pham %s:\n", id);
    printf("%-10s %-10s %-10s %-15s\n", "MA GD", "LOAI", "SO LUONG", "NGAY");
    printf("----------------------------------------------\n");

    int found = 0;
    for (int i = 0; i < transactionCount; i++) {
        if (strcmp(transactionList[i].productId, id) == 0) {
            printf("%-10s %-10s %-10d %-15s\n",
                   transactionList[i].transId,
                   transactionList[i].type,
                   transactionList[i].amount,
                   transactionList[i].date);
            found++;
        }
    }

    if (found == 0) printf("Chua co giao dich nao phat sinh cho san pham nay.\n");
}

int main() {
    int choice;
    while (1) {
        printf("\n\n==========================================\n");
        printf("    HE THONG QUAN LY CUA HANG TIEN LOI    \n");
        printf("==========================================\n");
        printf("1. Them hang hoa moi (Tu dong sinh ID)\n");
        printf("2. Cap nhat thong tin hang hoa\n");
        printf("3. Xoa mem (Khoa hang hoa)\n");
        printf("4. Tim kiem hang hoa\n");
        printf("5. Hien thi danh sach (Phan trang)\n");
        printf("6. Sap xep danh sach theo Ten\n");
        printf("7. Giao dich Nhap/Xuat (IN/OUT)\n");
        printf("8. Xem lich su giao dich\n");
        printf("0. Thoat chuong trinh\n");
        printf("==========================================\n");
        printf("Moi ban chon chuc nang (0-8): ");
        
    int choice=inputNumber();
    printf("Ban da nhap %d",choice);


        switch (choice) {
            case 1: 
                f01_AddProduct();
                break;
            case 2:
                f02_UpdateProduct(); 
                break;
            case 3:
                f03_SoftDelete();
                break;
            case 4:
                f04_SearchProduct();
                break;
            case 5:
            	f05_DisplayList();
            	break;
            case 6:
			    f06_Arrange();
			    break;
			case 7:
				f07_Transaction();
				break;
			case 8:
				f08_DisplayHistory();
				break;
            case 0:
            	printf("GOOD BYE SEE YOU AGAIN ");
                return 0;
            default:{
            	printf ("loi vui long nhap lai");
				break;
			}
            
        }
    } 
    return 0;
}
