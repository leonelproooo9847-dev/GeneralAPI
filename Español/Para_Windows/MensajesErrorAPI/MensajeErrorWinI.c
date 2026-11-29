// MensajeErrorWinI.c

#include "MensajeErrorWin.h"
#include "MensajesFuncion.h"
#include <windows.h>

static void escribirErr(
    const char* _texto_,
    DWORD cantidad
) {
    if (_texto_ == NULL)
        return;
    
    HANDLE consola = GetStdHandle(STD_ERROR_HANDLE);
    if (
        consola == INVALID_HANDLE_VALUE ||
        consola == NULL
    ) return;

    WriteFile(
        consola,
        (void*)_texto_,
        cantidad,
        NULL,
        NULL
    );

    return;
}

static void imprimirErr (
    const char* _texto_,
    void* ptr_arg_o_NULL
) {
    DWORD cantidad = 0;

    while (_texto_[cantidad] != 0x00)
        cantidad++;
    
    DWORD i = 0;

    while (i < cantidad) {
        char C = _texto_[i];

        if (C == '%') {
            if (ptr_arg_o_NULL == NULL)
                escribirErr("%", 1);
            else {
                Byte_t i_ = 11;
                Uint_t num = *((Uint_t*)(ptr_arg_o_NULL));
                char num_txt[12] = {0};
                
                do {
                    num_txt[i_] = '0'+(num%10);

                    num /= 10;

                    i_--;
                } while (num != 0);

                while (i_ < 11) {
                    i_++;
                    escribirErr((const char*)&(num_txt[i]), 1);
                }
            }
        } else {
            escribirErr((const char*)(&C), 1);
        }

        i++;
    }

    return;
}

#define Imperr(txt) escribirErr(txt, ((DWORD)(sizeof(txt)-1)))

