#ifndef MENSAJE_ERROR_WIN_H
    #define MENSAJE_ERROR_WIN_H "NumCab: 7"

    #include "../../DefGeneral.h"
    #include "../DefErrorAPI.h"
    #include "../ProcesosAPI/DefInfo.h"
    #include "MensajesFuncion.h"

    void ImprimirMensajeDeError(
        void*  PUNTERO__CODIGO_DE_RETORNO,
        Byte_t FUNCION_ESPECIFICA_DEL_ERROR
    );
#endif
