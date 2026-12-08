/*
    Proyecto: Bus Fever Party
    Curso: Fundamentos de Programación Orientada a Objetos (FPOO)
    Universidad del Valle

    Descripción:
    Implementación de los métodos de la clase Passager. Define el constructor
    del grupo de pasajeros y la lógica de partición (split) para separar los
    integrantes que abordan un vehículo de los que permanecen en espera.

    Autores:
    - Santiago Caicedo Cabrera (202617249) - santiago.caicedo.cabrera@correounivalle.edu.co
    - Gabriela Castaño Castillo (202617194) - gabriela.castano@correounivalle.edu.co
    - Luis Felipe Mosquera Machado (202617429) - luis.felipe.mosquera@correounivalle.edu.co
    - Alonso Javier Diaz Véliz (202616775) - alonso.diaz@correounivalle.edu.co
    - Jesús Rodrigo Arango Arias (202619236) - arango.jesus@correounivalle.edu.co

    Fecha: 8 de diciembre de 2026

    Este es un proyecto del curso FPOO de la Universidad del Valle,
    desarrollado con fines académicos. Puede ser utilizado con fines
    académicos dando los créditos de la autoría.
*/
#include "Passager.h"

Passager::Passager(int color, int groupAmount) { //Pasajero constructor
    this->color = color;  // Parámetro color guardado en color
    this->groupAmount = groupAmount; // Cantidad de personas enviada por parámetro guardada en groupAmount
}

Passager Passager::split(int n) {

    // Caso 1: Si pide añadir al vehículo número incorrecto como 0 o negativo (Solicitud no válida)
    if (n <= 0) {
        return Passager(color, 0); // Devuelve un grupo vacío ya que nadie entró al bus
    }

    // Caso 2: Si se necesitan para subir al vehículo más o exactamente todas las personas del grupo
    if (n >= groupAmount) {
        int abordando = groupAmount; // Variable que tendrá la cantidad total de personas que enviaron por parámetro
        groupAmount = 0; // En el grupo no sobró ninguna persona
        return Passager(color, abordando); // Devuelve el grupo completo, todos se subieron
    }

    // Caso 3: Si solo se necesita una parte del grupo para subir al vehículo (Se divide en dos grupos)
    groupAmount -= n; // Al grupo se le resta las personas que se subieron al vehículo
    return Passager(color, n); // Devuelve un grupo con las personas que se subieron al vehículo
}
