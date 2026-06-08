# ============================================================
#  PROGRAMA DE APRENDIZAJE DE ÁRBOLES (PAA)
#  Árbol Binario AVL - Universidad Popular del Cesar
#  Facultad de Ingenierías y Tecnológicas - Ing. de Sistemas
#  Estructura de Datos - Taller 3
# ============================================================
#  Entradas : valor entero para insertar/eliminar/buscar
#  Salidas  : árbol AVL visual (ASCII), recorridos, factor
#             de balance por nodo, archivo de persistencia
# ============================================================

import os
import json

ARCHIVO = "avl_datos.json"

# ─────────────────────────────────────────────
#  CLASE NODO
# ─────────────────────────────────────────────
class Nodo:
    def __init__(self, dato: int):
        self.dato:   int   = dato
        self.altura: int   = 1
        self.activo: bool  = True
        self.izq:  "Nodo | None" = None
        self.der:  "Nodo | None" = None

    def __repr__(self):
        estado = "" if self.activo else " [OFF]"
        return f"Nodo({self.dato}{estado})"


# ─────────────────────────────────────────────
#  CLASE ÁRBOL AVL
# ─────────────────────────────────────────────
class ArbolAVL:

    def __init__(self):
        self.raiz: Nodo | None = None

    # ── Utilidades internas ──────────────────
    def _altura(self, n: Nodo | None) -> int:
        return n.altura if n else 0

    def _factor_balance(self, n: Nodo | None) -> int:
        return self._altura(n.izq) - self._altura(n.der) if n else 0

    def _actualizar_altura(self, n: Nodo) -> None:
        n.altura = 1 + max(self._altura(n.izq), self._altura(n.der))

    # ── Rotaciones ──────────────────────────
    def _rotar_derecha(self, y: Nodo) -> Nodo:
        print(f"\n  [ROTACIÓN] Simple Derecha sobre nodo {y.dato}")
        x  = y.izq
        T2 = x.der
        x.der = y
        y.izq = T2
        self._actualizar_altura(y)
        self._actualizar_altura(x)
        return x

    def _rotar_izquierda(self, x: Nodo) -> Nodo:
        print(f"\n  [ROTACIÓN] Simple Izquierda sobre nodo {x.dato}")
        y  = x.der
        T2 = y.izq
        y.izq = x
        x.der = T2
        self._actualizar_altura(x)
        self._actualizar_altura(y)
        return y

    # ── Balanceo ────────────────────────────
    def _balancear(self, n: Nodo) -> Nodo:
        self._actualizar_altura(n)
        fb = self._factor_balance(n)

        # Caso LL
        if fb > 1 and self._factor_balance(n.izq) >= 0:
            return self._rotar_derecha(n)

        # Caso LR
        if fb > 1 and self._factor_balance(n.izq) < 0:
            print(f"\n  [ROTACIÓN] Doble Izquierda-Derecha sobre nodo {n.dato}")
            n.izq = self._rotar_izquierda(n.izq)
            return self._rotar_derecha(n)

        # Caso RR
        if fb < -1 and self._factor_balance(n.der) <= 0:
            return self._rotar_izquierda(n)

        # Caso RL
        if fb < -1 and self._factor_balance(n.der) > 0:
            print(f"\n  [ROTACIÓN] Doble Derecha-Izquierda sobre nodo {n.dato}")
            n.der = self._rotar_derecha(n.der)
            return self._rotar_izquierda(n)

        return n

    # ── Insertar ────────────────────────────
    def _insertar(self, n: Nodo | None, dato: int) -> Nodo:
        if n is None:
            return Nodo(dato)
        if dato < n.dato:
            n.izq = self._insertar(n.izq, dato)
        elif dato > n.dato:
            n.der = self._insertar(n.der, dato)
        else:
            if not n.activo:
                n.activo = True
                print(f"  [INFO] Nodo {dato} reactivado.")
            else:
                print(f"  [INFO] El valor {dato} ya existe en el árbol.")
            return n
        return self._balancear(n)

    def insertar(self, dato: int) -> None:
        print(f"\n  Insertando {dato}...")
        self.raiz = self._insertar(self.raiz, dato)

    # ── Nodo mínimo ─────────────────────────
    def _minimo(self, n: Nodo) -> Nodo:
        while n.izq:
            n = n.izq
        return n

    # ── Eliminar (físico) ───────────────────
    def _eliminar(self, n: Nodo | None, dato: int, enc: list) -> Nodo | None:
        if n is None:
            return None
        if dato < n.dato:
            n.izq = self._eliminar(n.izq, dato, enc)
        elif dato > n.dato:
            n.der = self._eliminar(n.der, dato, enc)
        else:
            enc[0] = True
            if not n.izq or not n.der:
                return n.izq if n.izq else n.der
            sucesor    = self._minimo(n.der)
            n.dato     = sucesor.dato
            n.activo   = sucesor.activo
            n.der      = self._eliminar(n.der, sucesor.dato, enc)
        return self._balancear(n)

    def eliminar_fisico(self, dato: int) -> None:
        enc = [False]
        self.raiz = self._eliminar(self.raiz, dato, enc)
        if enc[0]:
            print(f"  Nodo {dato} eliminado físicamente.")
        else:
            print(f"  Valor {dato} no encontrado.")

    # ── Desactivar (lógico) ─────────────────
    def _desactivar(self, n: Nodo | None, dato: int, enc: list) -> Nodo | None:
        if n is None:
            return None
        if dato < n.dato:
            n.izq = self._desactivar(n.izq, dato, enc)
        elif dato > n.dato:
            n.der = self._desactivar(n.der, dato, enc)
        else:
            enc[0] = True
            n.activo = False
        return n

    def desactivar_nodo(self, dato: int) -> None:
        enc = [False]
        self.raiz = self._desactivar(self.raiz, dato, enc)
        if enc[0]:
            print(f"  Nodo {dato} desactivado (eliminación lógica).")
        else:
            print(f"  Valor {dato} no encontrado.")

    # ── Buscar ──────────────────────────────
    def _buscar(self, n: Nodo | None, dato: int) -> Nodo | None:
        if n is None:
            return None
        if dato == n.dato:
            return n
        return self._buscar(n.izq, dato) if dato < n.dato else self._buscar(n.der, dato)

    def buscar_nodo(self, dato: int) -> bool:
        res = self._buscar(self.raiz, dato)
        if res is None:
            print(f"  Valor {dato} NO encontrado en el árbol.")
            return False
        estado = "activo" if res.activo else "desactivado"
        fb     = self._factor_balance(res)
        print(f"  Valor {dato} ENCONTRADO [{estado}] | altura: {res.altura} | fb: {fb}")
        return True

    # ── Modificar ───────────────────────────
    def modificar_nodo(self, viejo: int, nuevo: int) -> None:
        if self._buscar(self.raiz, viejo) is None:
            print(f"  Valor {viejo} no encontrado.")
            return
        enc = [False]
        self.raiz = self._eliminar(self.raiz, viejo, enc)
        self.raiz = self._insertar(self.raiz, nuevo)
        print(f"  Nodo {viejo} modificado a {nuevo}.")

    # ── Recorridos ──────────────────────────
    def _pre_orden(self, n: Nodo | None, res: list) -> None:
        if n is None:
            return
        etiq = f"({n.dato})" if not n.activo else str(n.dato)
        res.append(etiq)
        self._pre_orden(n.izq, res)
        self._pre_orden(n.der, res)

    def _in_orden(self, n: Nodo | None, res: list) -> None:
        if n is None:
            return
        self._in_orden(n.izq, res)
        etiq = f"({n.dato})" if not n.activo else str(n.dato)
        res.append(etiq)
        self._in_orden(n.der, res)

    def _post_orden(self, n: Nodo | None, res: list) -> None:
        if n is None:
            return
        self._post_orden(n.izq, res)
        self._post_orden(n.der, res)
        etiq = f"({n.dato})" if not n.activo else str(n.dato)
        res.append(etiq)

    def mostrar_recorridos(self) -> None:
        pre, ino, post = [], [], []
        self._pre_orden(self.raiz,  pre)
        self._in_orden(self.raiz,   ino)
        self._post_orden(self.raiz, post)

        def fmt(lst):
            return " -> ".join(lst) if lst else "(vacío)"

        print("\n  ══════════ RECORRIDOS ══════════")
        print(f"  Pre-Orden  (raíz-izq-der): {fmt(pre)}")
        print(f"  In-Orden   (izq-raíz-der): {fmt(ino)}")
        print(f"  Post-Orden (izq-der-raíz): {fmt(post)}")
        print("  ════════════════════════════════")

    # ── Visualización ASCII ─────────────────
    def _visualizar(self, n: Nodo | None, prefijo: str,
                    es_izq: bool, es_raiz: bool) -> None:
        if n is None:
            return

        if es_raiz:
            conector = ""
        else:
            conector = "├──L── " if es_izq else "└──R── "

        estado = "" if n.activo else " [OFF]"
        fb     = self._factor_balance(n)
        print(f"{prefijo}{conector}[ {n.dato}{estado} | h:{n.altura} | fb:{fb} ]")

        nuevo_prefijo = prefijo + ("" if es_raiz else ("│      " if es_izq else "       "))
        self._visualizar(n.izq, nuevo_prefijo, True,  False)
        self._visualizar(n.der, nuevo_prefijo, False, False)

    def mostrar_arbol(self) -> None:
        print()
        if self.raiz is None:
            print("  [ Árbol vacío ]")
            return
        print("  RAIZ")
        print("   |")
        self._visualizar(self.raiz, "   ", False, True)

    # ── Persistencia (JSON) ─────────────────
    def _nodos_a_lista(self, n: Nodo | None, lista: list) -> None:
        if n is None:
            return
        lista.append({"dato": n.dato, "activo": n.activo})
        self._nodos_a_lista(n.izq, lista)
        self._nodos_a_lista(n.der, lista)

    def guardar(self, archivo: str = ARCHIVO) -> None:
        lista: list = []
        self._nodos_a_lista(self.raiz, lista)
        with open(archivo, "w", encoding="utf-8") as f:
            json.dump(lista, f, indent=2, ensure_ascii=False)
        print(f"  Datos guardados en '{archivo}' ({len(lista)} nodos).")

    def cargar(self, archivo: str = ARCHIVO) -> None:
        if not os.path.exists(archivo):
            print(f"  Archivo '{archivo}' no encontrado.")
            return
        with open(archivo, "r", encoding="utf-8") as f:
            lista = json.load(f)
        self.raiz = None
        for item in lista:
            self.raiz = self._insertar(self.raiz, item["dato"])
            if not item["activo"]:
                enc = [False]
                self.raiz = self._desactivar(self.raiz, item["dato"], enc)
        print(f"  Datos cargados desde '{archivo}' ({len(lista)} nodos).")

    def esta_vacio(self) -> bool:
        return self.raiz is None


