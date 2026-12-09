
#include "FuncGeneral.h"

Byte_t SacarDirectorioActual(
    char*  UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada,
    char*  UBICACION_MODIFICADA_resultado,
    size_t LONGITUD_DEL_BUFFER_DE_RESULTADO,
    Bool_t DEJAR_BARRA_INVERTIDA
) {
    if (
        UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada   == NULL ||
        UBICACION_MODIFICADA_resultado             == NULL
    )
        return SacarDirectorioActual_Error_Punteros_NULLs;

    if (DEJAR_BARRA_INVERTIDA == 0)
        DEJAR_BARRA_INVERTIDA = No;
    size_t i_r = 0;

    {
        size_t i_e = 0;

        while (UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada[i_e] != 0x00)
            i_e++;

        if (i_e >= LONGITUD_DEL_BUFFER_DE_RESULTADO)
            return SacarDirectorioActual_Error_Longitud_Corta;

        while (UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada[i_r] != 0x00) {
            UBICACION_MODIFICADA_resultado[i_r] = UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada[i_r];
            i_r++;
        }
        UBICACION_MODIFICADA_resultado[i_r] = 0x00;
    }

    while (i_r != 0) {
        if (
            UBICACION_MODIFICADA_resultado[i_r] == '\\' ||
            UBICACION_MODIFICADA_resultado[i_r] == '/'
        ) {
            if (DEJAR_BARRA_INVERTIDA == No)
                UBICACION_MODIFICADA_resultado[i_r] = 0x00;

            break;
        } else {
            UBICACION_MODIFICADA_resultado[i_r] = 0x00;
        }
        i_r--;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t LimpiarBuffer(
    Byte_t* BUFFER,
    size_t  LONGITUD_DE_BUFFER
) {
    if (BUFFER == NULL)
        return LimpiarBuffer_Error_Puntero_NULL;

    size_t i = 0;
    while (i < LONGITUD_DE_BUFFER) {
        BUFFER[i] = 0x00;
        i++;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t TipoReprDeSignos() {
    signed char _referencia_ = -5;
    Byte_t* interno = (Byte_t*)&_referencia_;

    if ((Byte_t)(*interno) == 0b10000101)
        return _SIGNO_Y_MAGNITUD_;
    else if ((Byte_t)(*interno) == 0b11111010)
        return _COMPLEMENTO_UNO_;
    else
        return _COMPLEMENTO_DOS_;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t CopiarBuffers(
    void* BUFFER_ORIGEN,
    void* BUFFER_DESTINO,
    size_t LONGITUD_DEL_BUFFER_ORIGEN,
    size_t LONGITUD_DEL_BUFFER_DESTINO,
    Bool_t COMPROBAR_SOLAPAMIENTO_DE_BUFFERS
) {
    if (
        BUFFER_DESTINO == NULL ||
        BUFFER_ORIGEN  == NULL
    ) return CopiarBuffers_Error_Punteros_Buffers_NULLs;
    

    if (
        LONGITUD_DEL_BUFFER_DESTINO == 0 ||
        LONGITUD_DEL_BUFFER_ORIGEN  == 0
    ) return CopiarBuffers_Error_Longitudes_Buffers_Cero;
     
    if (COMPROBAR_SOLAPAMIENTO_DE_BUFFERS == Si) {
        if (BUFFER_DESTINO != BUFFER_ORIGEN) {
            UPTR Origen  = (UPTR)BUFFER_ORIGEN;
            UPTR Destino = (UPTR)BUFFER_DESTINO;
            if (Origen > Destino) {
                if ((Destino + LONGITUD_DEL_BUFFER_DESTINO) > Origen)
                    return CopiarBuffers_Error_Solapamiento_Buffers_Destino_Origen;
            }
            else {
                if ((Origen + LONGITUD_DEL_BUFFER_ORIGEN) > Destino)
                    return CopiarBuffers_Error_Solapamiento_Buffers_Origen_Destino;
            }
        } else {
            return CopiarBuffers_Error_Mismos_Punteros_Origen_Destino;
        }
    }
    
    size_t i = 0;

    while (
        i < LONGITUD_DEL_BUFFER_DESTINO &&
        i < LONGITUD_DEL_BUFFER_ORIGEN
    ) {
        *(((Byte_t*)BUFFER_DESTINO) + i) = *(((Byte_t*)BUFFER_ORIGEN) + i);
        i++;
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t ComprobarListaDeTexto(
    COMPROBACION_PARAMs* PARAMETROS
) {
    #define dParams (*PARAMETROS)
    if (PARAMETROS == NULL)
        return ComprobarListaDeTexto_Error_Estructura_NULL;
    
    if (dParams.Campo_datos_de_entrada._LISTA_DE_TEXTO_C_ == NULL)
        return ComprobarListaDeTexto_Error_Puntero_De_Lista_De_Texto_C_NULL;
    
    if (dParams.Campo_datos_de_entrada._LONGITUD_DE_LA_LISTA_ == 0)
        return ComprobarListaDeTexto_Error_Longitud_Cero;
    

    const char* lista_de_texto_c    = dParams.Campo_datos_de_entrada._LISTA_DE_TEXTO_C_;
    size_t  longitud_de_datos_ent   = dParams.Campo_datos_de_entrada._LONGITUD_DE_LA_LISTA_;
    size_t* lista_de_sizes          = NULL;
    size_t  cantidad_de_sizes       = 0;
    Bool_t  Guardar_cantidad        = No;

    if (dParams._GUARDAR_POSICIONES_DE_INICIO_DE_CADENAS_ == Si) {
        if (dParams.Campo_datos_de_salida._LISTA_DE_SIZEs__GUARDADO_DE_INDICES_ == NULL)
            Guardar_cantidad = No;
        else
            Guardar_cantidad = Si;
    }

    if (Guardar_cantidad) {
        if (dParams.Campo_datos_de_salida._CANTIDAD_DE_SIZEs_ == 0)
            return ComprobarListaDeTexto_Error_Cantidad_De_Sizes_Cero;
    }

    if (Guardar_cantidad) {
        lista_de_sizes     = dParams.Campo_datos_de_salida._LISTA_DE_SIZEs__GUARDADO_DE_INDICES_;
        cantidad_de_sizes  = dParams.Campo_datos_de_salida._CANTIDAD_DE_SIZEs_;
    }

    enum PASOS {
        NADA,
        TEXTO_C,
        CARACTER_CERO,
        TERMINO
    };

    Byte_t ETAPAS = NADA;
    Byte_t CARACTER = 0;
    size_t i = 0;
    size_t sizes_i = 0;

    while (i < longitud_de_datos_ent) {
        CARACTER = (Byte_t)(lista_de_texto_c[i]);

        if (ETAPAS == NADA) {
            if (CARACTER == '\0')
                return ComprobarListaDeTexto_Error_Inicio_Con_Cero;
            ETAPAS = TEXTO_C;
            if (Guardar_cantidad) {
                if (sizes_i >= cantidad_de_sizes)
                    return ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes;
                lista_de_sizes[sizes_i] = i;
                sizes_i += 1;
            }
            continue;
        } else if (ETAPAS == TEXTO_C) {
            if (CARACTER == '\0')
                ETAPAS = CARACTER_CERO;

        } else if (ETAPAS == CARACTER_CERO) {
            if (CARACTER == '\0') {
                ETAPAS = TERMINO;
                break;
            }
            ETAPAS = TEXTO_C;
            if (Guardar_cantidad) {
                if (sizes_i >= cantidad_de_sizes)
                    return ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes;
                lista_de_sizes[sizes_i] = i;
                sizes_i += 1;
            }
            continue;
        }

        i++;
    }
    if (ETAPAS == NADA)
        return ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1;
    else if (ETAPAS == TEXTO_C)
        return ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2;
    else if (ETAPAS == CARACTER_CERO)
        return ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP3;

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


U16 CompararBuffers(
    void* BUFFER_A,
    void* BUFFER_B,
    size_t LONGITUD_DEL_BUFFER_A,
    size_t LONGITUD_DEL_BUFFER_B,
    Bool_t LA_LONGITUD_DETERMINA_EL_RESULTADO
) {

    if (BUFFER_A == NULL || BUFFER_B == NULL) return CompararBuffers_Error_Punteros_Buffers_NULL;
    if (
        LONGITUD_DEL_BUFFER_A == 0 ||
        LONGITUD_DEL_BUFFER_B == 0
    ) return CompararBuffers_Error_Longitudes_Ceros;
    Bool_t Diferencia = No;
    size_t i = 0;

    if (LA_LONGITUD_DETERMINA_EL_RESULTADO == Si) {
        if (LONGITUD_DEL_BUFFER_A != LONGITUD_DEL_BUFFER_B)
            return INFO_CompararBuffers__SiDiferencia2;
    }

    while (i < LONGITUD_DEL_BUFFER_A && i < LONGITUD_DEL_BUFFER_B) {
        if (((U8*)BUFFER_A)[i] != ((U8*)BUFFER_B)[i]) {
            Diferencia = Si;
            break;
        }
        i++;
    }
 
    if (Diferencia)
        return INFO_CompararBuffers__SiDiferencia1;
    
    return INFO_CompararBuffers__NoDiferencia;
}

#undef dParams
