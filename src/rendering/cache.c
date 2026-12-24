/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cache.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define TEXT_TEXTURE_CACHE_SIZE 128
#define TEXT_TEXTURE_CACHE_TEXT_CAPACITY 102
#define TEXTURE_DIMENSION_CACHE_SIZE 1024

struct TextTextureCacheEntry
{
	SDL_Renderer *renderer;
	TTF_Font *font;
	SDL_Color fore;
	SDL_Color back;
	char text[TEXT_TEXTURE_CACHE_TEXT_CAPACITY];
	SDL_Texture *texture;
	int width;
	int height;
	unsigned long usage;
};

struct TextureDimensionCacheEntry
{
	SDL_Texture *texture;
	int width;
	int height;
};

static struct TextTextureCacheEntry textTextureCache[TEXT_TEXTURE_CACHE_SIZE];
static struct TextureDimensionCacheEntry
	textureDimensionCache[TEXTURE_DIMENSION_CACHE_SIZE];
static unsigned long textTextureCacheUsage;

SDL_Texture *GetTextTexture (SDL_Renderer *renderer, TTF_Font *font,
	const char *text, SDL_Color fore, SDL_Color back, int *iCached,
	int *iWidth, int *iHeight)
{
	SDL_Surface *surface;
	SDL_Texture *texture;
	int iCacheLoop;
	int iCacheSlot;
	int iTextLength;

	*iCached = 0;
	iTextLength = (int)strlen (text);
	if (iTextLength < TEXT_TEXTURE_CACHE_TEXT_CAPACITY)
	{
		for (iCacheLoop = 0; iCacheLoop < TEXT_TEXTURE_CACHE_SIZE;
			iCacheLoop++)
		{
			struct TextTextureCacheEntry *entry =
				&textTextureCache[iCacheLoop];
			if ((entry->texture != NULL) && (entry->renderer == renderer) &&
				(entry->font == font) && (strcmp (entry->text, text) == 0) &&
				(entry->fore.r == fore.r) && (entry->fore.g == fore.g) &&
				(entry->fore.b == fore.b) && (entry->fore.a == fore.a) &&
				(entry->back.r == back.r) && (entry->back.g == back.g) &&
				(entry->back.b == back.b) && (entry->back.a == back.a))
			{
				entry->usage = ++textTextureCacheUsage;
				*iCached = 1;
				*iWidth = entry->width;
				*iHeight = entry->height;
				return (entry->texture);
			}
		}
	}

	surface = TTF_RenderText_Shaded (font, text, fore, back);
	if (surface == NULL)
	{
		printf ("[ WARN ] TTF_RenderText_Shaded(): %s\n", TTF_GetError());
		return (NULL);
	}
	texture = SDL_CreateTextureFromSurface (renderer, surface);
	*iWidth = surface->w;
	*iHeight = surface->h;
	SDL_FreeSurface (surface);
	if (texture == NULL)
	{
		printf ("[ WARN ] SDL_CreateTextureFromSurface(): %s\n", SDL_GetError());
		return (NULL);
	}
	if (iTextLength >= TEXT_TEXTURE_CACHE_TEXT_CAPACITY) { return (texture); }

	iCacheSlot = 0;
	for (iCacheLoop = 0; iCacheLoop < TEXT_TEXTURE_CACHE_SIZE; iCacheLoop++)
	{
		if (textTextureCache[iCacheLoop].texture == NULL)
		{
			iCacheSlot = iCacheLoop;
			break;
		}
		if (textTextureCache[iCacheLoop].usage <
			textTextureCache[iCacheSlot].usage)
		{
			iCacheSlot = iCacheLoop;
		}
	}
	if (textTextureCache[iCacheSlot].texture != NULL)
		{ DestroyTexture (textTextureCache[iCacheSlot].texture); }
	textTextureCache[iCacheSlot].renderer = renderer;
	textTextureCache[iCacheSlot].font = font;
	textTextureCache[iCacheSlot].fore = fore;
	textTextureCache[iCacheSlot].back = back;
	snprintf (textTextureCache[iCacheSlot].text,
		sizeof (textTextureCache[iCacheSlot].text), "%s", text);
	textTextureCache[iCacheSlot].texture = texture;
	textTextureCache[iCacheSlot].width = *iWidth;
	textTextureCache[iCacheSlot].height = *iHeight;
	textTextureCache[iCacheSlot].usage = ++textTextureCacheUsage;
	*iCached = 1;
	return (texture);
}

void ClearTextTextureCache (void)
{
	int iCacheLoop;

	for (iCacheLoop = 0; iCacheLoop < TEXT_TEXTURE_CACHE_SIZE; iCacheLoop++)
	{
		if (textTextureCache[iCacheLoop].texture != NULL)
		{
			DestroyTexture (textTextureCache[iCacheLoop].texture);
			textTextureCache[iCacheLoop].texture = NULL;
		}
	}
	textTextureCacheUsage = 0;
}

int GetTextureDimensions (SDL_Texture *texture, int *iWidth, int *iHeight)
{
	uintptr_t textureAddress;
	unsigned int iCacheSlot;
	struct TextureDimensionCacheEntry *entry;

	if (texture == NULL)
	{
		printf ("[ WARN ] SDL_QueryTexture(): texture is NULL\n");
		return (0);
	}
	textureAddress = (uintptr_t)texture;
	iCacheSlot = (unsigned int)(((textureAddress >> 4) ^
		(textureAddress >> 12)) % TEXTURE_DIMENSION_CACHE_SIZE);
	entry = &textureDimensionCache[iCacheSlot];
	if (entry->texture == texture)
	{
		*iWidth = entry->width;
		*iHeight = entry->height;
		return (1);
	}
	if (SDL_QueryTexture (texture, NULL, NULL, iWidth, iHeight) != 0)
	{
		printf ("[ WARN ] SDL_QueryTexture(): %s\n", SDL_GetError());
		return (0);
	}
	entry->texture = texture;
	entry->width = *iWidth;
	entry->height = *iHeight;
	return (1);
}

void DestroyTexture (SDL_Texture *texture)
{
	uintptr_t textureAddress;
	unsigned int iCacheSlot;

	if (texture == NULL) { return; }
	textureAddress = (uintptr_t)texture;
	iCacheSlot = (unsigned int)(((textureAddress >> 4) ^
		(textureAddress >> 12)) % TEXTURE_DIMENSION_CACHE_SIZE);
	if (textureDimensionCache[iCacheSlot].texture == texture)
		{ textureDimensionCache[iCacheSlot].texture = NULL; }
	SDL_DestroyTexture (texture);
}
