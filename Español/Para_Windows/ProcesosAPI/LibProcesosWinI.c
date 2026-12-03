// LibProcesosWinI.c
#include <windows.h>
#include "LibProcesosWin.h"

typedef struct {
    Byte_t REG_CerrarManejador;
    U16 REG_CrearProceso;
    Byte_t REG_CerrarManejadoresDeProceso;
    Byte_t REG_TerminarProceso;
    U16 REG_EsperaDeTerminacion;
    struct {
        ADMIN_ERROR REG_CerrarManejador;
        ADMIN_ERROR REG_CrearProceso;
        ADMIN_ERROR REG_CerrarManejadoresDeProceso;
        ADMIN_ERROR REG_TerminarProceso;
        ADMIN_ERROR REG_EsperaDeTerminacion;
    } Campo_registros_os;
} REGISTROS_LibProcesos;

static REGISTROS_LibProcesos REGISTRO_DE_ERROR_OS_LibProcesos = {0};

static void ColocarDatosReg(
    void* PUNTERO__RETORNO,
    ADMIN_ERROR ERROR_OS,
    Byte_t FUNCION_ESPECIFICA
) {
    #define TipoDesref(tipo) (*((tipo*)PUNTERO__RETORNO))

    switch (FUNCION_ESPECIFICA) {
        case Especif_CerrarManejador:
            if (PUNTERO__RETORNO == NULL) {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_CerrarManejador = 0;
            } else {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_CerrarManejador = TipoDesref(Byte_t);
            }
            REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_CerrarManejador = ERROR_OS;
        break;

        case Especif_CrearProceso:
            if (PUNTERO__RETORNO == NULL) {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_CrearProceso = 0;
            } else {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_CrearProceso = TipoDesref(U16);
            }
            REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_CrearProceso = ERROR_OS;
        break;

        case Especif_CerrarManejadoresDeProceso:
            if (PUNTERO__RETORNO == NULL) {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_CerrarManejadoresDeProceso = 0;
            } else {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_CerrarManejadoresDeProceso = TipoDesref(Byte_t);
            }
            REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_CerrarManejadoresDeProceso = ERROR_OS;
        break;

        case Especif_TerminarProceso:
            if (PUNTERO__RETORNO == NULL) {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_TerminarProceso = 0;
            } else {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_TerminarProceso = TipoDesref(Byte_t);
            }
            REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_TerminarProceso = ERROR_OS;
        break;

        case Especif_EsperaDeTerminacion:
            if (PUNTERO__RETORNO == NULL) {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_EsperaDeTerminacion = 0;
            } else {
                REGISTRO_DE_ERROR_OS_LibProcesos.REG_EsperaDeTerminacion = TipoDesref(U16);
            }
            REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_EsperaDeTerminacion = ERROR_OS;
        break;
    }

    #undef TipoDesref
}

#define ColocarDatosRegAuto(x, y, z) {                    \
    Byte_t FUNCION_ESPECIFICA = (Byte_t)(z);              \
    ADMIN_ERROR ERROR_DEL_SISTEMA = (ADMIN_ERROR)(y);     \
    switch (FUNCION_ESPECIFICA) {                         \
\
        case Especif_CrearProceso:                        \
        case Especif_EsperaDeTerminacion: {               \
            U16 ERROR_FUNCION_16BIT = (U16)(x);           \
            ColocarDatosReg(                              \
                &ERROR_FUNCION_16BIT,                     \
                ERROR_DEL_SISTEMA,                        \
                FUNCION_ESPECIFICA                        \
            );                                            \
        } break;                                          \
\
        default: {                                        \
            Byte_t ERROR_FUNCION_8BIT = (Byte_t)(x);      \
            ColocarDatosReg(                              \
                &ERROR_FUNCION_8BIT,                      \
                ERROR_DEL_SISTEMA,                        \
                FUNCION_ESPECIFICA                        \
            );                                            \
        } break;                                          \
    }                                                     \
}


//IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII
//IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII
//IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII
//IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII
//IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII


