
#include "FuncGeneral.h"

U16 LeerBit(
    Byte_t BYTE,
    U8 BIT_DE_0_A_7
) {
    if (BIT_DE_0_A_7 > 7) return LeerBit_Error_Indice_De_Bit_Invalido;

    if (BYTE & (0x80>>BIT_DE_0_A_7))
        return INFO_LeerBit__1;
    return INFO_LeerBit__0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t EscribirBit(
    Byte_t *BYTE,
    U8 BIT_DE_0_A_7,
    Bool_t ESTADO_DE_BIT_EN_1
) {
    if (BYTE == NULL) return EscribirBit_Error_Puntero_A_Byte_NULL;
    if (BIT_DE_0_A_7 > 7) return EscribirBit_Error_Indice_De_Bit_Invalido;

    if (ESTADO_DE_BIT_EN_1 == Si)
        *BYTE |= (0x80>>BIT_DE_0_A_7);
    else
        *BYTE &= ~(0x80>>BIT_DE_0_A_7);

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t SacarDirectorioActual(
    char  *UBICACION_ACTUAL_DE_ESTE_ARCHIVO_entrada,
    char  *UBICACION_MODIFICADA_resultado,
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
    Byte_t *BUFFER,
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
    void   *BUFFER_ORIGEN,
    void   *BUFFER_DESTINO,
    size_t  LONGITUD_DEL_BUFFER_ORIGEN,
    size_t  LONGITUD_DEL_BUFFER_DESTINO,
    Bool_t  COMPROBAR_SOLAPAMIENTO_DE_BUFFERS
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
    COMPROBACION_PARAMs *PARAMETROS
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
    #undef dParams
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


U16 CompararBuffers(
    void   *BUFFER_A,
    void   *BUFFER_B,
    size_t  LONGITUD_DEL_BUFFER_A,
    size_t  LONGITUD_DEL_BUFFER_B,
    Bool_t  LA_LONGITUD_DETERMINA_EL_RESULTADO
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


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t InvertirBuffer(
    Byte_t *BUFFER,
    size_t LONGITUD_DE_BUFFER,
    U8 UNIDAD_DE_BYTE_HACIA_BIT
) {
    if (BUFFER == NULL) return InvertirBuffer_Error_Puntero_Buffer_NULL;
    if (LONGITUD_DE_BUFFER == 0) return InvertirBuffer_Error_Longitud_Cero;
    switch (UNIDAD_DE_BYTE_HACIA_BIT) {
        case UNIDAD_DE_BYTE:  case UNIDAD_DE_NIBBLE:
        case UNIDAD_DE_DIBIT: case UNIDAD_DE_BIT:
        break;
        default: return InvertirBuffer_Error_Parametro_De_Unidad_Invalido;
    }

    if (UNIDAD_DE_BYTE_HACIA_BIT == UNIDAD_DE_BYTE) {
        if (LONGITUD_DE_BUFFER == 1)
            return 0; // no hay nada de qué invertir.
        
        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }
    } else if (UNIDAD_DE_BYTE_HACIA_BIT == UNIDAD_DE_NIBBLE) {
        if (LONGITUD_DE_BUFFER == 1) {
            BUFFER[0] = (((BUFFER[0])>>4) & 0x0f) | (((BUFFER[0])<<4) & 0xf0);
            return 0;
        }
        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];

            ElemIz = ((ElemIz>>4)&0x0f) | ((ElemIz<<4)&0xf0);
            ElemDe = ((ElemDe>>4)&0x0f) | ((ElemDe<<4)&0xf0);

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }

        if ((LONGITUD_DE_BUFFER % 2) != 0) {
            BUFFER[PosicionByte] = (((BUFFER[PosicionByte])>>4) & 0x0f) | (((BUFFER[PosicionByte])<<4) & 0xf0);
        }
    } else if (UNIDAD_DE_BYTE_HACIA_BIT == UNIDAD_DE_DIBIT) {
        if (LONGITUD_DE_BUFFER == 1) {
            // 0b0101 1100
            BUFFER[0] = (((BUFFER[0])<<6)&0xc0) | (((BUFFER[0])<<2)&0x30) | (((BUFFER[0])>>6)&0x03) | (((BUFFER[0])>>2)&0x0c);
            return 0;
        }

        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];
            // 00011011|00011011 -> 11100100|11100100
            ElemIz = ((ElemIz<<6)&0xc0) | ((ElemIz<<2)&0x30) | ((ElemIz>>6)&0x03) | ((ElemIz>>2)&0x0c);
            ElemDe = ((ElemDe<<6)&0xc0) | ((ElemDe<<2)&0x30) | ((ElemDe>>6)&0x03) | ((ElemDe>>2)&0x0c);

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }

        if ((LONGITUD_DE_BUFFER % 2) != 0) {
            BUFFER[PosicionByte] = (((BUFFER[PosicionByte])<<6)&0xc0) | (((BUFFER[PosicionByte])<<2)&0x30) | (((BUFFER[PosicionByte])>>6)&0x03) | (((BUFFER[PosicionByte])>>2)&0x0c);
        }
    } else {
        if (LONGITUD_DE_BUFFER == 1) {
            U8 PosicionBit = 0;
            Byte_t Copia = BUFFER[0];
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(BUFFER[0]), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(BUFFER[0]), (7-PosicionBit), 0);
                }
            }
            return 0;
        }

        size_t Ubicacion_para_detenerse = LONGITUD_DE_BUFFER / 2;
        size_t PosicionByte = 0;

        while (PosicionByte < Ubicacion_para_detenerse) {
            Byte_t ElemIz = BUFFER[PosicionByte];
            Byte_t ElemDe = BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte];

            U8 PosicionBit = 0;
            Byte_t Copia = ElemIz;
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(ElemIz), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(ElemIz), (7-PosicionBit), 0);
                }
            }
            PosicionBit = 0;
            Copia = ElemDe;
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(ElemDe), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(ElemDe), (7-PosicionBit), 0);
                }
            }

            BUFFER[PosicionByte] = ElemDe;
            BUFFER[((LONGITUD_DE_BUFFER)-1)-PosicionByte] = ElemIz;

            ++PosicionByte;
        }

        if ((LONGITUD_DE_BUFFER % 2) != 0) {
            U8 PosicionBit = 0;
            Byte_t Copia = BUFFER[PosicionByte];
            for (; PosicionBit < 8; PosicionBit++) {
                U16 R = LeerBit(Copia, PosicionBit);
                if (NublarError16(R) == INFO_LeerBit__1) {
                    EscribirBit(&(BUFFER[PosicionByte]), (7-PosicionBit), 1);
                } else {
                    EscribirBit(&(BUFFER[PosicionByte]), (7-PosicionBit), 0);
                }
            }
        }
    }

    return 0;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


