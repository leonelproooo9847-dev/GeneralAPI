// DefErrorAPI.h

#ifndef DEF_ERROR_API_H
    #define DEF_ERROR_API_H "NumCab: 2"

    // Errores definiciones
    
    //|======================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|======================================================================|//
    /* funciones portables */

    // LeerBit(...);
    ///////////////////////////////////////////////////////
    #define LeerBit_Error_Indice_De_Bit_Invalido 0x0002 //
    /////////////////////////////////////////////////////

    // EscribirBit(...);
    /////////////////////////////////////////////////////////////
    #define EscribirBit_Error_Puntero_A_Byte_NULL       0x01  //
    #define EscribirBit_Error_Indice_De_Bit_Invalido    0x02 //
    //////////////////////////////////////////////////////////

    // SacarDirectorioActual(...);
    /////////////////////////////////////////////////////////////////
    #define SacarDirectorioActual_Error_Punteros_NULLs      0x01  //
    #define SacarDirectorioActual_Error_Longitud_Corta      0x02 //
    //////////////////////////////////////////////////////////////

    // LimpiarBuffer(...);
    ////////////////////////////////////////////////////////////////
    #define LimpiarBuffer_Error_Puntero_NULL                0x01 //
    //////////////////////////////////////////////////////////////

    // CopiarBuffer(...);
    /////////////////////////////////////////////////////////////////////////////
    #define CopiarBuffers_Error_Punteros_Buffers_NULLs               0x01     //
    #define CopiarBuffers_Error_Longitudes_Buffers_Cero              0x02    //
    #define CopiarBuffers_Error_Solapamiento_Buffers_Destino_Origen  0x03   //
    #define CopiarBuffers_Error_Solapamiento_Buffers_Origen_Destino  0x04  //
    #define CopiarBuffers_Error_Mismos_Punteros_Origen_Destino       0x05 //
    ///////////////////////////////////////////////////////////////////////

    // ComprobarListaDeTexto(...);
    ////////////////////////////////////////////////////////////////////////////////////////
    #define ComprobarListaDeTexto_Error_Longitud_Cero                       0x01         //
    #define ComprobarListaDeTexto_Error_Inicio_Con_Cero                     0x02        //
    #define ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1           0x03       //
    #define ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2           0x04      //
    #define ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP3           0x05     //
    #define ComprobarListaDeTexto_Error_Estructura_NULL                     0x06    //
    #define ComprobarListaDeTexto_Error_Puntero_De_Lista_De_Texto_C_NULL    0x07   //
    #define ComprobarListaDeTexto_Error_Cantidad_De_Sizes_Cero              0x08  //
    #define ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes           0x09 //
    //////////////////////////////////////////////////////////////////////////////

    // CompararBuffers(...);
    ///////////////////////////////////////////////////////////////////
    #define CompararBuffers_Error_Punteros_Buffers_NULL     0x0001  //
    #define CompararBuffers_Error_Longitudes_Ceros          0x0002 //
    ////////////////////////////////////////////////////////////////

    // InvertirBuffer(...);
    //////////////////////////////////////////////////////////////////////
    #define InvertirBuffer_Error_Puntero_Buffer_NULL            0x01   //
    #define InvertirBuffer_Error_Longitud_Cero                  0x02  //
    #define InvertirBuffer_Error_Parametro_De_Unidad_Invalido   0x03 //
    //////////////////////////////////////////////////////////////////

    //|============================================================================================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|============================================================================================================================================|//
    
    // CapturarTeclaUTF8(...);
    ///////////////////////////////////////////////////////////////////////////////////////////////
    #define CapturarTeclaUTF8_Error_Puntero_NULL                                             0x01 //
    #define CapturarTeclaUTF8_Error_Escritos_Cero                                            0x03 //
    #define CapturarTeclaUTF8_Error_ReadConsoleInputW                                        0x02 //
    #define CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Sin_KeyEvent                    0x05 //
    #define CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__KeyDown_Falso                   0x06 //
    #define CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Suplente_No_Correspondiente     0x07 //
    #define CapturarTeclaUTF8_Error_GetStdHandle_Consola_Salida                              0x08 //
    #define CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__ReadConsoleInputW               0x09 //
    ///////////////////////////////////////////////////////////////////////////////////////////////

    // CambiarCodigoDePagina(...);
    //////////////////////////////////////////////////////////////////////////////////
    #define CambiarCodigoDePagina_Error_Parametro_CodPag_Invalido               0x7f //
    #define CambiarCodigoDePagina_Error_Parametro_Consola_Invalido              0xff //
    #define CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_SetConsoleOutputCP       0x01 //
    #define CambiarCodigoDePagina_Error_CONSOLA_INPUT_SetConsoleCP              0x02 //
    #define CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleOutputCP 0x04 //
    #define CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleCP       0x08 //
    //////////////////////////////////////////////////////////////////////////////////

    // ObtenerCodigoDePagina(...);
    /////////////////////////////////////////////////////////////////////////////////
    #define ObtenerCodigoDePagina_Error_Parametro_Puntero_NULL                 0x01 //
    #define ObtenerCodigoDePagina_Error_GetConsoleCP_Entrada                   0x02 //
    #define ObtenerCodigoDePagina_Error_GetConsoleOutputCP_Salida              0x04 //
    #define ObtenerCodigoDePagina_Error_CodPag_Entrada_Indeterminado           0x08 //
    #define ObtenerCodigoDePagina_Error_CodPag_Salida_Indeterminado            0x10 //
    /////////////////////////////////////////////////////////////////////////////////

    // LimpiarConsola(...);
    ////////////////////////////////////////////////////////////////////////
    #define LimpiarConsola_Error_Parametro_Invalido                   0xff //
    #define LimpiarConsola_Error_GetStdHandle_stdOut                  0x01 //
    #define LimpiarConsola_Error_GetStdHandle_stdErr                  0x10 //
    #define LimpiarConsola_Error_GetStdHandle_stdIn                   0xf1 //
    #define LimpiarConsola_Error_stdIn_Sin_Consola                    0xf2 //
    #define LimpiarConsola_Error_FlushConsoleInputBuffer_stdIn        0xf3 //
    #define LimpiarConsola_Error_stdOut_Sin_Consola                   0x02 //
    #define LimpiarConsola_Error_stdErr_Sin_Consola                   0x20 //
    #define LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdOut    0x03 //
    #define LimpiarConsola_Error_FillConsoleCharacterA_stdOut         0x04 //
    #define LimpiarConsola_Error_FillConsoleAttribute_stdOut          0x05 //
    #define LimpiarConsola_Error_SetCursor_stdOut                     0x06 //
    #define LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdErr    0x30 //
    #define LimpiarConsola_Error_FillConsoleCharacterA_stdErr         0x40 //
    #define LimpiarConsola_Error_FillConsoleAttribute_stdErr          0x50 //
    #define LimpiarConsola_Error_SetCursor_stdErr                     0x60 //
    ////////////////////////////////////////////////////////////////////////


    // Entrada(...);
    ///////////////////////////////////////////////////////////////
    #define Entrada_Error_Puntero_Estructura_NULL            0x01 //
    #define Entrada_Error_Puntero_BufferEntrada_NULL         0x02 //
    #define Entrada_Error_LongitudBuffer_Menor_A_Dos         0x03 //
    #define Entrada_Error_CapturarTeclaUTF8                  0x04 //
    #define Entrada_ErrorNOFATAL_Salida_Por_Tecla_Especial   0x05 //
    #define Entrada_Error_LimpiarConsola                     0x06 //
    #define Entrada_Error_Escribir_Lista_De_Mensajes         0x11 //
    #define Entrada_Error_Longitud_Lista_Menor_A_Dos         0x12 //
    #define Entrada_Error_Lista_Mensajes_Inicio_Con_Nulo     0x13 //
    #define Entrada_Error_Lista_Mensajes_No_Termina_Con_Nulo 0x14 //
    ///////////////////////////////////////////////////////////////

    // Escribir(...);
    //////////////////////////////////////////////////////////////////////
    #define Escribir_Error_Param_Invalido                           0x01 //
    #define Escribir_Error_Puntero_NULL                             0x02 //
    #define Escribir_ErrorNOFATAL_Escritos_No_Iguales               0x05 //
    #define Escribir_Error_GetStdHandle                             0x03 //
    #define Escribir_Error_WriteFile                                0x04 //
    //////////////////////////////////////////////////////////////////////

    //|============================================================================================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|============================================================================================================================================|//

    // CrearProceso(...);
    ////////////////////////////////////////////////////////////////////////////////////////
    #define CrearProceso_Error_Estructura_Parametros_NULL                           0x0001 //
    #define CrearProceso_Error_Estructura_Informacion_NULL                          0x0002 //
    #define CrearProceso_Error_Direccion_NULL                                       0x0003 //
    #define CrearProceso_Error_Configuracion_Parametros_De_Flujos_Invalidos         0x0004 //
    #define CrearProceso_Error_CreateFileA_MANEJADOR_Invalido                       0x0005 //
    #define CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr              0x0006 //
    #define CrearProceso_Error_GetHandleInformation_stdErr                          0x0007 //
    #define CrearProceso_Error_DuplicateHandle_stdErr                               0x0008 //
    #define CrearProceso_Error_stdErr_No_Heredable                                  0x0009 //
    #define CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn               0x000a //
    #define CrearProceso_Error_GetHandleInformation_stdIn                           0x000b //
    #define CrearProceso_Error_DuplicateHandle_stdIn                                0x000c //
    #define CrearProceso_Error_stdIn_No_Heredable                                   0x000d //
    #define CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut              0x000e //
    #define CrearProceso_Error_GetHandleInformation_stdOut                          0x000f //
    #define CrearProceso_Error_DuplicateHandle_stdOut                               0x0010 //
    #define CrearProceso_Error_stdOut_No_Heredable                                  0x0011 //
    #define CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1             0x0012 //
    #define CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2             0x0013 //
    #define CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3             0x0014 //
    #define CrearProceso_Error_GetProcessHeap                                       0x0015 //
    #define CrearProceso_Error_HeapAlloc                                            0x0016 //
    #define CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4             0x0017 //
    #define CrearProceso_Error_UpdateProcThreadAttribute                            0x0018 //
    #define CrearProceso_Error_CreateProcessA                                       0x0019 //
    ////////////////////////////////////////////////////////////////////////////////////////

    // CerrarManejador(...);
    //////////////////////////////////////////////////////////////////////////
    #define CerrarManejador_Error_Manejador_Invalido                    0x02 //
    #define CerrarManejador_Error_CloseHandle                           0x03 //
    //////////////////////////////////////////////////////////////////////////

    // CerrarManejadoresDeProceso(...);
    ////////////////////////////////////////////////////////////////////////////
    #define CerrarManejadoresDeProceso_Error_Estructura_Informacion_NULL  0x01 //
    #define CerrarManejadoresDeProceso_Error_CloseHandle_Proceso          0x02 //
    #define CerrarManejadoresDeProceso_Error_CloseHandle_Hilo             0x03 //
    ////////////////////////////////////////////////////////////////////////////

    // TerminarProceso(...);
    //////////////////////////////////////////////////////////////////////////////////////////////////
    #define TerminarProceso_Error_Parametro_Estructura_Null                                     0x01 //
    #define TerminarProceso_Error_TerminateProcess                                              0x02 //
    #define TerminarProceso_Error_CerrarManejadorDeProceso                                      0x03 //
    #define TerminarProceso_Error_WaitForSingleObject                                           0x04 //
    #define TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente   0x05 //
    //////////////////////////////////////////////////////////////////////////////////////////////////

    // EsperaDeTerminacion(...);
    ////////////////////////////////////////////////////////////////////////////////////
    #define EsperaDeTerminacion_Error_Parametro_Estructura_NULL                 0x0001 //
    #define EsperaDeTerminacion_Error_GetExitCodeProcess                        0x0002 //
    #define EsperaDeTerminacion_Error_WaitForSingleObject                       0x0003 //
    #define EsperaDeTerminacion_Error_WaitForSingleObject_Codigo_Desconocido    0x00ff //
    ////////////////////////////////////////////////////////////////////////////////////

    //|======================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|======================================================================|//

    // funciones especificas:
    //=========================================================================
    #define Especif_LeerBit                     0x01
    #define Especif_EscribirBit                 0x02
    #define Especif_SacarDirectorioActual       0x03
    #define Especif_LimpiarBuffer               0x04
    #define Especif_CopiarBuffer                0x05
    #define Especif_ComprobarListaDeTexto       0x06
    #define Especif_CompararBuffers             0x07
    #define Especif_InvertirBuffer              0x08
    #define Especif_CapturarTeclaUTF8           0x09
    #define Especif_CambiarCodigoDePagina       0x0A
    #define Especif_ObtenerCodigoDePagina       0x0B
    #define Especif_LimpiarConsola              0x0C
    #define Especif_Entrada                     0x0D
    #define Especif_Escribir                    0x0E
    #define Especif_CrearProceso                0x0F
    #define Especif_CerrarManejador             0x10
    #define Especif_CerrarManejadoresDeProceso  0x11
    #define Especif_TerminarProceso             0x12
    #define Especif_EsperaDeTerminacion         0x13

#endif
