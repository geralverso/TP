cmake_minimum_required(VERSION 4.3.1)
project(ejercicio_papa)

set(CMAKE_CXX_STANDARD 20)

add_executable(ejercicio_papa main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/Acto.h
        Bibliotecas/Jornada.h
        Bibliotecas/NodoJornada.h)
