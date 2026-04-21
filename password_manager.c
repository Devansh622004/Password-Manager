#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define FILE_NAME "data.txt"
#define KEY 123
#define MAX_ACCOUNTS 100

// ─── Structure ───────────────────────────────────────────────
struct Account {
    char website[50];
    char username[50];
    char password[50];
};

// ─── XOR Encrypt / Decrypt ───────────────────────────────────
void encryptDecrypt(char *data) {
    for (int i = 0; data[i] != '\0'; i++)
        data[i] = data[i] ^ KEY;
}

// ════════════════════════════════════════════════════════════
//   ALGORITHM 1 — PASSWORD STRENGTH CHECKER
// ════════════════════════════════════════════════════════════
void checkPasswordStrength(const char *password) {
    int len        = strlen(password);
    int hasUpper   = 0, hasLower = 0;
    int hasDigit   = 0, hasSpecial = 0;
    int score      = 0;

    for (int i = 0; password[i]; i++) {
        if (isupper((unsigned char)password[i]))   hasUpper  = 1;
        if (islower((unsigned char)password[i]))   hasLower  = 1;
        if (isdigit((unsigned char)password[i]))   hasDigit  = 1;
        if (ispunct((unsigned char)password[i]))   hasSpecial= 1;
    }

    // ── Scoring ──────────────────────────────────────────────
    if (len >= 6)    score++;
    if (len >= 10)   score++;
    if (len >= 14)   score++;
    if (hasUpper)    score++;
    if (hasLower)    score++;
    if (hasDigit)    score++;
    if (hasSpecial)  score++;

    // ── Penalty: sequential chars (abc / 123) ────────────────
    for (int i = 0; i < len - 2; i++) {
        if (password[i+1] == password[i]+1 &&
            password[i+2] == password[i]+2) { score -= 2; break; }
    }

    // ── Penalty: repeated chars (aaa / 111) ──────────────────
    for (int i = 0; i < len - 2; i++) {
        if (password[i] == password[i+1] &&
            password[i] == password[i+2]) { score -= 2; break; }
    }

    if (score < 0) score = 0;
    if (score > 7) score = 7;

    // ── Meter Display ────────────────────────────────────────
    printf("\n  +-------------------------------+\n");
    printf("  |   PASSWORD STRENGTH CHECKER   |\n");
    printf("  +-------------------------------+\n");

    const char *label;
    const char *bar;

    if      (score <= 1) { label = "VERY WEAK  "; bar = "[==         ] 20%%"; }
    else if (score <= 2) { label = "WEAK       "; bar = "[====       ] 40%%"; }
    else if (score <= 3) { label = "MODERATE   "; bar = "[======     ] 60%%"; }
    else if (score <= 5) { label = "STRONG     "; bar = "[========   ] 80%%"; }
    else                 { label = "VERY STRONG"; bar = "[==========] 100%%"; }

    printf("  Strength : %s\n", label);
    printf("  Meter    : %s\n", bar);

    // ── Tips ─────────────────────────────────────────────────
    printf("  Tips     : ");
    if (!hasUpper)   printf("Add uppercase. ");
    if (!hasDigit)   printf("Add numbers. ");
    if (!hasSpecial) printf("Add symbols (!@#). ");
    if (len < 10)    printf("Use 10+ characters. ");
    if (score > 5)   printf("Great password!");
    printf("\n  +-------------------------------+\n");
}

// ════════════════════════════════════════════════════════════
//   ALGORITHM 2 — BUBBLE SORT  (sort accounts by website)
// ════════════════════════════════════════════════════════════
void bubbleSort(struct Account arr[], int n) {
    struct Account temp;
    int swapped;

    for (int i = 0; i < n - 1; i++) {
        swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            // Compare website names alphabetically
            if (strcmp(arr[j].website, arr[j+1].website) > 0) {
                temp      = arr[j];
                arr[j]    = arr[j+1];
                arr[j+1]  = temp;
                swapped   = 1;
            }
        }
        if (!swapped) break;   // Already sorted — early exit
    }
}

// ════════════════════════════════════════════════════════════
//   ALGORITHM 3 — BINARY SEARCH  (fast account lookup)
// ════════════════════════════════════════════════════════════
int binarySearch(struct Account arr[], int n, const char *target) {
    int low = 0, high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        int cmp = strcmp(arr[mid].website, target);

        if (cmp == 0)       return mid;   // Found
        else if (cmp < 0)   low  = mid + 1;
        else                high = mid - 1;
    }
    return -1;   // Not found
}

// ─── Helper: Load all accounts from file into array ──────────
int loadAccounts(struct Account arr[]) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (!fp) return 0;
    int count = 0;
    while (count < MAX_ACCOUNTS &&
           fread(&arr[count], sizeof(struct Account), 1, fp))
        count++;
    fclose(fp);
    return count;
}

