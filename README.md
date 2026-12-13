# EcoReto ♻️
### Sistema de registro y clasificación de residuos reciclables

## Descripción del proyecto

EcoReto es una aplicación de consola desarrollada en C++ que permite registrar, clasificar y consultar residuos reciclables. Su propósito es facilitar el seguimiento de los materiales recolectados, conocer las cantidades acumuladas y promover la cultura del reciclaje mediante un sistema simbólico de puntos ecológicos.

## Objetivo general

Desarrollar un programa que permita gestionar el registro y la clasificación de residuos reciclables, facilitando el control de las cantidades recolectadas y fomentando prácticas responsables con el medio ambiente.

## Funcionalidades principales

- **Registrar residuos:** ingresar el nombre, la categoría y la cantidad recolectada en kilogramos.
- **Consultar residuos:** visualizar los registros almacenados.
- **Buscar residuos:** localizar registros por su nombre.
- **Mostrar estadísticas:** consultar el peso total, la cantidad de registros y la distribución por categorías.
- **Consultar puntos ecológicos:** calcular los puntos obtenidos según el tipo y la cantidad de material reciclado.
- **Guardar información:** conservar los registros en un archivo de texto para recuperarlos al iniciar nuevamente el programa.

## Categorías de residuos

El programa permite clasificar los materiales en cinco categorías:

1. Plástico.
2. Papel y cartón.
3. Vidrio.
4. Metal.
5. Otros.

## Sistema de puntos ecológicos

Cada categoría tiene una asignación simbólica de puntos por kilogramo:

| Categoría | Puntos por kg |
| Plástico | 10 |
| Papel y cartón | 8 |
| Vidrio | 6 |
| Metal | 12 |
| Otros | 5 |

Los puntos tienen una finalidad educativa y de motivación; no representan dinero ni recompensas económicas.

## Tecnologías y conceptos utilizados

- Lenguaje de programación C++.
- Funciones y programación modular.
- Estructuras (`struct`).
- Vectores, arreglos y matrices.
- Estructuras de datos asociativas (`map`).
- Condicionales y ciclos.
- Recursividad.
- Manejo de archivos de texto.
- Validación de datos ingresados por el usuario.

## Cómo ejecutar el programa

1. Descargar o clonar el repositorio.
2. Abrir una terminal en la carpeta del proyecto.
3. Compilar el archivo fuente:

   `g++ -Wall -Wextra main.cpp -o EcoReto`

4. Ejecutar el programa:

   `./EcoReto`

## Autora

Paola Andrea Guerrero Castro

