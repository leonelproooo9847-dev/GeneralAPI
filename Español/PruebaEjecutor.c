#include "Para_Windows/Procesos/LibProcesosWin.h"
#include "Para_Windows/Entrada_y_Salida/EntradaSalidaWin.h"

int main() {
    PARAMETROS_DEL_PROCESO params = {
        ._TEXTP_C__DIRECCION_DEL_EJECUTABLE_ = "C:\\Users\\Usuario\\Desktop\\libreria_leo\\ImplemWin\\PruebaEntradaSalida.exe",
        ._PUNTERO_BUFFER_MODIFICABLE__LINEA_DE_COMANDOS_ = NULL,
        .ACTIVAR_CONFIGURACION = Si,
        .Campo_configuracion.CREAR_VENTANA = No,
        .Campo_configuracion.PERMITIR_HERENCIA_DE_CONSOLA = Si,
        .Campo_configuracion.Campo_herencias.HEREDAR_FLUJO_ERROR = Si,
        .Campo_configuracion.Campo_herencias.HEREDAR_FLUJO_INPUT = No,
        .Campo_configuracion.Campo_herencias.HEREDAR_FLUJO_OUTPUT = Si,
        .Campo_configuracion.Campo_herencias._BANDERAS__FORZAR_LA_HERENCIA_EN_ = 0xff,
        .Campo_configuracion.Campo_herencias.TERMINAR_SI_NO_ES_HEREDABLE_Y_NO_SE_FUERZA_HERENCIA = Si
    };
    INFORMACION_DEL_PROCESO info = {0};

    Imprimir("\n\n===============Ejecutando proceso con herencia de consola===============\n\n", NULL);

    U16 error = CrearProceso(&params, &info);
    if (error != 0) {
        Uint_t errorExtend = (Uint_t)error;
        Imprimir("\n\n\tError al crear proceso: %uint", &errorExtend);
        Imprimir("\n\n========================================================================\n\n", NULL);
        return 1;
    }
    U32 Codigo_de_Salida = 0;

    U16 Datos = EsperaDeTerminacion(&info, INFINITAMENTE, &Codigo_de_Salida);

    if ((Datos & 0xff00) == INFO__PROCESO_TERMINADO) {
        Uint_t arg = (Uint_t)Codigo_de_Salida;
        Imprimir("\n\nEl proceso termino: %uint", &arg);
    } else if ((Datos & 0x00ff) != 0) {
        Uint_t arg = (Uint_t)Datos;
        Imprimir("\n\nError al esperar terminacion: %uint", &arg);
    }

    Imprimir("\n\n========================================================================\n\n", NULL);
}

// gcc PruebaEjecutor.c ./Para_Windows/Procesos/LibProcesosWinI.c ./Para_Windows/Entrada_y_Salida/EntradaSalidaWinI.c -o PruebaEjecutor.exe
