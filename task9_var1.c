#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

void test_scenario(const char *name, const char *path, mode_t mode) {
    printf("--- %s (права %04o) ---\n", name, mode);

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, mode);
    if (fd >= 0) {
        write(fd, "original\n", 9);
        close(fd);
    }
    chmod(path, mode);

    FILE *f = fopen(path, "a");
    if (f) {
        fprintf(f, "змінено\n");
        fclose(f);
        printf("Запис: OK\n");
    } else {
        printf("Запис: Permission denied\n");
    }

    f = fopen(path, "r");
    if (f) {
        char buf[64] = {0};
        fread(buf, 1, sizeof(buf)-1, f);
        fclose(f);
        printf("Вміст: %s", buf);
    }
    printf("\n");
    remove(path);
}

int main() {
    printf("=== Варіант 1: Зміна файлу не власником ===\n\n");

    printf("Поточний користувач:\n");
    system("whoami");
    system("id");
    printf("\n");

    // Сценарій 1: файл з правами 0666 (всі можуть писати)
    test_scenario("Сценарій 1: права 0666 (всі мають доступ)",
                  "/tmp/test_s1.txt", 0666);

    // Сценарій 2: файл з правами 0664 (група може писати)
    test_scenario("Сценарій 2: права 0664 (група має доступ)",
                  "/tmp/test_s2.txt", 0664);

    // Сценарій 3: файл з правами 0644 (тільки власник)
    test_scenario("Сценарій 3: права 0644 (лише власник)",
                  "/tmp/test_s3.txt", 0644);

    // Сценарій 4: файл з правами 0777
    test_scenario("Сценарій 4: права 0777 (повний доступ)",
                  "/tmp/test_s4.txt", 0777);

    printf("=== Висновки ===\n");
    printf("Користувач може змінити файл не будучи власником якщо:\n");
    printf("1. Файл має права на запис для всіх (o+w, права 0666/0777)\n");
    printf("2. Файл має права на запис для групи (g+w) і користувач у цій групі\n");
    printf("3. Користувач є root (ігнорує всі права)\n");
    printf("4. Встановлено sticky bit на директорії\n");
    return 0;
}
