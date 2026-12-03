// LibProcesosWin.h
#ifndef LIB_PROCESOS_WIN_H
    #define LIB_PROCESOS_WIN_H "NumCab: 9"

    #include "../DefErrorAPI.h"
    #include "../../DefGeneral.h"

    #define TODAS_LAS_CONSOLAS (CONSOLA_ERROR | CONSOLA_INPUT | CONSOLA_OUTPUT)
    #define INFINITAMENTE ((U32)(0xffffffff))

    #define INFO_EsperaDeTerminacion__PROCESO_TERMINADO             0x0100
    #define INFO_EsperaDeTerminacion__TIEMPO_AGOTADO                0x0200
    #define INFO_EsperaDeTerminacion__ABANDONO_SIN_LIBERAR_MUTEX    0x0300

    #define INFO_CrearProceso__FLUJO_ERROR_NO_HEREDABLE  0x0100
    #define INFO_CrearProceso__FLUJO_INPUT_NO_HEREDABLE  0x0200
    #define INFO_CrearProceso__FLUJO_OUTPUT_NO_HEREDABLE 0x0400

    #define NublarInfo16(retorno)  (retorno & 0x00ff)
    #define NublarError16(retorno) (retorno & 0xff00)

    //====================================================================
    // estructuras y definiciones de tipos:


    typedef void* MANEJADOR;


    //--------------------------------------------------|


    typedef struct {
        char* _TEXTP_C__DIRECCION_DEL_EJECUTABLE_;
        char* _PUNTERO_BUFFER_MODIFICABLE__LINEA_DE_COMANDOS_;
        Bool_t ACTIVAR_CONFIGURACION;
        struct {
            Bool_t CREAR_VENTANA;
            struct {
                Bool_t PREDETERMINADOS;
                U32 _POS_EJE_Y_;
                U32 _POS_EJE_X_;
                U32 _TAM_EJE_Y_;
                U32 _TAM_EJE_X_;
            } Campo_dimenciones_de_ventana;
            Bool_t NOMBRAR_VENTANA;
            char* _TEXTO_C__NOMBRE_DE_LA_VENTANA_;
            Bool_t PERMITIR_HERENCIA_DE_CONSOLA;
            struct {
                Bool_t HEREDAR_FLUJO_OUTPUT;
                Bool_t HEREDAR_FLUJO_ERROR;
                Bool_t HEREDAR_FLUJO_INPUT;
                Byte_t _BANDERAS__FORZAR_LA_HERENCIA_EN_;
                Bool_t TERMINAR_SI_NO_ES_HEREDABLE_Y_NO_SE_FUERZA_HERENCIA;
            } Campo_herencias;
        } Campo_configuracion;
    } PARAMETROS_DEL_PROCESO;


    //--------------------------------------------------|


    typedef struct {
        struct { // no es necesario que lo vea el programador
            MANEJADOR MANEJADOR_DEL_PROCESO;
            MANEJADOR MANEJADOR_DEL_HILO;
        } Campo_manejadores;
        U32 PROCESO_ID;
        U32 HILO_ID;
    } INFORMACION_DEL_PROCESO;

    
    //--------------------------------------------------|


    typedef struct {
        struct {
            Byte_t REG_8_BIT;
            Byte_t REG_16_BIT;
        } Campo_reg_de_anchura_variable;
        ADMIN_ERROR ERROR_OS;
    } REGISTROS_ERROR_LibProcesos;



    //====================================================================


    REGISTROS_ERROR_LibProcesos ObtenerRegistrosLibProcesos(
        Byte_t FUNCION_ESPECIFICA
    );
    //====================================================================
    Byte_t CerrarManejador(
        MANEJADOR _MANEJADOR_A_CERRAR_
    );
    //====================================================================
    U16 CrearProceso(
        PARAMETROS_DEL_PROCESO*  _PARAMETROS_ENTRADA_,
        INFORMACION_DEL_PROCESO* _INFORMACION_SALIDA_
    );
    //====================================================================
    Byte_t CerrarManejadoresDeProceso(
        INFORMACION_DEL_PROCESO* INFO_DEL_PROCESO
    );
    //====================================================================
    Byte_t TerminarProceso(
        INFORMACION_DEL_PROCESO* INFO_DEL_PROCESO,
        Uint_t CODIGO_DE_RETORNO,
        Bool_t CERRAR_MANEJADORES_DEL_PROCESO
    );
    //====================================================================
    U16 EsperaDeTerminacion(
        INFORMACION_DEL_PROCESO* INFO_DEL_PROCESO,
        U32 TIEMPO_DE_ESPERA__MILLISEGUNDOS,
        U32* RETORNO_DEL_PROCESO_TERMINADO
    );

#endif
