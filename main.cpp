// main.cpp
// NO modificar este archivo.

#include <iostream>
#include <vector>
#include <string>
#include "examen.h"
using namespace std;

struct Funcion {
    string nombre;
    double puntos_totales;
    int pruebas_pasadas = 0;
    int pruebas_totales = 0;
    bool fallo_inesperado = false;
};

vector<Funcion> funciones;
Funcion* funcion_actual = nullptr;

void iniciar_funcion(const string& nombre, double puntos) {
    funciones.push_back({nombre, puntos});
    funcion_actual = &funciones.back();
}

void verificar(bool condicion, const string& descripcion) {
    funcion_actual->pruebas_totales++;
    if (condicion) {
        funcion_actual->pruebas_pasadas++;
        cout << "  [OK] " << descripcion << endl;
    } else {
        cout << "  [FALLO] " << descripcion << endl;
    }
}

template <typename F>
void correr_pruebas_de(const string& nombre, double puntos, F pruebas) {
    iniciar_funcion(nombre, puntos);
    cout << nombre << ":" << endl;
    try {
        pruebas();
    } catch (...) {
        funcion_actual->fallo_inesperado = true;
        cout << "  [ERROR] excepcion o fallo durante la ejecucion" << endl;
    }
    cout << endl;
}

int main() {

    correr_pruebas_de("direccion_logica_valida", 1.5, [] {
        verificar(direccion_logica_valida(0, 65536) == true, "direccion 0 esta dentro del espacio");
        verificar(direccion_logica_valida(65535, 65536) == true, "ultima direccion valida del espacio");
        verificar(direccion_logica_valida(65536, 65536) == false, "direccion igual al tamano ya esta fuera");
        verificar(direccion_logica_valida(-1, 65536) == false, "direccion negativa no es valida");
    });

    correr_pruebas_de("contar_paginas_necesarias", 1.0, [] {
        verificar(contar_paginas_necesarias(4096, 4096) == 1, "proceso exacto a una pagina -> 1");
        verificar(contar_paginas_necesarias(4097, 4096) == 2, "un byte mas de una pagina -> 2");
        verificar(contar_paginas_necesarias(10000, 4096) == 3, "10000 bytes con paginas de 4096 -> 3");
        verificar(contar_paginas_necesarias(1, 4096) == 1, "proceso pequeno -> 1 pagina");
    });

    correr_pruebas_de("actualizar_bit_referencia", 1.5, [] {
        vector<bool> bits = {false, false, false};
        auto r1 = actualizar_bit_referencia(bits, 1);
        verificar(r1[1] == true, "la pagina 1 queda marcada como referenciada");
        verificar(r1[0] == false && r1[2] == false, "las demas paginas no se alteran");

        vector<bool> bits2 = {true, false};
        auto r2 = actualizar_bit_referencia(bits2, 0);
        verificar(r2[0] == true, "una pagina ya referenciada sigue en true");

        auto r3 = actualizar_bit_referencia(bits2, 1);
        verificar(r3[1] == true, "la pagina 1 pasa de false a true");
    });

    correr_pruebas_de("hay_hit_en_tlb", 1.5, [] {
        vector<int> tlb = {2, 5, 9};
        verificar(hay_hit_en_tlb(tlb, 5) == true, "pagina 5 esta en la TLB -> hit");
        verificar(hay_hit_en_tlb(tlb, 9) == true, "pagina 9 esta en la TLB -> hit");
        verificar(hay_hit_en_tlb(tlb, 3) == false, "pagina 3 no esta en la TLB -> miss");
        verificar(hay_hit_en_tlb({}, 1) == false, "TLB vacia -> siempre miss");
    });

    correr_pruebas_de("pagina_a_reemplazar_fifo", 3.5, [] {
        verificar(pagina_a_reemplazar_fifo({1, 2, 3}, 3) == 1,
            "3 marcos llenos en orden 1,2,3 -> se reemplaza la primera que entro (1)");

        verificar(pagina_a_reemplazar_fifo({1, 2, 3, 1}, 3) == 1,
            "en FIFO reusar la pagina 1 no cambia su orden de llegada, sigue siendo la mas vieja");

        verificar(pagina_a_reemplazar_fifo({4, 5, 6, 7}, 3) == 5,
            "con memoria de 3 marcos, al entrar la pagina 7 se saca la 4 y la mas vieja pasa a ser la 5");

        verificar(pagina_a_reemplazar_fifo({1, 2}, 3) == 1,
            "si no se ha llenado la memoria aun, se reemplaza la primera que entro");
    });

    correr_pruebas_de("mejor_ajuste", 1.5, [] {
        vector<int> huecos = {20, 10, 30, 15};
        verificar(mejor_ajuste(huecos, 12) == 3, "el hueco mas pequeno que alcanza para 12 es el de 15 (indice 3)");
        verificar(mejor_ajuste(huecos, 18) == 0, "el hueco mas pequeno que alcanza para 18 es el de 20 (indice 0)");
        verificar(mejor_ajuste(huecos, 30) == 2, "solo el hueco de 30 alcanza exacto (indice 2)");
        verificar(mejor_ajuste(huecos, 100) == -1, "ningun hueco alcanza para 100 -> -1");
    });

    correr_pruebas_de("direccion_fisica_jerarquica", 3.0, [] {
        verificar(direccion_fisica_jerarquica(0, 0) == 0, "marco 0, desplazamiento 0 -> 0");
        verificar(direccion_fisica_jerarquica(1, 0) == 4096, "marco 1, desplazamiento 0 -> 4096");
        verificar(direccion_fisica_jerarquica(2, 50) == 8242, "marco 2, desplazamiento 50 -> 8242");
        verificar(direccion_fisica_jerarquica(5, 100) == 20580, "marco 5, desplazamiento 100 -> 20580");
    });

    correr_pruebas_de("contar_registros_archivo", 3.0, [] {
        verificar(contar_registros_archivo(10000, 2000) == 5, "10000 bytes con registros de 2000 -> 5 completos");
        verificar(contar_registros_archivo(10001, 2000) == 5, "el byte extra no alcanza para otro registro completo");
        verificar(contar_registros_archivo(8000, 2000) == 4, "archivo exacto a 4 registros");
        verificar(contar_registros_archivo(500, 2000) == 0, "archivo mas pequeno que un registro -> 0");
    });

    correr_pruebas_de("tamano_ultimo_bloque", 1.5, [] {
        verificar(tamano_ultimo_bloque(10000, 4096) == 1808, "10000 bytes en bloques de 4096, el ultimo usa 1808");
        verificar(tamano_ultimo_bloque(8192, 4096) == 4096, "archivo exacto a 2 bloques, el ultimo esta lleno");
        verificar(tamano_ultimo_bloque(1, 4096) == 1, "archivo de 1 byte, el unico bloque usa 1 byte");
        verificar(tamano_ultimo_bloque(4096, 4096) == 4096, "archivo exacto a un bloque, queda lleno");
    });

    correr_pruebas_de("tipo_de_enlace_tras_renombrar", 2.0, [] {
        verificar(tipo_de_enlace_tras_renombrar("datos importantes", true) == "datos importantes",
            "hard link sigue funcionando tras renombrar el original");
        verificar(tipo_de_enlace_tras_renombrar("datos importantes", false) == "",
            "symbolic link se rompe tras renombrar el original");
        verificar(tipo_de_enlace_tras_renombrar("otro contenido", true) == "otro contenido",
            "hard link con otro contenido");
        verificar(tipo_de_enlace_tras_renombrar("otro contenido", false) == "",
            "symbolic link roto con otro contenido");
    });

    double puntos_obtenidos_total = 0;
    double puntos_totales_total = 0;

    cout << "===== Resultado =====" << endl;
    for (auto& f : funciones) {
        bool paso_todas = !f.fallo_inesperado
                           && f.pruebas_totales > 0
                           && f.pruebas_pasadas == f.pruebas_totales;
        double puntos_funcion = paso_todas ? f.puntos_totales : 0;

        puntos_obtenidos_total += puntos_funcion;
        puntos_totales_total += f.puntos_totales;

        cout << f.nombre << ": " << f.pruebas_pasadas << "/" << f.pruebas_totales << " pruebas";
        if (f.fallo_inesperado) {
            cout << " (no implementada o con error, 0 puntos)";
        } else {
            cout << " -> " << puntos_funcion << " de " << f.puntos_totales << " puntos";
        }
        cout << endl;
    }

    cout << endl;
    cout << "Puntaje total: " << puntos_obtenidos_total << " de " << puntos_totales_total << endl;

    return 0;
}
