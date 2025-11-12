#include <stdio.h>
#include <string.h>

int anagram(char *s1, char *s2) {
    int freq[256] = {0}; // Vector pentru frecvențele caracterelor

    // Dacă lungimile sunt diferite, nu pot fi anagrame
    if (strlen(s1) != strlen(s2)) {
        return 0;
    }

    // Calculăm frecvența caracterelor pentru s1
    for (int i = 0; s1[i] != '\0'; i++) {
        freq[(unsigned char)s1[i]]++;
    }

    // Scădem frecvența caracterelor pentru s2
    for (int i = 0; s2[i] != '\0'; i++) {
        freq[(unsigned char)s2[i]]--;
    }

    // Verificăm dacă toate frecvențele sunt 0
    for (int i = 0; i < 256; i++) {
        if (freq[i] != 0) {
            return 0; // Nu sunt anagrame
        }
    }

    return 1; // Sunt anagrame
}

int main() {
    char s1[100], s2[100];
    scanf("%s%s", s1, s2);

    if (anagram(s1, s2)) {
        printf("Sunt anagrame\n");
    } else {
        printf("Nu sunt anagrame\n");
    }

    return 0;
}
