#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pwd.h>

int main() {
    printf("=== Завдання 9.1: Аналіз облікових записів ===\n\n");

    FILE *fp = popen("getent passwd", "r");
    if (!fp) { perror("popen"); return 1; }

    char line[256];
    int found = 0;

    printf("Звичайні користувачі (UID > 1000):\n");
    while (fgets(line, sizeof(line), fp)) {
        char *user = strtok(line, ":");
        strtok(NULL, ":");
        strtok(NULL, ":");
        char *uid_str = strtok(NULL, ":");
        if (!uid_str) continue;

        int uid = atoi(uid_str);
        if (uid > 1000 && uid < 65534) {
            printf("  Користувач: %-20s UID: %d\n", user, uid);
            found++;
        }
    }
    pclose(fp);

    if (found == 0)
        printf("  Інших звичайних користувачів не знайдено.\n");

    printf("\nВисновок: звичайні користувачі мають UID > 1000.\n");
    return 0;
}
