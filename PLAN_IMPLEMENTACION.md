# Plan de Implementación (Checklist) — Proyecto Final UCATECI

**Asignatura:** Estructura de Datos (`ISC 011 001` / `ISC 089 001`)  
**Tema:** Administración de sucursales de UCATECI mediante listas simplemente enlazadas  
**Lenguaje:** C  

---

## Fase 1: Estructura Base y Portada
- [x] **Proceso 1 (2 pts):** Definir `struct Nodo` (`provincia`, `sucursal`, `recaudacion`, `siguiente`) en `proyecto_ucateci.c`.
- [x] Inicializar la lista vacía con `struct Nodo *lista = NULL;`.
- [x] Implementar `mostrarPortada()` con el nombre de UCATECI, asignatura, fecha y hora del sistema (`time.h`).
- [ ] *(Opcional)* Reemplazar `[Estudiante(s)]` en `mostrarPortada()` con los nombres definitivos antes de entregar.

---

## Fase 2: Construcción, Inserción y Recorrido
- [x] Implementar `crearNodo()` usando `malloc()` y validación de memoria.
- [x] **Proceso 2 (3 pts):** Implementar `insertarOrdenado()` (ascendente por `provincia` y luego por `sucursal`) y el bucle de ingreso hasta `provincia == 0`.
- [x] **Proceso 3 (2 pts):** Implementar `mostrarLista()` para recorrer e imprimir los registros originales.

---

## Fase 3: Cálculos, Nodo Resumen y Eliminación
- [x] **Proceso 5 (2 pts):** Implementar `calcularPromedio()` exclusivamente sobre las sucursales originales (antes de insertar el resumen y antes de eliminar).
- [x] **Proceso 4 (3 pts):** Implementar `calcularTotal()` e `insertarResumen()` para agregar el nodo especial (`provincia = 100`, `sucursal = 0`, `recaudacion = total`) al final.
- [x] **Proceso 6 (3 pts):** Implementar `eliminarInferiores()` usando `free()` para eliminar sucursales individuales con `recaudacion < promedio` (cabeza, intermedios y último antes del resumen), sin tocar el nodo resumen ni registros iguales al promedio.
- [x] Implementar `actualizarResumen()` para mantener el total al día tras las eliminaciones.

---

## Fase 4: Nueva Inserción, Cierre y Memoria
- [x] **Proceso 7 (3 pts):** Solicitar una nueva sucursal, insertarla ordenadamente antes del nodo resumen y actualizar el nodo resumen con el nuevo total.
- [x] **Proceso 8 (2 pts):** Mostrar la lista final, presentar el total actualizado de recaudaciones e implementar `liberarLista()` para liberar todos los nodos con `free()`.

---

## Fase 5: Compilación y Pruebas (Pendiente en entorno local)
- [ ] Compilar `proyecto_ucateci.c` sin errores ni advertencias en Dev-C++ / Code::Blocks / GCC.
- [ ] Probar caso: **Lista vacía** (ingresar `0` al inicio).
- [ ] Probar caso: **Un solo nodo** (verificar promedio, resumen y nueva inserción).
- [ ] Probar caso: **Eliminación de cabeza, nodos intermedios y último nodo** antes del resumen.
- [ ] Probar caso: **Sucursal con recaudación igual al promedio** (confirmar que no se elimina).
- [ ] Probar caso: **Nueva sucursal en Proceso 7** (confirmar orden correcto y que el nodo `100, 0` quede al final con el total actualizado).
