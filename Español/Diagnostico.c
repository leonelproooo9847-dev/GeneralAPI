#include <stdio.h>
#include <string.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>
#include "Para_Windows/EntradaSalidaAPI/EntradaSalidaWin.h"
#include "FuncGeneralAPI/FuncGeneral.h"

#define LONGITUD_GNRAL 1024

U8 ProcesoEXE(
    char* dir_exe,
    char* comando
);
void ImprimirExcepcion(
    DWORD __EXCEPCION__
);
void Enter();

char *PUNTERO_ENTORNO = NULL;
DWORD LONGITUD_PEDIDO = 100+LONGITUD_GNRAL;


int main(
    int argc,
    char **argv
) {

    char ejecutable[LONGITUD_GNRAL] = {0};
    char linea_de_comando[LONGITUD_GNRAL] = {0};
    Bool_t usar_linea_de_comando = No;

    if (argc == 1) {
        ENTRADA_PARAMs parametros = {0};

        char opcion[3] = {0};

        while (1) {
            LimpiarBuffer(opcion, sizeof(opcion));
            LimpiarBuffer((Byte_t*)&parametros, sizeof(ENTRADA_PARAMs));
            
            parametros._PUNTERO_BUFFER_DE_ENTRADA_ = opcion;
            parametros._LONGITUD_DEL_BUFFER_ = sizeof(opcion);
            parametros._PERMITIR_CONFIGURACION_ = Si;
            parametros.
                Campo_Configuracion.
                    MOSTRAR_INDICADOR_DE_LONGITUD_USADA = Si;
            parametros.
                Campo_Configuracion.
                    MOSTRAR_PROMPT_DE_ENTRADA = Si;
            parametros.
                Campo_Configuracion.
                    _PROMPT_DE_ENTRADA_TEXTO_C_ = "|> ";
            parametros.
                Campo_Configuracion.
                    Campo_Avanzados.
                        USAR_METODO_DE_SALIDA_CON_TECLA_ESPECIAL = Si;
            parametros.
                Campo_Configuracion.
                    Campo_Avanzados.
                        _TECLA_ESPECIAL_DE_SALIDA_ = TECLA_ESCAPE;
            parametros.
                Campo_Configuracion.
                    Campo_Avanzados.
                        INDICAR_METODO_DE_SALIDA_AL_USUARIO = Si;
            parametros.
                Campo_Configuracion.
                    Campo_Avanzados.
                        MOSTRAR_LISTA_DE_MENSAJES_ANTES_DE_LA_ENTRADA = Si;
            parametros.
                Campo_Configuracion.
                    Campo_Avanzados.
                        _LISTA_DE_MENSAJES_ = "================MENU================\n\0\t[1] Ejecutar.\n\0\t[2] Ejecutable.\n\0\t[3] Linea de comandos.\n\0\0";
            parametros.
                Campo_Configuracion.
                    Campo_Avanzados.
                        _LONGITUD_DE_LA_LISTA_ = sizeof("================MENU================\n\0\t[1] Ejecutar.\n\0\t[2] Ejecutable.\n\0\t[3] Linea de comandos.\n\0\0");

            Byte_t error = Entrada(&parametros);
            if (error != 0) {
                if (error == Entrada_ErrorNOFATAL_Salida_Por_Tecla_Especial) {
                    return 0;
                }
                Imprimir("\n!! Error de entrada de opciones: %x\n", &error);
                Enter();
                return 10;
            }

            
            if (NublarError16(CompararBuffers(opcion, "1", sizeof(opcion), 2, No)) == INFO_CompararBuffers__NoDiferencia) {
                break;
            } else if (NublarError16(CompararBuffers(opcion, "2", sizeof(opcion), 2, No)) == INFO_CompararBuffers__NoDiferencia) {
                LimpiarBuffer((Byte_t*)&parametros, sizeof(ENTRADA_PARAMs));
                LimpiarBuffer(ejecutable, LONGITUD_GNRAL);
                parametros._PUNTERO_BUFFER_DE_ENTRADA_ = ejecutable;
                parametros._LONGITUD_DEL_BUFFER_ = LONGITUD_GNRAL;
                parametros._PERMITIR_CONFIGURACION_ = Si;
                parametros.Campo_Configuracion.MOSTRAR_INDICADOR_DE_LONGITUD_USADA = Si;
                parametros.Campo_Configuracion.MOSTRAR_PROMPT_DE_ENTRADA = Si;
                parametros.Campo_Configuracion._PROMPT_DE_ENTRADA_TEXTO_C_ = "[Nombre del ejecutable]: ";

                Byte_t error = Entrada(&parametros);
                if (error != 0) {
                    Imprimir("\n!! Error de entrada: %x\n", &error);
                    Enter();
                    return 11;
                }
            } else if (NublarError16(CompararBuffers(opcion, "3", sizeof(opcion), 2, No)) == INFO_CompararBuffers__NoDiferencia) {
                LimpiarBuffer((Byte_t*)&parametros, sizeof(ENTRADA_PARAMs));
                LimpiarBuffer(linea_de_comando, LONGITUD_GNRAL);
                parametros._PUNTERO_BUFFER_DE_ENTRADA_ = linea_de_comando;
                parametros._LONGITUD_DEL_BUFFER_ = LONGITUD_GNRAL;
                parametros._PERMITIR_CONFIGURACION_ = Si;
                parametros.Campo_Configuracion.MOSTRAR_INDICADOR_DE_LONGITUD_USADA = Si;
                parametros.Campo_Configuracion.MOSTRAR_PROMPT_DE_ENTRADA = Si;
                parametros.Campo_Configuracion._PROMPT_DE_ENTRADA_TEXTO_C_ = "[Linea de comandos]: ";

                Byte_t error = Entrada(&parametros);
                if (error != 0) {
                    Imprimir("\n!! Error de entrada: %x\n", &error);
                    Enter();
                    return 12;
                }
                usar_linea_de_comando = Si;
            } else {
                Imprimir("\nVuelva a intentarlo\n", NULL);
                Enter();
            }
            
        }
    } else {
        size_t longitud_del_arg = strlen(argv[1]);

        if (longitud_del_arg > LONGITUD_GNRAL) {
            Imprimir("\n!! El argumento tiene una tamaño mayor a 1024 byte.\n", NULL);
            Enter();
            return 1;
        } else {
            CopiarBuffers(argv[1], ejecutable, longitud_del_arg, LONGITUD_GNRAL, No);
        }
    }

    {
        DWORD longitud_r = 0;
        while (1) {
            Imprimir("\n# Sacando directorio actual...\n", NULL);
            PUNTERO_ENTORNO = (char*)malloc(LONGITUD_PEDIDO);

            if (PUNTERO_ENTORNO == NULL) {
                Imprimir("\n!! Ha ocurrido un error al intentar pedir más memoria.\n", NULL);
                Enter();
                return 2;
            }

            longitud_r = GetCurrentDirectoryA(LONGITUD_PEDIDO, PUNTERO_ENTORNO);

            if (longitud_r == 0) {
                DWORD error = GetLastError();
                free(PUNTERO_ENTORNO);
                Imprimir("\n!! Ha ocurrido un error al obtener el entorno actual del ejecutable: %uint\n", &error);
                Enter();
                return 3;
            } else if (longitud_r > LONGITUD_PEDIDO) {
                LONGITUD_PEDIDO = longitud_r + LONGITUD_GNRAL;
                free(PUNTERO_ENTORNO);
                Imprimir("\n! se pidió más memoria para almacenar el directorio.\n", NULL);
                continue;
            }
            break;

        }
    }

    strcat_s(PUNTERO_ENTORNO, LONGITUD_PEDIDO, "\\");

    Imprimir("\n# Ejecutable: %s\n", ejecutable);
    errno_t error = strcat_s(PUNTERO_ENTORNO, LONGITUD_PEDIDO, ejecutable);

    if (error == EINVAL) {
        Imprimir("\n!! Error al concatenar las direcciones: EINVAL\n", NULL);
        Enter();
        free(PUNTERO_ENTORNO);
        return 20;
    } else if (error == ERANGE) {
        Imprimir("\n!! Error al concatenar las direcciones: ERANGE\n", NULL);
        Enter();
        free(PUNTERO_ENTORNO);
        return 21;
    }

    Imprimir("\n# concatenado: %s\n", PUNTERO_ENTORNO);
    Enter();

    /* ... crear proceso ... */

    free(PUNTERO_ENTORNO);

    return 0;
}







