#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("=== Завдання 9.6: Права доступу у різних директоріях ===\n\n");

    printf("--- Домашній каталог ---\n");
    system("ls -l ~ 2>/dev/null | head -5");

    printf("\n--- /usr/bin (перші 5) ---\n");
    system("ls -l /usr/bin 2>/dev/null | head -6");

    printf("\n--- /etc (перші 5) ---\n");
    system("ls -l /etc 2>/dev/null | head -6");

    printf("\n--- Спроба читання /etc/shadow ---\n");
    FILE *f = fopen("/etc/shadow", "r");
    if (f) {
        printf("Читання: OK (root)\n");
        fclose(f);
    } else {
        printf("Читання: Permission denied\n");
    }

    printf("\n--- Спроба запису у /usr/bin ---\n");
    f = fopen("/usr/bin/test_write", "w");
    if (f) {
        printf("Запис: OK (root)\n");
        fclose(f);
        remove("/usr/bin/test_write");
    } else {
        printf("Запис: Permission denied\n");
    }

    printf("\nВисновок: права доступу захищають системні файли\n");
    printf("від модифікації звичайними користувачами.\n");
    return 0;
}