REGISTROS_ERROR_LibProcesos ObtenerRegistrosLibProcesos(
    Byte_t FUNCION_ESPECIFICA
) {
    REGISTROS_ERROR_LibProcesos reg_acceder = {0};
    switch (FUNCION_ESPECIFICA) {
        case Especif_CerrarManejador:
            reg_acceder.ERROR_OS = REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_CerrarManejador;
            reg_acceder.Campo_reg_de_anchura_variable.REG_8_BIT = REGISTRO_DE_ERROR_OS_LibProcesos.REG_CerrarManejador;
        break;
        case Especif_CrearProceso:
            reg_acceder.ERROR_OS = REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_CrearProceso;
            reg_acceder.Campo_reg_de_anchura_variable.REG_16_BIT = REGISTRO_DE_ERROR_OS_LibProcesos.REG_CrearProceso;
        break;
        case Especif_CerrarManejadoresDeProceso:
            reg_acceder.ERROR_OS = REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_CerrarManejadoresDeProceso;
            reg_acceder.Campo_reg_de_anchura_variable.REG_8_BIT = REGISTRO_DE_ERROR_OS_LibProcesos.REG_CerrarManejadoresDeProceso;
        break;
        case Especif_TerminarProceso:
            reg_acceder.ERROR_OS = REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_TerminarProceso;
            reg_acceder.Campo_reg_de_anchura_variable.REG_8_BIT = REGISTRO_DE_ERROR_OS_LibProcesos.REG_TerminarProceso;
        break;
        case Especif_EsperaDeTerminacion:
            reg_acceder.ERROR_OS = REGISTRO_DE_ERROR_OS_LibProcesos.Campo_registros_os.REG_EsperaDeTerminacion;
            reg_acceder.Campo_reg_de_anchura_variable.REG_16_BIT = REGISTRO_DE_ERROR_OS_LibProcesos.REG_EsperaDeTerminacion;
        break;
    }

    return reg_acceder;
}


/*****************************************************************************************/
/*****************************************************************************************/


Byte_t CerrarManejador(
    MANEJADOR MANEJADOR_A_CERRAR
) {
    if (MANEJADOR_A_CERRAR == NULL || MANEJADOR_A_CERRAR == INVALID_HANDLE_VALUE) {
        ColocarDatosRegAuto(CerrarManejador_Error_Manejador_Invalido, 0, Especif_CerrarManejador);
        return CerrarManejador_Error_Manejador_Invalido;
    }

    WINBOOL exito = CloseHandle(MANEJADOR_A_CERRAR);
    if (exito == FALSE) {
        ColocarDatosRegAuto(CerrarManejador_Error_CloseHandle, GetLastError(), Especif_CerrarManejador);
        return CerrarManejador_Error_CloseHandle;
    }

    ColocarDatosReg(NULL, 0, Especif_CerrarManejador);
    return 0;
}


/*****************************************************************************************/
/*****************************************************************************************/


