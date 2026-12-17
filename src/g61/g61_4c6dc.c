/* Row 0x4c6dc (G61_085D.O, carrier src/g61/g61.c, 6112 B exact slice).
 * Registration-code decoder (inverse of t_4c02c in src/g61/g61_4c02c.c),
 * followed by the 5,340-B .text string pool (0x4c9df..0x4deba) for the
 * registration/order/support form UI in row 0x4debc.
 */
extern unsigned int strlen(const char *);
extern void g_67484(char *, char *);

void t_4c6dc(char *table, char *b60)
{
    char buf[0x100];
    int i, j, k;

    k = strlen(b60) >> 1;
    for (j = 0, i = 0; i < (strlen(b60) >> 1); j++, i++) {
        k--;
        buf[j] = b60[k];
    }

    k = strlen(b60);
    i = strlen(b60) >> 1;
    for (j = i; i < strlen(b60); j++, i++) {
        k--;
        buf[j] = b60[k];
    }
    buf[strlen(b60)] = 0;

    g_67484(b60, buf);

    for (i = 0; i < strlen(b60); i++) {
        char c = b60[i];
        if ((unsigned char)(c + 0xd0) <= 9) {
            if (i % 2 == 1) {
                b60[i] = c + 1;
                if (b60[i] > 0x39)
                    b60[i] = 0x30;
            } else {
                b60[i] = c - 1;
                if (b60[i] < 0x30)
                    b60[i] = 0x39;
            }
        } else {
            if (i % 2 == 1) {
                b60[i] = c - 1;
                if (b60[i] < 0x41)
                    b60[i] = 0x5a;
            } else {
                b60[i] = c + 1;
                if (b60[i] > 0x5a)
                    b60[i] = 0x41;
            }
        }
    }

    for (i = 0; i < strlen(b60); i++) {
        for (j = 0; j <= 9; j++) {
            if (*(table + i * 11 + j) == b60[i]) {
                b60[i] = j + 0x30;
                break;
            }
        }
    }

    for (j = 0, i = 0; i < strlen(b60); j++, i++) {
        if ((i & 1) == 0)
            buf[j] = b60[((strlen(b60) - 1) & ~1) - i];
        else
            buf[j] = b60[i];
    }
    buf[j] = 0;

    g_67484(b60, buf);
}