# ─────────────────────────────────────────────
#  INTERFAZ DE USUARIO
# ─────────────────────────────────────────────
def encabezado() -> None:
    print()
    print("  ╔══════════════════════════════════════════════════╗")
    print("  ║     PROGRAMA DE APRENDIZAJE DE ÁRBOLES (PAA)    ║")
    print("  ║          Árbol Binario AVL - Taller 3            ║")
    print("  ║     Universidad Popular del Cesar - Ing. Sis.    ║")
    print("  ╚══════════════════════════════════════════════════╝")


def menu() -> None:
    print()
    print("  ┌─────────────────────────────────────┐")
    print("  │            MENÚ PRINCIPAL            │")
    print("  ├─────────────────────────────────────┤")
    print("  │  1. Insertar nodo                   │")
    print("  │  2. Eliminar nodo (físico)           │")
    print("  │  3. Desactivar nodo (lógico)         │")
    print("  │  4. Buscar nodo                     │")
    print("  │  5. Modificar nodo                  │")
    print("  │  6. Mostrar árbol (visual ASCII)     │")
    print("  │  7. Mostrar recorridos              │")
    print("  │  8. Guardar datos (persistencia)    │")
    print("  │  9. Cargar datos desde archivo      │")
    print("  │  0. Salir                           │")
    print("  └─────────────────────────────────────┘")


