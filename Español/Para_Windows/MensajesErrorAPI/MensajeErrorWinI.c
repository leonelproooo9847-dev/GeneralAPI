// MensajeErrorWinI.c

#include "MensajeErrorWin.h"
#include "MensajesFuncion.h"
#include <windows.h>

static void escribirErr (
    const char *_texto_,
    DWORD cantidad,
    Bool_t S_ERROR 
) {
    if (_texto_ == NULL)
        return;
    
    HANDLE consola = NULL;
    if (S_ERROR) {
        consola = GetStdHandle(STD_ERROR_HANDLE);
    } else {
        consola = GetStdHandle(STD_OUTPUT_HANDLE);
    }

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
    const char *_texto_,
    void *ptr_arg_o_NULL,
    Bool_t ERROR__SI_O_NO
) {
    DWORD cantidad = 0;

    while (_texto_[cantidad] != 0x00)
        cantidad++;
    
    DWORD i = 0;

    while (i < cantidad) {
        char C = _texto_[i];

        if (C == '%') {
            if (ptr_arg_o_NULL == NULL)
                escribirErr("%", 1, ERROR__SI_O_NO);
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
                    escribirErr((const char*)&(num_txt[i_]), 1, ERROR__SI_O_NO);
                }
            }
        } else {
            escribirErr((const char*)(&C), 1, ERROR__SI_O_NO);
        }

        i++;
    }

    return;
}

#define Imperr(txt) escribirErr(txt, ((DWORD)(sizeof(txt)-1)), Si)
#define Impout(txt) escribirErr(txt, ((DWORD)(sizeof(txt)-1)), No)

#define ptrRet  (PUNTERO__CODIGO_DE_RETORNO)
#define ptrRetDes(TIPO_DESREFERENCIA)   (*((TIPO_DESREFERENCIA*)(PUNTERO__CODIGO_DE_RETORNO)))
#define Especif_Funcion (FUNCION_ESPECIFICA_DEL_ERROR)
#define NumTabs (NUMERO_DE_TABULACIONES_INICIALES)
#define NumTabsLog if(NumTabs!=0){U32 temp=NumTabs;while(temp!=0){Impout("\t");--temp;}}