U16 BuscarEnBuffer(
    void *BUFFER,
    void *ELEMENTO,
    size_t LONGITUD_DEL_BUFFER,
    size_t LONGITUD_DEL_ELEMENTO,
    size_t POSICION_DE_BUSQUEDA_O_CERO,
    size_t *UBICACION_RESULTANTE_EN_BYTE
) {
    if (BUFFER == NULL || ELEMENTO == NULL) 
        return BuscarEnBuffer_Error_Puntero_Buffer_O_Elemento_NULL;
    if (LONGITUD_DEL_BUFFER == 0 || LONGITUD_DEL_ELEMENTO == 0) 
        return BuscarEnBuffer_Error_Longitud_Buffer_O_Elemento_NULL;
    if (POSICION_DE_BUSQUEDA_O_CERO > LONGITUD_DEL_BUFFER)
        return BuscarEnBuffer_Error_Posicion_De_Busqueda_Mayor_A_Longitud_Buffer;
    if (LONGITUD_DEL_ELEMENTO >= LONGITUD_DEL_BUFFER)
        return BuscarEnBuffer_Error_Longitud_Elemento_Mayor_A_Longitud_Buffer;
    if (POSICION_DE_BUSQUEDA_O_CERO > (LONGITUD_DEL_BUFFER - LONGITUD_DEL_ELEMENTO))
        return BuscarEnBuffer_Error_Posicion_De_Busqueda_Fuera_De_Los_Limites;

        
    size_t UbByte = POSICION_DE_BUSQUEDA_O_CERO;

    //          0x11    0x22    0x33    0x44    0x55    0x66 == 6 byte
    //          i=0     i=1     i=2     i=3     i=4     i=5
    // limiteUb:                                ^^^^
    // 0x1122 == 2 byte
    // Limite = 6-2 = 4 

    Byte_t *BufferB = BUFFER;
    Byte_t *ElementoB = ELEMENTO;
    Bool_t Iguales = No;

    while (UbByte <= LONGITUD_DEL_BUFFER-LONGITUD_DEL_ELEMENTO) {
        if (BufferB[UbByte] == ElementoB[0]) {
            size_t i_Elem = 0;
            while (i_Elem < LONGITUD_DEL_ELEMENTO) {
                if (BufferB[UbByte+i_Elem] == ElementoB[i_Elem]) {
                    Iguales = Si;
                } else {
                    Iguales = No;
                    break;
                }
                ++i_Elem;
            }
        } else {
            Iguales = No;
        }

        if (Iguales) break;
        ++UbByte;
    }

    if (!Iguales) {
        return INFO_BuscarEnBuffer__Elemento_No_Encontrado;
    }

    if (UBICACION_RESULTANTE_EN_BYTE != NULL)
        *UBICACION_RESULTANTE_EN_BYTE = UbByte;

    return INFO_BuscarEnBuffer__Elemento_Encontrado;
}