U16 CrearProceso(
    PARAMETROS_DEL_PROCESO*  PARAMETROS_ENTRADA,
    INFORMACION_DEL_PROCESO* INFORMACION_SALIDA
) {
    #define dParams         (*PARAMETROS_ENTRADA)
    #define dInformacion    (*INFORMACION_SALIDA)
    #define limpiar_recursos {\
        if (NUL_ARCH != NULL && NUL_ARCH != INVALID_HANDLE_VALUE) {\
            CloseHandle(NUL_ARCH); NUL_ARCH = NULL;\
        }\
        if (forz_error == Si && hErrorDuplicado != NULL) {\
            CloseHandle(hErrorDuplicado); hErrorDuplicado = NULL;\
        }\
        if (forz_input == Si && hInputDuplicado != NULL) {\
            CloseHandle(hInputDuplicado); hInputDuplicado = NULL;\
        }\
        if (forz_output == Si && hOutputDuplicado != NULL) {\
            CloseHandle(hOutputDuplicado); hOutputDuplicado = NULL;\
        }\
    }
    if (INFORMACION_SALIDA == NULL) {
        ColocarDatosRegAuto(CrearProceso_Error_Estructura_Informacion_NULL, 0, Especif_CrearProceso);
        return CrearProceso_Error_Estructura_Informacion_NULL;
    }

    dInformacion.PROCESO_ID = 0;
    dInformacion.HILO_ID = 0;
    dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO = NULL;
    dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO = NULL;

    if (PARAMETROS_ENTRADA == NULL) {
        ColocarDatosRegAuto(CrearProceso_Error_Estructura_Parametros_NULL, 0, Especif_CrearProceso);
        return CrearProceso_Error_Estructura_Parametros_NULL;
    }

    char* dir_ejecutable    = NULL;
    char* linea_de_comandos = NULL;
    char* nombre_de_ventana = NULL;
    
    // declaraciones propias:
    Bool_t CENTRAL__CONFIGURACION_ACTIVA = No;
    Bool_t pos_tam_predeterminado = No;
    Bool_t herencia_de_consola = No;
    Bool_t crear_ventana = No;
    Bool_t nombrar_ventana = No;
    Bool_t forz_error = No;
    Bool_t forz_input = No;
    Bool_t forz_output = No;
    Bool_t terminar = No;
    Byte_t flujo_heredar = 0;
    Byte_t flujo_forzado = 0;
    Bool_t Creacion_de_lista_de_herencias = No;
    U16 Info_de_retorno = 0;

    // declaraciones para windows:
    WINBOOL Heredar = FALSE;
    DWORD flags = 0;
    STARTUPINFOEXA informacion_1 = {0};
    PROCESS_INFORMATION info_proceso = {0};
    DWORD pos_y, pos_x, tam_y, tam_x;
        pos_y = 0;
        pos_x = 0;
        tam_y = 0;
        tam_x = 0;
    SECURITY_ATTRIBUTES atributos = {0};
    atributos.nLength = sizeof(SECURITY_ATTRIBUTES);
    atributos.bInheritHandle = TRUE;
    HANDLE hError, hInput, hOutput;
    HANDLE NUL_ARCH, hErrorDuplicado, hInputDuplicado, hOutputDuplicado;
    hError              = NULL;
    hOutput             = NULL;
    hInput              = NULL;
    NUL_ARCH            = NULL;
    hErrorDuplicado     = NULL;
    hInputDuplicado     = NULL;
    hOutputDuplicado    = NULL;
    HANDLE heap_proceso = NULL;
    LPPROC_THREAD_ATTRIBUTE_LIST PunteroLista = NULL;
    HANDLE LISTA_UNICA[3] = {0};
    HANDLE LISTA[3] = {0};
    SIZE_T LONGITUD_LISTA = 0;
    SIZE_T CantidadDeDistintos = 0;


    
    if (dParams._TEXTO_C__DIRECCION_DEL_EJECUTABLE_ == NULL) {
        ColocarDatosRegAuto(CrearProceso_Error_Direccion_NULL, 0, Especif_CrearProceso);
        return CrearProceso_Error_Direccion_NULL;
    } else
        dir_ejecutable = dParams._TEXTO_C__DIRECCION_DEL_EJECUTABLE_;
    
    if (dParams._PUNTERO_BUFFER_MODIFICABLE__LINEA_DE_COMANDOS_ != NULL)
        linea_de_comandos = dParams._PUNTERO_BUFFER_MODIFICABLE__LINEA_DE_COMANDOS_;
    
    // CONFIGURACIONES:
    ///////////////////
    ///////////////////
    ///////////////////
    CENTRAL__CONFIGURACION_ACTIVA =  dParams.ACTIVAR_CONFIGURACION;
    if (CENTRAL__CONFIGURACION_ACTIVA == Si) {
        
        if (dParams.Campo_configuracion.CREAR_VENTANA == Si) {
            crear_ventana = Si;
            if (dParams.Campo_configuracion.Campo_dimenciones_de_ventana.PREDETERMINADOS == Si) {
                pos_tam_predeterminado = Si;
            } else {
                pos_x = (DWORD)(dParams.Campo_configuracion.Campo_dimenciones_de_ventana._POS_EJE_X_);
                pos_y = (DWORD)(dParams.Campo_configuracion.Campo_dimenciones_de_ventana._POS_EJE_Y_);
                tam_x = (DWORD)(dParams.Campo_configuracion.Campo_dimenciones_de_ventana._TAM_EJE_X_);
                tam_y = (DWORD)(dParams.Campo_configuracion.Campo_dimenciones_de_ventana._TAM_EJE_Y_);
            }

            if (dParams.Campo_configuracion.NOMBRAR_VENTANA == Si) {
                if (dParams.Campo_configuracion._TEXTO_C__NOMBRE_DE_LA_VENTANA_ != NULL) {
                    nombre_de_ventana = dParams.Campo_configuracion._TEXTO_C__NOMBRE_DE_LA_VENTANA_;
                    nombrar_ventana = Si;
                } else
                    nombrar_ventana = No;
            } else
                nombrar_ventana = No;
            
        } else if (dParams.Campo_configuracion.PERMITIR_HERENCIA_DE_CONSOLA == Si) {
            if (dParams.Campo_configuracion.PERMITIR_HERENCIA_DE_CONSOLA == Si) {
                herencia_de_consola = Si;
                flujo_forzado = dParams.Campo_configuracion.Campo_herencias._BANDERAS__FORZAR_LA_HERENCIA_EN_;

                if (
                    ((flujo_forzado & FLUJO_OUTPUT) != 0 &&
                    (flujo_forzado & FLUJO_OUTPUT)  != FLUJO_OUTPUT)
                    ||
                    ((flujo_forzado & FLUJO_INPUT)  != 0 &&
                    (flujo_forzado & FLUJO_INPUT)   != FLUJO_INPUT)
                    ||
                    ((flujo_forzado & FLUJO_ERROR)  != 0 &&
                    (flujo_forzado & FLUJO_ERROR)   != FLUJO_ERROR)
                ) {
                    ColocarDatosRegAuto(CrearProceso_Error_Configuracion_Parametros_De_Flujos_Invalidos, 0, Especif_CrearProceso);
                    return CrearProceso_Error_Configuracion_Parametros_De_Flujos_Invalidos;
                }

                if (dParams.Campo_configuracion.Campo_herencias.HEREDAR_FLUJO_ERROR == Si) {
                    flujo_heredar |= FLUJO_ERROR;
                }
                if (dParams.Campo_configuracion.Campo_herencias.HEREDAR_FLUJO_INPUT == Si) {
                    flujo_heredar |= FLUJO_INPUT;
                }
                if (dParams.Campo_configuracion.Campo_herencias.HEREDAR_FLUJO_OUTPUT == Si) {
                    flujo_heredar |= FLUJO_OUTPUT;
                }

                if (dParams.Campo_configuracion.Campo_herencias.TERMINAR_SI_NO_ES_HEREDABLE_Y_NO_SE_FUERZA_HERENCIA == Si) {
                    terminar = Si;
                }
            }
        } else {
            CENTRAL__CONFIGURACION_ACTIVA = No;
        }
    }
    ///////////////////
    ///////////////////
    ///////////////////


    if (
        CENTRAL__CONFIGURACION_ACTIVA == Si && 
        herencia_de_consola == Si && 
        flujo_heredar != 0
    ) {
        NUL_ARCH = CreateFileA(
            "NUL",
            GENERIC_READ | GENERIC_WRITE,
            FILE_SHARE_READ | FILE_SHARE_WRITE,
            &atributos,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            NULL
        );
    
        if (NUL_ARCH == NULL || NUL_ARCH == INVALID_HANDLE_VALUE) {
            ColocarDatosRegAuto(CrearProceso_Error_CreateFileA_MANEJADOR_Invalido, GetLastError(), Especif_CrearProceso);
            return CrearProceso_Error_CreateFileA_MANEJADOR_Invalido;
        }
    }


    if (
        crear_ventana && 
        CENTRAL__CONFIGURACION_ACTIVA == Si
    ) {
        if (nombrar_ventana == Si)
            informacion_1.StartupInfo.lpTitle = nombre_de_ventana;
        
        if (pos_tam_predeterminado == No) {
            informacion_1.StartupInfo.dwFlags |= STARTF_USEPOSITION | STARTF_USESIZE;
            informacion_1.StartupInfo.dwX = pos_x;
            informacion_1.StartupInfo.dwY = pos_y;
            informacion_1.StartupInfo.dwXSize = tam_x;
            informacion_1.StartupInfo.dwYSize = tam_y;
        }
        Heredar = FALSE;
        flags |= CREATE_NEW_CONSOLE;
    } else if (
        herencia_de_consola == Si && 
        flujo_heredar != 0 && 
        CENTRAL__CONFIGURACION_ACTIVA == Si
    ) {
        informacion_1.StartupInfo.dwFlags |= STARTF_USESTDHANDLES;
        
        HANDLE PROCESO_ACTUAL = GetCurrentProcess();

        if (flujo_heredar&FLUJO_ERROR) {
            hError = GetStdHandle(STD_ERROR_HANDLE);

            if (hError == NULL || hError == INVALID_HANDLE_VALUE) {
                ColocarDatosRegAuto(CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr, GetLastError(), Especif_CrearProceso);
                CloseHandle(NUL_ARCH);
                return CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr;
            }

            DWORD InfoH = 0;
            if (GetHandleInformation(hError, &InfoH) == FALSE) {
                ColocarDatosRegAuto(CrearProceso_Error_GetHandleInformation_stdErr, GetLastError(), Especif_CrearProceso);
                CloseHandle(NUL_ARCH);
                return CrearProceso_Error_GetHandleInformation_stdErr;
            }

            if (!(InfoH & HANDLE_FLAG_INHERIT)) {
                if (
                    (flujo_forzado&FLUJO_ERROR)
                ) {

                    if (
                        DuplicateHandle(
                            PROCESO_ACTUAL,
                            hError,
                            PROCESO_ACTUAL,
                            &hErrorDuplicado,
                            0,
                            TRUE,
                            DUPLICATE_SAME_ACCESS
                        ) == FALSE
                    ) {
                        ColocarDatosRegAuto(CrearProceso_Error_DuplicateHandle_stdErr, GetLastError(), Especif_CrearProceso);
                        CloseHandle(NUL_ARCH);
                        return CrearProceso_Error_DuplicateHandle_stdErr;
                    }

                    hError = hErrorDuplicado;
                    forz_error = Si;
                } else {
                    hError = NUL_ARCH;
                    forz_error = No;

                    if (terminar) {
                        ColocarDatosRegAuto(CrearProceso_Error_stdErr_No_Heredable, 0, Especif_CrearProceso);
                        CloseHandle(NUL_ARCH);
                        return CrearProceso_Error_stdErr_No_Heredable;
                    } else {
                        Info_de_retorno |= INFO_CrearProceso__FLUJO_ERROR_NO_HEREDABLE;
                    }
                }
            } else {
                forz_error = No;
            }
            
            informacion_1.StartupInfo.hStdError = hError;
        } else {
            informacion_1.StartupInfo.hStdError = NUL_ARCH;
        }

        if (flujo_heredar&FLUJO_INPUT) {
            hInput = GetStdHandle(STD_INPUT_HANDLE);
            if (hInput == NULL || hInput == INVALID_HANDLE_VALUE) {
                ColocarDatosRegAuto(CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn, GetLastError(), Especif_CrearProceso);
                CloseHandle(NUL_ARCH);
                if (forz_error == Si) {
                    CloseHandle(hErrorDuplicado);
                }
                return CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn;
            }

            DWORD InfoH = 0;
            if (GetHandleInformation(hInput, &InfoH) == FALSE) {
                ColocarDatosRegAuto(CrearProceso_Error_GetHandleInformation_stdIn, GetLastError(), Especif_CrearProceso);
                CloseHandle(NUL_ARCH);
                if (forz_error == Si) {
                    CloseHandle(hErrorDuplicado);
                }
                return CrearProceso_Error_GetHandleInformation_stdIn;
            }

            if (!(InfoH & HANDLE_FLAG_INHERIT)) {
                if (
                    (flujo_forzado&FLUJO_INPUT)
                ) {
                    if (
                        DuplicateHandle(
                            PROCESO_ACTUAL,
                            hInput,
                            PROCESO_ACTUAL,
                            &hInputDuplicado,
                            0,
                            TRUE,
                            DUPLICATE_SAME_ACCESS
                        ) == FALSE
                    ) {
                        ColocarDatosRegAuto(CrearProceso_Error_DuplicateHandle_stdIn, GetLastError(), Especif_CrearProceso);
                        CloseHandle(NUL_ARCH);
                        if (forz_error == Si) {
                            CloseHandle(hErrorDuplicado);
                        }
                        return CrearProceso_Error_DuplicateHandle_stdIn;
                    }

                    hInput = hInputDuplicado;
                    forz_input = Si;
                } else {
                    hInput = NUL_ARCH;
                    forz_input = No;

                    if (terminar) {
                        ColocarDatosRegAuto(CrearProceso_Error_stdIn_No_Heredable, 0, Especif_CrearProceso);
                        CloseHandle(NUL_ARCH);
                        if (forz_error == Si) {
                            CloseHandle(hErrorDuplicado);
                        }
                        return CrearProceso_Error_stdIn_No_Heredable;
                    } else {
                        Info_de_retorno |= INFO_CrearProceso__FLUJO_INPUT_NO_HEREDABLE;
                    }
                }
            } else {
                forz_input = No;
            }
            
            informacion_1.StartupInfo.hStdInput = hInput;
        } else {
            informacion_1.StartupInfo.hStdInput = NUL_ARCH;
        }

        if (flujo_heredar & FLUJO_OUTPUT) {
            hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
            if (hOutput == NULL || hOutput == INVALID_HANDLE_VALUE) {
                ColocarDatosRegAuto(CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut, GetLastError(), Especif_CrearProceso);
                CloseHandle(NUL_ARCH);
                if ( forz_error == Si) {
                    CloseHandle(hErrorDuplicado);
                }
                if (forz_input == Si) {
                    CloseHandle(hInputDuplicado);
                }
                return CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut;
            }

            DWORD InfoH = 0;
            if (GetHandleInformation(hOutput, &InfoH) == FALSE) {
                ColocarDatosRegAuto(CrearProceso_Error_GetHandleInformation_stdOut, GetLastError(), Especif_CrearProceso);
                CloseHandle(NUL_ARCH);
                if (forz_error == Si) {
                    CloseHandle(hErrorDuplicado);
                }
                if (forz_input == Si) {
                    CloseHandle(hInputDuplicado);
                }
                return CrearProceso_Error_GetHandleInformation_stdOut;
            }

            if (!(InfoH & HANDLE_FLAG_INHERIT)) {
                if (
                    (flujo_forzado&FLUJO_OUTPUT)
                ) {
                    if (
                        DuplicateHandle(
                            PROCESO_ACTUAL,
                            hOutput,
                            PROCESO_ACTUAL,
                            &hOutputDuplicado,
                            0,
                            TRUE,
                            DUPLICATE_SAME_ACCESS
                        ) == FALSE
                    ) {
                        ColocarDatosRegAuto(CrearProceso_Error_DuplicateHandle_stdOut, GetLastError(), Especif_CrearProceso);
                        CloseHandle(NUL_ARCH);
                        if (forz_error == Si) {
                            CloseHandle(hErrorDuplicado);
                        }
                        if (forz_input == Si) {
                            CloseHandle(hInputDuplicado);
                        }
                        return CrearProceso_Error_DuplicateHandle_stdOut;
                    }

                    hOutput = hOutputDuplicado;
                    forz_output = Si;
                } else {
                    hOutput = NUL_ARCH;
                    forz_output = No;

                    if (terminar) {
                        ColocarDatosRegAuto(CrearProceso_Error_stdOut_No_Heredable, 0, Especif_CrearProceso);
                        CloseHandle(NUL_ARCH);
                        if (forz_error == Si) {
                            CloseHandle(hErrorDuplicado);
                        }
                        if (forz_input == Si) {
                            CloseHandle(hInputDuplicado);
                        }
                        return CrearProceso_Error_stdOut_No_Heredable;
                    } else {
                        Info_de_retorno |= INFO_CrearProceso__FLUJO_OUTPUT_NO_HEREDABLE;
                    }
                }
            } else {
                forz_output = No;
            }
            
            informacion_1.StartupInfo.hStdOutput = hOutput;
        } else {
            informacion_1.StartupInfo.hStdOutput = NUL_ARCH;
        }
        Heredar = TRUE;
        flags |= EXTENDED_STARTUPINFO_PRESENT;
        
        LISTA[0] = informacion_1.StartupInfo.hStdError;
        LISTA[1] = informacion_1.StartupInfo.hStdInput;
        LISTA[2] = informacion_1.StartupInfo.hStdOutput;

        for (Byte_t i = 0; i < 3; i++) {
            Bool_t NoRepetido = Si;

            for (Byte_t i_2 = 0; i_2 < CantidadDeDistintos; i_2++) {
                if (LISTA[i] == LISTA_UNICA[i_2]) {
                    NoRepetido = No;
                    break;
                }
            }

            if (NoRepetido) {
                LISTA_UNICA[CantidadDeDistintos] = LISTA[i];
                CantidadDeDistintos++;
            }
        }

        if (
            InitializeProcThreadAttributeList(
                NULL,
                1,
                0,
                &LONGITUD_LISTA
            ) == TRUE
        ) {
            ColocarDatosRegAuto(CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1, 0, Especif_CrearProceso);
            limpiar_recursos
            return CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1;
        }
        ADMIN_ERROR error_intencional = (ADMIN_ERROR)GetLastError();
        if (error_intencional != ERROR_INSUFFICIENT_BUFFER) {
            ColocarDatosRegAuto(CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2, error_intencional, Especif_CrearProceso);
            limpiar_recursos
            return CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2;
        }
        if (LONGITUD_LISTA == 0) {
            ColocarDatosRegAuto(CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3, 0, Especif_CrearProceso);
            limpiar_recursos
            return CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3;
        }

        heap_proceso = GetProcessHeap();

        if (heap_proceso == NULL) {
            ColocarDatosRegAuto(CrearProceso_Error_GetProcessHeap, GetLastError(), Especif_CrearProceso);
            limpiar_recursos
            return CrearProceso_Error_GetProcessHeap;
        }

        PunteroLista = (LPPROC_THREAD_ATTRIBUTE_LIST)HeapAlloc(heap_proceso, 0, LONGITUD_LISTA);

        if (PunteroLista == NULL) {
            ColocarDatosRegAuto(CrearProceso_Error_HeapAlloc, 0, Especif_CrearProceso);
            limpiar_recursos
            return CrearProceso_Error_HeapAlloc;
        }

        informacion_1.lpAttributeList = PunteroLista;

        if (
            InitializeProcThreadAttributeList(
                PunteroLista, 
                1, 
                0, 
                &LONGITUD_LISTA
            ) == FALSE
        ) {
            ColocarDatosRegAuto(CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4, GetLastError(), Especif_CrearProceso);
            limpiar_recursos
            HeapFree(heap_proceso, 0, PunteroLista);
            return CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4;
        }

        if (
            UpdateProcThreadAttribute(
                PunteroLista,
                0,
                PROC_THREAD_ATTRIBUTE_HANDLE_LIST,
                LISTA_UNICA,
                CantidadDeDistintos * sizeof(LISTA_UNICA[0]),
                NULL,
                NULL
            ) == FALSE
        ) {
            ColocarDatosRegAuto(CrearProceso_Error_UpdateProcThreadAttribute, GetLastError(), Especif_CrearProceso);
            DeleteProcThreadAttributeList(PunteroLista);
            HeapFree(heap_proceso, 0, PunteroLista);
            limpiar_recursos
            return CrearProceso_Error_UpdateProcThreadAttribute;
        }

        Creacion_de_lista_de_herencias = Si;
    } else {
        informacion_1.StartupInfo.dwFlags = 0;
        Heredar = FALSE;
        flags = 0;
    }

    if (flags & EXTENDED_STARTUPINFO_PRESENT) {
        informacion_1.StartupInfo.cb = sizeof(STARTUPINFOEXA);
    } else {
        informacion_1.StartupInfo.cb = sizeof(STARTUPINFOA);
    }


    WINBOOL exito = CreateProcessA(
        dir_ejecutable,
        linea_de_comandos,
        NULL,
        NULL,
        Heredar,
        flags,
        NULL,
        NULL,
        &informacion_1.StartupInfo,
        &info_proceso
    );

    if (exito == FALSE) {
        if (Info_de_retorno != 0) {
            ColocarDatosRegAuto((CrearProceso_Error_CreateProcessA | Info_de_retorno), GetLastError(), Especif_CrearProceso);
        } else {
            ColocarDatosRegAuto(CrearProceso_Error_CreateProcessA, GetLastError(), Especif_CrearProceso);
        }
    }

    if (Creacion_de_lista_de_herencias == Si) {
        DeleteProcThreadAttributeList(PunteroLista);
        HeapFree(heap_proceso, 0, PunteroLista);
    }

    if (
        CENTRAL__CONFIGURACION_ACTIVA == Si && 
        herencia_de_consola == Si && 
        flujo_heredar != 0
    ) limpiar_recursos

    if (exito == FALSE) {
        dInformacion.PROCESO_ID = 0;
        dInformacion.HILO_ID = 0;
        dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO = NULL;
        dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO = NULL;
        if (Info_de_retorno != 0) {
            return CrearProceso_Error_CreateProcessA | Info_de_retorno;
        }
        return CrearProceso_Error_CreateProcessA;
    } else {
        dInformacion.PROCESO_ID = info_proceso.dwProcessId; 
        dInformacion.HILO_ID    = info_proceso.dwThreadId;
        dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO = info_proceso.hProcess;
        dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO    = info_proceso.hThread;
        if (Info_de_retorno != 0) {
            ColocarDatosRegAuto(Info_de_retorno, 0, Especif_CrearProceso);
            return Info_de_retorno;
        }
        ColocarDatosReg(NULL, 0, Especif_CrearProceso);
        return 0;
    }

    #undef dParams
    #undef dInformacion
    #undef limpiar_recursos
}


