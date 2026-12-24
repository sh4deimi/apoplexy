/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef APOPLEXY_RENDERING_CACHE_H
#define APOPLEXY_RENDERING_CACHE_H

#include <SDL.h>
#include <SDL_ttf.h>

SDL_Texture *GetTextTexture (SDL_Renderer *renderer, TTF_Font *font,
	const char *text, SDL_Color fore, SDL_Color back, int *iCached,
	int *iWidth, int *iHeight);
void ClearTextTextureCache (void);
int GetTextureDimensions (SDL_Texture *texture, int *iWidth, int *iHeight);
void DestroyTexture (SDL_Texture *texture);

#endif
