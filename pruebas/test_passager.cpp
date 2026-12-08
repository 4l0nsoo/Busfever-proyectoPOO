/**
 * @file test_passager.cpp
 * @brief Pruebas unitarias para la clase Passager.
 *
 * @details
 * Verifica la creación de grupos de pasajeros con color y cantidad, la
 * división parcial y total de grupos mediante split(), y el manejo seguro
 * ante solicitudes con valores inválidos (cero o negativos).
 *
 * -----------------------------------------------------------------------------
 * Compilación y ejecución (desde la raíz del proyecto):
 *   g++ pruebas/test_passager.cpp Modelo/Passager.cpp -o pruebas/test_passager.exe
 *   ./pruebas/test_passager.exe
 * -----------------------------------------------------------------------------
 *
 * Información del Curso y Autores:
 * Proyecto: Bus Fever Party
 * Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
 * Universidad del Valle
 *
 * @author Santiago Caicedo Cabrera (202617249), Gabriela Castaño Castillo (202617194),
 *         Luis Felipe Mosquera Machado (202617429), Alonso Javier Diaz Véliz (202616775),
 *         Jesús Rodrigo Arango Arias (202619236)
 * @email santiago.caicedo.cabrera@correounivalle.edu.co,
 *        gabriela.castano@correounivalle.edu.co,
 *        luis.felipe.mosquera@correounivalle.edu.co,
 *        alonso.diaz@correounivalle.edu.co,
 *        arango.jesus@correounivalle.edu.co
 * @date 8 de diciembre de 2026
 *
 * Este es un proyecto del curso FPOO de la Universidad del Valle,
 * desarrollado con fines académicos. Puede ser utilizado con fines
 * académicos dando los créditos de la autoría.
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