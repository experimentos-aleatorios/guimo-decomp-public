extern unsigned int strlen(const char *);

extern void g_6810c(char *, const char *);
extern int g_67bfc(char *, const char *, ...);
extern void g_68590(void);
extern int g_687e4(void);
extern int g_68784(void);
extern void g_4fedc(void *, int);
extern void g_683d0(int);
extern void g_683ac(int);
extern void g_68264(int, int);
extern int g_68bb0(const char *, ...);
extern int g_692a4(unsigned int, void *);
extern int g_4c02c(void *, char *);
extern int g_4c2cc(void *, char *, int, int, int, int, int, int, int);
extern int g_674ac(const char *, const char *);
extern void *g_67134(const char *, const char *);
extern int g_69318(void *, const char *, ...);
extern int g_673d8(void *);

struct diskfree_t {
    unsigned short total_clusters;
    unsigned short avail_clusters;
    unsigned short sectors_per_cluster;
    unsigned short bytes_per_sector;
};

#define S(a) ((const char *)(a))

#define DRAW_BANNER() \
    g_68590(); \
    while (g_687e4()) \
        g_68784(); \
    g_683d0(1); \
    g_683ac(14); \
    g_68264(1, 1); \
    g_68bb0(S(0x4ca23)); \
    g_68264(1, 2); \
    g_68bb0(S(0x4ca76)); \
    g_68264(1, 3); \
    g_68bb0(S(0x4ca23)); \
    g_683d0(0)