void ImprimirMensajeDeError(
    void   *PUNTERO__CODIGO_DE_RETORNO,
    U8      FUNCION_ESPECIFICA_DEL_ERROR,
    U32     NUMERO_DE_TABULACIONES_INICIALES
) {
    if (PUNTERO__CODIGO_DE_RETORNO == NULL) return;

    NumTabsLog

    if (FUNCION_ESPECIFICA_DEL_ERROR == 0) {
        imprimirErr(
            "NO_ESPECIFICO : NO_DATOS : %",
            PUNTERO__CODIGO_DE_RETORNO,
            Si
        );
    } else {
        switch (Especif_Funcion) {
            case Especif_CrearProceso:
            case Especif_EsperaDeTerminacion:
                if (NublarInfo16(ptrRetDes(U16))) {
                    Imperr("Error");
                    if (NublarError16(ptrRetDes(U16))) {
                        Imperr("+Info");
                    }
                } else if (NublarError16(ptrRetDes(U16))) {
                    Imperr("Info");
                } else {
                    Imperr("???");
                }
                Imperr(" : ");
            break;
            default:
                Imperr("Error : ");
            break;
        }

        switch (Especif_Funcion) {

            //==============================================================
            // LeerBit
            //==============================================================
            case Especif_LeerBit:
                Imperr(MJ_Func17_Especif);
                NumTabsLog
                switch (ptrRetDes(U16)) {
                    case LeerBit_Error_Indice_De_Bit_Invalido:
                        Imperr(MJ_Func17_Err1);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // EscribirBit
            //==============================================================
            case Especif_EscribirBit:
                Imperr(MJ_Func18_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {
                    case EscribirBit_Error_Puntero_A_Byte_NULL:
                        Imperr(MJ_Func18_Err1);
                    break;

                    case EscribirBit_Error_Indice_De_Bit_Invalido:
                        Imperr(MJ_Func18_Err2);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // SacarDirectorioActual
            //==============================================================
            case Especif_SacarDirectorioActual:
                Imperr(MJ_Func1_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {

                    case SacarDirectorioActual_Error_Punteros_NULLs:
                        Imperr(MJ_Func1_Err1);
                    break;

                    case SacarDirectorioActual_Error_Longitud_Corta:
                        Imperr(MJ_Func1_Err2);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // LimpiarBuffer
            //==============================================================
            case Especif_LimpiarBuffer:
                Imperr(MJ_Func2_Especif);
                NumTabsLog
                
                switch (ptrRetDes(Byte_t)) {

                    case LimpiarBuffer_Error_Puntero_NULL:
                        Imperr(MJ_Func2_Err1);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // CopiarBuffer
            //==============================================================
            case Especif_CopiarBuffer:
                Imperr(MJ_Func3_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {

                    case CopiarBuffers_Error_Punteros_Buffers_NULLs:
                        Imperr(MJ_Func3_Err1);
                    break;

                    case CopiarBuffers_Error_Longitudes_Buffers_Cero:
                        Imperr(MJ_Func3_Err2);
                    break;

                    case CopiarBuffers_Error_Solapamiento_Buffers_Destino_Origen:
                        Imperr(MJ_Func3_Err3);
                    break;

                    case CopiarBuffers_Error_Solapamiento_Buffers_Origen_Destino:
                        Imperr(MJ_Func3_Err4);
                    break;

                    case CopiarBuffers_Error_Mismos_Punteros_Origen_Destino:
                        Imperr(MJ_Func3_Err5);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // ComprobarListaDeTexto
            //==============================================================
            case Especif_ComprobarListaDeTexto:
                Imperr(MJ_Func4_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {

                    case ComprobarListaDeTexto_Error_Estructura_NULL:
                        Imperr(MJ_Func4_Err1);
                    break;

                    case ComprobarListaDeTexto_Error_Longitud_Cero:
                        Imperr(MJ_Func4_Err2);
                        NumTabsLog
                        Imperr(MJ_Func4_Err2_1);
                    break;

                    case ComprobarListaDeTexto_Error_Inicio_Con_Cero:
                        Imperr(MJ_Func4_Err3);
                    break;

                    case ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1:
                    case ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2:
                    case ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP3:
                        Imperr(MJ_Func4_Err4);
                        NumTabsLog
                        Imperr(MJ_Func4_Err4_1);
                        NumTabsLog
                        Imperr(MJ_Func4_Err4_2);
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
                        NumTabsLog
                        Imperr(MJ_Func4_Err5_1);
                    break;

                    case ComprobarListaDeTexto_Error_Cantidad_De_Sizes_Cero:
                        Imperr(MJ_Func4_Err6);
                        NumTabsLog
                        Imperr(MJ_Func4_Err6_1);
                    break;

                    case ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes:
                        Imperr(MJ_Func4_Err7);
                        NumTabsLog
                        Imperr(MJ_Func4_Err7_1);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // CompararBuffers
            //==============================================================
            case Especif_CompararBuffers:
                Imperr(MJ_Func16_Especif);
                NumTabsLog
                switch (NublarInfo16(ptrRetDes(U16))) {
                    case CompararBuffers_Error_Punteros_Buffers_NULL:
                        Imperr(MJ_Func16_Err1);
                    break;
                    case CompararBuffers_Error_Longitudes_Ceros:
                        Imperr(MJ_Func16_Err2);
                    break;
                }
            break;

            //==============================================================
            // InvertirBuffer
            //==============================================================
            case Especif_InvertirBuffer:
                Imperr(MJ_Func19_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {
                    case InvertirBuffer_Error_Puntero_Buffer_NULL:
                        Imperr(MJ_Func19_Err1);
                    break;
                    
                    case InvertirBuffer_Error_Longitud_Cero:
                        Imperr(MJ_Func19_Err2);
                    break;

                    case InvertirBuffer_Error_Parametro_De_Unidad_Invalido:
                        Imperr(MJ_Func19_Err3);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // CapturarTeclaUTF8
            //==============================================================
            case Especif_CapturarTeclaUTF8:
                Imperr(MJ_Func5_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {

                    case CapturarTeclaUTF8_Error_Puntero_NULL:
                        Imperr(MJ_Func5_Err1);
                    break;

                    case CapturarTeclaUTF8_Error_ReadConsoleInputW:
                        Imperr(MJ_Func5_Err2);
                        NumTabsLog
                        Imperr(MJ_Func5_Err2_1);
                    break;

                    case CapturarTeclaUTF8_Error_Escritos_Cero:
                        Imperr(MJ_Func5_Err3);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Sin_KeyEvent:
                        Imperr(MJ_Func5_Err4);
                        NumTabsLog
                        Imperr(MJ_Func5_Err4_1);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__KeyDown_Falso:
                        Imperr(MJ_Func5_Err5);
                        NumTabsLog
                        Imperr(MJ_Func5_Err5_1);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Suplente_No_Correspondiente:
                        Imperr(MJ_Func5_Err6);
                        NumTabsLog
                        Imperr(MJ_Func5_Err6_1);
                    break;

                    case CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__ReadConsoleInputW:
                        Imperr(MJ_Func5_Err7);
                        NumTabsLog
                        Imperr(MJ_Func5_Err7_1);
                        NumTabsLog
                        Imperr(MJ_Func5_Err7_2);
                    break;

                    case CapturarTeclaUTF8_Error_GetStdHandle_Consola_Salida:
                        Imperr(MJ_Func5_Err8);
                        NumTabsLog
                        Imperr(MJ_Func5_Err8_1);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;
            //==============================================================
            // CambiarCodigoDePagina
            //==============================================================
            case Especif_CambiarCodigoDePagina:
                Imperr(MJ_Func6_Especif);
                NumTabsLog

                switch (ptrRetDes(Byte_t)) {
                    case CambiarCodigoDePagina_Error_Parametro_CodPag_Invalido:
                        Imperr(MJ_Func6_Err1);
                    break;

                    case CambiarCodigoDePagina_Error_Parametro_Consola_Invalido:
                        Imperr(MJ_Func6_Err2);
                    break;

                    case CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_SetConsoleOutputCP:
                        Imperr(MJ_Func6_Err3);
                        NumTabsLog
                        Imperr(MJ_Func6_Err3_1);
                        NumTabsLog
                        Imperr(MJ_Func6_Err3_2);
                    break;

                    case CambiarCodigoDePagina_Error_CONSOLA_INPUT_SetConsoleCP:
                        Imperr(MJ_Func6_Err4);
                        NumTabsLog
                        Imperr(MJ_Func6_Err4_1);
                        NumTabsLog
                        Imperr(MJ_Func6_Err4_2);
                    break;

                    case CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleOutputCP:
                    case CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleCP:
                        Imperr(MJ_Func6_Err5);
                        NumTabsLog
                        Imperr(MJ_Func6_Err5_1);
                        NumTabsLog
                        if (ptrRetDes(Byte_t) == CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleOutputCP) {
                            Imperr(MJ_Func6_Err5_Aux1);
                            Imperr("ERR\n");
                            NumTabsLog
                            Imperr(MJ_Func6_Err5_Aux2);
                            Imperr("NO_CONFIGURADO\n");
                            NumTabsLog
                            Imperr(MJ_Func6_Err5_Aux3);
                        } else {
                            Imperr(MJ_Func6_Err5_Aux1);
                            Imperr("OK\n");
                            NumTabsLog
                            Imperr(MJ_Func6_Err5_Aux2);
                            Imperr("ERR\n");
                            NumTabsLog
                            Imperr(MJ_Func6_Err5_Aux3);
                        }
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;
            //==============================================================
            // ObtenerCodigoDePagina
            //==============================================================
            case Especif_ObtenerCodigoDePagina:
                Imperr(MJ_Func7_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {
                    case ObtenerCodigoDePagina_Error_Parametro_Puntero_NULL:
                        Imperr(MJ_Func7_Err1);
                    break;

                    case ObtenerCodigoDePagina_Error_GetConsoleOutputCP_Salida:
                        Imperr(MJ_Func7_Err2);
                        NumTabsLog
                        Imperr(MJ_Func7_Err2_1);
                    break;

                    case ObtenerCodigoDePagina_Error_GetConsoleCP_Entrada:
                        Imperr(MJ_Func7_Err3);
                        NumTabsLog
                        Imperr(MJ_Func7_Err3_1);
                    break;

                    case ObtenerCodigoDePagina_Error_CodPag_Salida_Indeterminado:
                        Imperr(MJ_Func7_Err4);
                    break;

                    case ObtenerCodigoDePagina_Error_CodPag_Entrada_Indeterminado:
                        Imperr(MJ_Func7_Err5);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;
            //==============================================================
            // LimpiarConsola
            //==============================================================
            case Especif_LimpiarConsola:
                Imperr(MJ_Func8_Especif);
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {

                    case LimpiarConsola_Error_Parametro_Invalido:
                        Imperr(MJ_Func8_Err1);
                    break;

                    case LimpiarConsola_Error_stdOut_Sin_Consola:
                        Imperr(MJ_Func8_Err2);
                    break;

                    case LimpiarConsola_Error_stdErr_Sin_Consola:
                        Imperr(MJ_Func8_Err3);
                    break;

                    case LimpiarConsola_Error_GetStdHandle_stdIn:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog
                        Imperr(MJ_Func8_Err4);
                    break;

                    case LimpiarConsola_Error_stdIn_Sin_Consola:
                        Imperr(MJ_Func8_Err5);
                    break;

                    case LimpiarConsola_Error_FlushConsoleInputBuffer_stdIn:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog
                        Imperr(MJ_Func8_Err6);
                    break;

                    case LimpiarConsola_Error_GetStdHandle_stdOut:
                    case LimpiarConsola_Error_GetStdHandle_stdErr:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog
                        Imperr(MJ_Func8_Err7);
                    break;

                    case LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdOut:
                    case LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdErr:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog
                        Imperr(MJ_Func8_Err8);
                    break;

                    case LimpiarConsola_Error_FillConsoleCharacterA_stdOut:
                    case LimpiarConsola_Error_FillConsoleCharacterA_stdErr:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog    
                        Imperr(MJ_Func8_Err9);
                    break;

                    case LimpiarConsola_Error_FillConsoleAttribute_stdOut:
                    case LimpiarConsola_Error_FillConsoleAttribute_stdErr:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog
                        Imperr(MJ_Func8_Err10);
                    break;

                    case LimpiarConsola_Error_SetCursor_stdOut:
                    case LimpiarConsola_Error_SetCursor_stdErr:
                        Imperr(MJ_Func8_ErrG);
                        NumTabsLog
                        Imperr(MJ_Func8_Err11);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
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
                    Imperr(MJ_Func9_EspecifNOFATAL);
                } else {
                    Imperr(MJ_Func9_Especif);
                }
                NumTabsLog
                switch (ptrRetDes(Byte_t)) {

                    case Entrada_Error_Puntero_Estructura_NULL:
                        Imperr(MJ_Func9_Err1);
                    break;

                    case Entrada_Error_Puntero_BufferEntrada_NULL:
                        Imperr(MJ_Func9_Err2);
                        NumTabsLog
                        Imperr(MJ_Func9_Err2_1);
                    break;

                    case Entrada_Error_LongitudBuffer_Menor_A_Dos:
                        Imperr(MJ_Func9_Err3);
                        NumTabsLog
                        Imperr(MJ_Func9_Err3_1);
                    break;

                    case Entrada_Error_Longitud_Lista_Menor_A_Dos:
                        Imperr(MJ_Func9_Err4);
                        NumTabsLog
                        Imperr(MJ_Func9_Err4_1);
                        NumTabsLog
                        Imperr(MJ_Func9_Err4_2);
                        NumTabsLog
                        Imperr(MJ_Func9_Err4_3);
                    break;

                    case Entrada_Error_CapturarTeclaUTF8:
                        Imperr(MJ_Func9_Err5);
                    break;

                    case Entrada_ErrorNOFATAL_Salida_Por_Tecla_Especial:
                        Imperr(MJ_Func9_Err6);
                        NumTabsLog
                        Imperr(MJ_Func9_Err6_1);
                    break;

                    case Entrada_Error_LimpiarConsola:
                        Imperr(MJ_Func9_Err7);
                    break;

                    case Entrada_Error_Lista_Mensajes_Inicio_Con_Nulo:
                        Imperr(MJ_Func9_Err8);
                        NumTabsLog
                        Imperr(MJ_Func9_Err8_1);
                        NumTabsLog
                        Imperr(MJ_Func9_Err8_2);
                        NumTabsLog
                        Imperr(MJ_Func9_Err8_3);
                    break;

                    case Entrada_Error_Lista_Mensajes_No_Termina_Con_Nulo:
                        Imperr(MJ_Func9_Err9);
                        NumTabsLog
                        Imperr(MJ_Func9_Err9_1);
                        NumTabsLog
                        Imperr(MJ_Func9_Err9_2);
                        NumTabsLog
                        Imperr(MJ_Func9_Err9_3);
                        NumTabsLog
                        Imperr(MJ_Func9_Err9_4);
                        NumTabsLog
                        Imperr(MJ_Func9_Err9_5);
                    break;

                    case Entrada_Error_Escribir_Lista_De_Mensajes:
                        Imperr(MJ_Func9_Err10);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;

                }
            break;

            //==============================================================
            // Escribir
            //==============================================================
            case Especif_Escribir:
                if (ptrRetDes(Byte_t) == Escribir_ErrorNOFATAL_Escritos_No_Iguales) {
                    Imperr(MJ_Func10_EspecifNOFATAL);
                } else {
                    Imperr(MJ_Func10_Especif);
                }
                NumTabsLog

                switch (ptrRetDes(Byte_t)) {

                    case Escribir_Error_Param_Invalido:
                        Imperr(MJ_Func10_Err1);
                    break;

                    case Escribir_Error_Puntero_NULL:
                        Imperr(MJ_Func10_Err2);
                    break;

                    case Escribir_ErrorNOFATAL_Escritos_No_Iguales:
                        Imperr(MJ_Func10_Err3);
                    break;

                    case Escribir_Error_GetStdHandle:
                        Imperr(MJ_Func10_Err4);
                        NumTabsLog
                        Imperr(MJ_Func10_Err4_1);
                    break;

                    case Escribir_Error_WriteFile:
                        Imperr(MJ_Func10_Err5);
                        NumTabsLog
                        Imperr(MJ_Func10_Err5_1);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // CerrarManejador
            //==============================================================
            case Especif_CerrarManejador:
                Imperr(MJ_Func11_Especif);
                NumTabsLog

                switch (ptrRetDes(Byte_t)) {
                    case CerrarManejador_Error_CloseHandle:
                        Imperr(MJ_Func11_Err1);
                        NumTabsLog
                        Imperr(MJ_Func11_Err1_1);
                    break;

                    case CerrarManejador_Error_Manejador_Invalido:
                        Imperr(MJ_Func11_Err2);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // CrearProceso
            //==============================================================
            case Especif_CrearProceso:
                Imperr(MJ_Func12_Especif);
                NumTabsLog
                switch (NublarInfo16(ptrRetDes(U16))) {
                    case CrearProceso_Error_Estructura_Parametros_NULL                  :
                        Imperr(MJ_Func12_Err1);
                    break;

                    case CrearProceso_Error_Estructura_Informacion_NULL                 :
                        Imperr(MJ_Func12_Err2);
                    break;

                    case CrearProceso_Error_Direccion_NULL                              :
                        Imperr(MJ_Func12_Err3);
                        NumTabsLog
                        Imperr(MJ_Func12_Err3_1);
                    break;

                    case CrearProceso_Error_Configuracion_Parametros_De_Flujos_Invalidos:
                        Imperr(MJ_Func12_Err4);
                        NumTabsLog
                        Imperr(MJ_Func12_Err4_1);
                        NumTabsLog
                        Imperr(MJ_Func12_Err4_2);
                        NumTabsLog
                        Imperr(MJ_Func12_Err4_3);
                    break;

                    case CrearProceso_Error_CreateFileA_MANEJADOR_Invalido              :
                        Imperr(MJ_Func12_Err5);
                        NumTabsLog
                        Imperr(MJ_Func12_Err5_1);
                    break;

                    case CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr     :
                    case CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn      :
                    case CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut     :
                        Imperr(MJ_Func12_Err6);
                        NumTabsLog
                        Imperr(MJ_Func12_Err6_1);
                    goto _SALTO1;

                    case CrearProceso_Error_GetHandleInformation_stdErr                 :
                    case CrearProceso_Error_GetHandleInformation_stdIn                  :
                    case CrearProceso_Error_GetHandleInformation_stdOut                 :
                        Imperr(MJ_Func12_Err7);
                        NumTabsLog
                        Imperr(MJ_Func12_Err7_1);
                    goto _SALTO1;

                    case CrearProceso_Error_DuplicateHandle_stdErr                      :
                    case CrearProceso_Error_DuplicateHandle_stdIn                       :
                    case CrearProceso_Error_DuplicateHandle_stdOut                      :
                        Imperr(MJ_Func12_Err8);
                        NumTabsLog
                        Imperr(MJ_Func12_Err8_1);
                    goto _SALTO1;

                    case CrearProceso_Error_stdErr_No_Heredable                         :
                    case CrearProceso_Error_stdIn_No_Heredable                          :
                    case CrearProceso_Error_stdOut_No_Heredable                         :
                        Imperr(MJ_Func12_Err9);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_stdErr_No_Heredable)
                            Imperr(MJ_Func12_Err9_Aux1);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_stdIn_No_Heredable)
                            Imperr(MJ_Func12_Err9_Aux2);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_stdOut_No_Heredable)
                            Imperr(MJ_Func12_Err9_Aux3);
                    break;

                    _SALTO1:
                        if (
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr ||
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_GetHandleInformation_stdErr ||
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_DuplicateHandle_stdErr
                        ) {
                            Imperr("En el flujo error.");
                        }
                        if (
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn ||
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_GetHandleInformation_stdIn ||
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_DuplicateHandle_stdIn
                        ) {
                            Imperr("En el flujo input.");
                        }
                        if (
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut ||
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_GetHandleInformation_stdOut ||
                            NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_DuplicateHandle_stdOut
                        ) {
                            Imperr("En el flujo output.");
                        }
                    break;

                    case CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1    :
                    case CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2    :
                    case CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3    :
                    case CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4    :
                        Imperr(MJ_Func12_Err10);
                        NumTabsLog
                        Imperr(MJ_Func12_Err10_1);
                        NumTabsLog
                        Imperr(MJ_Func12_Err10_2);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1)
                            Imperr(MJ_Func12_Err10_Aux1);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2)
                            Imperr(MJ_Func12_Err10_Aux2);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3)
                            Imperr(MJ_Func12_Err10_Aux3);
                        if (NublarInfo16(ptrRetDes(U16)) == CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4)
                            Imperr(MJ_Func12_Err10_Aux4);
                    break;

                    case CrearProceso_Error_GetProcessHeap                              :
                        Imperr(MJ_Func12_Err11);
                        NumTabsLog
                        Imperr(MJ_Func12_Err11_1);
                    break;

                    case CrearProceso_Error_HeapAlloc                                   :
                        Imperr(MJ_Func12_Err12);
                        NumTabsLog
                        Imperr(MJ_Func12_Err12_1);
                    break;

                    case CrearProceso_Error_UpdateProcThreadAttribute                   :
                        Imperr(MJ_Func12_Err13);
                        NumTabsLog
                        Imperr(MJ_Func12_Err13_1);
                    break;

                    case CrearProceso_Error_CreateProcessA                              :
                        Imperr(MJ_Func12_Err14);
                        NumTabsLog
                        Imperr(MJ_Func12_Err14_1);
                    break;

                    default:
                        Imperr("----");
                    break;
                }   
            break;

            //==============================================================
            // CerrarManejadoresDeProceso
            //==============================================================
            case Especif_CerrarManejadoresDeProceso:
                Imperr(MJ_Func13_Especif);
                NumTabsLog

                switch (ptrRetDes(Byte_t)) {
                    case CerrarManejadoresDeProceso_Error_Estructura_Informacion_NULL:
                        Imperr(MJ_Func13_Err1);
                    break;

                    case CerrarManejadoresDeProceso_Error_CloseHandle_Proceso:
                        Imperr(MJ_Func13_Err2);
                        NumTabsLog
                        Imperr(MJ_Func13_Err2_1);
                    break;

                    case CerrarManejadoresDeProceso_Error_CloseHandle_Hilo:
                        Imperr(MJ_Func13_Err3);
                        NumTabsLog
                        Imperr(MJ_Func13_Err3_1);
                    break;

                    default:
                        Imperr("\tNO_DATOS");
                    break;
                }
            break;

            //==============================================================
            // TerminarProceso
            //==============================================================
            case Especif_TerminarProceso:
                if (ptrRetDes(Byte_t) == TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente)
                    Imperr(MJ_Func14_EspecifNOFATAL);
                else
                    Imperr(MJ_Func14_Especif);
                NumTabsLog
                
                switch (ptrRetDes(Byte_t)) {
                    case TerminarProceso_Error_Parametro_Estructura_Null:
                        Imperr(MJ_Func14_Err1);
                    break;

                    case TerminarProceso_Error_TerminateProcess:
                        Imperr(MJ_Func14_Err2);
                        NumTabsLog
                        Imperr(MJ_Func14_Err2_1);
                    break;

                    case TerminarProceso_Error_WaitForSingleObject:
                        Imperr(MJ_Func14_Err3);
                        NumTabsLog
                        Imperr(MJ_Func14_Err3_1);
                    break;

                    case TerminarProceso_Error_CerrarManejadorDeProceso:
                        Imperr(MJ_Func14_Err4);
                    break;

                    case TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente:
                        Imperr(MJ_Func14_Err5);
                        NumTabsLog
                        Imperr(MJ_Func14_Err5_1);
                    break;
                }
            break;

            //==============================================================
            // EsperaDeTerminacion
            //==============================================================
            case Especif_EsperaDeTerminacion:
                Imperr(MJ_Func15_Especif);
                NumTabsLog
                switch (NublarInfo16(ptrRetDes(U16))) {
                    case EsperaDeTerminacion_Error_Parametro_Estructura_NULL:
                        Imperr(MJ_Func15_Err1);
                    break;

                    case EsperaDeTerminacion_Error_GetExitCodeProcess:
                        Imperr(MJ_Func15_Err2);
                        NumTabsLog
                        Imperr(MJ_Func15_Err2_1);
                    break;

                    case EsperaDeTerminacion_Error_WaitForSingleObject:
                        Imperr(MJ_Func15_Err3);
                        NumTabsLog
                        Imperr(MJ_Func15_Err3_1);
                    break;

                    case EsperaDeTerminacion_Error_WaitForSingleObject_Codigo_Desconocido:
                        Imperr(MJ_Func15_Err4);
                        NumTabsLog
                        Imperr(MJ_Func15_Err4_1);
                    break;

                    default:
                        Imperr("----");
                    break;
                }
            break;

            default:
                imprimirErr(
                    "NO_ESPECIFICO : NO_DATOS : %",
                    PUNTERO__CODIGO_DE_RETORNO,
                    Si
                );
            break;
        }
    }
}

void ImprimirMensajeInfo(
    void   *PUNTERO__CODIGO_DE_RETORNO,
    U8      FUNCION_ESPECIFICA_DEL_ERROR,
    U32     NUMERO_DE_TABULACIONES_INICIALES
) {
    if (PUNTERO__CODIGO_DE_RETORNO == NULL) return;

    NumTabsLog

    Impout("INFO : ");

    switch (Especif_Funcion) {
        case Especif_CompararBuffers:
            Impout(MJI_Func16_Especif "\n");
            NumTabsLog

            switch (NublarError16(ptrRetDes(U16))) {
                case INFO_CompararBuffers__SiDiferencia1:
                    Impout(MJI_Func16_Info1);
                break;
                case INFO_CompararBuffers__SiDiferencia2:
                    Impout(MJI_Func16_Info2);
                break;
                case INFO_CompararBuffers__NoDiferencia:
                    Impout(MJI_Func16_Info3);
                break;
                default:
                    Impout("\tNO_DATOS");
                break;
            }
        break;

        case Especif_CrearProceso:
            Impout(MJI_Func12_Especif);
            if (NublarError16(ptrRetDes(U16)) & INFO_CrearProceso__FLUJO_ERROR_NO_HEREDABLE) {
                Impout("\n");
                NumTabsLog
                Impout("\t" MJI_Func12_Info1);
            }
            if (NublarError16(ptrRetDes(U16)) & INFO_CrearProceso__FLUJO_INPUT_NO_HEREDABLE) {
                Impout("\n");
                NumTabsLog
                Impout("\t" MJI_Func12_Info2);
            }
            if (NublarError16(ptrRetDes(U16)) & INFO_CrearProceso__FLUJO_OUTPUT_NO_HEREDABLE) {
                Impout("\n");
                NumTabsLog
                Impout("\t" MJI_Func12_Info3);
            }
            if (
                !(
                    NublarError16(ptrRetDes(U16))
                    & 
                    (
                        INFO_CrearProceso__FLUJO_ERROR_NO_HEREDABLE|
                        INFO_CrearProceso__FLUJO_INPUT_NO_HEREDABLE|
                        INFO_CrearProceso__FLUJO_OUTPUT_NO_HEREDABLE
                    )
                )
            ) {
                Impout("\n");
                NumTabsLog
                Impout("\tNO_DATOS");
            }
        break;

        case Especif_EsperaDeTerminacion:
            Impout(MJI_Func15_Especif "\n\t");
            switch (NublarError16(ptrRetDes(U16))) {
                case INFO_EsperaDeTerminacion__PROCESO_TERMINADO:
                    NumTabsLog
                    Impout(MJI_Func15_Info1);
                break;
                case INFO_EsperaDeTerminacion__TIEMPO_AGOTADO:
                    NumTabsLog
                    Impout(MJI_Func15_Info2);
                break;
                default:
                    NumTabsLog
                    Impout("\tNO_DATOS");
                break;
            }
        break;

        default:
            Impout("NO_ESPECIFICO :");
        break;
    }

}

#undef ptrRet
#undef ptrRetDes
#undef Especif_Funcion
#undef Imperr
#undef Impout
#undef NumTabs
#undef NumTabsLog
