/* examen.cpp
   Completar el cuerpo de cada funcion. No cambiar el nombre, los
   parametros ni el tipo de retorno de ninguna funcion. */

#include "examen.h"

/* Ej: direccion 50000 con espacio de direcciones de 65536, es valida porque esta dentro del rango. */
bool direccion_logica_valida(int direccion_logica, int tamano_espacio_direcciones) {
    return false;
}

/* Ej: proceso de 10000 bytes con paginas de 4096, necesita 3 paginas (redondeando hacia arriba). */
int contar_paginas_necesarias(int tamano_proceso, int tamano_pagina) {
    return 0;
}

/* Ej: marcar la pagina 2 como referenciada en la tabla de bits. */
vector<bool> actualizar_bit_referencia(vector<bool> bits_referencia, int numero_pagina) {
    return bits_referencia;
}

/* Ej: la pagina 5 esta en la lista de paginas cargadas en la TLB, entonces hay hit. */
bool hay_hit_en_tlb(const vector<int>& paginas_en_tlb, int numero_pagina) {
    return false;
}

/* Ej: si la memoria esta llena, se saca la pagina que entro primero, aunque se haya usado despues. */
int pagina_a_reemplazar_fifo(const vector<int>& orden_de_entrada, int cantidad_marcos) {
    return -1;
}

/* Ej: de varios huecos libres, elegir el mas pequeno que todavia alcance para el proceso. */
int mejor_ajuste(const vector<int>& huecos_libres, int tamano_proceso) {
    return -1;
}

/* Ej: con marco 2 y desplazamiento 50, arma la direccion fisica real. */
int direccion_fisica_jerarquica(int marco, int desplazamiento) {
    return 0;
}

/* Ej: archivo de 10000 bytes con registros de 2000 bytes, caben 5 registros completos. */
int contar_registros_archivo(int tamano_archivo, int tamano_registro) {
    return 0;
}

/* Ej: archivo de 10000 bytes con bloques de 4096, el ultimo bloque usa solo 1808 bytes. */
int tamano_ultimo_bloque(int tamano_archivo, int tamano_bloque) {
    return 0;
}

/* Ej: si renombras el original, con hard link el contenido se mantiene, con symbolic link se rompe. */
string tipo_de_enlace_tras_renombrar(const string& contenido_original, bool es_hard_link) {
    return "";
}
