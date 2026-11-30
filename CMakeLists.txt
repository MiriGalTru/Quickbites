cmake_minimum_required(VERSION 3.19)
project(QuickBites VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Svg)

# ---------------------------------------------------------------------------
# qb_comun: clases compartidas por los tres ejecutables (RNF-04).
#   modelo/  datos y cálculos en memoria (dinero en centavos, carrito)
#   logica/  validaciones compartidas por interfaz y servicios
#   ui/      tema, iconos, componentes, login y marco de navegación
#   demo/    datos de ejemplo de la vista previa (se retira al conectar MySQL)
# ---------------------------------------------------------------------------
file(GLOB QB_COMUN CONFIGURE_DEPENDS
    comun/*.h comun/modelo/*.h comun/modelo/*.cpp comun/logica/*.h comun/logica/*.cpp
    comun/ui/*.h comun/ui/*.cpp comun/demo/*.h comun/demo/*.cpp)
add_library(qb_comun STATIC ${QB_COMUN})
target_include_directories(qb_comun PUBLIC comun)
target_link_libraries(qb_comun PUBLIC Qt6::Widgets Qt6::Svg)

file(GLOB QB_ICONOS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} CONFIGURE_DEPENDS comun/recursos/iconos/*.svg)
qt_add_resources(qb_comun "iconos" PREFIX "/iconos" BASE comun/recursos/iconos FILES ${QB_ICONOS})
qt_add_resources(qb_comun "marca" PREFIX "/marca" BASE comun/recursos/marca FILES comun/recursos/marca/logo.png)

# Pantallas de cada módulo como biblioteca interna. Las tres se integran en un
# solo programa; cada módulo usará su propio usuario MySQL de privilegios mínimos.
foreach(modulo cliente cocina repartidor)
    file(GLOB QB_${modulo} CONFIGURE_DEPENDS ${modulo}/*.h ${modulo}/*.cpp)
    add_library(qb_${modulo} STATIC ${QB_${modulo}})
    target_include_directories(qb_${modulo} PUBLIC ${modulo})
    target_link_libraries(qb_${modulo} PUBLIC qb_comun)
endforeach()

# Ventana única: pantalla de inicio con la elección de módulo + los tres módulos.
add_library(qb_app STATIC app/VentanaPrincipal.h app/VentanaPrincipal.cpp)
target_include_directories(qb_app PUBLIC app)
target_link_libraries(qb_app PUBLIC qb_cliente qb_cocina qb_repartidor)

# Único ejecutable del sistema integral.
qt_add_executable(QuickBites WIN32 app/main.cpp)
target_link_libraries(QuickBites PRIVATE qb_app)

# Herramienta de desarrollo (desactivada por defecto): genera capturas de las
# pantallas para revisión visual. Activar con -DQB_CAPTURAS=ON (solo para desarrollo).
option(QB_CAPTURAS "Compilar la herramienta de capturas automáticas" OFF)
if(QB_CAPTURAS)
    qt_add_executable(CapturasInterfaz pruebas/CapturasInterfaz.cpp)
    target_link_libraries(CapturasInterfaz PRIVATE qb_app)
endif()
