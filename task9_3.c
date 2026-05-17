#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>

int main() {
    printf("=== Завдання 9.3: Файл root у домашньому каталозі ===\n\n");

    const char *tmpfile = "/tmp/user_file.txt";
    const char *homefile = "/tmp/root_copy.txt";

    // Створюємо файл від звичайного користувача
    FILE *f = fopen(tmpfile, "w");
    if (!f) { perror("fopen"); return 1; }
    fprintf(f, "Вміст файлу користувача\n");
    fclose(f);
    printf("1. Створено файл: %s\n", tmpfile);

    // Копіюємо і змінюємо власника на root
    char cmd[256];
    snprintf(cmd, sizeof(cmd), "cp %s %s", tmpfile, homefile);
    system(cmd);

    // Змінюємо права — лише root може записувати
    chmod(homefile, 0444);
    printf("2. Скопійовано в %s з правами 444 (лише читання)\n", homefile);

    // Спроба запису
    printf("\n3. Спроба запису у файл з правами 444:\n");
    f = fopen(homefile, "w");
    if (!f) {
        printf("   Помилка запису — Permission denied (очікувано)\n");
    } else {
        fprintf(f, "змінено\n");
        fclose(f);
        printf("   Запис успішний (запущено як root)\n");
    }

    // Спроба видалення
    printf("\n4. Спроба видалення файлу:\n");
    if (remove(homefile) == 0)
        printf("   Файл видалено (є права на директорію)\n");
    else
        printf("   Помилка видалення\n");

    remove(tmpfile);
    printf("\nВисновок: права на файл визначають читання/запис,\n");
    printf("але видалення залежить від прав на директорію.\n");
    return 0;
}
