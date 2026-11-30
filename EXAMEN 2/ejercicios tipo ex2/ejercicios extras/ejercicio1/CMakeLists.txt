cmake_minimum_required(VERSION 4.3)
project(ejercicio1)

set(CMAKE_CXX_STANDARD 20)

add_executable(ejercicio1 main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/Fecha.h
        Bibliotecas/Direccion.h
        Bibliotecas/Tratamiento.h
        Bibliotecas/Dueno.h
        Bibliotecas/Consulta.h
        Bibliotecas/Mascota.h
)