// ─── Helper: Save all accounts from array to file ────────────
void saveAccounts(struct Account arr[], int n) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (!fp) return;
    fwrite(arr, sizeof(struct Account), n, fp);
    fclose(fp);
}

// ════════════════════════════════════════════════════════════
//   ADD ACCOUNT  (uses Algorithm 1 — strength checker)
// ════════════════════════════════════════════════════════════
void addAccount() {
    struct Account accounts[MAX_ACCOUNTS];
    int count = loadAccounts(accounts);

    if (count >= MAX_ACCOUNTS) {
        printf("Storage full!\n");
        return;
    }

    struct Account acc;
    printf("Enter Website  : "); scanf("%49s", acc.website);
    printf("Enter Username : "); scanf("%49s", acc.username);
    printf("Enter Password : "); scanf("%49s", acc.password);

    // ── Run strength checker before saving ───────────────────
    checkPasswordStrength(acc.password);

    char confirm;
    printf("\n  Save this password anyway? (y/n): ");
    scanf(" %c", &confirm);
    if (confirm != 'y' && confirm != 'Y') {
        printf("Account not saved. Please try a stronger password.\n");
        return;
    }

    encryptDecrypt(acc.password);

    accounts[count++] = acc;

    // ── Sort after every insert (Algorithm 2) ────────────────
    bubbleSort(accounts, count);
    saveAccounts(accounts, count);

    printf("\nAccount Saved & List Sorted Successfully!\n");
}

// ════════════════════════════════════════════════════════════
//   VIEW ACCOUNTS  (displays sorted list)
// ════════════════════════════════════════════════════════════
void viewAccounts() {
    struct Account accounts[MAX_ACCOUNTS];
    int count = loadAccounts(accounts);

    if (count == 0) { printf("No records found.\n"); return; }

    printf("\n========== SAVED ACCOUNTS (Sorted A-Z) ==========\n");
    for (int i = 0; i < count; i++) {
        struct Account acc = accounts[i];
        encryptDecrypt(acc.password);
        printf("\n[%d] Website  : %s\n", i+1, acc.website);
        printf("    Username : %s\n", acc.username);
        printf("    Password : %s\n", acc.password);
    }
    printf("\n==================================================\n");
}

// ════════════════════════════════════════════════════════════
//   SEARCH ACCOUNT  (uses Algorithm 3 — binary search)
// ════════════════════════════════════════════════════════════
void searchAccount() {
    struct Account accounts[MAX_ACCOUNTS];
    int count = loadAccounts(accounts);

    if (count == 0) { printf("No records found.\n"); return; }

    // List must be sorted for binary search to work
    bubbleSort(accounts, count);

    char search[50];
    printf("Enter Website to search: ");
    scanf("%49s", search);

    int idx = binarySearch(accounts, count, search);

    if (idx != -1) {
        struct Account acc = accounts[idx];
        encryptDecrypt(acc.password);
        printf("\n  [FOUND via Binary Search]\n");
        printf("  Website  : %s\n", acc.website);
        printf("  Username : %s\n", acc.username);
        printf("  Password : %s\n", acc.password);
    } else {
        printf("  No record found for \"%s\".\n", search);
    }
}

// ════════════════════════════════════════════════════════════
//   DELETE ACCOUNT
// ════════════════════════════════════════════════════════════
void deleteAccount() {
    struct Account accounts[MAX_ACCOUNTS];
    int count = loadAccounts(accounts);

    if (count == 0) { printf("No records found.\n"); return; }

    char del[50];
    printf("Enter Website to delete: ");
    scanf("%49s", del);

    int found = -1;
    for (int i = 0; i < count; i++) {
        if (strcmp(accounts[i].website, del) == 0) {
            found = i;
            break;
        }
    }

    if (found == -1) {
        printf("Account not found.\n");
        return;
    }

    // Shift left to remove the entry
    for (int i = found; i < count - 1; i++)
        accounts[i] = accounts[i+1];

    count--;
    saveAccounts(accounts, count);
    printf("Account deleted successfully.\n");
}

// ════════════════════════════════════════════════════════════
//   MAIN MENU
// ════════════════════════════════════════════════════════════
int main() {
    int choice;
    while (1) {
        printf("\n╔═══════════════════════════╗\n");
        printf("║     PASSWORD MANAGER      ║\n");
        printf("╠═══════════════════════════╣\n");
        printf("║  1. Add Account           ║\n");
        printf("║  2. View Accounts         ║\n");
        printf("║  3. Search Account        ║\n");
        printf("║  4. Delete Account        ║\n");
        printf("║  5. Exit                  ║\n");
        printf("╚═══════════════════════════╝\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addAccount();   break;
            case 2: viewAccounts(); break;
            case 3: searchAccount();break;
            case 4: deleteAccount();break;
            case 5: printf("Goodbye!\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}