#ifndef MENSAJE_ERROR_WIN_H
    #define MENSAJE_ERROR_WIN_H "NumCab: 7"

    #include "../../DefGeneral.h"
    #include "../DefErrorAPI.h"
    #include "../ProcesosAPI/DefInfo.h"
    #include "../../FuncGeneralAPI/DefInfoFuncGeneral.h"

    void ImprimirMensajeDeError(
        void*   PUNTERO__CODIGO_DE_RETORNO,
        U8      FUNCION_ESPECIFICA_DEL_ERROR,
        U32     NUMERO_DE_TABULACIONES_INICIALES
    );

    void ImprimirMensajeInfo(
        void*   PUNTERO__CODIGO_DE_RETORNO,
        U8      FUNCION_ESPECIFICA_DEL_ERROR,
        U32     NUMERO_DE_TABULACIONES_INICIALES
    );
#endif