const char tail_4c9df[] =
    "VISA\0"
    "MASTERCARD\0"
    "DINERS\0"
    "SOLLO\0"
    "AMERICANEXPRESS\0"
    "Credit Card:\0"
    " [ ]\0"
    "%08d\0"
    "                                                                                \r\n\0"
    "                                  G U I M O                                     \r\n\0"
    "                              Shareware Version\r\n\0"
    "________________________________________________________________________________\r\n\0"
    "                        Jack in the Box Computing 1997                           \r\n\0"
    "                    You can have \0"
    "NOW\0"
    " all of Guimo's action!\r\n\0"
    "                  You are just playing 1/5 of the full version.\r\n\r\n\0"
    "            Downloading the full version upgrade pack at our web site\r\n\0"
    "                               www.jackbox.com\r\n\0"
    "               you can play all the five levels for ONLY US$ 14.95\r\n\r\n\0"
    "                                                       Press any key to start\0"
    "                        You got the \"UPGRADE.ZIP\" file!\r\n\r\n\0"
    "                   Please unzip this file before registering!\r\n\r\n\0"
    "                  To do so, type the command \"pkunzip upgrade\".\r\n\0"
    "                        You got the \"UPGRADE.PAK\" file!\r\n\r\n\0"
    "                   Do you want to play the full version (Y/N)?\0"
    "             Remember, you're having only 20%% of Guimo's excitement!\n\r\n\r\0"
    "                                   HAVE FUN!\n\r\0"
    "                                 Registering\r\n\0"
    "             To register the full version, you need the access code\n\r\0"
    "                    provided by Jack in the Box Computing.\n\r\n\r\0"
    "                      Do you have the access code (Y/N)?\0"
    "                   Not enough free memory in your hard disk:\n\r\0"
    "               You need %d KBytes to install the full version\n\r\n\r\0"
    "                            Continue anyway (Y/N)?\0"
    "               Type the access code to install the full version\n\r\0"
    ">            <\n\r\0"
    "%08ld\0"
    "                               Wrong access code.\n\r\n\r\0"
    "                               Congratulations!\n\r\n\r\0"
    "                    Now you have all of Guimo's features enabled,\n\r\0"
    "             with five different levels of pure action waiting for you!\n\r\n\r\0"
    "                  Read your full manual in the file \"MANUAL.TXT\"\n\r\n\r\0"
    "                ...and don't forget to visit our web site to know\n\r\0"
    "                       more about your next coolest game!\n\r\n\r\0"
    "                                  HAVE FUN!\n\r\0"
    "                                                     What you're waiting for?\0"
    ":\r\n\0"
    "          To obtain the access code, fill the following order form\n\r\0"
    "             and send it to us by e-mail, fax or stardard mail.\n\r\0"
    "            You can play all the five levels for ONLY US$ 14.95\n\r\0"
    "                     When done, press [Esc] to exit.\n\r\0"
    "                Invalid field or field missing. Retype (Y/N)?\0"
    "                              Registering canceled.\n\r\n\r\0"
    "\r                     When done, press [Esc] to exit.         \n\0"
    "--------------------------------------------------------------------------------\r\n\0"
    "Name       :\n\r\0"
    "Address    :\n\r\0"
    "City       :\n\r\0"
    "State      :\n\r\0"
    "Zip Code   :\n\r\0"
    "Country    :\n\r\0"
    "Phone      :\n\r\0"
    "E-mail     :\n\r\0"
    "%s\n\r\0"
    "Card Number:\n\r\0"
    "Expire Date:\n\r\0"
    "--------------------------------------------------------------------------------\0"
    "x\0"
    "         This form was saved as plain text file, with name \"ORDER.TXT\"\n\r\0"
    "             You can send it by e-mail, fax or standard mail to us.\n\r\n\r\0"
    "              If you wish to send the file by e-mail we recommend,\n\r\0"
    "             for your security, to encrypt your credit card number.\n\r\n\r\0"
    "             Do you want to encrypt your credit card number (Y/N)?\0"
    "            Now you can review your form, editing the file \"ORDER.TXT\"\n\r\0"
    "          using any text editor, as EDIT, WORDPAD or even Window's WORD.\n\r\n\r\0"
    "         For your convenience, our address, fax number and e-mail address\n\r\0"
    "                        can be read in your form file.\n\r\n\r\0"
    "                    Jack in the Box Computing would like to\n\r\0"
    "                       congratulate you for your choice,\n\r\n\r\0"
    "                                                        Press any key to exit\0"
    "w+b\0"
    "ORDER.TXT\0"
    "\r\n\0"
    "-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-=-\r\n\0"
    "                                                  Jack in the Box Computing\r\n\0"
    "                      -= O R D E R I N G   F O R M =-\r\n\0"
    "   Product    : GUIMO Full Version (upgrade installation)\r\n\0"
    "   Price      : US$ 14.95\r\n\0"
    "   Name       : %s\r\n\0"
    "   Address    : %s\r\n\0"
    "   City       : %s\r\n\0"
    "   State      : %s\r\n\0"
    "   Zip Code   : %s\r\n\0"
    "   Country    : %s\r\n\0"
    "   Phone      : %s\r\n\0"
    "   E-mail     : %s\r\n\0"
    "   %s\r\n\0"
    "   Card Number: %s\r\n\0"
    "   Card Number: %s (encrypted)\r\n\0"
    "   Expire Date: %s\r\n\0"
    "   Serial #   : %s (internal use, do not change)\r\n\0"
    "   Address: Ave Cairu 1208/201\r\n\0"
    "            Porto Alegre - Brazil\r\n\0"
    "            90230 030\r\n\0"
    "   Fax    : +55 (51)343-3300\r\n\0"
    "   E-mail : order@jackbox.com\r\n\0"
    "SUPPORT.TXT\0"
    "                       -= S U P P O R T   F O R M =-\r\n\0"
    "   Product    : GUIMO\r\n\0"
    "   Machine    : [ ]486  [ ]Pentium   [ ]Other:______\r\n\0"
    "   Clock      : ___Mhz\r\n\0"
    "   RAM Memory : [ ]8Mb  [ ]12Mb      [ ]16Mb            [ ]more-than-16Mb\r\n\0"
    "   Op.System  : [ ]DOS  [ ]Windows-3 [ ]Windows-95      [ ]Windows-NT\r\n\0"
    "   SoundCard  : [ ]SoundBlaster-pro  [ ]SoundBlaster16  [ ]SoundBlaster-AWE32\r\n\0"
    "   Problem    : _____________________________________________________________\r\n\0"
    "                _____________________________________________________________\r\n\0"
    "   E-mail : support@jackbox.com\r\n";
