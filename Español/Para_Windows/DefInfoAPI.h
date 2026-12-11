// DefInfoAPI.h

#ifndef DEF_INFO_API_H
    #define DEF_INFO_API_H "NumCab: 11"

    #define NublarInfo16(retorno)  (retorno & 0x00ff)
    #define NublarError16(retorno) (retorno & 0xff00)

    #define INFO_EsperaDeTerminacion__PROCESO_TERMINADO             0x0100
    #define INFO_EsperaDeTerminacion__TIEMPO_AGOTADO                0x0200

    #define INFO_CrearProceso__FLUJO_ERROR_NO_HEREDABLE  0x0100
    #define INFO_CrearProceso__FLUJO_INPUT_NO_HEREDABLE  0x0200
    #define INFO_CrearProceso__FLUJO_OUTPUT_NO_HEREDABLE 0x0400

    #define INFO_CompararBuffers__SiDiferencia1 0x0100
    #define INFO_CompararBuffers__SiDiferencia2 0x0200
    #define INFO_CompararBuffers__NoDiferencia  0x0000

    #define INFO_LeerBit__1     0x0100
    #define INFO_LeerBit__0     0x0000
#endif
