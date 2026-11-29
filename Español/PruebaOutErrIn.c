#include "./Para_Windows/Entrada_y_Salida/EntradaSalidaWin.h"

#define ESCRIBIR(x, y) Escribir(x, (sizeof(x) - 1), NULL, y)

int main() {

    ESCRIBIR("PRUEBA DE STD_OUTPUT EN ESTE PROGRAMA\n\n", CONSOLA_OUTPUT);
    ESCRIBIR("PRUEBA DE STD_ERROR EN ESTE PROGRAMA TAMBIEN\n\n", CONSOLA_ERROR);

    char enter[12] = {0};
    ENTRADA_PARAMs params = {
        ._LONGITUD_DEL_BUFFER_ = 10,
        ._PUNTERO_BUFFER_DE_ENTRADA_ = enter,
        ._PERMITIR_CONFIGURACION_ = Si,
        .Campo_Configuracion
                .MOSTRAR_PROMPT_DE_ENTRADA = Si,
        .Campo_Configuracion
                ._PROMPT_DE_ENTRADA_TEXTO_C_ = "\n\nApriete enter>>> "
    };

    Byte_t error = Entrada(&params);
    if (error != 0) {
        return (int)error;
    }

    return 0;
}


/* comando:
    gcc PruebaOutErrIn.c ./Para_Windows/Entrada_y_Salida/EntradaSalidaWinI.c -o PruebaOutErrIn.exe
*/
