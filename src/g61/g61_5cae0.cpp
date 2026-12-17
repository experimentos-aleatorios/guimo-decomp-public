/* Row 0x5cae0..0x5d01f (1,344 B) -- Part 2 of slice 0x5b8dc..0x5d020 (original TU #2).
 * Exact byte-for-byte match (1,344/1,344 B, differing: 0, 0 B tail) under default g61 C++ flags
 * (-x c++ -O3 -Wall -fomit-frame-pointer -m486 -malign-functions=4 -malign-loops=2 -malign-jumps=4).
 * Zero EXTRA_FLAGS, zero __asm__, lawcheck --strict-code CLEAN.
 */
extern "C" {

extern int g_7329c;

extern void g_683ac(int);
extern void g_683d0(int);
extern void g_68590(void);
extern int g_68bb0(const char *, ...);
extern void g_693c4(int) __attribute__((noreturn));

void f_5cf70(int code)
{
    const char *msgs[2][11] = {
        {
            "ERRO FATAL: ",
            "Erro de inicializacao!",
            "Nao inicializou os graficos por falta de memoria!",
            "Nao encontrei arquivo de dados!",
            "Falta de memoria!",
            "Erro ao acessar arquivo de dados!",
            "Erro ao iniciar dispositivo de som!",
            "Arquivo GUIMO.JBC nao encontrado no diretorio atual.\r\n            Por favor, execute dentro do diretorio do Guimo!",
            "Para mais informacoes, execute \"MANUAL.EXE\".",
            "Voce esta executando diretamente do CDROM.\r\n            Instale no Hard Disk.",
            "Problemas durante a instalacao da versao completa.\r\n            Faltou espaco em disco."
        },
        {
            "FATAL ERROR: ",
            "Start up error!",
            "Graphics not initialized because there are not enough memory!",
            "Data file not found!",
            "Not enough memory!",
            "Error while acessing a data file!",
            "Error while starting sound device!",
            "File GUIMO.JBC not found in the current directory.\r\n             Please execute the game from Guimo's directory!",
            "For more information, execute \"MANUAL.EXE\".",
            "You are running directly from CDROM.\r\n             You must install in the Hard Disk.",
            "Problems while installing the full version.\r\n             Not enough disk space."
        }
    };

    if (code == 0)
        code = 1;
    g_683ac(7);
    g_683d0(0);
    g_68590();
    g_683ac(14);
    g_68bb0("\n\r%s", msgs[g_7329c][0]);
    g_683ac(9);
    g_68bb0("%s\r\n\r\n", msgs[g_7329c][code]);
    g_683ac(12);
    g_68bb0("%s\r\n", msgs[g_7329c][8]);
    g_693c4(1);
}

}
