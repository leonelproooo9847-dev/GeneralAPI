#include "Para_Windows/Procesos/LibProcesosWin.h"
#include "Para_Windows/Entrada_y_Salida/EntradaSalidaWin.h"

#define fin_bar Imprimir("\n\n========================================================================\n\n", NULL);

int main() {
    PARAMETROS_DEL_PROCESO params = {
        ._TEXTP_C__DIRECCION_DEL_EJECUTABLE_ = "C:\\Users\\Usuario\\Desktop\\libreria_leo\\ImplemWin\\PruebaOutErrIn.exe",
        ._PUNTERO_BUFFER_MODIFICABLE__LINEA_DE_COMANDOS_ = NULL,
        .ACTIVAR_CONFIGURACION = Si,
        .Campo_configuracion.CREAR_VENTANA = Si,
        .Campo_configuracion.PERMITIR_HERENCIA_DE_CONSOLA = No,

        .Campo_configuracion.Campo_dimenciones_de_ventana.PREDETERMINADOS = Si,
        .Campo_configuracion.NOMBRAR_VENTANA = Si,
        .Campo_configuracion._TEXTO_C__NOMBRE_DE_LA_VENTANA_ = "[PruebaOutErrIn.exe]"
    };
    INFORMACION_DEL_PROCESO info = {0};

    Imprimir("\n\n===============Ejecutando proceso con herencia de consola===============\n\n", NULL);

    U16 error = CrearProceso(&params, &info);
    if (error != 0) {
        Uint_t errorExtend = (Uint_t)error;
        Imprimir("\n\n\tError al crear proceso: %uint", &errorExtend);
        REGISTROS_ERROR_LibProcesos reg = ObtenerRegistrosLibProcesos(Especif_CrearProceso);
        Uint_t Error_os = (Uint_t)(reg.ERROR_OS);
        Imprimir("\n\n\t[ERROR_OS] %uint", &Error_os);
        fin_bar
        return 1;
    }
    U32 Codigo_de_Salida = 0;

    U16 Datos = EsperaDeTerminacion(&info, INFINITAMENTE, &Codigo_de_Salida);

    if ((Datos & 0xff00) == INFO__PROCESO_TERMINADO) {
        Uint_t arg = (Uint_t)Codigo_de_Salida;
        Imprimir("\n\nEl proceso termino: %uint", &arg);

        Byte_t error_ = CerrarManejadoresDeProceso(&info);
        if (error_ != 0) {
            Imprimir("\n\n\tOcurrió un error al cerrar los manejadores: %x", &error);
            fin_bar
            return 2;
        }
    } else if ((Datos & 0x00ff) != 0) {
        Uint_t arg = (Uint_t)Datos;
        Imprimir("\n\n\tError al esperar terminacion: %uint", &arg);
        fin_bar
        return 1;
    }

    Imprimir("\n\n========================================================================\n\n", NULL);

    return 0;
}

// gcc PruebaEjecutor.c ./Para_Windows/Procesos/LibProcesosWinI.c ./Para_Windows/Entrada_y_Salida/EntradaSalidaWinI.c -o PruebaEjecutor.exe