/*----------------------------------------------------------------------------*/
/*----------------------------------------------------------------------------*/


Byte_t DesplazarBuffer(
    Byte_t *BUFFER,
    size_t LONGITUD_DE_BUFFER,
    size_t CANTIDAD_DE_DESPLAZAMIENTO,
    Bool_t HACIA_LA_IZQUIERDA,
    Bool_t A_UNIDAD_DE_BYTE,
    Bool_t DESPLAZAMIENTO_CIRCULAR
) {
    if (BUFFER == NULL)
        return DesplazarBuffer_Error_Puntero_Buffer_NULL;
    if (LONGITUD_DE_BUFFER == 0)
        return DesplazarBuffer_Error_Longitud_Es_Cero;
    if (CANTIDAD_DE_DESPLAZAMIENTO == 0)
        return 0;
    
    if (A_UNIDAD_DE_BYTE == Si) {
        if (CANTIDAD_DE_DESPLAZAMIENTO >= LONGITUD_DE_BUFFER) {
            if (DESPLAZAMIENTO_CIRCULAR == No) {
                LimpiarBuffer(BUFFER, LONGITUD_DE_BUFFER);
                // Pruebas de que pueden haber contratos justos en C (XD):
                // |   Byte_t LimpiarBuffer(Byte_t *BUFFER, size_t LONGITUD_DE_BUFFER)
                return 0;
            }
        }
        size_t i = 0;    // es para la cantidad de desplazamiento

        // 0x12 34 56 78 -circular-> 0x78 12 34 56
        if (DESPLAZAMIENTO_CIRCULAR == Si) {
            if (LONGITUD_DE_BUFFER == 1)
                return 0; // no tiene sentido hacer la operación con una longitud de 1.
            
            while (i < CANTIDAD_DE_DESPLAZAMIENTO) {

                if (HACIA_LA_IZQUIERDA == Si) {
                    size_t des = LONGITUD_DE_BUFFER - 1;
                    Byte_t actual = BUFFER[des];
                    Byte_t adelante = 0;

                    while (des > 0) {
                        adelante = BUFFER[des - 1];

                        BUFFER[des - 1] = actual;
                        actual = adelante;

                        --des;
                    }

                    BUFFER[LONGITUD_DE_BUFFER - 1] = actual;
                } else {
                    size_t des = 0; // indice del buffer para desreferencia
                    Byte_t actual = 0;
                    Byte_t adelante = 0;
                    actual = BUFFER[des];

                    while (des < LONGITUD_DE_BUFFER) {
                        if (des >= (LONGITUD_DE_BUFFER-1)) {
                            adelante = BUFFER[des-(LONGITUD_DE_BUFFER-1)];
                        } else {
                            adelante = BUFFER[des+1];
                        }

                        if (des >= (LONGITUD_DE_BUFFER-1)) {
                            BUFFER[des-(LONGITUD_DE_BUFFER-1)] = actual;
                        } else {
                            BUFFER[des+1] = actual;
                        }
                        actual = adelante;

                        ++des;
                    }
                }
                
                ++i;
            }
        } else {
            if (LONGITUD_DE_BUFFER == 1) {
                *BUFFER = 0;
                return 0;
            }

            while (i < CANTIDAD_DE_DESPLAZAMIENTO) {
                
                if (HACIA_LA_IZQUIERDA == Si) {
                    size_t des = LONGITUD_DE_BUFFER-1;
                    Byte_t tmp1 = 0;
                    Byte_t tmp2 = 0;
                    Bool_t hay_ceros = Si;

                    while (des > 0) {
                        if (BUFFER[des] == 0x00 && hay_ceros) {
                            --des;
                        } else {
                            if (hay_ceros) {
                                tmp1 = BUFFER[des];
                                tmp2 = BUFFER[des-1];

                                BUFFER[des] = 0x00;
                                BUFFER[des-1] = tmp1;
                            } else {
                                tmp1 = BUFFER[des-1];
                                BUFFER[des-1] = tmp2;
                                tmp2 = tmp1;
                            }

                            hay_ceros = No;

                            --des;
                        }

                        if (des == 0) {
                            if (hay_ceros)
                                BUFFER[0] = 0;
                            break;
                        }
                    }

                    if (hay_ceros) {
                        return 0;
                        // ya no hace falta hacer más desplazamiento no circular.
                    }

                } else {
                    size_t des = 0;
                    Byte_t tmp1 = 0;
                    Byte_t tmp2 = 0;
                    Bool_t hay_ceros = Si;

                    while (des < LONGITUD_DE_BUFFER) {
                        if (BUFFER[des] == 0x00 && hay_ceros) {
                            ++des;
                        } else {
                            if (hay_ceros) {
                                tmp1 = BUFFER[des];
                                tmp2 = BUFFER[des+1];

                                BUFFER[des] = 0x00;
                                BUFFER[des+1] = tmp1;
                            } else {
                                tmp1 = BUFFER[des+1];
                                BUFFER[des+1] = tmp2;
                                tmp2 = tmp1;
                            }
                            hay_ceros = No;

                            ++des;
                        }

                        if (des >= (LONGITUD_DE_BUFFER - 1)) {
                            if (hay_ceros)
                                BUFFER[des] = 0;
                            break;
                        }
                    }

                    if (hay_ceros) {
                        return 0;
                        // ya no hace falta hacer más desplazamiento no circular.
                    }
                }
                ++i;
            }
        }

        
    } else {
        if ((CANTIDAD_DE_DESPLAZAMIENTO / 8) >= LONGITUD_DE_BUFFER) {
            if (DESPLAZAMIENTO_CIRCULAR == No) {
                LimpiarBuffer(BUFFER, LONGITUD_DE_BUFFER);
                return 0;
            }
        }

        if (DESPLAZAMIENTO_CIRCULAR == Si) {
            if (HACIA_LA_IZQUIERDA == Si) {

            } else {

            }
        } else {
            if (HACIA_LA_IZQUIERDA == Si) {

            } else {
                
            }
        }
    }
    
    return 0;
}
