/* examen.h
   NO modificar este archivo. */

#ifndef EXAMEN_H
#define EXAMEN_H

#include <vector>
#include <string>
using namespace std;

const int TAMANO_PAGINA = 4096;

/* Determinar si una direccion logica cabe dentro del espacio de direcciones del proceso. */
bool direccion_logica_valida(int direccion_logica, int tamano_espacio_direcciones);

/* Calcular cuantas paginas se necesitan para un proceso de cierto tamano. */
int contar_paginas_necesarias(int tamano_proceso, int tamano_pagina);

/* Marcar como referenciada (true) la pagina indicada dentro de la tabla de bits de referencia. */
vector<bool> actualizar_bit_referencia(vector<bool> bits_referencia, int numero_pagina);

/* Determinar si una pagina produce un acierto (hit) en la TLB. */
bool hay_hit_en_tlb(const vector<int>& paginas_en_tlb, int numero_pagina);

/* FIFO (First In, First Out): cuando la memoria esta llena, se reemplaza
   la pagina que entro primero, sin importar si se uso despues o no.
   Dado el orden en que entraron las paginas y la cantidad de marcos,
   devolver la pagina que debe reemplazarse. */
int pagina_a_reemplazar_fifo(const vector<int>& orden_de_entrada, int cantidad_marcos);

/* Mejor ajuste (Best-fit): de una lista de huecos libres, devolver el
   indice del hueco mas pequeno que aun alcance para el proceso.
   Si ninguno alcanza, devolver -1. */
int mejor_ajuste(const vector<int>& huecos_libres, int tamano_proceso);

/* Calcular la direccion fisica final usando paginacion jerarquica de dos
   niveles: marco encontrado en el segundo nivel, mas el desplazamiento. */
int direccion_fisica_jerarquica(int marco, int desplazamiento);

/* Calcular cuantos registros completos de tamano fijo caben en un archivo. */
int contar_registros_archivo(int tamano_archivo, int tamano_registro);

/* Calcular cuantos bytes ocupa el ultimo bloque de un archivo (puede no estar lleno). */
int tamano_ultimo_bloque(int tamano_archivo, int tamano_bloque);

/* Simular que pasa si renombras (mueves) el archivo original.
   Con hard link, el enlace sigue funcionando porque apunta al mismo
   contenido en disco. Con symbolic link, el enlace apuntaba a la ruta
   vieja y se rompe. */
string tipo_de_enlace_tras_renombrar(const string& contenido_original, bool es_hard_link);

#endif
