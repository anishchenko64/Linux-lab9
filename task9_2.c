#include <stdio.h>
#include <stdlib.h>

int main() {
    printf("=== Завдання 9.2: Читання /etc/shadow від імені root ===\n\n");

    printf("Поточний користувач:\n");
    system("whoami");

    printf("\nСпроба читання /etc/shadow без sudo:\n");
    FILE *fp = fopen("/etc/shadow", "r");
    if (!fp) {
        printf("Помилка: немає доступу до /etc/shadow\n");
    } else {
        printf("Файл відкрито (несподівано)\n");
        fclose(fp);
    }

    printf("\nСпроба через sudo:\n");
    int ret = system("sudo cat /etc/shadow 2>/dev/null | head -3");
    if (ret != 0) {
        printf("sudo не доступний або потребує пароль\n");
        printf("(У Docker запускаємось як root — читаємо напряму)\n");
        system("head -3 /etc/shadow 2>/dev/null || echo 'Файл недоступний'");
    }

    printf("\nВисновок: /etc/shadow доступний лише root або через sudo.\n");
    return 0;
}
