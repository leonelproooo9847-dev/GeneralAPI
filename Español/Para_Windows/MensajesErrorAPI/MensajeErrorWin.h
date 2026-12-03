#ifndef MENSAJE_ERROR_WIN_H
    #define MENSAJE_ERROR_WIN_H "NumCab: 7"

    #include "../../DefGeneral.h"
    #include "../DefErrorAPI.h"
    #include "MensajesFuncion.h"

    void ImprimirMensajeDeError(
        void*  PUNTERO__CODIGO_DE_RETORNO,
        Byte_t FUNCION_ESPECIFICA_DEL_ERROR
    );
    //================================================
    // TODO: Solo se encuentra la declaración, pero no la implementación
    void ImprimirMensajeDeErrorOS(
        ADMIN_ERROR ERROR_DEL_SISTEMA_OPERATIVO
    );
#endif