int t_4debc(void *obj, int serial, int needed_bytes, int auto_mode, int has_zip, unsigned char card_mask)
{
    char serial_str[0x100];
    char f_name[0x100];
    char f_addr[0x100];
    char f_city[0x100];
    char f_state[0x100];
    char f_zip[0x100];
    char f_country[0x100];
    char f_phone[0x100];
    char f_email[0x100];
    char f_code[0x100];
    char f_card[0x400];
    char f_expire[0x100];
    const char *card_names[5];
    int card_en[5];
    char card_chk[5][0x100];
    int card_col[5];
    char card_line[0x100];
    struct diskfree_t df;
    int key = 0;
    int field = 0;
    int form_y = 12;
    int err_field = 0;
    int draw_form = 1;
    int num_cards;
    int card_sel;
    int encrypt_cc;
    int i;
    char ch;
    void *fp;

    card_names[0] = S(0x4c9df);
    card_names[1] = S(0x4c9e4);
    card_names[2] = S(0x4c9ef);
    card_names[3] = S(0x4c9f6);
    card_names[4] = S(0x4c9fc);

    num_cards = 0;
    encrypt_cc = 0;
    if (card_mask & 1) { card_en[0] = 1; num_cards++; } else card_en[0] = 0;
    if (card_mask & 2) { card_en[1] = 1; num_cards++; } else card_en[1] = 0;
    if (card_mask & 4) { card_en[2] = 1; num_cards++; } else card_en[2] = 0;
    if (card_mask & 8) { card_en[3] = 1; num_cards++; } else card_en[3] = 0;
    if (card_mask & 16) { card_en[4] = 1; num_cards++; } else card_en[4] = 0;

    f_name[0] = 0;
    f_addr[0] = 0;
    f_city[0] = 0;
    f_state[0] = 0;
    f_zip[0] = 0;
    f_country[0] = 0;
    f_phone[0] = 0;
    f_email[0] = 0;
    serial_str[0] = 0;
    f_code[0] = 0;
    f_card[0] = 0;
    f_expire[0] = 0;

    for (i = 0; i <= 4; i++) {
        card_chk[i][0] = 0;
        card_col[i] = 15;
    }

    *(int *)(card_line + 0) = *(const int *)0x4ca0c;
    *(int *)(card_line + 4) = *(const int *)0x4ca10;
    *(int *)(card_line + 8) = *(const int *)0x4ca14;
    card_line[12] = *(const char *)0x4ca18;

    for (i = 0; i <= 4; i++) {
        if (card_en[i] == 1) {
            g_6810c(card_line, S(0x4ca19));
            card_col[i] = strlen(card_line) - 1;
            g_6810c(card_line, card_names[i]);
        }
    }

    if (auto_mode == 1) {
        g_67bfc(serial_str, S(0x4ca1e), serial);
        encrypt_cc = 0;
    } else {
        g_68590();
        while (g_687e4())
            g_68784();
        g_4fedc(obj, 1);
        g_4fedc(obj, 0);
        g_4fedc(obj, 3);
        g_4fedc(obj, 2);

        g_683d0(1);
        g_683ac(14);
        g_68264(1, 1);
        g_68bb0(S(0x4ca23));
        g_68264(1, 2);
        g_68bb0(S(0x4ca76));
        g_68264(1, 3);
        g_68bb0(S(0x4ca23));
        g_683d0(0);
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(0x4cac9));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(0x4cafb));
        g_68264(1, 8);
        g_683ac(13);
        g_68bb0(S(0x4cb4e));
        g_68264(1, 9);
        g_683ac(1);
        g_68bb0(S(0x4cafb));
        g_68264(1, 11);
        g_683ac(9);
        g_68bb0(S(0x4cba2));
        g_683ac(0x8e);
        g_68bb0(S(0x4cbc4));
        g_683ac(9);
        g_68bb0(S(0x4cbc8));

        if (needed_bytes == 0) {
            if (has_zip == 0) {
                g_68264(1, 13);
                g_683ac(9);
                g_68bb0(S(0x4cbe2));
                g_68bb0(S(0x4cc26));
                g_683ac(13);
                g_68bb0(S(0x4cc6e));
                g_683ac(9);
                g_68bb0(S(0x4cc9f));
                g_683ac(4);
                g_68264(1, 24);
                g_68bb0(S(0x4cce6));
                g_68784();
                g_683d0(0);
                g_683ac(7);
                g_68590();
                return 2;
            }
            if (has_zip == 1) {
                g_68264(1, 13);
                g_683ac(9);
                g_68bb0(S(0x4cd34));
                g_683ac(11);
                g_68bb0(S(0x4cd70));
                g_683ac(9);
                g_68bb0(S(0x4cdb2));
                g_683ac(4);
                g_68264(1, 24);
                g_68bb0(S(0x4cce6));
                g_68784();
                g_683d0(0);
                g_683ac(7);
                g_68590();
                return 2;
            }
        }

        g_68264(1, 13);
        g_683ac(9);
        g_68bb0(S(0x4cdf4));
        g_683ac(13);
        g_68bb0(S(0x4ce30));

        do {
            ch = g_68784();
        } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

        if (ch == 'N' || ch == 'n') {
            DRAW_BANNER();
            g_683ac(9);
            g_68264(1, 5);
            g_68bb0(S(0x4cac9));
            g_68264(1, 6);
            g_683ac(1);
            g_68bb0(S(0x4cafb));
            g_68264(1, 8);
            g_683ac(9);
            g_68bb0(S(0x4ce6f));
            g_683ac(13);
            g_68bb0(S(0x4ceb9));
            g_683ac(4);
            g_68264(1, 24);
            g_68bb0(S(0x4cce6));
            g_68784();
            g_68590();
            return 2;
        }

        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(0x4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(0x4cafb));
        g_68264(1, 8);
        g_683ac(9);
        g_68bb0(S(0x4cf17));
        g_4fedc(obj, 1);
        g_68bb0(S(0x4cf5d));
        g_683ac(13);
        g_68bb0(S(0x4cf9c));

        do {
            ch = g_68784();
        } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

        if (ch == 'Y' || ch == 'y') {
            if (g_692a4(0, &df) == 0) {
                unsigned int free_bytes = (unsigned int)df.avail_clusters * df.bytes_per_sector * df.sectors_per_cluster;
                if ((unsigned int)needed_bytes >= free_bytes) {
                    DRAW_BANNER();
                    g_683ac(9);
                    g_68264(1, 5);
                    g_68bb0(S(0x4cee8));
                    g_68264(1, 6);
                    g_683ac(1);
                    g_68bb0(S(0x4cafb));
                    g_68264(1, 8);
                    g_683ac(9);
                    g_68bb0(S(0x4cfd5));
                    g_68bb0(S(0x4d014), needed_bytes / 1024);
                    g_683ac(13);
                    g_68bb0(S(0x4d056));
                    do {
                        ch = g_68784();
                    } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');
                    if (ch == 'n' || ch == 'N') {
                        g_683d0(0);
                        g_683ac(7);
                        g_68590();
                        return 0;
                    }
                }
            }

            {
                char expected_code[0x100];
                int ok;
                DRAW_BANNER();
                g_683ac(9);
                g_68264(1, 5);
                g_68bb0(S(0x4cee8));
                g_68264(1, 6);
                g_683ac(1);
                g_68bb0(S(0x4cafb));
                g_68264(1, 8);
                g_683ac(9);
                g_68bb0(S(0x4d089));
                g_683ac(13);
                g_68264(33, 10);
                g_68bb0(S(0x4d0cb));

                g_67bfc(expected_code, S(0x4d0dc), serial);
                ok = g_4c02c(obj, expected_code);

                do {
                    key = g_4c2cc(obj, f_code, 10, 35, 10, 13, 5, 0, 0);
                } while (key != 13 && key != 27);

                if (key == 27)
                    goto canceled;

                if (g_674ac(f_code, expected_code) != 0 || ok == 0) {
                wrong_code:
                    DRAW_BANNER();
                    g_683ac(9);
                    g_68264(1, 5);
                    g_68bb0(S(0x4cee8));
                    g_68264(1, 6);
                    g_683ac(1);
                    g_68bb0(S(0x4cafb));
                    g_68264(1, 8);
                    g_683ac(9);
                    g_68bb0(S(0x4d0e2));
                    goto exit_cancel;
                }

                if (g_674ac(f_code, expected_code) != 0)
                    goto wrong_code;
                DRAW_BANNER();
                g_68264(1, 5);
                g_683ac(0x8e);
                g_68bb0(S(0x4d118));
                if (g_674ac(f_code, expected_code) != 0)
                    goto wrong_code;
                g_68264(1, 6);
                g_683ac(1);
                g_68bb0(S(0x4cafb));
                g_68264(1, 8);
                g_683ac(9);
                g_68bb0(S(0x4d14c));
                g_68bb0(S(0x4d190));
                g_68bb0(S(0x4d1dc));
                g_68bb0(S(0x4d221));
                g_68bb0(S(0x4d265));
                g_683ac(13);
                g_68bb0(S(0x4d2a3));
                if (g_674ac(f_code, expected_code) != 0)
                    goto wrong_code;
                g_683ac(4);
                g_68264(1, 24);
                g_68bb0(S(0x4d2d1));
                g_68784();
                if (ok != 1)
                    goto wrong_code;
                g_68590();
                while (g_687e4())
                    g_68784();
                return 1;
            }
        }

        g_67bfc(serial_str, S(0x4ca1e), serial);
        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(0x4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(0x4cafb));

        form_top:
            if (err_field > 0) {
                g_683ac(0x8e);
                g_68264(12, form_y + err_field - 1);
                g_68bb0(S(0x4d31f));
            }
            g_68264(1, 8);
            g_683ac(9);
            g_68bb0(S(0x4d323));
            g_68bb0(S(0x4d368));
            g_68bb0(S(0x4d3aa));
            g_683ac(4);
            if (err_field == 0) {
                g_68bb0(S(0x4d3ec));
            } else {
                g_68bb0(S(0x4d423));
                do {
                    ch = g_68784();
                } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');
                if (ch == 'N' || ch == 'n') {
                canceled:
                    DRAW_BANNER();
                    g_683ac(9);
                    g_68264(1, 5);
                    g_68bb0(S(0x4cee8));
                    g_68264(1, 6);
                    g_683ac(1);
                    g_68bb0(S(0x4cafb));
                    g_68264(1, 8);
                    g_683ac(9);
                    g_68bb0(S(0x4d461));
                exit_cancel:
                    g_683ac(13);
                    g_68bb0(S(0x4ceb9));
                    g_683ac(4);
                    g_68264(1, 24);
                    g_68bb0(S(0x4cce6));
                    g_68784();
                    g_68590();
                    return 2;
                }
                g_683ac(4);
                g_68bb0(S(0x4d499));
            }

            if (err_field > 0) {
                g_683ac(13);
                g_68264(12, form_y + err_field - 1);
                g_68bb0(S(0x4d31f));
                field = err_field - 1;
                err_field = 0;
            }

            if (draw_form == 1) {
                g_68264(1, form_y++);
                g_683ac(5);
                g_68bb0(S(0x4d4d9));
                g_68264(1, form_y);
                g_683ac(13);
                draw_form = 0;
                g_68bb0(S(0x4d52c));
                g_68bb0(S(0x4d53b));
                g_68bb0(S(0x4d54a));
                g_68bb0(S(0x4d559));
                g_68bb0(S(0x4d568));
                g_68bb0(S(0x4d577));
                g_68bb0(S(0x4d586));
                g_68bb0(S(0x4d595));
                g_68bb0(S(0x4d5a4), card_line);
                g_68bb0(S(0x4d5a9));
                g_68bb0(S(0x4d5b8));
                g_683ac(5);
                g_68bb0(S(0x4d5c7));
            }

            card_sel = 1;
            do {
                switch (field) {
                case 0:
                    key = g_4c2cc(obj, f_name, 60, 14, form_y, 13, 5, 0, 0);
                    break;
                case 1:
                    key = g_4c2cc(obj, f_addr, 60, 14, form_y + 1, 13, 5, 0, 0);
                    break;
                case 2:
                    key = g_4c2cc(obj, f_city, 60, 14, form_y + 2, 13, 5, 0, 0);
                    break;
                case 3:
                    key = g_4c2cc(obj, f_state, 60, 14, form_y + 3, 13, 5, 0, 0);
                    break;
                case 4:
                    key = g_4c2cc(obj, f_zip, 60, 14, form_y + 4, 13, 5, 0, 0);
                    break;
                case 5:
                    key = g_4c2cc(obj, f_country, 60, 14, form_y + 5, 13, 5, 0, 0);
                    break;
                case 6:
                    key = g_4c2cc(obj, f_phone, 60, 14, form_y + 6, 13, 5, 0, 0);
                    break;
                case 7:
                    key = g_4c2cc(obj, f_email, 60, 14, form_y + 7, 13, 5, 0, 0);
                    break;
                case 8:
                    for (;;) {
                        int rem = card_sel;
                        int idx;
                        int was_set;
                        for (idx = 0; idx <= 4; idx++) {
                            if (card_en[idx] == 1) {
                                rem--;
                                if (rem <= 0)
                                    break;
                            }
                        }
                        if (card_chk[idx][0] != 0)
                            was_set = 1;
                        else
                            was_set = 0;
                        key = g_4c2cc(obj, card_chk[idx], 1, card_col[idx], form_y + 8, 13, 5, 0, 1);
                        if (key == 27)
                            break;
                        if (key == 0x4b) {
                            card_sel--;
                            if (card_sel == 0)
                                card_sel = num_cards;
                        } else if (key == 0x4d) {
                            card_sel++;
                            if (card_sel > num_cards)
                                card_sel = 1;
                        } else if (key == 0x48) {
                            field--;
                            key = 0;
                            break;
                        } else if (key == 0x50 || key == 13 || key == 9) {
                            field++;
                            key = 0;
                            break;
                        } else if (was_set == 1 && card_chk[idx][0] == ' ') {
                            for (i = 0; i <= 4; i++) {
                                card_chk[i][0] = 0;
                                if (card_en[i] == 1) {
                                    g_68264(card_col[i], form_y + 8);
                                    g_68bb0(S(0x4c2bc));
                                }
                            }
                        } else if (was_set == 0 && card_chk[idx][0] != 0) {
                            card_chk[idx][0] = 'x';
                            for (i = 0; i <= 4; i++) {
                                if (i != idx) {
                                    card_chk[i][0] = 0;
                                    if (card_en[i] == 1) {
                                        g_68264(card_col[i], form_y + 8);
                                        g_68bb0(S(0x4c2bc));
                                    }
                                } else {
                                    g_68264(card_col[i], form_y + 8);
                                    g_68bb0(S(0x4d618));
                                }
                            }
                        } else if (was_set == 1 && card_chk[idx][0] != 0) {
                            card_chk[idx][0] = 'x';
                        }
                    }
                    break;
                case 9:
                    key = g_4c2cc(obj, f_card, 20, 14, form_y + 9, 13, 5, 1, 0);
                    break;
                case 10:
                    key = g_4c2cc(obj, f_expire, 10, 14, form_y + 10, 13, 5, 0, 0);
                    break;
                }
                if (key == 0x48) {
                    field--;
                    if (field < 0)
                        field = 10;
                }
                if (key == 0x50 || key == 13 || key == 9) {
                    field++;
                    if (field > 10)
                        field = 0;
                }
            } while (key != 27);

            if (f_expire[0] == 0)
                err_field = 11;
            {
                unsigned char bad = 0;
                if (strlen(f_card) <= 9 || strlen(f_card) > 20)
                    bad = 1;
                if (bad)
                    err_field = 10;
            }
            {
                unsigned char bad = 0;
                if (strlen(f_card) <= 9 || strlen(f_card) > 20)
                    bad = 1;
                if (bad)
                    err_field = 10;
            }
            if (f_card[0] == 0)
                err_field = 10;
            {
                int cnt = 0;
                for (i = 0; i <= 4; i++) {
                    if (card_en[i] == 1 && card_chk[i][0] != 0)
                        cnt++;
                }
                if (cnt == 0)
                    err_field = 9;
            }
            if (f_country[0] == 0)
                err_field = 6;
            if (f_city[0] == 0)
                err_field = 3;
            if (f_addr[0] == 0)
                err_field = 2;
            if (f_name[0] == 0)
                err_field = 1;
        if (err_field > 0)
            goto form_top;

        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(0x4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(0x4cafb));
        g_68264(1, 8);
        g_683ac(9);
        g_68bb0(S(0x4d61a));
        g_68bb0(S(0x4d663));
        g_68bb0(S(0x4d6ab));
        g_68bb0(S(0x4d6f0));
        g_683ac(13);
        g_68bb0(S(0x4d738));

        do {
            ch = g_68784();
        } while (ch != 'y' && ch != 'Y' && ch != 'n' && ch != 'N');

        if (ch == 'Y' || ch == 'y')
            encrypt_cc = 1;
        else
            encrypt_cc = 0;

        DRAW_BANNER();
        g_683ac(9);
        g_68264(1, 5);
        g_68bb0(S(0x4cee8));
        g_68264(1, 6);
        g_683ac(1);
        g_68bb0(S(0x4cafb));
        g_68264(1, 8);
        g_683ac(9);
        g_68bb0(S(0x4d77b));
        g_68bb0(S(0x4d7c4));
        g_68bb0(S(0x4d811));
        g_68bb0(S(0x4d85d));
        g_68bb0(S(0x4d898));
        g_68bb0(S(0x4d8d6));
        g_683ac(13);
        g_68bb0(S(0x4d2a3));
        g_683ac(4);
        g_68264(1, 24);
        g_68bb0(S(0x4d913));
        g_68784();
    }

    fp = g_67134(S(0x4d965), S(0x4d961));
    if (fp == 0) {
        g_683d0(0);
        g_683ac(7);
        g_68590();
        return 0;
    }

    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4d972));
    g_69318(fp, S(0x4d9c2));
    g_69318(fp, S(0x4d972));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4da10));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4da48));
    g_69318(fp, S(0x4da84));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4daa0), f_name);
    g_69318(fp, S(0x4dab5), f_addr);
    g_69318(fp, S(0x4daca), f_city);
    g_69318(fp, S(0x4dadf), f_state);
    g_69318(fp, S(0x4daf4), f_zip);
    g_69318(fp, S(0x4db09), f_country);
    g_69318(fp, S(0x4db1e), f_phone);
    g_69318(fp, S(0x4db33), f_email);
    g_69318(fp, S(0x4d96f));

    for (i = 0; i <= 4; i++) {
        if (card_en[i] == 1 && card_chk[i][0] == 'x')
            card_line[card_col[i] - 1] = 'x';
    }
    g_69318(fp, S(0x4db48), card_line);

    if (encrypt_cc == 0) {
        g_69318(fp, S(0x4db50), f_card);
    } else {
        g_4fedc(obj, 0);
        g_4c02c(obj, f_card);
        g_69318(fp, S(0x4db65), f_card);
    }

    g_69318(fp, S(0x4db86), f_expire);
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4db9b), serial_str);
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4d972));
    g_69318(fp, S(0x4dbce));
    g_69318(fp, S(0x4dbef));
    g_69318(fp, S(0x4dc13));
    g_69318(fp, S(0x4dc2b));
    g_69318(fp, S(0x4dc4a));
    g_69318(fp, S(0x4d972));
    g_673d8(fp);

    fp = g_67134(S(0x4dc6a), S(0x4d961));
    if (fp == 0) {
        g_683d0(0);
        g_683ac(7);
        g_68590();
        return 0;
    }

    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4d972));
    g_69318(fp, S(0x4d9c2));
    g_69318(fp, S(0x4d972));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4dc76));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4dcad));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4daa0), f_name);
    g_69318(fp, S(0x4dab5), f_addr);
    g_69318(fp, S(0x4daca), f_city);
    g_69318(fp, S(0x4dadf), f_state);
    g_69318(fp, S(0x4daf4), f_zip);
    g_69318(fp, S(0x4db09), f_country);
    g_69318(fp, S(0x4db1e), f_phone);
    g_69318(fp, S(0x4db33), f_email);
    g_69318(fp, S(0x4dcc5));
    g_69318(fp, S(0x4dcfc));
    g_69318(fp, S(0x4dd15));
    g_69318(fp, S(0x4dd61));
    g_69318(fp, S(0x4dda9));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4ddf9));
    g_69318(fp, S(0x4de49));
    g_69318(fp, S(0x4de49));
    g_69318(fp, S(0x4de49));
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4db9b), serial_str);
    g_69318(fp, S(0x4d96f));
    g_69318(fp, S(0x4d972));
    g_69318(fp, S(0x4dbce));
    g_69318(fp, S(0x4dbef));
    g_69318(fp, S(0x4dc13));
    g_69318(fp, S(0x4dc2b));
    g_69318(fp, S(0x4de99));
    g_69318(fp, S(0x4d972));
    g_673d8(fp);

    if (auto_mode != 1) {
        g_683d0(0);
        g_683ac(7);
        g_68590();
        return 0;
    }
    return 0;
}

