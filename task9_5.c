#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    printf("=== Завдання 9.5: chown та chmod ===\n\n");

    const char *path = "/tmp/test_perms.txt";

    // Створюємо файл
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "test\n", 5);
    close(fd);
    printf("1. Файл створено: %s (права 644)\n", path);

    // Права 644 — читання і запис
    printf("\n2. Права 644 (rw-r--r--):\n");
    FILE *f = fopen(path, "r");
    printf("   Читання: %s\n", f ? "OK" : "FAIL");
    if (f) fclose(f);
    f = fopen(path, "a");
    printf("   Запис:   %s\n", f ? "OK" : "FAIL");
    if (f) fclose(f);

    // Права 444 — лише читання
    chmod(path, 0444);
    printf("\n3. Права 444 (r--r--r--):\n");
    f = fopen(path, "r");
    printf("   Читання: %s\n", f ? "OK" : "FAIL");
    if (f) fclose(f);
    f = fopen(path, "a");
    printf("   Запис:   %s\n", f ? "OK (root)" : "FAIL (не root)");
    if (f) fclose(f);

    // Права 000 — немає доступу
    chmod(path, 0000);
    printf("\n4. Права 000 (----------):\n");
    f = fopen(path, "r");
    printf("   Читання: %s\n", f ? "OK (root)" : "FAIL");
    if (f) fclose(f);

    chmod(path, 0644);
    remove(path);
    printf("\nВисновок: root ігнорує права доступу до файлів.\n");
    return 0;
}
