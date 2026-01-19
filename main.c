#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "funciones.h"

int main() {
    Zona zonas[NUM_ZONAS];
    Contaminacion promedio_historico;
    char recomendaciones[10][200];
    int num_recomendaciones;
    int opcion;
    int datos_cargados = 0;
    int datos_climaticos_ingresados = 0;

    const char *ciudades[NUM_ZONAS] = {"Cuenca", "Esmeraldas", "Ambato", "Portoviejo", "Tena"};
    for (int i = 0; i < NUM_ZONAS; i++) {
        strncpy(zonas[i].nombre, ciudades[i], sizeof(zonas[i].nombre) - 1);
        zonas[i].nombre[sizeof(zonas[i].nombre) - 1] = '\0';
    }

    do {
        printf("\nSISTEMA DE PREDICCION DE CONTAMINANTES EN EL AIRE\n");
        printf("1. Cargar historicos\n");
        printf("2. Mostrar analisis\n");
        printf("3. Generar reporte en archivo\n");
        printf("4. Salir\n");
        printf("Seleccione una opcion: ");

            if (scanf("%d", &opcion) != 1) {
                printf("Entrada invalida. Por favor ingrese una opcion valida.\n");
                vaciarBuffer();
                continue;
            }
            vaciarBuffer();

        switch (opcion) {
            case 1:
                if (importarDatosHistoricos(zonas) == 0) {
                    if (importarDatosClimaticos(zonas) == 0) {
                        printf("Archivos historicos y climaticos cargados exitosamente.\n");
                        datos_cargados = 1;

                        printf("Ciudades ingresadas por los archivos:\n");
                        for (int i = 0; i < NUM_ZONAS; i++) {
                            printf("- %s\n", zonas[i].nombre);
                        }
                    } else {
                        printf("Error al cargar datos climaticos.\n");
                    }
                } else {
                    printf("Error al cargar datos historicos.\n");
                }
                break;
            case 2:
                if (!datos_cargados) {
                    printf("Primero debe cargar los datos historicos y climaticos (opcion 1).\n");
                    break;
                }
                printf("Mostrando reporte y analisis:\n");
                for (int i = 0; i < NUM_ZONAS; i++) {
                evaluarContaminacionActual(&zonas[i]);
                estimarContaminacion(&zonas[i]);
                calcularMediaHistorica(&zonas[i], &promedio_historico);

                printf("\n--- Zona: %s ---\n", zonas[i].nombre);
                printf("Contaminacion en base al 1 de julio de 2025: CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                    zonas[i].contaminacion_actual.co2,
                    zonas[i].contaminacion_actual.so2,
                    zonas[i].contaminacion_actual.no2,
                    zonas[i].contaminacion_actual.pm25);
                    printf("Promedio Historico (31 dias): CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                        promedio_historico.co2,
                        promedio_historico.so2,
                        promedio_historico.no2,
                        promedio_historico.pm25);
            // Removed prediction print line as per user request

            // Print data for July 2nd (index 1)
            printf("Prediccion 24h (2/07/2025): CO2=%.2f SO2=%.2f NO2=%.2f PM2.5=%.2f\n",
                zonas[i].datos_historicos[1].co2,
                zonas[i].datos_historicos[1].so2,
                zonas[i].datos_historicos[1].no2,
                zonas[i].datos_historicos[1].pm25);

                if (generarAlerta(&zonas[i])) {
                    printf("ALERTA: Los niveles de contaminacion actual o predichos superan los limites diarios de la OMS.\n");
                } else {
                    printf("Los niveles de contaminacion estan dentro de los limites aceptables.\n");
                }

                crearRecomendaciones(&zonas[i], recomendaciones, &num_recomendaciones);
                printf("Recomendaciones:\n");
                for (int j = 0; j < num_recomendaciones; j++) {
                    printf("- %s\n", recomendaciones[j]);
                }

                evaluarContaminacion(&zonas[i], &zonas[i].datos_historicos[1]);
                }
                break;
            case 3:
                if (!datos_cargados) {
                    printf("Primero debe cargar los datos historicos y climaticos (opcion 1).\n");
                    break;
                }
                if (exportarInforme(zonas) == 0) {
                    printf("Reporte guardado exitosamente en 'ReporteDatos.txt'.\n");
                } else {
                    printf("Error al guardar el reporte.\n");
                }
                break;
            case 4:
                printf("Saliendo del programa.\n");
                break;
            default:
                printf("Opcion invalida. Por favor seleccione una opcion valida.\n");
        }
    } while (opcion != 4);

    return 0;
}
