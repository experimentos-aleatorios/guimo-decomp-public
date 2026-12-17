extern "C" {
extern int g_8512c;
extern int g_7512c[];
extern const double g_73dec[];
extern unsigned char g_8516d;
extern unsigned char g_85150;
extern unsigned char g_85135;

extern void g_3890(void *, int);
extern void g_3a10(void *, void *);
extern int g_41d0(void *);
extern void g_42a0(void *, int, int, int, int, int);
extern void g_4550(void *, int);
extern void g_4630(void *, int);
extern void g_4770(void *);
extern void g_65e80(int, void *, void *, void *, void *, void *, int *);

#define rnd(d) ((g_8512c <= 0x3fff) ? (g_7512c[g_8512c++] % (d)) : (g_8512c = 0, g_7512c[0] % (d)))

int t_516fc(unsigned char *b60)
{
	int x[4], y[4], amp[4], dy[4], ang[4], dang[4], c[4], dc[4];
	int i, j;
	int d10 = 10;
	int c4b = 0x4b;
	int c0c = 0xc;
	int quit = 0;
	int redraw = 1;
	int life = 0x190;
	int hit = 0;
	int cnt;
	int r600;
	int cb7 = 0xb7;

	i = 0;
	r600 = 0x600;
	for (; i <= 3; i++) {
		ang[i] = 0;
		dang[i] = rnd(d10) + 1;
		amp[i] = rnd(r600);
		dy[i] = rnd(0x60) + 0x40;
		x[i] = 0x5b80;
		y[i] = c4b << 7;
		c[i] = 0;
		dc[i] = rnd(12) + 0x18;
		cnt = dc[i] >> 7;
		if (cnt != 0) {
			int dv = 16 / cnt;
			cnt = rnd(dv);
		}
		for (j = 0; j < cnt; j++) {
			c[i] += dc[i];
			if (c[i] > 0x7ff) {
				ang[i] = 0;
				dang[i] = rnd(d10) + 1;
				amp[i] = rnd(r600);
				dy[i] = rnd(0x60) + 0x40;
				x[i] = 0x5b80;
				y[i] = c4b << 7;
				c[i] = 0;
				dc[i] = rnd(12) + 0x18;
				break;
			} else {
				ang[i] += dang[i];
				if (ang[i] > 0x167)
					ang[i] -= 0x168;
				x[i] = (int)(g_73dec[ang[i]] * amp[i]) + 0x5b80;
				y[i] -= dy[i];
			}
		}
	}

	g_3a10(b60 + 4, b60 + 0x5cc4);
	g_4770(b60 + 4);
	{
		int a, b2, c2, d2, e2, f2;
		int x0 = 0;

		do {
			unsigned char *p = b60 + 4;
			int s600 = c0c << 7;
			g_3890(p, 0);
			g_42a0(p, *(int *)(b60 + 0x5c80), 0x53, 5, 0, 0);
			for (i = 0; i <= 3; i++) {
				g_42a0(p, *(int *)(b60 + 0x5c84 + (c[i] >> 7) * 4),
				       x[i] >> 7, y[i] >> 7, 0, 1);
				c[i] += dc[i];
				if (c[i] > 0x7ff) {
					ang[i] = 0;
					dang[i] = rnd(d10) + 1;
					amp[i] = rnd(s600);
					dy[i] = rnd(0x60) + 0x40;
					x[i] = cb7 << 7;
					y[i] = c4b << 7;
					c[i] = 0;
					dc[i] = rnd(12) + 0x18;
				} else {
					ang[i] += dang[i];
					if (ang[i] > 0x167)
						ang[i] -= 0x168;
					x0 = cb7 << 7;
					x[i] = x0 + (int)(g_73dec[ang[i]] * amp[i]);
					y[i] -= dy[i];
				}
			}
			g_41d0(p);
			if (redraw == 1) {
				redraw = 0;
				g_4630(p, 1);
			}
			{
				unsigned char flag = 0;
				int st;
				if (*(int *)(b60 + 0x4e6c) == 1 && (g_65e80(1, &f2, &e2, &d2, &c2, &b2, &a), b2 == 1))
					st = 1;
				else
					st = g_8516d;
				if (st == 1 || ((*(int *)(b60 + 0x4e6c) == 1 && (g_65e80(1, &f2, &e2, &d2, &c2, &b2, &a), 0)) || g_85150 == 1))
					flag = 1;
				if (flag)
					quit = 1;
			}
			if (*(int *)(b60 + 0x4e6c) == 1)
				g_65e80(1, &f2, &e2, &d2, &c2, &b2, &a);
			if (g_85135 == 1) {
				hit = 1;
				quit = 1;
			}
			if (--life <= 0)
				quit = 1;
		} while (quit == 0);
	}

	g_4550(b60 + 4, 1);
	g_3890(b60 + 4, 0);
	g_41d0(b60 + 4);
	return hit;
}
}
