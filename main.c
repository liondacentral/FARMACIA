#include "menu.h"
#include "remedio.h"
#include <locale.h>
int main() {
    setlocale(LC_ALL, "Portuguese");
    Remedio remedios[MAX_REMEDIOS];
    int totalRemedios = 0;
    int proximoId = 1;

    menuPrincipal(remedios, &totalRemedios, &proximoId);

    return 0;
}