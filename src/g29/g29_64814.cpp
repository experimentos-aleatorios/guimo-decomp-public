/* cand_neon.c -- row 0x64814 (2158 B, src/g29/g29.c) MOD loader */
#include <string.h>
extern "C" {

struct sample {
	char *data;                 /* 0x00 */
	char name[22];              /* 0x04..0x19 */
	unsigned short len;         /* 0x1a */
	signed char finetune;       /* 0x1c */
	unsigned char volume;       /* 0x1d */
	unsigned short loop_start;  /* 0x1e */
	unsigned short loop_len;    /* 0x20 */
};

struct song {
	char title[20];             /* 0x00..0x13 */
	struct sample *samples;     /* 0x14 */
	unsigned char song_len;     /* 0x18 */
	unsigned char restart;      /* 0x19 */
	unsigned char order[128];   /* 0x1a..0x99 */
	char magic[4];              /* 0x9a..0x9d */
	unsigned char *patterns;    /* 0xa0 */
	int num_samples;            /* 0xa4 */
	int num_channels;           /* 0xa8 */
};

extern int g_8530c;
extern int g_86f94;
extern unsigned int g_85468[];
extern char g_85988[];

extern const char g_647bf[]; /* "Out of memory!" (15) */
extern const char g_647ce[]; /* "File not found!" (16) */
extern const char g_647de[]; /* "M.K." */
extern const char g_647e3[]; /* "FLT4" */
extern const char g_647e8[]; /* "M!K!" */
extern const char g_647ed[]; /* "6CHN" */
extern const char g_647f2[]; /* "8CHN" */
extern const char g_647f7[]; /* "Bad .MOD file!" (15) */

extern void *g_6634c(int);
extern void g_6649c(void *);
extern void g_1710(void *);
extern int g_1670(void *, const char *);
extern void g_18b0(void *, int, int);
extern int g_1a40(void *);
extern void g_1740(void *, void *, int);
extern unsigned char g_1810(void *);
extern unsigned short g_650e4(void *);

}
extern "C" struct song *t_64814(const char *filename, void *file)
{
	char sig[84];
	struct song *song;
	int i, num_patterns, j, k;
	unsigned char *p;
	int inst, eff, eff_param;
	unsigned int period;

	g_8530c += sizeof(struct song);
	song = (struct song *)g_6634c(sizeof(struct song));
	if (song == 0) {
		memcpy(g_85988, g_647bf, 15);
		return 0;
	}

	if (!g_1670(file, filename)) {
		memcpy(g_85988, g_647ce, 16);
		g_6649c(song);
		return 0;
	}

	g_18b0(file, 0, 2);
	g_1a40(file);
	g_18b0(file, 0x438, 0);
	g_1740(file, song->magic, 4);
	g_18b0(file, 0, 0);

	if (!memcmp(g_647de, song->magic, 4) ||
	    !memcmp(g_647e3, song->magic, 4) ||
	    !memcmp(g_647e8, song->magic, 4)) {
		song->num_samples = 31;
		song->num_channels = 4;
	} else if (!memcmp(g_647ed, song->magic, 4)) {
		song->num_samples = 31;
		song->num_channels = 6;
	} else if (!memcmp(g_647f2, song->magic, 4)) {
		song->num_samples = 31;
		song->num_channels = 8;
	} else {
		song->num_samples = 15;
		song->num_channels = 4;
	}

	g_8530c += song->num_samples * sizeof(struct sample);
	song->samples = (struct sample *)g_6634c(song->num_samples * sizeof(struct sample));
	if (song->samples == 0) {
		memcpy(g_85988, g_647bf, 15);
		g_1710(file);
		g_6649c(song);
		return 0;
	}

	g_1740(file, song->title, 20);
	for (i = 0; i < song->num_samples; i++) {
		g_1740(file, song->samples[i].name, 22);
		song->samples[i].name[21] = 0;
		song->samples[i].len = g_650e4(file);
		song->samples[i].finetune = g_1810(file);
		if (song->samples[i].finetune > 7)
			song->samples[i].finetune -= 16;
		song->samples[i].volume = g_1810(file);
		song->samples[i].loop_start = g_650e4(file);
		song->samples[i].loop_len = g_650e4(file);
		if (song->samples[i].loop_len == 2)
			song->samples[i].loop_len = 0;
		if (song->samples[i].loop_start + song->samples[i].loop_len > song->samples[i].len) {
			if (song->samples[i].loop_len > song->samples[i].len) {
				song->samples[i].loop_len = song->samples[i].len;
				song->samples[i].loop_start = 0;
			} else {
				song->samples[i].loop_start -= (song->samples[i].loop_start + song->samples[i].loop_len) - song->samples[i].len;
			}
		}
	}

	song->song_len = g_1810(file);
	if (song->song_len > 128) {
		g_1710(file);
		g_6649c(song->samples);
		g_6649c(song);
		memcpy(g_85988, g_647f7, 15);
		return 0;
	}
	song->restart = g_1810(file);
	g_1740(file, song->order, 128);
	if (song->num_samples == 31) {
		g_1740(file, sig, 4);
		if (memcmp(sig, song->magic, 4) != 0) {
			g_1710(file);
			g_6649c(song->samples);
			g_6649c(song);
			memcpy(g_85988, g_647f7, 15);
			return 0;
		}
	}

	num_patterns = 0;
	for (i = 0; i < 128; i++) {
		if (song->order[i] > num_patterns)
			num_patterns = song->order[i];
	}
	num_patterns++;
	g_86f94 = num_patterns;

	g_8530c += (num_patterns * song->num_channels) << 8;
	song->patterns = (unsigned char *)g_6634c((num_patterns * song->num_channels) << 8);
	if (song->patterns == 0) {
		memcpy(g_85988, g_647bf, 15);
		g_1710(file);
		g_6649c(song->samples);
		g_6649c(song);
		return 0;
	}

	g_1740(file, song->patterns, (num_patterns * song->num_channels) << 8);
	for (i = 0; i < num_patterns; i++) {
		p = song->patterns + ((i * song->num_channels) << 8);
		for (j = 0; j < (song->num_channels << 6); j++, p += 4) {
			inst = (unsigned char)((p[0] & 0xf0) | (p[2] >> 4));
			period = ((p[0] & 0x0f) << 8) | p[1];
			eff = p[2] & 0x0f;
			eff_param = p[3];
			for (k = 1; k <= 36; k++) {
				if (period > g_85468[k * 8] - 2 && period < g_85468[k * 8] + 2) {
					period = k * 8;
					k = 37;
				}
			}
			if (k != 38)
				period = 0xfff;
			p[0] = inst;
			p[1] = (eff << 4) | (period >> 8);
			p[2] = period;
			p[3] = eff_param;
		}
	}

	for (i = 0; i < song->num_samples; i++) {
		g_8530c += song->samples[i].len;
		song->samples[i].data = (char *)g_6634c(song->samples[i].len);
		if (song->samples[i].data == 0) {
			memcpy(g_85988, g_647bf, 15);
			g_1710(file);
			for (k = i - 1; k >= 0; k--)
				g_6649c(song->samples[k].data);
			g_6649c(song->samples);
			g_6649c(song->patterns);
			g_6649c(song);
			return 0;
		}
		g_1740(file, song->samples[i].data, song->samples[i].len);
	}

	g_1710(file);
	return song;
}
