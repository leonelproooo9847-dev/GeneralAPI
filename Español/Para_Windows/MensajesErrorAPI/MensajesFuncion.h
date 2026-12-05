// MensajesFuncion.h

#ifndef MENSAJES_FUNCION_H
    #define MENSAJES_FUNCION_H "NumCab: 8"

    #define MJ_Func1_Err1 "SacarDirectorioActual :\n\tUno o ambos parametros punteros buffer a char es NULL."
    #define MJ_Func1_Err2 "SacarDirectorioActual :\n\tLongitud corta del buffer de resultado."

    #define MJ_Func2_Err1 "LimpiarBuffer :\n\tEl parametro de puntero buffer Byte_t es NULL."

    #define MJ_Func3_Err1 "CopiarBuffer :\n\tUno o ambos parametros de punteros buffer void es NULL."
    #define MJ_Func3_Err2 "CopiarBuffer :\n\tUno o ambos parametros de longitudes de buffers es cero."
    #define MJ_Func3_Err3 "CopiarBuffer :\n\tHay solapamiento de memoria de los buffers Destino sobre Origen."
    #define MJ_Func3_Err4 "CopiarBuffer :\n\tHay solapamiento de memoria de los buffers Origen sobre Destino."
    #define MJ_Func3_Err5 "CopiarBuffer :\n\tAmbos parametros de punteros buffer void son iguales."

    #define MJ_Func4_Err1 "ComprobarListaDeTexto :\n\tEl parametro de puntero a COMPROBACION_PARAMs es NULL."
    #define MJ_Func4_Err2 "ComprobarListaDeTexto :\n\tEn el Campo_datos_de_entrada :\n\t\tLa longitud del buffer es cero."
    #define MJ_Func4_Err3 "ComprobarListaDeTexto :\n\tLa lista de texto comienza con cero: \\000."
    #define MJ_Func4_Err4 "ComprobarListaDeTexto :\n\tNo se pudo analizar toda la estructura :\n\t\tEtapa en enum\n\t\t|       "
        #define MJ_Func4_Err4_Aux1 "NADA."
        #define MJ_Func4_Err4_Aux2 "TEXTO_C."
        #define MJ_Func4_Err4_Aux3 "CARACTER_CERO."
    #define MJ_Func4_Err5 "ComprobarListaDeTexto :\n\tEn el Campo_datos_de_entrada :\n\t\tEl puntero buffer char es NULL."
    #define MJ_Func4_Err6 "ComprobarListaDeTexto :\n\tEn el Campo_datos_de_salida :\n\t\tLa cantidad de Size_t proporcionada es cero."
    #define MJ_Func4_Err7 "ComprobarListaDeTexto :\n\tEn el Campo_datos_de_salida :\n\t\tHay menos Size_t que cantidad de elementos en la lista."

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define MJ_Func5_Err1 "CapturarTeclaUTF8 :\n\tEl parametro de puntero de EVENTO_TECLA es NULL."
    #define MJ_Func5_Err2 "CapturarTeclaUTF8 :\n\tError API windows.h\n\t|       ReadConsoleInputW."
    #define MJ_Func5_Err3 "CapturarTeclaUTF8 :\n\tLa cantidad escrita de bytes a _Caracter_UNICODE_ es cero."
    #define MJ_Func5_Err4 "CapturarTeclaUTF8 :\n\tLectura de par suplente :\n\t\tNo se encontro un KeyEvent para completar la lectura del par suplente."
    #define MJ_Func5_Err5 "CapturarTeclaUTF8 :\n\tLectura de par suplente :\n\t\tEl KeyDown capturado fue Falso."
    #define MJ_Func5_Err6 "CapturarTeclaUTF8 :\n\tLectura de par suplente :\n\t\tEl par suplente capturado por el KeyEvent no corresponde."
    #define MJ_Func5_Err7 "CapturarTeclaUTF8 :\n\tLectura de par suplente :\n\t\tError API windows.h\n\t\t|       ReadConsoleInputW."
    #define MJ_Func5_Err8 "CapturarTeclaUTF8 :\n\tError API windows.h\n\t|      GetStdHandle."

    #define MJ_Func6_Especif    "CambiarCodigoDePagina :\n\t"
    #define MJ_Func6_Err1       "El codigo de pagina seleccionado no es reconocido."
    #define MJ_Func6_Err2       "La consola seleccionada no es reconocida."
    #define MJ_Func6_Err3       "En Consola Output :\n\t\tError API windows.h\n\t\t|       SetConsoleOutputCP."
    #define MJ_Func6_Err4       "En Consola Input :\n\t\tError API windows.h\n\t\t|       SetConsoleCP."
    #define MJ_Func6_Err5       "En Consola Output y Input :\n\t\tError API windows.h\n\t\t"
        #define MJ_Func6_Err5_Aux1  "|       SetConsoleOutputCP: "
        #define MJ_Func6_Err5_Aux2  "|       SetConsoleCP: ERR\n\t\tEstado de consola incompleto.\n\t\tFalta configurar CONSOLA_INPUT."

    #define MJ_Func7_Especif    "ObtenerCodigoDePagina :\n\t"
    #define MJ_Func7_Err1       "El parametro de puntero a DATOS_DE_COD_PAG es NULL."
    #define MJ_Func7_Err2       "Error API windows.h\n\t|       GetConsoleOutputCP: En salida"
    #define MJ_Func7_Err3       "Error API windows.h\n\t|       GetConsoleCP: En entrada"
    #define MJ_Func7_Err4       "El codigo de pagina obtenido por GetConsoleOutputCP no se reconoce por la funcion."
    #define MJ_Func7_Err5       "El codigo de pagina obtenido por GetConsoleCP no se reconoce por la funcion."

    #define MJ_Func8_Especif    "LimpiarConsola :\n\t"
    #define MJ_Func8_Err1       "El parametro de especificacion de consola es invalido o incorrecto."
    #define MJ_Func8_Err2       "stdOut sin consola para limpiar."
    #define MJ_Func8_Err3       "stdErr sin consola para limpiar."
    #define MJ_Func8_Err4       "Error API windows.h\n\t|       GetStdHandle en stdIn."
    #define MJ_Func8_Err5       "stdIn sin consola para limpiar."
    #define MJ_Func8_Err6       "Error API windows.h\n\t|       FlushConsoleInputBuffer en stdIn."
    #define MJ_Func8_Err7       "Error API windows.h\n\t|       GetStdHandle"
    #define MJ_Func8_Err8       "Error API windows.h\n\t|       GetConsoleScreenBufferInfo"
    #define MJ_Func8_Err9       "Error API windows.h\n\t|       FillConsoleOutputCharacterA"
    #define MJ_Func8_Err10      "Error API windows.h\n\t|       FillConsoleOutputAttribute"
    #define MJ_Func8_Err11      "Error API windows.h\n\t|       SetConsoleCursorPosition"

    #define MJ_Func9_Especif    "Entrada :\n\t"
    #define MJ_Func9_EspecifNOFATAL "NOFATAL : Entrada :\n\t"
    #define MJ_Func9_Err1       "El parametro de puntero ENTRADA_PARAMs es NULL."
    #define MJ_Func9_Err2       "En ENTRADA_PARAMs :\n\t\tEl puntero al buffer de entrada es NULL."
    #define MJ_Func9_Err3       "En ENTRADA_PARAMs :\n\t\tLa longitud del buffer proporcionada es menor a 2 bytes."
    #define MJ_Func9_Err4       "En ENTRADA_PARAMs :\n\t\tEn Campo_Configuracion :\n\t\t\tEn Campo_Avanzados :\n\t\t\t\tLa longitud de la lista de texto proporcionada es menor a 2 bytes."
    #define MJ_Func9_Err5       "Error en la funcion CapturarTeclaUTF8 (EntradaSalidaWin.h)."
    #define MJ_Func9_Err6       "Interrupcion por tecla especial.\n\tLa operacion no ha colocado el caracter nulo al final."
    #define MJ_Func9_Err7       "Error en la funcion LimpiarConsola (EntradaSalidaWin.h)."
    #define MJ_Func9_Err8       "En ENTRADA_PARAMs :\n\t\tEn Campo_Configuracion :\n\t\t\tEn Campo_Avanzados :\n\t\t\t\tLa lista de texto proporcionada empieza con caracter nulo."
    #define MJ_Func9_Err9       "En ENTRADA_PARAMs :\n\t\tEn Campo_Configuracion :\n\t\t\tEn Campo_Avanzados :\n\t\t\t\tCaso 1: La lista de texto no termina con doble \\000\\000.\n\t\t\t\tCaso 2: La lista de texto solo termina con un \\000.\n\t\t\t\tCaso 3: La longitud de la lista de texto no fue suficiente para analizar toda la lista."
    #define MJ_Func9_Err10      "Error en la funcion Escribir (EntradaSalidaWin.h)"

    #define MJ_Func10_Especif    "Escribir :\n\t"
    #define MJ_Func10_EspecifNOFATAL "NOFATAL : Escribir :\n\t"
    #define MJ_Func10_Err1       "El parametro de especificacion de consola es invalido."
    #define MJ_Func10_Err2       "El parametro de puntero buffer const char es NULL."
    #define MJ_Func10_Err3       "La cantidad de escritura realizada no es igual al proporcionado."
    #define MJ_Func10_Err4       "Error API windows.h\n\t|       GetStdHandle."
    #define MJ_Func10_Err5       "Error API windows.h\n\t|       WriteFile."

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define MJ_Func11_Especif   "CerrarManejador :\n\t"
    #define MJ_Func11_Err1      "Error API windows.h\n\t|       CloseHandle."
    #define MJ_Func11_Err2      "El parametro de MANEJADOR (de tipo void*) es NULL o contiene un valor invalido."

    #define MJ_Func12_Especif   "CrearProceso :\n\t"
    #define MJ_Func12_Err1      "El parametro de puntero a PARAMETROS_DEL_PROCESO es NULL."
    #define MJ_Func12_Err2      "El parametro de puntero a INFORMACION_DEL_PROCESO es NULL."
    #define MJ_Func12_Err3      "En PARAMETROS_DEL_PROCESO :\n\t\tLa direccion del archivo proporcionado es NULL."
    #define MJ_Func12_Err4      "En PARAMETROS_DEL_PROCESO :\n\t\tEn Campo_configuracion :\n\t\t\tEn Campo_herencias :\n\t\t\t\tLa configuracion de los flujos forzados son invalidos."
    #define MJ_Func12_Err5      "Error API windows.h\n\t|       CreateFileA: No se pudo crear el flujo NUL."
    #define MJ_Func12_Err6      "Error API windows.h\n\t|       GetStdHandle: "
    #define MJ_Func12_Err7      "Error API windows.h\n\t|       GetHandleInformation: "
    #define MJ_Func12_Err8      "Error API windows.h\n\t|       DuplicateHandle: "
    #define MJ_Func12_Err9      "El flujo "
        #define MJ_Func12_Err9_Aux1 "error no admite herencia."
        #define MJ_Func12_Err9_Aux2 "input no admite herencia."
        #define MJ_Func12_Err9_Aux3 "output no admite herencia."
    #define MJ_Func12_Err10     "Error API windows.h\n\t|       InitializeProcThreadAttributeList:\n\t|       "
        #define MJ_Func12_Err10_Aux1     "Caso 1: Se esperaba un fallo intencionado de la funcion, pero tuvo exito."
        #define MJ_Func12_Err10_Aux2     "Caso 2: El fallo que se esperaba no es 'ERROR_INSUFFICIENT_BUFFER'"
        #define MJ_Func12_Err10_Aux3     "Caso 3: En el fallo intencionado, se esperaba una cantidad de longitud necesario, pero devolvio 0."
        #define MJ_Func12_Err10_Aux4     "Caso 4: La operacion fallo y no era intencionado."
    #define MJ_Func12_Err11     "Error API windows.h\n\t|       GetProcessHeap."
    #define MJ_Func12_Err12     "Error API windows.h\n\t|       HeapAlloc."
    #define MJ_Func12_Err13     "Error API windows.h\n\t|       UpdateProcThreadAttribute."
    #define MJ_Func12_Err14     "Error API windows.h\n\t|       CreateProcessA."

    #define MJ_Func13_Especif   "CerrarManejadoresDeProceso :\n\t"
    #define MJ_Func13_Err1      "El parametro de puntero a INFORMACION_DEL_PROCESO es NULL."
    #define MJ_Func13_Err2      "Error API windows.h\n\t|       CloseHandle: En el manejador de proceso"
    #define MJ_Func13_Err3      "Error API windows.h\n\t|       CloseHandle: En el manejador de hilo"
    
    #define MJ_Func14_Especif   "TerminarProceso :\n\t"
    #define MJ_Func14_EspecifNOFATAL "NOFATAL : TerminarProceso :\n\t"
    #define MJ_Func14_Err1      "El parametro de puntero a INFORMACION_DEL_PROCESO es NULL."
    #define MJ_Func14_Err2      "Error API windows.h\n\t|       TerminateProcess."
    #define MJ_Func14_Err3      "Error API windows.h\n\t|       WaitForSingleObject."
    #define MJ_Func14_Err4      "Error en la funcion CerrarManejadoresDeProceso (LibProcesosWin.h)"
    #define MJ_Func14_Err5      "Error API windows.h\n\t|       WaitForSingleObject: tuvo exito, pero no devolvio 'WAIT_OBJETC_0'"

    #define MJ_Func15_Especif   "EsperaDeTerminacion :\n\t"
    #define MJ_Func15_Err1      "El parametro de puntero a INFORMACION_DEL_PRCOESO es NULL."
    #define MJ_Func15_Err2      "Error API windows.h\n\t|       GetExitCodeProcess."
    #define MJ_Func15_Err3      "Error API windows.h\n\t|       WaitForSingleObject: devolvio 'WAIT_FAILED'"
    #define MJ_Func15_Err4      "Error API windows.h\n\t|       WaitForSingleObject: devolvio codigo de retorno desconocido."

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    /*IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII_IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII*/
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    #define MJI_Func1_Especif   "CrearProceso :"
    #define MJI_Func1_Info1     "Se asigno el flujo de error para heredar, pero no lo admite."
    #define MJI_Func1_Info2     "Se asigno el flujo de input para heredar, pero no lo admite."
    #define MJI_Func1_Info3     "Se asigno el flujo de output para heredar, pero no lo admite."
    #define MJI_Func2_Especif   "EsperaDeTerminacion :"
    #define MJI_Func2_Info1     "El proceso ha terminado."
    #define MJI_Func2_Info2     "Tiempo de espera agotado."
#endif