def leer_entero(msg: str) -> int:
    while True:
        try:
            return int(input(msg))
        except ValueError:
            print("  [ERROR] Ingrese un número entero válido.")


# ─────────────────────────────────────────────
#  MAIN
# ─────────────────────────────────────────────
def main() -> None:
    arbol = ArbolAVL()

    encabezado()

    resp = input("\n  ¿Desea cargar datos desde el archivo de persistencia? (s/n): ").strip().lower()
    if resp == "s":
        arbol.cargar()
        print("\n  Estado actual del árbol tras la carga:")
        arbol.mostrar_arbol()
        arbol.mostrar_recorridos()

    while True:
        menu()
        opcion = input("  Opción: ").strip()
        print("\n  ──────────────────────────────────────")

        if opcion == "1":
            val = leer_entero("  Valor a insertar: ")
            arbol.insertar(val)
            arbol.mostrar_arbol()
            arbol.mostrar_recorridos()

        elif opcion == "2":
            val = leer_entero("  Valor a eliminar físicamente: ")
            arbol.eliminar_fisico(val)
            arbol.mostrar_arbol()
            arbol.mostrar_recorridos()

        elif opcion == "3":
            val = leer_entero("  Valor a desactivar: ")
            arbol.desactivar_nodo(val)
            arbol.mostrar_arbol()
            arbol.mostrar_recorridos()

        elif opcion == "4":
            val = leer_entero("  Valor a buscar: ")
            arbol.buscar_nodo(val)

        elif opcion == "5":
            viejo = leer_entero("  Valor actual:  ")
            nuevo = leer_entero("  Nuevo valor:   ")
            arbol.modificar_nodo(viejo, nuevo)
            arbol.mostrar_arbol()
            arbol.mostrar_recorridos()

        elif opcion == "6":
            arbol.mostrar_arbol()

        elif opcion == "7":
            arbol.mostrar_recorridos()

        elif opcion == "8":
            arbol.guardar()

        elif opcion == "9":
            arbol.cargar()
            arbol.mostrar_arbol()
            arbol.mostrar_recorridos()

        elif opcion == "0":
            print("  Guardando datos automáticamente antes de salir...")
            arbol.guardar()
            print("  ¡Hasta luego!\n")
            break

        else:
            print("  Opción inválida. Intente de nuevo.")


if __name__ == "__main__":
    main()
