#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdint.h>

void win() {
    puts("bjWH{c@LL_my_1nt3g3r_4nd_W1n}");
    fflush(stdout);
    exit(0);
}

void safe_func() {
    puts("Rien ici.");
    fflush(stdout);
}

int main(void) {
    unsigned int count;
    unsigned int total32;
    unsigned long long to_read;

    setbuf(stdout, NULL);

    printf("Donne un count : ");
    if (scanf("%u", &count) != 1) {
        puts("Erreur.");
        return 1;
    }

    // multiplication en unsigned int -> overflow possible
    total32 = count * 64u;
    if (total32 == 0) total32 = 8; // éviter VLA(0)

    // taille "réelle" à lire calculée en 64-bit
    to_read = (unsigned long long)count * 64ULL;

    // On réserve un buffer plus grand : total32 + sizeof(void*)
    // et on place le pointeur fn **immédiatement après** le buffer
    char buf[total32 + sizeof(void *)];
    void (**fn_ptr)() = (void (**)())(buf + total32);
    *fn_ptr = safe_func;

    printf("Envoie maintenant les donnees (%llu bytes attendus)...\n", to_read);

    // Lecture sans vérification -> possible stack overflow
    ssize_t r = read(STDIN_FILENO, buf, (size_t)to_read);
    (void)r;

    // Appel du callback (potentiellement corrompu)
    puts("Appel du callback...");
    (*fn_ptr)();

    puts("Fin normale.");
    return 0;
}
