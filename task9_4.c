#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    printf("=== Завдання 9.4: whoami та id ===\n\n");

    printf("Команда whoami:\n");
    system("whoami");

    printf("\nКоманда id:\n");
    system("id");

    printf("\nПоточний UID через getuid(): %d\n", getuid());
    printf("Поточний GID через getgid(): %d\n", getgid());
    printf("Ефективний UID (euid): %d\n", geteuid());
    printf("Ефективний GID (egid): %d\n\n", getegid());

    printf("Висновок: id показує всі групи користувача,\n");
    printf("whoami — лише ім'я поточного користувача.\n");
    return 0;
}