/*****************************************************************************************/
/*****************************************************************************************/


Byte_t CerrarManejadoresDeProceso(
    INFORMACION_DEL_PROCESO* INFO_DEL_PROCESO
) {
    #define dInformacion    (*INFO_DEL_PROCESO)
    if (INFO_DEL_PROCESO == NULL) {
        ColocarDatosRegAuto(CerrarManejadoresDeProceso_Error_Estructura_Informacion_NULL, 0, Especif_CerrarManejadoresDeProceso);
        return CerrarManejadoresDeProceso_Error_Estructura_Informacion_NULL;
    }


    WINBOOL error = FALSE;
    if (dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO != NULL && dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO != INVALID_HANDLE_VALUE) {
        error = CloseHandle(dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO);
        if (error == FALSE) {
            ColocarDatosRegAuto(CerrarManejadoresDeProceso_Error_CloseHandle_Hilo, GetLastError(), Especif_CerrarManejadoresDeProceso);
            return CerrarManejadoresDeProceso_Error_CloseHandle_Hilo;
        }
        dInformacion.Campo_manejadores.MANEJADOR_DEL_HILO = NULL;
    }

    if (dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO != NULL && dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO != INVALID_HANDLE_VALUE) {
        error = CloseHandle(dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO);
        if (error == FALSE) {
            ColocarDatosRegAuto(CerrarManejadoresDeProceso_Error_CloseHandle_Proceso, GetLastError(), Especif_CerrarManejadoresDeProceso);
            return CerrarManejadoresDeProceso_Error_CloseHandle_Proceso;
        }
        dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO = NULL;
    }


    #undef dInformacion
    ColocarDatosReg(NULL, 0, Especif_CerrarManejadoresDeProceso);
    return 0;
}


