#ifndef API_GENERAL_H
    #define API_GENERAL_H "NumCab: 0"

    #include "DefGeneral.h"
    #include "Para_Windows/DefErrorAPI.h"

    #define TIPO_8bit   0x01
    #define TIPO_16bit  0x02
    #define TIPO_32bit  0x04
    #ifdef TIPO64_DEFINIDO
        #define TIPO_64bit 0x08
    #endif

    #define UNIDAD_DE_BYTE      8
    #define UNIDAD_DE_NIBBLE    4
    #define UNIDAD_DE_DIBIT     2
    #define UNIDAD_DE_BIT       1

    // estructuras:
    /*----------------------------------------------------------------------------*/

    typedef struct {
        Bool_t _GUARDAR_POSICIONES_DE_INICIO_DE_CADENAS_;
        struct {
            const char* _LISTA_DE_TEXTO_C_;
            size_t  _LONGITUD_DE_LA_LISTA_;
        } Campo_datos_de_entrada;
        struct {
            size_t* _LISTA_DE_SIZEs__GUARDADO_DE_INDICES_;
            size_t  _CANTIDAD_DE_SIZEs_;
        } Campo_datos_de_salida;
    } COMPROBACION_PARAMs;

    // funciones:
    /*----------------------------------------------------------------------------*/

    Byte_t SacarDirectorioActual(
        char*  UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada,
        char*  UBICACION_MODIFICADA_resultado,
        size_t LONGITUD_DEL_BUFFER_DE_RESULTADO,
        Bool_t DEJAR_BARRA_INVERTIDA
    );
    //=========================================================================
    Byte_t LimpiarBuffer(
        Byte_t* BUFFER,
        size_t  LONGITUD_DE_BUFFER
    );
    //=========================================================================
    Byte_t TipoReprDeSignos();
    //=========================================================================
    Byte_t CopiarBuffers(
        void* BUFFER_ORIGEN,
        void* BUFFER_DESTINO,
        size_t LONGITUD_DEL_BUFFER_ORIGEN,
        size_t LONGITUD_DEL_BUFFER_DESTINO,
        Bool_t COMPROBAR_SOLAPAMIENTO_DE_BUFFERS
        // no permite representacion: representacion regida a Byte_t
    );
    Byte_t ComprobarListaDeTexto(
        COMPROBACION_PARAMs* PARAMETROS
    );
    // TODO: Apartir de aquí, estas funciones no tienen implementaciones.
    //=========================================================================
    Byte_t CompararBuffers(
        void* BUFFER_A,
        void* BUFFER_B,
        size_t LONGITUD_DEL_BUFFER_A,
        size_t LONGITUD_DEL_BUFFER_B,
        U8 TIPO_DE_REPRESENTACION_DE_BUFFER
    );
    //=========================================================================
    Byte_t InvertirBuffer(
        Byte_t* BUFFER,
        size_t LONGITUD_DE_BUFFER,
        U8 UNIDAD__DE_BYTE_HACIA_BIT // permite byte, nibble, 2bit o bit
        /* diferencia:
            a unidad de
                byte:       0x2b2c -> 0x2c2b
                nibble:     0x2b2c -> 0xc2b2
                dibit:      0x2b2c -> 0x34e4
                bit:        0x2b2c -> 0x34d4
        */
    );
    //=========================================================================
    Byte_t BuscarEnBuffer(
        void* BUFFER,
        void* ELEMENTO,
        size_t LONGITUD_DEL_BUFFER,
        size_t LONGITUD_DEL_ELEMENTO,
        size_t POSICION_DE_BUSQUEDA_O_CERO,
        // permite posicionar el comienzo de la busqueda en el buffer
        size_t* UBICACION_RESULTANTE
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t DesplazarBuffer(
        Byte_t* BUFFER,
        size_t LONGITUD_DE_BUFFER,
        size_t CANTIDAD_DE_POSICIONES,
        Bool_t HACIA_LA_IZQUIERDA,  // "Si" para la izquierda, "No" para la derecha
        Bool_t A_UNIDAD_DE_BYTE     // "Si" para unidad de byte, "No" para unidad de bit
    );
    //=========================================================================
    Byte_t ConcatenarBuffers(
        void* BUFFER_PRINCIPAL,
        void* BUFFER_CONCATENAR,
        size_t LONGITUD_DEL_BUFFER_PRINCIPAL,
        size_t LONGITUD_DEL_BUFFER_CONCATENAR,
        ssize_t UBICACION_DE_CONCATENACION_O_MenosUno
        // permite ubicar el comienzo de la concatenacion en el buffer principal.
        // esta opción naturalmente producirá solapamiento de datos.

        // si se coloca -1, simplemente lo ubicará en la longitud del buffer principal proporcionada
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t LlenarBuffer(
        void* BUFFER,
        void* PUNTERO__ELEMENTO,
        size_t  LONGITUD_DEL_BUFFER,
        size_t  LONGITUD_DEL_ELEMENTO
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t IntercambiarBuffers(
        void* BUFFER_DESTINO,
        void* BUFFER_B,
        size_t LONGITUD_DEL_BUFFER_DESTINO,
        size_t LONGITUD_DEL_BUFFER_B
        // no permite representacion: representacion regida a Byte_t
    );
    //=========================================================================
    Byte_t ConvertirTextoYNumero(
        double NUMERO,
        char* TEXTO_C,
        Bool_t ES_ENTERO,           // "Si" para entero, "No" para float
        Bool_t ES_CON_SIGNO,        // "Si" para signo, "No" para sin signo
        Bool_t DE_TEXTO_A_NUMERO    // "Si" para hacer conversion de texto a número, "No" para la inversa.
    );
    //=========================================================================
    size_t LongitudDeTexto(
        char* TEXTO_C,
        U8 TIPO_DE_REPRESENTACION_DE_TEXTO
    );
    //=========================================================================
    Byte_t MinusMayusConversion(
        char* TEXTO_C,
        Bool_t CONVERSION_A_MAYUSCULAS // "Si" para mayúsculas, "No" para mínusculas
    );
    //=========================================================================
    Byte_t ConcatenarTexto(
        char* TEXTO_C_DESTINO,
        char* TEXTO_C_DE_CONCATENACION
    );
    //=========================================================================


#endif
