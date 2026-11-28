/**
 * @file test_passager.cpp
 * @brief Pruebas unitarias para la clase Passager.
 *
 * Compilación y ejecución:
 *   g++ pruebas/test_passager.cpp Modelo/Passager.cpp -o pruebas/test_passager.exe
 *   ./pruebas/test_passager.exe
 */

#include <iostream>
#include <cassert>
#include "../Modelo/Passager.h"

void testDividirGrupo() {
    Passager p(1, 10);
    assert(p.getColor() == 1);
    assert(p.getGroupAmount() == 10);

    // sale una parte del grupo
    Passager g = p.split(4);
    assert(g.getGroupAmount() == 4);
    assert(p.getGroupAmount() == 6);

    // piden mas de los que quedan: sale todo el grupo
    Passager h = p.split(20);
    assert(h.getGroupAmount() == 6);
    assert(p.getGroupAmount() == 0);
}

void testSplitInvalido() {
    Passager q(2, 5);

    // pedir 0 no cambia el grupo
    assert(q.split(0).getGroupAmount() == 0);
    assert(q.getGroupAmount() == 5);
}

int main() {
    std::cout << "=== INICIANDO PRUEBAS UNITARIAS: CLASE PASSAGER ===\n";

    testDividirGrupo();
    std::cout << "  [OK] Dividir un grupo (split).\n";

    testSplitInvalido();
    std::cout << "  [OK] Split con valor invalido.\n";

    std::cout << "=== TODAS LAS PRUEBAS DE PASSAGER PASARON CORRECTAMENTE ===\n";
    return 0;
}