void Enter(void) {
    EVENTO_TECLA tecla = {0};
    Imprimir("[Presione Enter]", NULL);
    CapturarTeclaUTF8(&tecla);
}

U8 ProcesoEXE(
    char *dir_exe,
    char *comando
) {
    Byte_t retorno = 0;
   
    WINBOOL proceso_exe;
    DEBUG_EVENT __EVENTOS__ = {0};

    PROCESS_INFORMATION datos_del_proceso = {0};
    STARTUPINFOA info = {0};
    info.cb = sizeof(info);

   
    proceso_exe = CreateProcessA(
        dir_exe,
        comando,
        NULL,
        NULL,
        FALSE,
        (DEBUG_ONLY_THIS_PROCESS),
        NULL,
        NULL,
        &info,
        &datos_del_proceso
    );

    
}


void ImprimirExcepcion(
    DWORD __EXCEPCION__
) {
    switch (__EXCEPCION__)
    {
    case EXCEPTION_ACCESS_VIOLATION:
        printf("EXCEPTION_ACCESS_VIOLATION (Violacion por acceso invalido en memoria)");
        break;

    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED:
        printf("EXCEPTION_ARRAY_BOUNDS_EXCEEDED (Acceso fuera de los limites de un array)");
        break;

    case EXCEPTION_BREAKPOINT:
        printf("EXCEPTION_BREAKPOINT (Punto de interrupcion)");
        break;

    case EXCEPTION_DATATYPE_MISALIGNMENT:
        printf("EXCEPTION_DATATYPE_MISALIGNMENT (Acceso desalineado a datos)");
        break;

    case EXCEPTION_FLT_DENORMAL_OPERAND:
        printf("EXCEPTION_FLT_DENORMAL_OPERAND (Operando denormalizado en una operacion de punto flotante)");
        break;

    case EXCEPTION_FLT_DIVIDE_BY_ZERO:
        printf("EXCEPTION_FLT_DIVIDE_BY_ZERO (Division de punto flotante por cero)");
        break;

    case EXCEPTION_FLT_INEXACT_RESULT:
        printf("EXCEPTION_FLT_INEXACT_RESULT (Resultado inexacto de punto flotante)");
        break;

    case EXCEPTION_FLT_INVALID_OPERATION:
        printf("EXCEPTION_FLT_INVALID_OPERATION (Operacion invalida de punto flotante)");
        break;

    case EXCEPTION_FLT_OVERFLOW:
        printf("EXCEPTION_FLT_OVERFLOW (Desbordamiento de punto flotante)");
        break;

    case EXCEPTION_FLT_STACK_CHECK:
        printf("EXCEPTION_FLT_STACK_CHECK (Desbordamiento o corrupcion de la pila de punto flotante)");
        break;

    case EXCEPTION_FLT_UNDERFLOW:
        printf("EXCEPTION_FLT_UNDERFLOW (Subdesbordamiento de punto flotante)");
        break;

    case EXCEPTION_ILLEGAL_INSTRUCTION:
        printf("EXCEPTION_ILLEGAL_INSTRUCTION (Instruccion ilegal)");
        break;

    case EXCEPTION_IN_PAGE_ERROR:
        printf("EXCEPTION_IN_PAGE_ERROR (Error al cargar una pagina de memoria)");
        break;

    case EXCEPTION_INT_DIVIDE_BY_ZERO:
        printf("EXCEPTION_INT_DIVIDE_BY_ZERO (Division entera por cero)");
        break;

    case EXCEPTION_INT_OVERFLOW:
        printf("EXCEPTION_INT_OVERFLOW (Desbordamiento de una operacion entera)");
        break;

    case EXCEPTION_INVALID_DISPOSITION:
        printf("EXCEPTION_INVALID_DISPOSITION (Disposicion de excepcion invalida)");
        break;

    case EXCEPTION_NONCONTINUABLE_EXCEPTION:
        printf("EXCEPTION_NONCONTINUABLE_EXCEPTION (Excepcion no continuable)");
        break;

    case EXCEPTION_PRIV_INSTRUCTION:
        printf("EXCEPTION_PRIV_INSTRUCTION (Instruccion privilegiada)");
        break;

    case EXCEPTION_SINGLE_STEP:
        printf("EXCEPTION_SINGLE_STEP (Ejecucion paso a paso)");
        break;

    case EXCEPTION_STACK_OVERFLOW:
        printf("EXCEPTION_STACK_OVERFLOW (Desbordamiento de la pila)");
        break;
    
    case DBG_CONTROL_C:
        printf("DBG_CONTROL_C (se precionó Ctrl + C durante su ejecución)");
        break;

    default:
        printf("Excepcion desconocida");
        break;
    }
}