void ImprimirMensajeDeError(
    void*  PUNTERO_DE_RETORNO_O_DE_CODIGO_DE_ERROR,
    Byte_t FUNCION_ESPECIFICA_DEL_ERROR
) {
    #define ptrRet  (PUNTERO_DE_RETORNO_O_DE_CODIGO_DE_ERROR)
    #define ptrRetDes(TIPO_DESREFERENCIA)   (*((TIPO_DESREFERENCIA*)(PUNTERO_DE_RETORNO_O_DE_CODIGO_DE_ERROR)))
    #define Especif_Funcion (FUNCION_ESPECIFICA_DEL_ERROR)

    Imperr("Error : ");

    if (FUNCION_ESPECIFICA_DEL_ERROR == 0) {
        imprimirErr(
            "NO_ESPECIFICO : NO_DATOS : %",
            PUNTERO_DE_RETORNO_O_DE_CODIGO_DE_ERROR
        );
    } else {
        switch (Especif_Funcion) {

            //==============================================================
            // SacarDirectorioActual
            //==============================================================
            case Especif_SacarDirectorioActual:
                switch (ptrRetDes(Byte_t)) {

                    case SacarDirectorioActual_Error_Punteros_NULLs:
                        Imperr(MJ_Func1_Err1);
                    break;

                    case SacarDirectorioActual_Error_Longitud_Corta:
                        Imperr(MJ_Func1_Err2);
                    break;
                }
            break;

            //==============================================================
            // LimpiarBuffer
            //==============================================================
            case Especif_LimpiarBuffer:
                switch (ptrRetDes(Byte_t)) {

                    case LimpiarBuffer_Error_Puntero_NULL:
                        Imperr(MJ_Func2_Err1);
                    break;
                }
            break;

            //==============================================================
            // CopiarBuffer
            //==============================================================
            case Especif_CopiarBuffer:
                switch (ptrRetDes(Byte_t)) {

                    case CopiarBuffer_Error_Punteros_Buffers_NULLs:
                        Imperr(MJ_Func3_Err1);
                    break;

                    case CopiarBuffer_Error_Longitudes_Buffers_Cero:
                        Imperr(MJ_Func3_Err2);
                    break;

                    case CopiarBuffer_Error_Solapamiento_Buffers_Destino_Origen:
                        Imperr(MJ_Func3_Err3);
                    break;

                    case CopiarBuffer_Error_Solapamiento_Buffers_Origen_Destino:
                        Imperr(MJ_Func3_Err4);
                    break;

                    case CopiarBuffer_Error_Mismos_Punteros_Origen_Destino:
                        Imperr(MJ_Func3_Err5);
                    break;
                }
            break;

            //==============================================================
            // ComprobarListaDeTexto
            //==============================================================
            case Especif_ComprobarListaDeTexto:
                switch (ptrRetDes(Byte_t)) {

                    case ComprobarListaDeTexto_Error_Estructura_NULL:
                        Imperr(MJ_Func4_Err1);
                    break;

                    case ComprobarListaDeTexto_Error_Longitud_Cero:
                        Imperr(MJ_Func4_Err2);
                    break;

                    case ComprobarListaDeTexto_Error_Inicio_Con_Cero:
                        Imperr(MJ_Func4_Err3);
                    break;

                    case ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1:
                    case ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2:
                    case ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP3:
                        Imperr(MJ_Func4_Err4);
                        if (ptrRetDes(Byte_t) == ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1) {
                            Imperr(MJ_Func4_Err4_Aux1);
                        } else if (ptrRetDes(Byte_t) == ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2) {
                            Imperr(MJ_Func4_Err4_Aux2);
                        } else {
                            Imperr(MJ_Func4_Err4_Aux3);
                        }
                    break;

                    case ComprobarListaDeTexto_Error_Puntero_De_Lista_De_Texto_C_NULL:
                        Imperr(MJ_Func4_Err5);
                    break;

                    case ComprobarListaDeTexto_Error_Cantidad_De_Sizes_Cero:
                        Imperr(MJ_Func4_Err6);
                    break;

                    case ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes:
                        Imperr(MJ_Func4_Err7);
                    break;
                }
            break;

            //==============================================================
            // CapturarTeclaUTF8
            //==============================================================
            case Especif_CapturarTeclaUTF8:
                switch (ptrRetDes(Byte_t)) {

                    case CapturarTeclaUTF8_Error_Puntero_NULL:
                        Imperr(MJ_Func5_Err1);
                    break;

                    case CapturarTeclaUTF8_Error_ReadConsoleInputW:
                        Imperr(MJ_Func5_Err2);  
                    break;

                    case CapturarTeclaUTF8_Error_Escritos_Cero:
                        Imperr(MJ_Func5_Err3);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Sin_KeyEvent:
                        Imperr(MJ_Func5_Err4);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__KeyDown_Falso:
                        Imperr(MJ_Func5_Err5);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Suplente_No_Correspondiente:
                        Imperr(MJ_Func5_Err6);
                    break;
                }
            break;
            //==============================================================
            // CambiarCodigoDePagina
            //==============================================================
            case Especif_CambiarCodigoDePagina:
                Imperr(MJ_Func6_Especif);

                switch (ptrRetDes(Byte_t)) {
                    case CambiarCodigoDePagina_Error_Parametro_CodPag_Invalido:
                        Imperr(MJ_Func6_Err1);
                    break;

                    case CambiarCodigoDePagina_Error_Parametro_Consola_Invalido:
                        Imperr(MJ_Func6_Err2);
                    break;

                    case CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_SetConsoleOutputCP:
                        Imperr(MJ_Func6_Err3);
                    break;

                    case CambiarCodigoDePagina_Error_CONSOLA_INPUT_SetConsoleCP:
                        Imperr(MJ_Func6_Err4);
                    break;

                    case CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleOutputCP:
                    case CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleCP:
                        Imperr(MJ_Func6_Err5);
                        Imperr(MJ_Func6_Err5_Aux1);
                        if (ptrRetDes(Byte_t) == CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleOutputCP) {
                            Imperr("ERR");
                            break;
                        } else {Imperr("OK\n\t\t");}

                        Imperr(MJ_Func6_Err5_Aux2);
                    
                    break;
                }
            break;
            //==============================================================
            // LimpiarConsola
            //==============================================================
            case Especif_LimpiarConsola:
                Imperr(MJ_Func7_Especif);
                switch (ptrRetDes(Byte_t)) {

                    case LimpiarConsola_Error_Parametro_Invalido:
                        Imperr(MJ_Func7_Err1);
                    break;

                    case LimpiarConsola_Error_stdOut_Sin_Consola:
                        Imperr(MJ_Func7_Err2);
                    break;

                    case LimpiarConsola_Error_stdErr_Sin_Consola:
                        Imperr(MJ_Func7_Err3);
                    break;

                    case LimpiarConsola_Error_GetStdHandle_stdIn:
                        Imperr(MJ_Func7_Err4);
                    break;

                    case LimpiarConsola_Error_stdIn_Sin_Consola:
                        Imperr(MJ_Func7_Err5);
                    break;

                    case LimpiarConsola_Error_FlushConsoleInputBuffer_stdIn:
                        Imperr(MJ_Func7_Err6);
                    break;

                    case LimpiarConsola_Error_GetStdHandle_stdOut:
                    case LimpiarConsola_Error_GetStdHandle_stdErr:
                        Imperr(MJ_Func7_Err7);
                    break;

                    case LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdOut:
                    case LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdErr:
                        Imperr(MJ_Func7_Err8);
                    break;

                    case LimpiarConsola_Error_FillConsoleCharacterA_stdOut:
                    case LimpiarConsola_Error_FillConsoleCharacterA_stdErr:
                        Imperr(MJ_Func7_Err9);
                    break;

                    case LimpiarConsola_Error_FillConsoleAttribute_stdOut:
                    case LimpiarConsola_Error_FillConsoleAttribute_stdErr:
                        Imperr(MJ_Func7_Err10);
                    break;

                    case LimpiarConsola_Error_SetCursor_stdOut:
                    case LimpiarConsola_Error_SetCursor_stdErr:
                        Imperr(MJ_Func7_Err11);
                    break;

                }
                if (
                    (ptrRetDes(Byte_t) != LimpiarConsola_Error_Parametro_Invalido)  &&
                    (ptrRetDes(Byte_t) != LimpiarConsola_Error_stdOut_Sin_Consola)  &&
                    (ptrRetDes(Byte_t) != LimpiarConsola_Error_stdErr_Sin_Consola)  &&
                    (ptrRetDes(Byte_t) != LimpiarConsola_Error_GetStdHandle_stdIn)  &&
                    (ptrRetDes(Byte_t) != LimpiarConsola_Error_stdIn_Sin_Consola)   &&
                    (ptrRetDes(Byte_t) != LimpiarConsola_Error_FlushConsoleInputBuffer_stdIn)
                ) {
                    if (!!(ptrRetDes(Byte_t)&0x0f)) {
                        /*STDOUT*/
                        Imperr(" en stdOut.");
                    } else {
                        /*STDERR*/
                        Imperr(" en stdErr.");
                    }
                }
            break;

            //==============================================================
            // Entrada
            //==============================================================
            case Especif_Entrada:
                if (ptrRetDes(Byte_t) == Entrada_ErrorNOFATAL_Salida_Por_Tecla_Especial) {
                    Imperr(MJ_Func8_EspecifNOFATAL);
                } else {
                    Imperr(MJ_Func8_Especif);
                }
                switch (ptrRetDes(Byte_t)) {

                    case Entrada_Error_Puntero_Estructura_NULL:
                        Imperr(MJ_Func8_Err1);
                    break;

                    case Entrada_Error_Puntero_BufferEntrada_NULL:
                        Imperr(MJ_Func8_Err2);
                    break;

                    case Entrada_Error_LongitudBuffer_Menor_A_Dos:
                        Imperr(MJ_Func8_Err3);
                    break;

                    case Entrada_Error_Longitud_Lista_Menor_A_Dos:
                        Imperr(MJ_Func8_Err4);
                    break;

                    case Entrada_Error_CapturarTeclaUTF8:
                        Imperr(MJ_Func8_Err5);
                    break;

                    case Entrada_ErrorNOFATAL_Salida_Por_Tecla_Especial:
                        Imperr(MJ_Func8_Err6);
                    break;

                    case Entrada_Error_LimpiarConsola:
                        Imperr(MJ_Func8_Err7);
                    break;

                    case Entrada_Error_Lista_Mensajes_Inicio_Con_Nulo:
                        Imperr(MJ_Func8_Err8);
                    break;

                    case Entrada_Error_Lista_Mensajes_No_Termina_Con_Nulo:
                        Imperr(MJ_Func8_Err9);
                    break;

                    case Entrada_Error_Escribir_Lista_De_Mensajes:
                        Imperr(MJ_Func8_Err10);
                    break;

                }
            break;

            //==============================================================
            // Escribir
            //==============================================================
            case Especif_Escribir:
                if (ptrRetDes(Byte_t) == Escribir_ErrorNOFATAL_Escritos_No_Iguales) {
                    Imperr(MJ_Func9_EspecifNOFATAL);
                } else {
                    Imperr(MJ_Func9_Especif);
                }

                switch (ptrRetDes(Byte_t)) {

                    case Escribir_Error_Param_Invalido:
                        Imperr(MJ_Func9_Err1);
                    break;

                    case Escribir_Error_Puntero_NULL:
                        Imperr(MJ_Func9_Err2);
                    break;

                    case Escribir_ErrorNOFATAL_Escritos_No_Iguales:
                        Imperr(MJ_Func9_Err3);
                    break;

                    case Escribir_Error_GetStdHandle:
                        Imperr(MJ_Func9_Err4);
                    break;

                    case Escribir_Error_WriteFile:
                        Imperr(MJ_Func9_Err5);
                    break;
                }
            break;

            // TODO: HACER MENSAJES DE ERRORES DE LibProcesosWinI.c

            default:
                imprimirErr(
                    "NO_ESPECIFICO : NO_DATOS : %",
                    PUNTERO_DE_RETORNO_O_DE_CODIGO_DE_ERROR
                );
            break;
        }
    }

    #undef ptrRet
    #undef ptrRetDes
    #undef Especif_Funcion
}
