/* Leitura minima de um quadro em um .plist de folha de sprites (Cocos2d). */
#include <stdio.h>
#include <string.h>

typedef struct { int x, y, w, h, girado; } Quadro;

static int ler_quadro(const char *texto, const char *nome, Quadro *q)
{
    char chave[128];
    snprintf(chave, sizeof chave, "<key>%s</key>", nome);

    const char *ini = strstr(texto, chave);
    if (!ini) return 0;
    const char *fim = strstr(ini, "</dict>");
    const char *r = strstr(ini, "<key>textureRect</key>");
    if (!fim || !r || r > fim) return 0;
    r = strstr(r, "<string>");
    if (!r || sscanf(r, "<string>{{%d,%d},{%d,%d}}", &q->x, &q->y, &q->w, &q->h) != 4)
        return 0;

    const char *g = strstr(ini, "<key>textureRotated</key>");
    q->girado = 0;
    if (g && g < fim) {
        g += strlen("<key>textureRotated</key>");
        g += strspn(g, " \t\r\n");
        q->girado = strncmp(g, "<true", 5) == 0;
    }
    return 1;
}
