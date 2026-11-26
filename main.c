#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
#include <png.h>
#include "plist.h"

#define PASTA  "/dev_hdd0/gd_data/"
#define CHAO   560
#define LADO   120

static char *ler_texto(const char *caminho)
{
    FILE *f = fopen(caminho, "rb");
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *t = n > 0 ? malloc(n + 1) : NULL;
    if (t && fread(t, 1, n, f) == (size_t)n) t[n] = '\0';
    else { free(t); t = NULL; }
    fclose(f);
    return t;
}

static SDL_Texture *ler_png(SDL_Renderer *r, const char *caminho)
{
    png_image img;
    memset(&img, 0, sizeof img);
    img.version = PNG_IMAGE_VERSION;
    if (!png_image_begin_read_from_file(&img, caminho)) return NULL;

    img.format = PNG_FORMAT_RGBA;
    unsigned char *px = malloc(PNG_IMAGE_SIZE(img));
    if (!px || !png_image_finish_read(&img, NULL, px, 0, NULL)) {
        png_image_free(&img);
        free(px);
        return NULL;
    }
    SDL_Texture *t = SDL_CreateTexture(r, SDL_PIXELFORMAT_RGBA32,
                                       SDL_TEXTUREACCESS_STATIC, img.width, img.height);
    if (t) {
        SDL_UpdateTexture(t, NULL, px, img.width * 4);
        SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    }
    free(px);
    return t;
}

int main(int argc, char **argv)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) != 0) return 1;

    SDL_Window *janela = SDL_CreateWindow("GD Teste", SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED, 1280, 720, SDL_WINDOW_SHOWN);
    SDL_Renderer *r = janela ? SDL_CreateRenderer(janela, -1, 0) : NULL;
    if (!r) { SDL_Quit(); return 1; }
    SDL_RenderSetLogicalSize(r, 1280, 720);
    if (SDL_NumJoysticks() > 0) SDL_JoystickOpen(0);

    Quadro q;
    SDL_Texture *folha = ler_png(r, PASTA "player_01-hd.png");
    char *plist = ler_texto(PASTA "player_01-hd.plist");
    int ok = folha && plist && ler_quadro(plist, "player_01_001.png", &q);
    free(plist);

    float y = CHAO - LADO, vy = 0;
    int rodando = 1;
    while (rodando) {
        Uint32 inicio = SDL_GetTicks();
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) rodando = 0;
            if (e.type == SDL_JOYBUTTONDOWN && y >= CHAO - LADO) vy = -20;
        }
        vy += 1.1f;
        y += vy;
        if (y > CHAO - LADO) { y = CHAO - LADO; vy = 0; }

        /* fundo azul: arquivos lidos; vermelho: algo faltou */
        SDL_SetRenderDrawColor(r, ok ? 20 : 150, 20, ok ? 120 : 20, 255);
        SDL_RenderClear(r);

        SDL_Rect chao = { 0, CHAO, 1280, 720 - CHAO };
        SDL_SetRenderDrawColor(r, 0, 0, 60, 255);
        SDL_RenderFillRect(r, &chao);

        SDL_Rect destino = { 300, (int)y, LADO, LADO };
        if (ok) {
            /* quadro girado fica deitado na folha: largura e altura trocadas */
            SDL_Rect origem = { q.x, q.y, q.girado ? q.h : q.w, q.girado ? q.w : q.h };
            SDL_RenderCopyEx(r, folha, &origem, &destino, q.girado ? -90 : 0,
                             NULL, SDL_FLIP_NONE);
        } else {
            SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
            SDL_RenderFillRect(r, &destino);
        }
        SDL_RenderPresent(r);

        Uint32 gasto = SDL_GetTicks() - inicio;
        if (gasto < 16) SDL_Delay(16 - gasto);
    }
    SDL_Quit();
    return 0;
}
