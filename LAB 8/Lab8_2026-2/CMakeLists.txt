cmake_minimum_required(VERSION 4.3)
project(Lab8_2026_2)

set(CMAKE_CXX_STANDARD 20)

add_executable(Lab8_2026_2 main.cpp
        Bibliotecas/FuncionesAuxiliares.cpp
        Bibliotecas/FuncionesAuxiliares.h
        Bibliotecas/Corredor.h
        Bibliotecas/CorredorEnCarrera.h
        Bibliotecas/Carrera.h)