/*****************************************************************************************/
/*****************************************************************************************/


Byte_t TerminarProceso(
    INFORMACION_DEL_PROCESO* INFO_DEL_PROCESO,
    Uint_t COLOCAR_CODIGO_DE_RETORNO,
    Bool_t ESPERAR_A_QUE_TERMINE,
    Bool_t CERRAR_MANEJADORES_DEL_PROCESO
) {
    #define dInformacion (*INFO_DEL_PROCESO)

    if (INFO_DEL_PROCESO == NULL) {
        ColocarDatosRegAuto(TerminarProceso_Error_Parametro_Estructura_Null, 0, Especif_TerminarProceso);
        return TerminarProceso_Error_Parametro_Estructura_Null;
    }

    if (!TerminateProcess(
        dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO,
        COLOCAR_CODIGO_DE_RETORNO
    )) {
        ColocarDatosRegAuto(TerminarProceso_Error_TerminateProcess, GetLastError(), Especif_TerminarProceso);
        return TerminarProceso_Error_TerminateProcess;
    }

    if (ESPERAR_A_QUE_TERMINE == Si) {
        DWORD CodigoRet = WaitForSingleObject(
            dInformacion.Campo_manejadores.MANEJADOR_DEL_PROCESO,
            INFINITE
        );

        if (CodigoRet == WAIT_FAILED) {
            ColocarDatosRegAuto(TerminarProceso_Error_WaitForSingleObject, GetLastError(), Especif_TerminarProceso);
            return TerminarProceso_Error_WaitForSingleObject;
        }

        if (CodigoRet == WAIT_OBJECT_0) {
            if (CERRAR_MANEJADORES_DEL_PROCESO == Si) {
                Byte_t error = CerrarManejadoresDeProceso(
                    INFO_DEL_PROCESO
                );
                if (error != 0) {
                    ColocarDatosRegAuto(TerminarProceso_Error_CerrarManejadorDeProceso, 0, Especif_TerminarProceso);
                    return TerminarProceso_Error_CerrarManejadorDeProceso;
                }
            }
        } else {
            ColocarDatosRegAuto(TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente, 0, Especif_TerminarProceso);
            return TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente;
        }
    }

    #undef dInformacion
    ColocarDatosReg(NULL, 0, Especif_TerminarProceso);
    return 0;
}