const char t_4fccd[526] =
    "AZXWVRHYLO\0"
    "QPIEJFBCMO\0"
    "2S3G4J5K6B\0"
    "8976405312\0"
    "GFJDKEOWPX\0"
    "CD8WF7YJ42\0"
    "65BRAZIL97\0"
    "123GUIMO45\0"
    "1D368IRENM\0"
    "AM4KRIUHGF\0"
    "46CO093ABD\0"
    "JACKINBOX7\0"
    "321CHRIS75\0"
    "AMOJU12435\0"
    "3QU2TV1ZOL\0"
    "XYZABDECFG\0"
    "HJIKMLNPOQ\0"
    "7D5G8HKL13\0"
    "SLFO432XPW\0"
    "MN347BULET\0"
    "LHS3UTZ0NV\0"
    "2ZW7N8D3OU\0"
    "OI21AU80YE\0"
    "B6KX17ZG3L\0"
    "PQAOCUBRMD\0"
    "FHSKOEBMZ4\0"
    "5647382910\0"
    "0192837465\0"
    "D12R4E6B8N\0"
    "JG2TRCABPO\0"
    "38942O1657\0"
    "A4J3TE5F1G\0"
    "E5J3TA4F1G\0"
    "D13R4E6B8N\0"
    "5192837460\0"
    "FHSK0EBMZ4\0"
    "B8KX17ZG3L\0"
    "IO21AU80YE\0"
    "2ZW7M8D3OU\0"
    "LHS0UTZ3NV\0"
    "N347BULETA\0"
    "7D5G8KHL13\0"
    "123CHRIS75\0"
    "7JACKINBOX\0"
    "45GUIMO678\0"
    "9754BRAZIL\0"
    "9765BRAZIL\0"
    "Hacking?";