/*****************************************************************************************/
/*****************************************************************************************/

U16 EsperaDeTerminacion (
    INFORMACION_DEL_PROCESO* INFO_DEL_PROCESO,
    U32 TIEMPO_DE_ESPERA__MILLISEGUNDOS,
    U32* RETORNO_DEL_PROCESO_TERMINADO
) {
    #define desInfo (*INFO_DEL_PROCESO)

    if (INFO_DEL_PROCESO == NULL) {
        ColocarDatosRegAuto(EsperaDeTerminacion_Error_Parametro_Estructura_NULL, 0, Especif_EsperaDeTerminacion);
        return EsperaDeTerminacion_Error_Parametro_Estructura_NULL;
    }

    DWORD Espera = 0;
    if (INFINITAMENTE == TIEMPO_DE_ESPERA__MILLISEGUNDOS) {
        Espera = INFINITE;
    } else {
        Espera = (DWORD)TIEMPO_DE_ESPERA__MILLISEGUNDOS;
    }

    DWORD Codigo = WaitForSingleObject(
        desInfo.Campo_manejadores.MANEJADOR_DEL_PROCESO, 
        Espera
    );

    if (Codigo == WAIT_OBJECT_0) {
        
        if (RETORNO_DEL_PROCESO_TERMINADO != NULL) {
            DWORD CodSalida = 0;
            if (
                GetExitCodeProcess(
                    desInfo.Campo_manejadores.MANEJADOR_DEL_PROCESO, 
                    &CodSalida
                ) == FALSE
            ) {
                ColocarDatosRegAuto((EsperaDeTerminacion_Error_GetExitCodeProcess | INFO_EsperaDeTerminacion__PROCESO_TERMINADO), GetLastError(), Especif_EsperaDeTerminacion);
                return EsperaDeTerminacion_Error_GetExitCodeProcess | INFO_EsperaDeTerminacion__PROCESO_TERMINADO;
            }

            *RETORNO_DEL_PROCESO_TERMINADO = (U32)CodSalida;
        }

        ColocarDatosRegAuto(INFO_EsperaDeTerminacion__PROCESO_TERMINADO, 0, Especif_EsperaDeTerminacion);
        return INFO_EsperaDeTerminacion__PROCESO_TERMINADO;

    } else if (Codigo == WAIT_TIMEOUT) {
        ColocarDatosRegAuto(INFO_EsperaDeTerminacion__TIEMPO_AGOTADO, 0, Especif_EsperaDeTerminacion);
        return INFO_EsperaDeTerminacion__TIEMPO_AGOTADO;
    } else if (Codigo == WAIT_FAILED) {
        ColocarDatosRegAuto(EsperaDeTerminacion_Error_WaitForSingleObject, GetLastError(), Especif_EsperaDeTerminacion);
        return EsperaDeTerminacion_Error_WaitForSingleObject;
    }
    
    ColocarDatosRegAuto(EsperaDeTerminacion_Error_WaitForSingleObject_Codigo_Desconocido, 0, Especif_EsperaDeTerminacion);
    return EsperaDeTerminacion_Error_WaitForSingleObject_Codigo_Desconocido;
}
