/* Dialogs and level editing actions. */
/*****************************************************************************/
void InitPopUp (void)
/*****************************************************************************/
{
	SDL_Event event;
	int iPopUp;

	iPopUp = 1;

	PlaySound ("wav/popup.wav");
	ShowPopUp();
	SDL_RaiseWindow (window);

	while (iPopUp == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_A:
							iPopUp = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_o:
							iPopUp = 0;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (440, 317, 440 + 85, 317 + 32) == 1) /*** OK ***/
						{
							if (iOKOn != 1) { iOKOn = 1; }
							ShowPopUp();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iOKOn = 0;
					if (event.button.button == 1)
					{
						if (InArea (440, 317, 440 + 85, 317 + 32) == 1) /*** OK ***/
						{
							iPopUp = 0;
						}
					}
					ShowPopUp(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowScreen (iScreen, ascreen); ShowPopUp(); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	PlaySound ("wav/popup_close.wav");
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowPopUp (void)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];

	/*** faded background ***/
	ShowImage (-9, (int[]){1, 0, 0, 0}, ascreen, 31, 0, 0, 692, 455);
	/*** popup ***/
	ShowImage (-9, (int[]){2, 0, 0, 0}, ascreen, 44, 0, 0, 524, 361);
	switch (iOKOn)
	{
		case 0:
			/*** OK off ***/
			ShowImage (-9, (int[]){3, 0, 0, 0}, ascreen, 45, 0, 0, 85, 32); break;
		case 1:
			/*** OK on ***/
			ShowImage (-9, (int[]){4, 0, 0, 0}, ascreen, 45, 0, 0, 85, 32); break;
	}

	snprintf (arText[0], MAX_TEXT, "%s %s", EDITOR_NAME, EDITOR_VERSION);
	snprintf (arText[1], MAX_TEXT, "%s", COPYRIGHT);
	snprintf (arText[2], MAX_TEXT, "%s",
		"Maintained by sh4deimi (Aniello Barletta)");
	if (iController != 1)
	{
		snprintf (arText[3], MAX_TEXT, "%s", "single tile (change or select)");
		snprintf (arText[4], MAX_TEXT, "%s", "entire room (clear or fill)");
		snprintf (arText[5], MAX_TEXT, "%s", "entire level (randomize or fill)");
	} else {
		snprintf (arText[3], MAX_TEXT, "%s", "The detected game controller:");
		snprintf (arText[4], MAX_TEXT, "%s", sControllerName);
		snprintf (arText[5], MAX_TEXT, "%s", "Have fun using it!");
	}
	snprintf (arText[6], MAX_TEXT, "%s", "");
	if (iEditPoP != 2)
	{
		snprintf (arText[7], MAX_TEXT, "%s", "You may use one guard per room.");
	} else {
		snprintf (arText[7], MAX_TEXT, "%s", "You may use five guards per room.");
	}
	snprintf (arText[8], MAX_TEXT, "%s", "The tile behavior may differ per"
		" level.");

	DisplayText (180, 118, FONT_SIZE_15, arText, 9, font1);

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
int InitPopUpYN (int iYNText)
/*****************************************************************************/
{
	SDL_Event event;
	int iPopUp;
	int iReturn;

	iReturn = 0; /*** Cancelled. ***/
	iPopUp = 1;

	PlaySound ("wav/popup_yn.wav");
	ShowPopUpYN (iYNText);
	SDL_RaiseWindow (window);

	while (iPopUp == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_B: /*** Cancelled. ***/
							iReturn = 0;
							iPopUp = 0;
							break;
						case SDL_CONTROLLER_BUTTON_X: /*** No (left) ***/
							iReturn = 1;
							iPopUp = 0;
							break;
						case SDL_CONTROLLER_BUTTON_Y: /*** Yes (right) ***/
							iReturn = 2;
							iPopUp = 0;
							break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE: /*** Cancelled. ***/
							iReturn = 0;
							iPopUp = 0;
							break;
						case SDLK_n: /*** No (left) ***/
							iReturn = 1;
							iPopUp = 0;
							break;
						case SDLK_y: /*** Yes (right) ***/
							iReturn = 2;
							iPopUp = 0;
							break;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (167, 317, 167 + 85, 317 + 32) == 1)
						{ /*** No (left) ***/
							if (iNoOn != 1) { iNoOn = 1; }
							ShowPopUpYN (iYNText);
						}
						if (InArea (440, 317, 440 + 85, 317 + 32) == 1)
						{ /*** Yes (right) ***/
							if (iYesOn != 1) { iYesOn = 1; }
							ShowPopUpYN (iYNText);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iYesOn = 0;
					iNoOn = 0;
					if (event.button.button == 1)
					{
						if (InArea (167, 317, 167 + 85, 317 + 32) == 1)
						{ /*** No (left) ***/
							iReturn = 1;
							iPopUp = 0;
						}
						if (InArea (440, 317, 440 + 85, 317 + 32) == 1)
						{ /*** Yes (right) ***/
							iReturn = 2;
							iPopUp = 0;
						}
					}
					ShowPopUpYN (iYNText); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowScreen (iScreen, ascreen); ShowPopUpYN (iYNText); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	PlaySound ("wav/popup_close.wav");
	ShowScreen (iScreen, ascreen);

	return (iReturn);
}
/*****************************************************************************/
void ShowPopUpYN (int iYNText)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];

	/*** faded background ***/
	ShowImage (-9, (int[]){1, 0, 0, 0}, ascreen, 31, 0, 0, 692, 455);
	/*** popup_yn ***/
	ShowImage (-9, (int[]){5, 0, 0, 0}, ascreen, 84, 0, 0, 392, 277);
	switch (iYesOn)
	{
		case 0:
			/*** Yes off ***/
			ShowImage (-9, (int[]){6, 0, 0, 0}, ascreen, 85, 0, 0, 85, 32); break;
		case 1:
			/*** Yes on ***/
			ShowImage (-9, (int[]){7, 0, 0, 0}, ascreen, 85, 0, 0, 85, 32); break;
	}
	switch (iNoOn)
	{
		case 0:
			/*** No off ***/
			ShowImage (-9, (int[]){8, 0, 0, 0}, ascreen, 86, 0, 0, 85, 32); break;
		case 1:
			/*** No on ***/
			ShowImage (-9, (int[]){9, 0, 0, 0}, ascreen, 86, 0, 0, 85, 32); break;
	}

	switch (iYNText)
	{
		case 1:
			if (iChanged == 1)
			{
				snprintf (arText[0], MAX_TEXT, "%s", "You made an unsaved change.");
				snprintf (arText[1], MAX_TEXT, "%s", "Do you want to save it?");
			} else {
				snprintf (arText[0], MAX_TEXT, "There are unsaved changes.");
				snprintf (arText[1], MAX_TEXT, "%s", "Do you wish to save these?");
			}
			break;
		case 2:
			snprintf (arText[0], MAX_TEXT, "%s", "Randomize the entire level?");
			snprintf (arText[1], MAX_TEXT, "%s", "");
			break;
		case 3:
			snprintf (arText[0], MAX_TEXT, "%s", "Sprinkle the level with");
			snprintf (arText[1], MAX_TEXT, "%s", "decorations?");
			break;
	}

	DisplayText (180, 118, FONT_SIZE_15, arText, 2, font1);

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void DisplayText (int iStartX, int iStartY, int iFontSize,
	char arText[9 + 2][MAX_TEXT + 2], int iLines, TTF_Font *font)
/*****************************************************************************/
{
	int iTemp;
	int iCached;
	int iWidth, iHeight;

	for (iTemp = 0; iTemp <= (iLines - 1); iTemp++)
	{
		if (strcmp (arText[iTemp], "") != 0)
		{
			messaget = GetTextTexture (ascreen, font, arText[iTemp],
				color_bl, color_wh, &iCached, &iWidth, &iHeight);
			if (messaget == NULL) { continue; }
			if ((strcmp (arText[iTemp], "single tile (change or select)") == 0) ||
				(strcmp (arText[iTemp], "entire room (clear or fill)") == 0) ||
				(strcmp (arText[iTemp], "entire level (randomize or fill)") == 0))
			{
				offset.x = iStartX + 20;
			} else {
				offset.x = iStartX;
			}
			offset.y = iStartY + (iTemp * (iFontSize + 4));
			offset.w = iWidth; offset.h = iHeight;
			CustomRenderCopy (messaget, "message", NULL, ascreen, &offset);
			if (iCached == 0) { DestroyTexture (messaget); }
		}
	}
}
/*****************************************************************************/
void DisplayTextLine (int iStartX, int iStartY, const char *sText,
	TTF_Font *font, SDL_Color fore, SDL_Color back, int iOnMap)
/*****************************************************************************/
{
	SDL_Renderer *renderer;
	int iCached;
	int iWidth, iHeight;

	if (strcmp (sText, "") == 0)
	{
		printf ("[ WARN ] Tried to display an empty text.\n");
	} else {
		if (iOnMap == 0)
		{
			renderer = ascreen;
		} else {
			renderer = mscreen;
		}
		messaget = GetTextTexture (renderer, font, sText, fore, back,
			&iCached, &iWidth, &iHeight);
		if (messaget == NULL) { return; }
		offset.x = iStartX;
		offset.y = iStartY;
		offset.w = iWidth; offset.h = iHeight;
		if (iOnMap == 0)
		{
			CustomRenderCopy (messaget, "message", NULL, ascreen, &offset);
		} else {
			CustomRenderCopy (messaget, "map message", NULL, mscreen, &offset);
		}
		if (iCached == 0) { DestroyTexture (messaget); }
	}
}
/*****************************************************************************/
void ShowPos (SDL_Rect loc, SDL_Rect dest, int iLocation,
	SDL_Texture *img_first[2 + 2], SDL_Texture *img_second[2 + 2], char *sLbl)
/*****************************************************************************/
{
	if (cCurType == 'd')
	{
		CustomRenderCopy (img_first[1], "img_first[1]", &loc,
			ascreen, &dest);
	} else {
		CustomRenderCopy (img_second[1], "img_second[1]", &loc,
			ascreen, &dest);
	}

	if ((strcmp (sLbl, "") != 0) && (strcmp (sLbl, "SDLPoP") != 0) &&
		(strcmp (sLbl, "MININIM") != 0) && (strcmp (sLbl, "both") != 0) &&
		(strcmp (sLbl, "Puny Prince") != 0))
	{
		DisplayTextLine (dest.x + 7, dest.y + 145 - FONT_SIZE_11,
			sLbl, font2, color_bl, color_wh, 0);
	}

	if (iSelected == iLocation)
	{
		if (cCurType == 'd')
		{
			CustomRenderCopy (img_first[2], "img_first[2]", &loc,
				ascreen, &dest);
		} else {
			CustomRenderCopy (img_second[2], "img_second[2]", &loc,
				ascreen, &dest);
		}
	}

	if (strcmp (sLbl, "SDLPoP") == 0)
	{
		ShowImageBasic (imgnative_s, dest.x + 22, dest.y + 32, "imgnative_s",
			ascreen, iScale, 1);
	}
	if (strcmp (sLbl, "MININIM") == 0)
	{
		ShowImageBasic (imgnative_m, dest.x + 22, dest.y + 32, "imgnative_m",
			ascreen, iScale, 1);
	}
	if (strcmp (sLbl, "both") == 0)
	{
		ShowImageBasic (imgnative_b, dest.x + 22, dest.y + 32, "imgnative_b",
			ascreen, iScale, 1);
	}
	if (strcmp (sLbl, "Puny Prince") == 0)
	{
		ShowImageBasic (imgnative_y, dest.x + 22, dest.y + 32, "imgnative_y",
			ascreen, iScale, 1);
	}

	iPosShown = 1;
}
/*****************************************************************************/
void ShowPosPoP2 (SDL_Rect loc, SDL_Rect dest, int iLocation,
	SDL_Texture *img[2 + 2], char *sLbl)
/*****************************************************************************/
{
	CustomRenderCopy (img[1], "img[1]", &loc, ascreen, &dest);

	if (strcmp (sLbl, "") != 0)
	{
		DisplayTextLine (dest.x + 7, dest.y + 145 - FONT_SIZE_11,
			sLbl, font2, color_bl, color_wh, 0);
	}

	if (iSelected == iLocation)
	{
		CustomRenderCopy (img[2], "img[2]", &loc, ascreen, &dest);
	}

	iPosShown = 1;
}
/*****************************************************************************/
void ShowPosSNES (SDL_Rect loc, SDL_Rect dest, int iLocation,
	SDL_Texture *img[2 + 2], char *sLbl)
/*****************************************************************************/
{
	/*** Currently, the only difference from ShowPosPoP2() is 145->119. ***/

	CustomRenderCopy (img[1], "img[1]", &loc, ascreen, &dest);

	if (strcmp (sLbl, "") != 0)
	{
		DisplayTextLine (dest.x + 7, dest.y + 119 - FONT_SIZE_11,
			sLbl, font2, color_bl, color_wh, 0);
	}

	if (iSelected == iLocation)
	{
		CustomRenderCopy (img[2], "img[2]", &loc, ascreen, &dest);
	}

	iPosShown = 1;
}
/*****************************************************************************/
void ShowDetail (SDL_Texture *img[2 + 2], SDL_Rect loc,
	SDL_Renderer *screen, SDL_Rect dest, int iLocation)
/*****************************************************************************/
{
	CustomRenderCopy (img[1], "img[1]", &loc, screen, &dest);
	if (iSelected == iLocation)
	{
		CustomRenderCopy (img[2], "img[2]", &loc, screen, &dest);
	}
}
/*****************************************************************************/
void ChangePosAction (char *sAction, int iLocation)
/*****************************************************************************/
{
	if (strcmp (sAction, "left") == 0)
	{
		do {
			iOnTile--;
			if ((cCurType == 'd') || (cCurType == 'p'))
			{
				switch (iOnTile)
				{
					case 0: iOnTile = 13; break;
					case 13: iOnTile = 26; break;
					case 26: iOnTile = 39; break;
					case 39: iOnTile = 52; break;
					case 52: iOnTile = 65; break;
					case 65: iOnTile = 78; break;
					case 91: iOnTile = 109; break;
					case 107: iOnTile = 105; break;
				}
			}
			if (cCurType == 'o')
			{
				switch (iOnTile)
				{
					case 16: iOnTile = 26; break;
					case 22: iOnTile = 19; break;
					case 28: iOnTile = 39; break;
					case 35: iOnTile = 32; break;
					case 39: iOnTile = 52; break;
					case 52: iOnTile = 62; break;
					case 65: iOnTile = 75; break;
					case 78: iOnTile = 88; break;
					case 105: iOnTile = 83; break;
					case 86: iOnTile = 107; break;
				}
			}
			if (cCurType == 'c')
			{
				switch (iOnTile)
				{
					case 0: iOnTile = 13; break;
					case 13: iOnTile = 26; break;
					case 26: iOnTile = 39; break;
					case 39: iOnTile = 52; break;
					case 52: iOnTile = 58; break;
					case 105: iOnTile = 107; break;
				}
			}
			if (cCurType == 'r')
			{
				switch (iOnTile)
				{
					case 0: iOnTile = 13; break;
					case 13: iOnTile = 26; break;
					case 26: iOnTile = 39; break;
					case 39: iOnTile = 52; break;
					case 52: iOnTile = 55; break;
					case 105: iOnTile = 107; break;
				}
			}
			if (cCurType == 't')
			{
				switch (iOnTile)
				{
					case 0: iOnTile = 13; break;
					case 13: iOnTile = 26; break;
					case 31: iOnTile = 39; break;
					case 44: iOnTile = 52; break;
					case 57: iOnTile = 58; break;
					case 105: iOnTile = 107; break;
				}
			}
			if (iEditPoP == 3)
			{
				switch (iOnTile)
				{
					case 0: iOnTile = 13; break;
					case 13: iOnTile = 26; break;
					case 26: iOnTile = 39; break;
					case 39: iOnTile = 48; break;
					case 91: iOnTile = 117; break;
					case 117: iOnTile = 129; break;
				}
			}
		} while (IsDisabled (iOnTile) == 1);
	}

	if (strcmp (sAction, "right") == 0)
	{
		do {
			iOnTile++;
			if ((cCurType == 'd') || (cCurType == 'p'))
			{
				switch (iOnTile)
				{
					case 14: iOnTile = 1; break;
					case 27: iOnTile = 14; break;
					case 40: iOnTile = 27; break;
					case 53: iOnTile = 40; break;
					case 66: iOnTile = 53; break;
					case 79: iOnTile = 66; break;
					case 106: iOnTile = 108; break;
					case 110: iOnTile = 92; break;
				}
			}
			if (cCurType == 'o')
			{
				switch (iOnTile)
				{
					case 20: iOnTile = 23; break;
					case 27: iOnTile = 17; break;
					case 33: iOnTile = 36; break;
					case 40: iOnTile = 29; break;
					case 53: iOnTile = 40; break;
					case 63: iOnTile = 53; break;
					case 76: iOnTile = 66; break;
					case 84: iOnTile = 106; break;
					case 108: iOnTile = 87; break;
					case 89: iOnTile = 79; break;
				}
			}
			if (cCurType == 'c')
			{
				switch (iOnTile)
				{
					case 14: iOnTile = 1; break;
					case 27: iOnTile = 14; break;
					case 40: iOnTile = 27; break;
					case 53: iOnTile = 40; break;
					case 59: iOnTile = 53; break;
					case 108: iOnTile = 106; break;
				}
			}
			if (cCurType == 'r')
			{
				switch (iOnTile)
				{
					case 14: iOnTile = 1; break;
					case 27: iOnTile = 14; break;
					case 40: iOnTile = 27; break;
					case 53: iOnTile = 40; break;
					case 56: iOnTile = 53; break;
					case 108: iOnTile = 106; break;
				}
			}
			if (cCurType == 't')
			{
				switch (iOnTile)
				{
					case 14: iOnTile = 1; break;
					case 27: iOnTile = 14; break;
					case 40: iOnTile = 32; break;
					case 53: iOnTile = 45; break;
					case 59: iOnTile = 58; break;
					case 108: iOnTile = 106; break;
				}
			}
			if (iEditPoP == 3)
			{
				switch (iOnTile)
				{
					case 14: iOnTile = 1; break;
					case 27: iOnTile = 14; break;
					case 40: iOnTile = 27; break;
					case 49: iOnTile = 40; break;
					case 118: iOnTile = 92; break;
					case 130: iOnTile = 118; break;
				}
			}
		} while (IsDisabled (iOnTile) == 1);
	}

	if (strcmp (sAction, "up") == 0)
	{
		if ((cCurType == 'd') || (cCurType == 'p'))
		{
			switch (iOnTile)
			{
				case 1: iOnTile = 92; break;
				case 2: iOnTile = 94; break;
				case 3: iOnTile = 96; break;
				case 4: iOnTile = 98; break;
				case 5: iOnTile = 100; break;
				case 6: iOnTile = 102; break;
				case 7: iOnTile = 104; break;
				case 8: iOnTile = 105; break;
				case 9: iOnTile = 108; break;
				case 10: iOnTile = 109; break;
				case 11: iOnTile = 109; break;
				case 12: iOnTile = 109; break;
				case 13: iOnTile = 109; break;
				case 92: iOnTile = 66; break;
				case 93: iOnTile = 66; break;
				case 94: iOnTile = 67; break;
				case 95: iOnTile = 67; break;
				case 96: iOnTile = 68; break;
				case 97: iOnTile = 68; break;
				case 98: iOnTile = 69; break;
				case 99: iOnTile = 69; break;
				case 100: iOnTile = 70; break;
				case 101: iOnTile = 70; break;
				case 102: iOnTile = 71; break;
				case 103: iOnTile = 71; break;
				case 104: iOnTile = 72; break;
				case 105: iOnTile = 72; break;
				case 108: iOnTile = 74; break;
				case 109: iOnTile = 74; break;
				default: iOnTile-=13; break;
			}
		}
		if (cCurType == 'o')
		{
			switch (iOnTile)
			{
				case 40: iOnTile = 79; break;
				case 41: iOnTile = 80; break;
				case 29: iOnTile = 81; break;
				case 17: iOnTile = 82; break;
				case 18: iOnTile = 83; break;
				case 19: iOnTile = 71; break;
				case 46: iOnTile = 72; break;
				case 47: iOnTile = 106; break;
				case 48: iOnTile = 87; break;
				case 23: iOnTile = 88; break;
				case 24: iOnTile = 50; break;
				case 25: iOnTile = 51; break;
				case 26: iOnTile = 52; break;
				case 106: iOnTile = 73; break;
				case 107: iOnTile = 73; break;
				default: iOnTile-=13; break;
			}
		}
		if (cCurType == 'c')
		{
			switch (iOnTile)
			{
				case 1: iOnTile = 53; break;
				case 2: iOnTile = 54; break;
				case 3: iOnTile = 55; break;
				case 4: iOnTile = 56; break;
				case 5: iOnTile = 57; break;
				case 6: iOnTile = 58; break;
				case 7: iOnTile = 46; break;
				case 8: iOnTile = 106; break;
				case 9: iOnTile = 48; break;
				case 10: iOnTile = 49; break;
				case 11: iOnTile = 50; break;
				case 12: iOnTile = 51; break;
				case 13: iOnTile = 52; break;
				case 106: iOnTile = 47; break;
				case 107: iOnTile = 47; break;
				default: iOnTile-=13; break;
			}
		}
		if (cCurType == 'r')
		{
			switch (iOnTile)
			{
				case 1: iOnTile = 53; break;
				case 2: iOnTile = 54; break;
				case 3: iOnTile = 55; break;
				case 4: iOnTile = 43; break;
				case 5: iOnTile = 44; break;
				case 6: iOnTile = 45; break;
				case 7: iOnTile = 46; break;
				case 8: iOnTile = 106; break;
				case 9: iOnTile = 48; break;
				case 10: iOnTile = 49; break;
				case 11: iOnTile = 50; break;
				case 12: iOnTile = 51; break;
				case 13: iOnTile = 52; break;
				case 106: iOnTile = 47; break;
				case 107: iOnTile = 47; break;
				default: iOnTile-=13; break;
			}
		}
		if (cCurType == 't')
		{
			switch (iOnTile)
			{
				case 1: iOnTile = 14; break;
				case 2: iOnTile = 15; break;
				case 3: iOnTile = 16; break;
				case 4: iOnTile = 17; break;
				case 5: iOnTile = 18; break;
				case 6: iOnTile = 58; break;
				case 7: iOnTile = 46; break;
				case 8: iOnTile = 106; break;
				case 9: iOnTile = 48; break;
				case 10: iOnTile = 49; break;
				case 11: iOnTile = 50; break;
				case 12: iOnTile = 51; break;
				case 13: iOnTile = 52; break;
				case 106: iOnTile = 47; break;
				case 107: iOnTile = 47; break;
				default: iOnTile-=13; break;
			}
		}
		if (iEditPoP == 3)
		{
			switch (iOnTile)
			{
				case 1: iOnTile = 118; break;
				case 2: iOnTile = 120; break;
				case 3: iOnTile = 122; break;
				case 4: iOnTile = 124; break;
				case 5: iOnTile = 126; break;
				case 6: iOnTile = 128; break;
				case 7: iOnTile = 104; break;
				case 8: iOnTile = 106; break;
				case 9: iOnTile = 108; break;
				case 10: iOnTile = 110; break;
				case 11: iOnTile = 112; break;
				case 12: iOnTile = 114; break;
				case 13: iOnTile = 116; break;
				/***/
				case 92: case 93: iOnTile = 40; break;
				case 94: case 95: iOnTile = 41; break;
				case 96: case 97: iOnTile = 42; break;
				case 98: case 99: iOnTile = 43; break;
				case 100: case 101: iOnTile = 44; break;
				case 102: case 103: iOnTile = 45; break;
				case 104: case 105: iOnTile = 46; break;
				case 106: case 107: iOnTile = 47; break;
				case 108: case 109: iOnTile = 48; break;
				case 110: case 111: iOnTile = 36; break;
				case 112: case 113: iOnTile = 37; break;
				case 114: case 115: iOnTile = 38; break;
				case 116: case 117: iOnTile = 39; break;
				/***/
				case 118: iOnTile = 92; break;
				case 119: iOnTile = 93; break;
				case 120: iOnTile = 94; break;
				case 121: iOnTile = 95; break;
				case 122: iOnTile = 96; break;
				case 123: iOnTile = 97; break;
				case 124: iOnTile = 98; break;
				case 125: iOnTile = 99; break;
				case 126: iOnTile = 100; break;
				case 127: iOnTile = 101; break;
				case 128: iOnTile = 102; break;
				case 129: iOnTile = 103; break;
				/***/
				default: iOnTile-=13; break;
			}
		}
		while (IsDisabled (iOnTile) == 1) { iOnTile--; }
	}

	if (strcmp (sAction, "down") == 0)
	{
		if ((cCurType == 'd') || (cCurType == 'p'))
		{
			switch (iOnTile)
			{
				case 66: iOnTile = 92; break;
				case 67: iOnTile = 94; break;
				case 68: iOnTile = 96; break;
				case 69: iOnTile = 98; break;
				case 70: iOnTile = 100; break;
				case 71: iOnTile = 102; break;
				case 72: iOnTile = 104; break;
				case 73: iOnTile = 105; break;
				case 74: iOnTile = 108; break;
				case 75: iOnTile = 109; break;
				case 76: iOnTile = 109; break;
				case 77: iOnTile = 109; break;
				case 78: iOnTile = 109; break;
				case 92: iOnTile = 1; break;
				case 93: iOnTile = 1; break;
				case 94: iOnTile = 2; break;
				case 95: iOnTile = 2; break;
				case 96: iOnTile = 3; break;
				case 97: iOnTile = 3; break;
				case 98: iOnTile = 4; break;
				case 99: iOnTile = 4; break;
				case 100: iOnTile = 5; break;
				case 101: iOnTile = 5; break;
				case 102: iOnTile = 6; break;
				case 103: iOnTile = 6; break;
				case 104: iOnTile = 7; break;
				case 105: iOnTile = 7; break;
				case 108: iOnTile = 9; break;
				case 109: iOnTile = 9; break;
				default: iOnTile+=13; break;
			}
		}
		if (cCurType == 'o')
		{
			switch (iOnTile)
			{
				case 79: iOnTile = 40; break;
				case 80: iOnTile = 41; break;
				case 81: iOnTile = 29; break;
				case 82: iOnTile = 17; break;
				case 83: iOnTile = 18; break;
				case 71: iOnTile = 19; break;
				case 72: iOnTile = 46; break;
				case 73: iOnTile = 106; break;
				case 87: iOnTile = 48; break;
				case 88: iOnTile = 23; break;
				case 50: iOnTile = 24; break;
				case 51: iOnTile = 25; break;
				case 52: iOnTile = 26; break;
				case 106: iOnTile = 47; break;
				case 107: iOnTile = 47; break;
				default: iOnTile+=13; break;
			}
		}
		if (cCurType == 'c')
		{
			switch (iOnTile)
			{
				case 53: iOnTile = 1; break;
				case 54: iOnTile = 2; break;
				case 55: iOnTile = 3; break;
				case 56: iOnTile = 4; break;
				case 57: iOnTile = 5; break;
				case 58: iOnTile = 6; break;
				case 46: iOnTile = 7; break;
				case 47: iOnTile = 106; break;
				case 48: iOnTile = 9; break;
				case 49: iOnTile = 10; break;
				case 50: iOnTile = 11; break;
				case 51: iOnTile = 12; break;
				case 52: iOnTile = 13; break;
				case 106: iOnTile = 8; break;
				case 107: iOnTile = 8; break;
				default: iOnTile+=13; break;
			}
		}
		if (cCurType == 'r')
		{
			switch (iOnTile)
			{
				case 53: iOnTile = 1; break;
				case 54: iOnTile = 2; break;
				case 55: iOnTile = 3; break;
				case 43: iOnTile = 4; break;
				case 44: iOnTile = 5; break;
				case 45: iOnTile = 6; break;
				case 46: iOnTile = 7; break;
				case 47: iOnTile = 106; break;
				case 48: iOnTile = 9; break;
				case 49: iOnTile = 10; break;
				case 50: iOnTile = 11; break;
				case 51: iOnTile = 12; break;
				case 52: iOnTile = 13; break;
				case 106: iOnTile = 8; break;
				case 107: iOnTile = 8; break;
				default: iOnTile+=13; break;
			}
		}
		if (cCurType == 't')
		{
			switch (iOnTile)
			{
				case 14: iOnTile = 1; break;
				case 15: iOnTile = 2; break;
				case 16: iOnTile = 3; break;
				case 17: iOnTile = 4; break;
				case 18: iOnTile = 5; break;
				case 58: iOnTile = 6; break;
				case 46: iOnTile = 7; break;
				case 47: iOnTile = 106; break;
				case 48: iOnTile = 9; break;
				case 49: iOnTile = 10; break;
				case 50: iOnTile = 11; break;
				case 51: iOnTile = 12; break;
				case 52: iOnTile = 13; break;
				case 106: iOnTile = 8; break;
				case 107: iOnTile = 8; break;
				default: iOnTile+=13; break;
			}
		}
		if (iEditPoP == 3)
		{
			switch (iOnTile)
			{
				case 36: iOnTile = 110; break;
				case 37: iOnTile = 112; break;
				case 38: iOnTile = 114; break;
				case 39: iOnTile = 116; break;
				/***/
				case 40: iOnTile = 92; break;
				case 41: iOnTile = 94; break;
				case 42: iOnTile = 96; break;
				case 43: iOnTile = 98; break;
				case 44: iOnTile = 100; break;
				case 45: iOnTile = 102; break;
				case 46: iOnTile = 104; break;
				case 47: iOnTile = 106; break;
				case 48: iOnTile = 108; break;
				/***/
				case 92: iOnTile = 118; break;
				case 93: iOnTile = 119; break;
				case 94: iOnTile = 120; break;
				case 95: iOnTile = 121; break;
				case 96: iOnTile = 122; break;
				case 97: iOnTile = 123; break;
				case 98: iOnTile = 124; break;
				case 99: iOnTile = 125; break;
				case 100: iOnTile = 126; break;
				case 101: iOnTile = 127; break;
				case 102: iOnTile = 128; break;
				case 103: iOnTile = 129; break;
				case 104: case 105: iOnTile = 7; break;
				case 106: case 107: iOnTile = 8; break;
				case 108: case 109: iOnTile = 9; break;
				case 110: case 111: iOnTile = 10; break;
				case 112: case 113: iOnTile = 11; break;
				case 114: case 115: iOnTile = 12; break;
				case 116: case 117: iOnTile = 13; break;
				/***/
				case 118: case 119: iOnTile = 1; break;
				case 120: case 121: iOnTile = 2; break;
				case 122: case 123: iOnTile = 3; break;
				case 124: case 125: iOnTile = 4; break;
				case 126: case 127: iOnTile = 5; break;
				case 128: case 129: iOnTile = 6; break;
				/***/
				default: iOnTile+=13; break;
			}
		}
		while (IsDisabled (iOnTile) == 1) { iOnTile--; }
	}

	if (strcmp (sAction, "no") == 0)
	{
		if (iChangeStuck != 0)
		{
			iChangeStuck = 0;
			PlaySound ("wav/check_box.wav");
			ApplyStuckIfNecessary (iLocation);
		}
	}

	if (strcmp (sAction, "harmful") == 0)
	{
		if (iChangeStuck != 1)
		{
			iChangeStuck = 1;
			PlaySound ("wav/check_box.wav");
			ApplyStuckIfNecessary (iLocation);
		}
	}

	if (strcmp (sAction, "harmless") == 0)
	{
		if (iChangeStuck != 2)
		{
			iChangeStuck = 2;
			PlaySound ("wav/check_box.wav");
			ApplyStuckIfNecessary (iLocation);
		}
	}

	if (strcmp (sAction, "marker") == 0)
	{
		switch (iChangeMarker)
		{
			case 0x0d: ChangePosAction ("marker 0x11", iLocation); break;
			case 0x11: ChangePosAction ("marker 0x12", iLocation); break;
			case 0x12: ChangePosAction ("marker 0x14", iLocation); break;
			case 0x14: ChangePosAction ("marker 0x15", iLocation); break;
			case 0x15: ChangePosAction ("marker 0x16", iLocation); break;
			case 0x16: ChangePosAction ("marker 0x17", iLocation); break;
			case 0x17: ChangePosAction ("marker 0x0d", iLocation); break;
		}
	}

	if (strcmp (sAction, "marker 0x0d") == 0)
	{
		if (iChangeMarker != 0x0d)
		{
			iChangeMarker = 0x0d;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}
	if (strcmp (sAction, "marker 0x11") == 0)
	{
		if (iChangeMarker != 0x11)
		{
			iChangeMarker = 0x11;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}
	if (strcmp (sAction, "marker 0x12") == 0)
	{
		if (iChangeMarker != 0x12)
		{
			iChangeMarker = 0x12;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}
	if (strcmp (sAction, "marker 0x14") == 0)
	{
		if (iChangeMarker != 0x14)
		{
			iChangeMarker = 0x14;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}
	if (strcmp (sAction, "marker 0x15") == 0)
	{
		if (iChangeMarker != 0x15)
		{
			iChangeMarker = 0x15;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}
	if (strcmp (sAction, "marker 0x16") == 0)
	{
		if (iChangeMarker != 0x16)
		{
			iChangeMarker = 0x16;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}
	if (strcmp (sAction, "marker 0x17") == 0)
	{
		if (iChangeMarker != 0x17)
		{
			iChangeMarker = 0x17;
			PlaySound ("wav/check_box.wav");
			ApplyMarkerIfNecessary (iLocation);
		}
	}

	if (strcmp (sAction, "skill less") == 0)
	{
		if (iGuardSkill > 0)
		{
			iGuardSkill--;
			PlaySound ("wav/plus_minus.wav");
			ApplySkillIfNecessary (iLocation);
		}
	}

	if (strcmp (sAction, "skill more") == 0)
	{
		if (iGuardSkill < 255)
		{
			iGuardSkill++;
			PlaySound ("wav/plus_minus.wav");
			ApplySkillIfNecessary (iLocation);
		}
	}
}
/*****************************************************************************/
void ChangePos (int iLocation, SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iChanging;
	int iTemp;
	int iTemp2;
	int iNowOn;
	int iOldXPos;
	int iOldYPos;
	int iUseTile;
	int iWallChanged;
	int iMod2Ch;
	int iXJoy1, iYJoy1, iXJoy2, iYJoy2;

	iChanging = 1;
	iSkillTooltip = 0;
	iJaffarTooltip = 0;
	if (iEditPoP != 3) { iGuardSkill = 0; } else { iGuardSkill = 1; }
	iTooltip = 0;
	iTooltipHeight = 0;

	ShowChange (iLocation, ascreen);
	while (iChanging == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_A:
							if (iOnTile != 0)
							{
								UseTile (iOnTile, iLocation, iCurRoom, 0);
								if ((iOnTile <= 72) || ((iOnTile <= (7 * 13))
									&& (iEditPoP == 2))) { iChanging = 0; }
								iChanged++;
							}
							break;
						case SDL_CONTROLLER_BUTTON_B:
							iChanging = 0; break;
						case SDL_CONTROLLER_BUTTON_X:
							switch (iEditPoP)
							{
								case 1:
									if (iGuardSkill < 11) { iGuardSkill++; }
										else { iGuardSkill = 0; }
									if (sGuardLocations[iCurRoom - 1] + 1 == iSelected)
									{
										sGuardSkills[iCurRoom - 1] = iGuardSkill;
										iChanged++;
									}
									PlaySound ("wav/check_box.wav");
									break;
								case 2:
									PlaySound ("wav/screen2or3.wav");
									ChangeGuards (screen);
									break;
								case 3:
									switch (iChangeStuck)
									{
										case 0: ChangePosAction ("harmful", iLocation); break;
										case 1: ChangePosAction ("harmless", iLocation); break;
										case 2: ChangePosAction ("no", iLocation); break;
									}
									break;
							}
							break;
						case SDL_CONTROLLER_BUTTON_Y:
							PlaySound ("wav/screen2or3.wav");
							iChanging = ChangePosCustom (iLocation, screen); break;
						case SDL_CONTROLLER_BUTTON_BACK:
							if (((iEditPoP == 2) && ((cCurType == 'r') ||
								(cCurType == 't'))) || (iEditPoP == 3))
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = ChangeBackground (iLocation, screen);
							}
							break;
						case SDL_CONTROLLER_BUTTON_START:
							if (iEditPoP == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = Kid (iLocation, screen);
								ShowChange (iLocation, ascreen); break;
							}
							if (iEditPoP == 2)
							{
								PlaySound ("wav/screen2or3.wav");
								ChangeMusic (screen);
							}
							if (iEditPoP == 3)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = PickTemplate (screen);
							}
							break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
							if (iEditPoP != 1)
							{
								iChangePercent--;
								if (iChangePercent == -1) { iChangePercent = 100; }
								PlaySound ("wav/plus_minus.wav");
								ApplyPercentIfNecessary (iLocation);
							}
							break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
							if (iEditPoP != 1)
							{
								iChangePercent++;
								if (iChangePercent == 101) { iChangePercent = 0; }
								PlaySound ("wav/plus_minus.wav");
								ApplyPercentIfNecessary (iLocation);
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							ChangePosAction ("left", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							ChangePosAction ("right", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							ChangePosAction ("up", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							ChangePosAction ("down", iLocation); break;
						case SDL_CONTROLLER_BUTTON_GUIDE:
							if (cCurType == 'g')
								{ ChangePosAction ("marker", iLocation); }
							break;
					}
					ShowChange (iLocation, ascreen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iYJoy1 = SDL_JoystickGetAxis (joystick, 1);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					iYJoy2 = SDL_JoystickGetAxis (joystick, 4);
					if ((iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if ((SDL_GetTicks() - joyleft) > 300)
						{
							ChangeEvent (-1, 1);
							joyleft = SDL_GetTicks();
						}
					}
					if ((iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if ((SDL_GetTicks() - joyright) > 300)
						{
							ChangeEvent (1, 1);
							joyright = SDL_GetTicks();
						}
					}
					if ((iYJoy1 < -30000) || (iYJoy2 < -30000)) /*** up ***/
					{
						if ((SDL_GetTicks() - joyup) > 300)
						{
							ChangeEvent (10, 1);
							joyup = SDL_GetTicks();
						}
					}
					if ((iYJoy1 > 30000) || (iYJoy2 > 30000)) /*** down ***/
					{
						if ((SDL_GetTicks() - joydown) > 300)
						{
							ChangeEvent (-10, 1);
							joydown = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT)
					{
						if ((SDL_GetTicks() - trigleft) > 300)
						{
							if (iEditPoP == 2)
							{
								iChangeJumps--;
								if (iChangeJumps == 0) { iChangeJumps = 4; }
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							if (iEditPoP == 3) { ChangePosAction ("skill less", iLocation); }
							trigleft = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
					{
						if ((SDL_GetTicks() - trigright) > 300)
						{
							if (iEditPoP == 2)
							{
								iChangeJumps++;
								if (iChangeJumps == 5) { iChangeJumps = 1; }
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							if (iEditPoP == 3) { ChangePosAction ("skill more", iLocation); }
							trigright = SDL_GetTicks();
						}
					}
					ShowChange (iLocation, ascreen);
					break;
				case SDL_KEYDOWN:
					iTemp = 0;
					switch (event.key.keysym.sym)
					{
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if ((iOnTile >= 1) && (
									((iOnTile <= 72) && (iEditPoP == 1)) ||
									((iOnTile <= (7 * 13)) && (iEditPoP == 2)) ||
									((iOnTile <= 48) && (iEditPoP == 3))
									))
								{
									for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
									{
										for (iTemp = 1; iTemp <= 30; iTemp++)
											{ UseTile (iOnTile, iTemp, iTemp2, 0); }
									}
									iChanging = 0;
									iChanged++;
								}
							} else if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if ((iOnTile >= 1) && (
									((iOnTile <= 72) && (iEditPoP == 1)) ||
									((iOnTile <= (7 * 13)) && (iEditPoP == 2)) ||
									((iOnTile <= 48) && (iEditPoP == 3))
									))
								{
									for (iTemp = 1; iTemp <= 30; iTemp++)
										{ UseTile (iOnTile, iTemp, iCurRoom, 0); }
									iChanging = 0;
									iChanged++;
								}
							} else if (iOnTile != 0) {
								UseTile (iOnTile, iLocation, iCurRoom, 0);
								if (
									((iOnTile <= 72) && (iEditPoP == 1)) ||
									((iOnTile <= (7 * 13)) && (iEditPoP == 2)) ||
									((iOnTile <= 48) && (iEditPoP == 3))
									) { iChanging = 0; }
								iChanged++;
							}
							break;
						case SDLK_ESCAPE:
						case SDLK_q:
							iChanging = 0; break;
						case SDLK_c:
							if (cCurType == 'r')
							{
								switch (iChangeCrk)
								{
									case 1: iChangeCrk = 3; break;
									case 12: iChangeCrk = 0; break;
									case 2: case 13: case 14: case 15:
										printf ("[ WARN ] Strange crack value: %i\n",
											iChangeCrk);
										iChangeCrk = 1; break;
									default: iChangeCrk++; break;
								}
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							} else if (iEditPoP == 3) {
								/*** No PlaySound() here. ***/
								KidColors();
								ShowChange (iLocation, ascreen);
							} else {
								iChanging = 0;
							}
							break;
						case SDLK_0:
						case SDLK_KP_0:
							if ((iEditPoP == 1) && (iGuardSkill != 0))
								{ iGuardSkill = 0; iTemp = 1; } break;
						case SDLK_1:
						case SDLK_KP_1:
							if ((iEditPoP == 1) && (iGuardSkill != 1))
								{ iGuardSkill = 1; iTemp = 1; }
							if ((iEditPoP == 2) && (iChangeJumps != 1))
							{
								iChangeJumps = 1;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							break;
						case SDLK_2:
						case SDLK_KP_2:
							if ((iEditPoP == 1) && (iGuardSkill != 2))
								{ iGuardSkill = 2; iTemp = 1; }
							if ((iEditPoP == 2) && (iChangeJumps != 2))
							{
								iChangeJumps = 2;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							break;
						case SDLK_3:
						case SDLK_KP_3:
							if ((iEditPoP == 1) && (iGuardSkill != 3))
								{ iGuardSkill = 3; iTemp = 1; }
							if ((iEditPoP == 2) && (iChangeJumps != 3))
							{
								iChangeJumps = 3;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							break;
						case SDLK_4:
						case SDLK_KP_4:
							if ((iEditPoP == 1) && (iGuardSkill != 4))
								{ iGuardSkill = 4; iTemp = 1; }
							if ((iEditPoP == 2) && (iChangeJumps != 4))
							{
								iChangeJumps = 4;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							break;
						case SDLK_5:
						case SDLK_KP_5:
							if ((iEditPoP == 1) && (iGuardSkill != 5))
								{ iGuardSkill = 5; iTemp = 1; } break;
						case SDLK_6:
						case SDLK_KP_6:
							if ((iEditPoP == 1) && (iGuardSkill != 6))
								{ iGuardSkill = 6; iTemp = 1; } break;
						case SDLK_7:
						case SDLK_KP_7:
							if ((iEditPoP == 1) && (iGuardSkill != 7))
								{ iGuardSkill = 7; iTemp = 1; } break;
						case SDLK_8:
						case SDLK_KP_8:
							if ((iEditPoP == 1) && (iGuardSkill != 8))
								{ iGuardSkill = 8; iTemp = 1; } break;
						case SDLK_9:
						case SDLK_KP_9:
							if ((iEditPoP == 1) && (iGuardSkill != 9))
								{ iGuardSkill = 9; iTemp = 1; } break;
						case SDLK_a:
							if ((iEditPoP == 1) && (iGuardSkill != 10))
								{ iGuardSkill = 10; iTemp = 1; }
							if (cCurType == 'c')
							{
								iChangeWall++;
								if (iChangeWall == 3) { iChangeWall = 1; }
								PlaySound ("wav/check_box.wav");
								ApplyWallIfNecessary (iLocation);
							}
							if (cCurType == 't')
							{
								iChangeWall++;
								if (iChangeWall == 4) { iChangeWall = 1; }
								PlaySound ("wav/check_box.wav");
								ApplyWallIfNecessary (iLocation);
							}
							break;
						case SDLK_b:
							if ((iEditPoP == 1) && (iGuardSkill != 11))
								{ iGuardSkill = 11; iTemp = 1; }
							if (((iEditPoP == 2) && ((cCurType == 'r') ||
								(cCurType == 't'))) || (iEditPoP == 3))
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = ChangeBackground (iLocation, screen);
							}
							if ((iEditPoP == 2) && (cCurType == 'c'))
							{
								iChangeBot++;
								if (iChangeBot == 8) { iChangeBot = 0; }
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}
							break;
						case SDLK_f:
							if (iEditPoP == 2)
							{
								iChangeFrame++;
								if (iChangeFrame == 16) { iChangeFrame = 0; }
								PlaySound ("wav/plus_minus.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							if (iEditPoP == 3)
								{ ChangePosAction ("harmful", iLocation); }
							break;
						case SDLK_g:
							if (iEditPoP == 2)
							{
								PlaySound ("wav/screen2or3.wav");
								ChangeGuards (screen);
							}
							break;
						case SDLK_j: /*** jumps ***/
							if (iEditPoP == 2)
							{
								iChangeJumps++;
								if (iChangeJumps == 5) { iChangeJumps = 1; }
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							break;
						case SDLK_l:
							if (iEditPoP == 3)
								{ ChangePosAction ("harmless", iLocation); }
							break;
						case SDLK_m:
							if (iEditPoP == 2)
							{
								PlaySound ("wav/screen2or3.wav");
								ChangeMusic (screen);
							}
							if (cCurType == 'g')
								{ ChangePosAction ("marker", iLocation); }
							break;
						case SDLK_n:
							if (iEditPoP == 3)
								{ ChangePosAction ("no", iLocation); }
							break;
						case SDLK_p:
							if (iEditPoP == 2)
							{
								iChangePercent++;
								if (iChangePercent == 101) { iChangePercent = 0; }
								PlaySound ("wav/plus_minus.wav");
								ApplyPercentIfNecessary (iLocation);
							}
							break;
						case SDLK_r:
							if (cCurType == 'r')
							{
								iChangeWall++;
								if (iChangeWall == 5) { iChangeWall = 1; }
								PlaySound ("wav/check_box.wav");
								ApplyWallIfNecessary (iLocation);
							}
							if (iEditPoP == 3)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = PickTemplate (screen);
								ShowChange (iLocation, ascreen);
							}
							break;
						case SDLK_s:
							if ((cCurType == 'd') || (cCurType == 'p'))
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = Kid (iLocation, screen);
								ShowChange (iLocation, ascreen); break;
							}
							if (cCurType == 'c')
							{
								iChangeStal++;
								if (iChangeStal == 8) { iChangeStal = 0; }
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}
							if (cCurType == 'r')
							{
								iChangeSym++;
								if (iChangeSym == 4) { iChangeSym = 0; }
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}
							break;
						case SDLK_LEFT:
							if (event.key.keysym.mod & KMOD_LCTRL)
							{
								ChangeEvent (-10, 1);
							} else if (event.key.keysym.mod & KMOD_RCTRL) {
								if (iEditPoP != 1)
								{
									if (iChangePercent > 0)
									{
										iChangePercent-=10;
										if (iChangePercent < 0) { iChangePercent = 0; }
										PlaySound ("wav/plus_minus.wav");
										ApplyPercentIfNecessary (iLocation);
									}
								} else {
									ChangeEvent (-10, 1);
								}
							} else if (event.key.keysym.mod & KMOD_LSHIFT) {
								ChangeEvent (-1, 1);
							} else if (event.key.keysym.mod & KMOD_RSHIFT) {
								if (iEditPoP != 1)
								{
									if (iChangePercent > 0)
									{
										iChangePercent--;
										PlaySound ("wav/plus_minus.wav");
										ApplyPercentIfNecessary (iLocation);
									}
								} else {
									ChangeEvent (-1, 1);
								}
							} else {
								ChangePosAction ("left", iLocation);
							}
							break;
						case SDLK_RIGHT:
							if (event.key.keysym.mod & KMOD_LCTRL)
							{
								ChangeEvent (10, 1);
							} else if (event.key.keysym.mod & KMOD_RCTRL) {
								if (iEditPoP != 1)
								{
									if (iChangePercent < 100)
									{
										iChangePercent+=10;
										if (iChangePercent > 100) { iChangePercent = 100; }
										PlaySound ("wav/plus_minus.wav");
										ApplyPercentIfNecessary (iLocation);
									}
								} else {
									ChangeEvent (10, 1);
								}
							} else if (event.key.keysym.mod & KMOD_LSHIFT) {
								ChangeEvent (1, 1);
							} else if (event.key.keysym.mod & KMOD_RSHIFT) {
								if (iEditPoP != 1)
								{
									if (iChangePercent < 100)
									{
										iChangePercent++;
										PlaySound ("wav/plus_minus.wav");
										ApplyPercentIfNecessary (iLocation);
									}
								} else {
									ChangeEvent (1, 1);
								}
							} else {
								ChangePosAction ("right", iLocation);
							}
							break;
						case SDLK_UP:
							ChangePosAction ("up", iLocation);
							break;
						case SDLK_DOWN:
							ChangePosAction ("down", iLocation);
							break;
						case SDLK_o:
							PlaySound ("wav/screen2or3.wav");
							iChanging = ChangePosCustom (iLocation, screen);
							ShowChange (iLocation, ascreen); break;
						case SDLK_LEFTBRACKET:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iEditPoP == 3)
									{ ChangePosAction ("skill less", iLocation); }
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if ((iEditPoP == 3) && (iGuardSkill > 0))
								{
									iGuardSkill-=10;
									if (iGuardSkill < 0) { iGuardSkill = 0; }
									PlaySound ("wav/plus_minus.wav");
									ApplySkillIfNecessary (iLocation);
								}
							} else {
								/*** Nothing for now. ***/
							}
							break;
						case SDLK_RIGHTBRACKET:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iEditPoP == 3)
									{ ChangePosAction ("skill more", iLocation); }
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if ((iEditPoP == 3) && (iGuardSkill < 255))
								{
									iGuardSkill+=10;
									if (iGuardSkill > 255) { iGuardSkill = 255; }
									PlaySound ("wav/plus_minus.wav");
									ApplySkillIfNecessary (iLocation);
								}
							} else {
								/*** Nothing for now. ***/
							}
							break;
						default: break;
					}
					if (iTemp == 1)
					{
						ApplySkillIfNecessary (iSelected);
						PlaySound ("wav/check_box.wav");
					}
					ShowChange (iLocation, ascreen);
					break;
				case SDL_MOUSEMOTION:
					iOldXPos = iXPos;
					iOldYPos = iYPos;
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if ((iOldXPos == iXPos) && (iOldYPos == iYPos)) { break; }

					/*** skill tooltip ***/
					if (iEditPoP == 3)
					{
						iSkillTooltipOld = iSkillTooltip;
						iSkillTooltip = 0;
						if (InArea (355, 419, 501, 449) == 1) { iSkillTooltip = 1; }
						if (iSkillTooltip != iSkillTooltipOld)
							{ ShowChange (iLocation, ascreen); }
					}

					/*** jaffar tooltip ***/
					if (cCurType == 'j')
					{
						iJaffarTooltipOld = iJaffarTooltip;
						iJaffarTooltip = 0;
						if (InArea (4, 4, 652, 258) == 1) { iJaffarTooltip = 1; }
						if (iJaffarTooltip != iJaffarTooltipOld)
							{ ShowChange (iLocation, ascreen); }
					}

					if (iEditPoP == 1)
					{
						if (InArea (530, 420, 530 + 121, 420 + 29) == 1)
						{
							if (iEventHover == 0)
								{ iEventHover = 1; ShowChange (iLocation, ascreen); }
						} else {
							if (iEventHover == 1)
								{ iEventHover = 0; ShowChange (iLocation, ascreen); }
						}
					}

					iNowOn = OnTile();
					if ((iOnTile != iNowOn) && (iNowOn != 0))
					{
						if (IsDisabled (iNowOn) == 0)
						{
							iOnTile = iNowOn;
							ShowChange (iLocation, ascreen);
						}
					}
					break;
				case SDL_MOUSEBUTTONDOWN: /*** ChangePos ***/
					if (event.button.button == 1) /*** left mouse button ***/
					{
						if (InArea (656, 0, 692, 387) == 1) /*** close ***/
						{
							if (iCloseOn != 1) { iCloseOn = 1; }
							ShowChange (iLocation, ascreen);
						}
						if (InArea (656, 387, 692, 455) == 1) /*** custom ***/
						{
							if (iCustomOn != 1) { iCustomOn = 1; }
							ShowChange (iLocation, ascreen);
						}
						if ((cCurType == 'r') || (cCurType == 't'))
						{
							if (InArea (254, 324, 402, 386) == 1) /*** background ***/
							{
								if (iBackgroundOn != 1) { iBackgroundOn = 1; }
								ShowChange (iLocation, ascreen);
							}
						}
						if (iEditPoP == 1)
						{
							if (InArea (354, 388, 354 + 48, 388 + 62) == 1) /*** kid ***/
							{
								if (iKidOn != 1) { iKidOn = 1; }
								ShowChange (iLocation, ascreen);
							}
						}
						if (iEditPoP == 2)
						{
							if (InArea (254, 388, 352, 450) == 1) /*** guards ***/
							{
								if (iGuardsOn != 1) { iGuardsOn = 1; }
								ShowChange (iLocation, ascreen);
							}
							if (InArea (637, 305, 651, 329) == 1) /*** music ***/
							{
								if (iMusicOn != 1) { iMusicOn = 1; }
								ShowChange (iLocation, ascreen);
							}
						}
						if (iEditPoP == 3)
						{
							if (InArea (504, 196, 652, 258) == 1) /*** background ***/
							{
								if (iBackgroundOn != 1) { iBackgroundOn = 1; }
								ShowChange (iLocation, ascreen);
							}
							if (InArea (454, 196, 502, 258) == 1) /*** templates ***/
							{
								if (iTemplatesOn != 1) { iTemplatesOn = 1; }
								ShowChange (iLocation, ascreen);
							}
							if (InArea (304, 324, 352, 386) == 1) /*** kid colors ***/
							{
								if (iColorsOn != 1) { iColorsOn = 1; }
								ShowChange (iLocation, ascreen);
							}
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseOn = 0;
					iBackgroundOn = 0;
					iTemplatesOn = 0;
					iColorsOn = 0;
					iKidOn = 0;
					iGuardsOn = 0;
					iCustomOn = 0;
					iMusicOn = 0;

					/*** On tile or human. ***/
					iUseTile = 0;
					if (((cCurType == 'd') || (cCurType == 'p')) &&
						((InArea (2, 2, 654, 388) == 1) ||
						(InArea (2, 386, 354, 452) == 1) ||
						(InArea (402, 386, 454, 452) == 1))) { iUseTile = 1; }
					if ((cCurType == 'o') &&
						((InArea (154, 48, 302, 110) == 1) ||
						(InArea (454, 48, 652, 110) == 1) ||
						(InArea (104, 122, 302, 184) == 1) ||
						(InArea (454, 122, 652, 184) == 1) ||
						(InArea (4, 196, 652, 258) == 1) ||
						(InArea (4, 260, 502, 386) == 1) ||
						(InArea (4, 388, 252, 450) == 1) ||
						(InArea (354, 388, 502, 450) == 1))) { iUseTile = 1; }
					if ((cCurType == 'c') &&
						((InArea (4, 4, 652, 258) == 1) ||
						(InArea (4, 260, 302, 322) == 1) ||
						(InArea (354, 388, 402, 450) == 1))) { iUseTile = 1; }
					if ((cCurType == 'r') &&
						((InArea (4, 4, 652, 258) == 1) ||
						(InArea (4, 260, 152, 322) == 1) ||
						(InArea (354, 388, 402, 450) == 1))) { iUseTile = 1; }
					if ((cCurType == 't') &&
						((InArea (4, 4, 652, 130) == 1) ||
						(InArea (254, 132, 652, 258) == 1) ||
						(InArea (254, 260, 302, 322) == 1) ||
						(InArea (354, 388, 402, 450) == 1))) { iUseTile = 1; }
					if ((iEditPoP == 3) &&
						((InArea (2, 2, 654, 196) == 1) ||
						(InArea (2, 194, 454, 260) == 1) ||
						(InArea (2, 258, 654, 324) == 1) ||
						(InArea (2, 322, 304, 388) == 1))) { iUseTile = 1; }

					if (event.button.button == 1) /*** left mouse button, tile ***/
					{
						if (iEditPoP == 1)
						{
							iTemp = 0;
							if (InArea (455, 420, 468, 433) == 1)
								if (iGuardSkill != 0) { iGuardSkill = 0; iTemp = 1; }
							if (InArea (470, 420, 483, 433) == 1)
								if (iGuardSkill != 1) { iGuardSkill = 1; iTemp = 1; }
							if (InArea (485, 420, 498, 433) == 1)
								if (iGuardSkill != 2) { iGuardSkill = 2; iTemp = 1; }
							if (InArea (500, 420, 513, 433) == 1)
								if (iGuardSkill != 3) { iGuardSkill = 3; iTemp = 1; }
							if (InArea (515, 420, 528, 433) == 1)
								if (iGuardSkill != 4) { iGuardSkill = 4; iTemp = 1; }
							if (InArea (455, 435, 468, 448) == 1)
								if (iGuardSkill != 5) { iGuardSkill = 5; iTemp = 1; }
							if (InArea (470, 435, 483, 448) == 1)
								if (iGuardSkill != 6) { iGuardSkill = 6; iTemp = 1; }
							if (InArea (485, 435, 498, 448) == 1)
								if (iGuardSkill != 7) { iGuardSkill = 7; iTemp = 1; }
							if (InArea (500, 435, 513, 448) == 1)
								if (iGuardSkill != 8) { iGuardSkill = 8; iTemp = 1; }
							if (InArea (515, 435, 528, 448) == 1)
								if (iGuardSkill != 9) { iGuardSkill = 9; iTemp = 1; }
							if (InArea (500, 405, 513, 418) == 1)
								if (iGuardSkill != 10) { iGuardSkill = 10; iTemp = 1; }
							if (InArea (515, 405, 528, 418) == 1)
								if (iGuardSkill != 11) { iGuardSkill = 11; iTemp = 1; }
							if (iTemp == 1)
							{
								ApplySkillIfNecessary (iSelected);
								PlaySound ("wav/check_box.wav");
							}
						}
						if (iEditPoP == 3)
						{
							iTemp = 0;
							if (PlusMinus (&iGuardSkill, 371, 424, 0, 255, -10, 0))
								{ iTemp = 1; }
							if (PlusMinus (&iGuardSkill, 386, 424, 0, 255, -1, 0))
								{ iTemp = 1; }
							if (PlusMinus (&iGuardSkill, 456, 424, 0, 255, 1, 0))
								{ iTemp = 1; }
							if (PlusMinus (&iGuardSkill, 471, 424, 0, 255, 10, 0))
								{ iTemp = 1; }
							if (iTemp == 1)
							{
								ApplySkillIfNecessary (iSelected);
								/*** No PlaySound here. ***/
							}
						}

						/*** Changing the event number. ***/
						if (iEditPoP == 1)
						{
							if (InArea (534, 424, 546, 444) == 1)
								{ ChangeEvent (-10, 1); }
							if (InArea (549, 424, 561, 444) == 1)
								{ ChangeEvent (-1, 1); }
							if (InArea (619, 424, 631, 444) == 1)
								{ ChangeEvent (1, 1); }
							if (InArea (634, 424, 646, 444) == 1)
								{ ChangeEvent (10, 1); }
						} else {
							if (InArea (521, 424, 534, 444) == 1)
								{ ChangeEvent (-10, 1); }
							if (InArea (536, 424, 549, 444) == 1)
								{ ChangeEvent (-1, 1); }
							if (InArea (606, 424, 619, 444) == 1)
								{ ChangeEvent (1, 1); }
							if (InArea (621, 424, 634, 444) == 1)
								{ ChangeEvent (10, 1); }
						}

						/*** On close: exit ChangePos. ***/
						if (InArea (656, 0, 692, 387) == 1) { iChanging = 0; }

						/*** On custom, mouse button up. ***/
						if (InArea (656, 387, 692, 455) == 1)
						{
							PlaySound ("wav/screen2or3.wav");
							iChanging = ChangePosCustom (iLocation, screen);
							ShowChange (iLocation, ascreen); break;
						}

						if (iEditPoP == 1)
						{
							/*** kid button ***/
							if (InArea (354, 388, 354 + 48, 388 + 62) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = Kid (iLocation, screen);
								ShowChange (iLocation, ascreen); break;
							}
						}

						if (iEditPoP == 2)
						{
							if (InArea (254, 388, 352, 450) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								ChangeGuards (screen);
								ShowChange (iLocation, ascreen); break;
							}
							if (InArea (637, 305, 651, 327) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								ChangeMusic (screen);
								ShowChange (iLocation, ascreen); break;
							}

							/*** jumps ***/
							if ((InArea (588, 265, 602, 279) == 1) &&
								(iChangeJumps != 1))
							{
								iChangeJumps = 1;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							if ((InArea (603, 265, 617, 279) == 1) &&
								(iChangeJumps != 2))
							{
								iChangeJumps = 2;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							if ((InArea (618, 265, 632, 279) == 1) &&
								(iChangeJumps != 3))
							{
								iChangeJumps = 3;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}
							if ((InArea (633, 265, 647, 279) == 1) &&
								(iChangeJumps != 4))
							{
								iChangeJumps = 4;
								PlaySound ("wav/check_box.wav");
								ApplyJumpsFrameIfNecessary (iLocation);
							}

							/*** alt wall ***/
							iWallChanged = 0;
							if (cCurType == 'c')
							{
								if ((InArea (618, 287, 632, 301) == 1) &&
									(iChangeWall != 1)) { iChangeWall = 1; iWallChanged = 1; }
								if ((InArea (633, 287, 647, 301) == 1) &&
									(iChangeWall != 2)) { iChangeWall = 2; iWallChanged = 1; }
							}
							if (cCurType == 'r')
							{
								if ((InArea (588, 287, 602, 301) == 1) &&
									(iChangeWall != 1)) { iChangeWall = 1; iWallChanged = 1; }
								if ((InArea (603, 287, 617, 301) == 1) &&
									(iChangeWall != 2)) { iChangeWall = 2; iWallChanged = 1; }
								if ((InArea (618, 287, 632, 301) == 1) &&
									(iChangeWall != 3)) { iChangeWall = 3; iWallChanged = 1; }
								if ((InArea (633, 287, 647, 301) == 1) &&
									(iChangeWall != 4)) { iChangeWall = 4; iWallChanged = 1; }
							}
							if (cCurType == 't')
							{
								if ((InArea (603, 287, 617, 301) == 1) &&
									(iChangeWall != 1)) { iChangeWall = 1; iWallChanged = 1; }
								if ((InArea (618, 287, 632, 301) == 1) &&
									(iChangeWall != 2)) { iChangeWall = 2; iWallChanged = 1; }
								if ((InArea (633, 287, 647, 301) == 1) &&
									(iChangeWall != 3)) { iChangeWall = 3; iWallChanged = 1; }
							}
							if (iWallChanged == 1)
							{
								PlaySound ("wav/check_box.wav");
								ApplyWallIfNecessary (iLocation);
							}

							/*** frame ***/
							if (PlusMinus (&iChangeFrame, 574, 307, 0, 15, -1, 0))
								{ ApplyJumpsFrameIfNecessary (iLocation); }
							if (PlusMinus (&iChangeFrame, 621, 307, 0, 15, 1, 0))
								{ ApplyJumpsFrameIfNecessary (iLocation); }

							/*** percent open ***/
							if (PlusMinus (&iChangePercent, 521, 364, 0, 100, -10, 0))
								{ ApplyPercentIfNecessary (iLocation); }
							if (PlusMinus (&iChangePercent, 536, 364, 0, 100, -1, 0))
								{ ApplyPercentIfNecessary (iLocation); }
							if (PlusMinus (&iChangePercent, 606, 364, 0, 100, 1, 0))
								{ ApplyPercentIfNecessary (iLocation); }
							if (PlusMinus (&iChangePercent, 621, 364, 0, 100, 10, 0))
								{ ApplyPercentIfNecessary (iLocation); }
						}

						if (iEditPoP == 3)
						{
							/*** percent open ***/
							if (PlusMinus (&iChangePercent, 371, 360, 0, 100, -10, 0))
								{ ApplyPercentIfNecessary (iLocation); }
							if (PlusMinus (&iChangePercent, 386, 360, 0, 100, -1, 0))
								{ ApplyPercentIfNecessary (iLocation); }
							if (PlusMinus (&iChangePercent, 456, 360, 0, 100, 1, 0))
								{ ApplyPercentIfNecessary (iLocation); }
							if (PlusMinus (&iChangePercent, 471, 360, 0, 100, 10, 0))
								{ ApplyPercentIfNecessary (iLocation); }

							/*** background ***/
							if (InArea (504, 196, 652, 258) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = ChangeBackground (iLocation, screen);
								ShowChange (iLocation, ascreen); break;
							}

							/*** templates ***/
							if (InArea (454, 196, 502, 258) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = PickTemplate (screen);
								ShowChange (iLocation, ascreen); break;
							}

							/*** kid colors ***/
							if (InArea (304, 324, 352, 386) == 1)
							{
								/*** No PlaySound() here. ***/
								KidColors();
								ShowChange (iLocation, ascreen); break;
							}

							/*** stuck tile ***/
							if (InArea (163, 427, 177, 441) == 1)
								{ ChangePosAction ("no", iLocation); }
							if (InArea (206, 427, 220, 441) == 1)
								{ ChangePosAction ("harmful", iLocation); }
							if (InArea (278, 427, 292, 441) == 1)
								{ ChangePosAction ("harmless", iLocation); }

							/*** teleport marker ***/
							if (cCurType == 'g')
							{
								if (InArea (14, 427, 28, 441) == 1)
									{ ChangePosAction ("marker 0x0d", iLocation); }
								if (InArea (33, 427, 47, 441) == 1)
									{ ChangePosAction ("marker 0x11", iLocation); }
								if (InArea (52, 427, 66, 441) == 1)
									{ ChangePosAction ("marker 0x12", iLocation); }
								if (InArea (71, 427, 85, 441) == 1)
									{ ChangePosAction ("marker 0x14", iLocation); }
								if (InArea (90, 427, 104, 441) == 1)
									{ ChangePosAction ("marker 0x15", iLocation); }
								if (InArea (109, 427, 123, 441) == 1)
									{ ChangePosAction ("marker 0x16", iLocation); }
								if (InArea (128, 427, 142, 441) == 1)
									{ ChangePosAction ("marker 0x17", iLocation); }
							}
						}

						if ((cCurType == 'r') || (cCurType == 't'))
						{
							if (InArea (254, 324, 402, 386) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								iChanging = ChangeBackground (iLocation, screen);
								ShowChange (iLocation, ascreen); break;
							}
						}

						if (cCurType == 'c')
						{
							/*** stal ***/
							iMod2Ch = iChangeStal;
							if (InArea (231, 393, 245, 407) == 1) { iChangeStal = 0; }
							if (InArea (11, 347, 25, 361) == 1) { iChangeStal = 1; }
							if (InArea (67, 347, 81, 361) == 1) { iChangeStal = 2; }
							if (InArea (117, 347, 131, 361) == 1) { iChangeStal = 3; }
							if (InArea (185, 347, 199, 361) == 1) { iChangeStal = 4; }
							if (InArea (11, 393, 25, 407) == 1) { iChangeStal = 5; }
							if (InArea (95, 393, 109, 407) == 1) { iChangeStal = 6; }
							if (InArea (145, 393, 159, 407) == 1) { iChangeStal = 7; }
							if (iMod2Ch != iChangeStal)
							{
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}

							/*** bot ***/
							iMod2Ch = iChangeBot;
							if (InArea (411, 283, 425, 297) == 1) { iChangeBot = 0; }
							if (InArea (411, 304, 425, 318) == 1) { iChangeBot = 1; }
							if (InArea (411, 325, 425, 339) == 1) { iChangeBot = 2; }
							if (InArea (411, 346, 425, 360) == 1) { iChangeBot = 3; }
							if (InArea (411, 367, 425, 381) == 1) { iChangeBot = 4; }
							if (InArea (411, 388, 425, 402) == 1) { iChangeBot = 5; }
							if (InArea (411, 409, 425, 423) == 1) { iChangeBot = 6; }
							if (InArea (411, 430, 425, 444) == 1) { iChangeBot = 7; }
							if (iMod2Ch != iChangeBot)
							{
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}
						}

						if (cCurType == 'r')
						{
							/*** sym ***/
							iMod2Ch = iChangeSym;
							if (InArea (411, 429, 425, 443) == 1) { iChangeSym = 0; }
							if (InArea (411, 304, 425, 318) == 1) { iChangeSym = 1; }
							if (InArea (411, 362, 425, 376) == 1) { iChangeSym = 2; }
							if (InArea (411, 404, 425, 418) == 1) { iChangeSym = 3; }
							if (iMod2Ch != iChangeSym)
							{
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}

							/*** crk ***/
							iMod2Ch = iChangeCrk;
							if (InArea (231, 415, 245, 429) == 1) { iChangeCrk = 0; }
							if (InArea (11, 352, 25, 366) == 1) { iChangeCrk = 1; }
							if (InArea (115, 331, 129, 345) == 1) { iChangeCrk = 3; }
							if (InArea (161, 331, 175, 345) == 1) { iChangeCrk = 4; }
							if (InArea (202, 331, 216, 345) == 1) { iChangeCrk = 5; }
							if (InArea (11, 380, 25, 394) == 1) { iChangeCrk = 6; }
							if (InArea (85, 380, 99, 394) == 1) { iChangeCrk = 7; }
							if (InArea (85, 415, 99, 429) == 1) { iChangeCrk = 8; }
							if (InArea (11, 415, 25, 429) == 1) { iChangeCrk = 9; }
							if (InArea (143, 415, 157, 429) == 1) { iChangeCrk = 10; }
							if (InArea (143, 380, 157, 394) == 1) { iChangeCrk = 11; }
							if (InArea (231, 380, 245, 394) == 1) { iChangeCrk = 12; }
							if (iMod2Ch != iChangeCrk)
							{
								PlaySound ("wav/check_box.wav");
								UpdateMod2IfNecessary (iLocation);
							}
						}

						if (iUseTile == 1)
						{
							UseTile (iOnTile, iLocation, iCurRoom, 0);
							if (((iEditPoP != 2) && (iOnTile <= 72)) ||
								((iEditPoP == 2) && (iOnTile <= 91)))
							{
								iChanging = 0;
							}
							iChanged++;
						}
					}

					if (event.button.button == 2)
					{
						if ((iUseTile == 1) && (iOnTile >= 1) && (iOnTile <= 91))
						{
							for (iTemp = 1; iTemp <= 30; iTemp++)
							{
								UseTile (iOnTile, iTemp, iCurRoom, 0);
							}
							iChanging = 0;
							iChanged++;
						}
					}

					if (event.button.button == 3)
					{
						if ((iUseTile == 1) && (iOnTile >= 1) && (iOnTile <= 91))
						{
							for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
							{
								for (iTemp = 1; iTemp <= 30; iTemp++)
								{
									UseTile (iOnTile, iTemp, iTemp2, 0);
								}
							}
							iChanging = 0;
							iChanged++;
						}
					}

					ShowChange (iLocation, ascreen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowChange (iLocation, ascreen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}

		/*** tooltip ***/
		switch (iTooltip)
		{
			case 0:
				if (iTooltipHeight != 0)
				{
					iTooltipHeight = 0;
					ShowChange (iLocation, ascreen);
				}
				break;
			case 1:
				if (iTooltipHeight < 32)
				{
					switch (iTooltipHeight)
					{
						case 31: case 30: case 29: iTooltipHeight++; break;
						case 27: case 25: case 23: case 21: iTooltipHeight+=2; break;
						default: iTooltipHeight+=3; break;
					}
					ShowChange (iLocation, ascreen);
				}
				break;
		}
		PreventCPUEating();
	}
	PlaySound ("wav/ok_close.wav");
}
/*****************************************************************************/
void ChangePosCustomAction (char *sAction, int iLocation)
/*****************************************************************************/
{
	int iTemp;

	if (strcmp (sAction, "use") == 0)
	{
		if (iEditPoP != 3)
		{
			iTemp = 0;
			switch (iChangeForeRand)
			{
				case 0: break;
				case 1: iTemp+=64; break;
				case 2: iTemp+=128; break;
				case 3: iTemp+=192; break;
			}
			if (iChangeForeMod == 1) { iTemp+=32; }
			iTemp+=iChangeFore;
			SetLocation (iCurRoom, iLocation, iTemp, iChangeMod[1],
				iChangeMod[2], iChangeMod[3], iChangeMod[4]);
		} else {
			SetLocationSNES (iCurRoom, iLocation, iChangeBlock[1],
				iChangeBlock[2], iChangeBlock[3], iChangeBlock[4],
				iChangeMod[1], 0);
		}
	}
}
/*****************************************************************************/
int ChangePosCustom (int iLocation, SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iChanging;
	int iChangingCustom;
	int iTemp;
	int iArNr;
	int iXJoy1, iYJoy1, iXJoy2, iYJoy2;
	int iPlusMinus;

	iChanging = 1;
	iChangingCustom = 1;

	/*** Set iChangeForeRand, iChangeForeMod and iChangeFore. ***/
	if (iEditPoP != 3)
	{
		iTemp = iThingA[iCurRoom][iLocation - 1];
		iChangeForeRand = 0;
		if (iTemp >= 192) { iTemp-=192; iChangeForeRand = 3; }
		if (iTemp >= 128) { iTemp-=128; iChangeForeRand = 2; }
		if (iTemp >= 64) { iTemp-=64; iChangeForeRand = 1; }
		if (iTemp >= 32) { iTemp-=32; iChangeForeMod = 1; }
			else { iChangeForeMod = 0; }
		iChangeFore = iTemp;
	}

	/*** Set iChangeBlock[]. ***/
	if (iEditPoP == 3)
	{
		iChangeBlock[1] = iBlock1A[iCurRoom][iLocation - 1];
		iChangeBlock[2] = iBlock2A[iCurRoom][iLocation - 1];
		iChangeBlock[3] = iBlock3A[iCurRoom][iLocation - 1];
		iChangeBlock[4] = iBlock4A[iCurRoom][iLocation - 1];
	}

	/*** Set iChangeMod. ***/
	for (iArNr = 1; iArNr <= 4; iArNr++)
	{
		iTemp = iModifierA[iCurRoom][iLocation - 1][iArNr];
		if (iTemp == -1) { iTemp = 255; }
		iChangeMod[iArNr] = iTemp;
	}

	ShowChangeCustom (screen);
	while (iChangingCustom == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_A:
							ChangePosCustomAction ("use", iLocation);
							iChanged++;
							iChangingCustom = 0;
							iChanging = 0;
							break;
						case SDL_CONTROLLER_BUTTON_B:
							iChangingCustom = 0; break;
						case SDL_CONTROLLER_BUTTON_X:
							if (iEditPoP != 3)
							{
								if (iChangeForeRand < 3) { iChangeForeRand++; }
									else { iChangeForeRand = 0; }
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_Y:
							if (iEditPoP != 3)
							{
								if (iChangeForeMod != 0) { iChangeForeMod = 0; }
									else { iChangeForeMod = 1; }
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_BACK:
							if ((iEditPoP == 1) && (iUsesNative != 0))
							{
								PlaySound ("wav/screen2or3.wav");
								iChangingCustom = Native (iLocation, screen, 1);
								if (iChangingCustom == 0) { iChanging = 0; }
							}
							if (iEditPoP == 2)
							{
								ChangeCustom (-1, 2, 3);
							}
							if (iEditPoP == 3)
							{
								switch (iChangeBlock[4])
								{
									case 0x00: iChangeBlock[4] = 0x02; break;
									case 0x01: iChangeBlock[4] = 0x00; break;
									case 0x02: iChangeBlock[4] = 0x01; break;
									default: iChangeBlock[4] = 0x00; break;
								}
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_START:
							if (iEditPoP == 2)
							{
								ChangeCustom (1, 2, 3);
							}
							if (iEditPoP == 3)
							{
								switch (iChangeBlock[4])
								{
									case 0x00: iChangeBlock[4] = 0x01; break;
									case 0x01: iChangeBlock[4] = 0x02; break;
									case 0x02: iChangeBlock[4] = 0x00; break;
									default: iChangeBlock[4] = 0x02; break;
								}
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
							if (iEditPoP != 3)
							{
								ChangeCustom (-1, 1, 1);
							} else {
								ChangeCustom (-1, 1, 3);
							}
							break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
							if (iEditPoP != 3)
							{
								ChangeCustom (1, 1, 1);
							} else {
								ChangeCustom (1, 1, 3);
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							if (iEditPoP == 2)
							{
								ChangeCustom (-1, 2, 2);
							}
							if (iEditPoP == 3)
							{
								ChangeCustom (-1, 1, 1);
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							if (iEditPoP == 2)
							{
								ChangeCustom (1, 2, 2);
							}
							if (iEditPoP == 3)
							{
								ChangeCustom (1, 1, 1);
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							if (iEditPoP == 2)
							{
								ChangeCustom (10, 2, 2);
							}
							if (iEditPoP == 3)
							{
								ChangeCustom (10, 1, 1);
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							if (iEditPoP == 2)
							{
								ChangeCustom (-10, 2, 2);
							}
							if (iEditPoP == 3)
							{
								ChangeCustom (-10, 1, 1);
							}
							break;
					}
					ShowChangeCustom (screen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iYJoy1 = SDL_JoystickGetAxis (joystick, 1);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					iYJoy2 = SDL_JoystickGetAxis (joystick, 4);
					if ((iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if ((SDL_GetTicks() - joyleft) > 300)
						{
							ChangeCustom (-1, 2, 1);
							joyleft = SDL_GetTicks();
						}
					}
					if ((iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if ((SDL_GetTicks() - joyright) > 300)
						{
							ChangeCustom (1, 2, 1);
							joyright = SDL_GetTicks();
						}
					}
					if ((iYJoy1 < -30000) || (iYJoy2 < -30000)) /*** up ***/
					{
						if ((SDL_GetTicks() - joyup) > 300)
						{
							ChangeCustom (10, 2, 1);
							joyup = SDL_GetTicks();
						}
					}
					if ((iYJoy1 > 30000) || (iYJoy2 > 30000)) /*** down ***/
					{
						if ((SDL_GetTicks() - joydown) > 300)
						{
							ChangeCustom (-10, 2, 1);
							joydown = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT)
					{
						if ((SDL_GetTicks() - trigleft) > 300)
						{
							if (iEditPoP == 2)
							{
								ChangeCustom (-1, 2, 4);
							}
							if (iEditPoP == 3)
							{
								ChangeCustom (-1, 1, 2);
							}
							trigleft = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
					{
						if ((SDL_GetTicks() - trigright) > 300)
						{
							if (iEditPoP == 2)
							{
								ChangeCustom (1, 2, 4);
							}
							if (iEditPoP == 3)
							{
								ChangeCustom (1, 1, 2);
							}
							trigright = SDL_GetTicks();
						}
					}
					ShowChangeCustom (screen);
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							ChangePosCustomAction ("use", iLocation);
							iChanged++;
							iChangingCustom = 0;
							iChanging = 0;
							break;
						case SDLK_f:
							if ((iEditPoP == 3) && (iChangeBlock[4] != 0x01))
							{
								iChangeBlock[4] = 0x01;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_n:
							if ((iEditPoP != 3) && (iChangeForeMod != 0))
							{
								iChangeForeMod = 0;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_s:
							if ((iEditPoP == 3) && (iChangeBlock[4] != 0x00))
							{
								iChangeBlock[4] = 0x00;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_w:
							if ((iEditPoP == 3) && (iChangeBlock[4] != 0x02))
							{
								iChangeBlock[4] = 0x02;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_x:
							if ((iEditPoP == 1) && (iUsesNative != 0))
							{
								PlaySound ("wav/screen2or3.wav");
								iChangingCustom = Native (iLocation, screen, 1);
								if (iChangingCustom == 0) { iChanging = 0; }
							}
							break;
						case SDLK_y:
							if ((iEditPoP != 3) && (iChangeForeMod != 1))
							{
								iChangeForeMod = 1;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_ESCAPE:
						case SDLK_q:
						case SDLK_c:
							iChangingCustom = 0; break;
						case SDLK_0:
						case SDLK_KP_0:
							if ((iEditPoP != 3) && (iChangeForeRand != 0))
								{ iChangeForeRand = 0; PlaySound ("wav/check_box.wav"); }
							break;
						case SDLK_1:
						case SDLK_KP_1:
							if ((iEditPoP != 3) && (iChangeForeRand != 1))
								{ iChangeForeRand = 1; PlaySound ("wav/check_box.wav"); }
							break;
						case SDLK_2:
						case SDLK_KP_2:
							if ((iEditPoP != 3) && (iChangeForeRand != 2))
								{ iChangeForeRand = 2; PlaySound ("wav/check_box.wav"); }
							break;
						case SDLK_3:
						case SDLK_KP_3:
							if ((iEditPoP != 3) && (iChangeForeRand != 3))
								{ iChangeForeRand = 3; PlaySound ("wav/check_box.wav"); }
							break;
						case SDLK_LEFT:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								ChangeCustom (-10, 2, 1);
							} else if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								ChangeCustom (-1, 2, 1);
							} else {
								if (iEditPoP != 3)
								{
									ChangeCustom (-1, 1, 1);
								} else {
									ChangeCustom (-1, 1, 3);
								}
							}
							break;
						case SDLK_RIGHT:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								ChangeCustom (10, 2, 1);
							} else if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								ChangeCustom (1, 2, 1);
							} else {
								if (iEditPoP != 3)
								{
									ChangeCustom (1, 1, 1);
								} else {
									ChangeCustom (1, 1, 3);
								}
							}
							break;
						default: break;
					}
					ShowChangeCustom (screen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (656, 0, 692, 387) == 1) /*** close ***/
						{
							if (iCloseCustomOn != 1) { iCloseCustomOn = 1; }
							ShowChangeCustom (screen);
						}
						if (InArea (656, 387, 692, 455) == 1) /*** use ***/
						{
							if (iCustomUseOn != 1) { iCustomUseOn = 1; }
							ShowChangeCustom (screen);
						}
						if (InArea (275, 14, 381, 147) == 1) /*** native ***/
						{
							if (iNativeOn != 1) { iNativeOn = 1; }
							ShowChangeCustom (screen);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseCustomOn = 0;
					iCustomUseOn = 0;
					iNativeOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** foreground random ***/
						if (iEditPoP != 3)
						{
							iTemp = 0;
							if (InArea (33, 114, 46, 127) == 1)
								if (iChangeForeRand != 0) { iChangeForeRand = 0; iTemp = 1; }
							if (InArea (48, 114, 61, 127) == 1)
								if (iChangeForeRand != 1) { iChangeForeRand = 1; iTemp = 1; }
							if (InArea (63, 114, 76, 127) == 1)
								if (iChangeForeRand != 2) { iChangeForeRand = 2; iTemp = 1; }
							if (InArea (78, 114, 91, 127) == 1)
								if (iChangeForeRand != 3) { iChangeForeRand = 3; iTemp = 1; }
							if (iTemp == 1) { PlaySound ("wav/check_box.wav"); }
						}

						/*** foreground mod ***/
						if (iEditPoP != 3)
						{
							if ((InArea (114, 114, 127, 127) == 1) &&
								(iChangeForeMod != 0))
							{
								iChangeForeMod = 0;
								PlaySound ("wav/check_box.wav");
							}
							if ((InArea (129, 114, 142, 127) == 1) &&
								(iChangeForeMod != 1))
							{
								iChangeForeMod = 1;
								PlaySound ("wav/check_box.wav");
							}
						}

						if (iEditPoP == 3)
						{
							/*** fore ***/
							if (InArea (32, 109, 32 + 13, 109 + 20) == 1)
								{ ChangeCustom (-16, 1, 1); }
							if (InArea (47, 109, 47 + 13, 109 + 20) == 1)
								{ ChangeCustom (-1, 1, 1); }
							if (InArea (117, 109, 117 + 13, 109 + 20) == 1)
								{ ChangeCustom (1, 1, 1); }
							if (InArea (132, 109, 132 + 13, 109 + 20) == 1)
								{ ChangeCustom (16, 1, 1); }

							/*** back ***/
							if (InArea (32, 57, 32 + 13, 57 + 20) == 1)
								{ ChangeCustom (-16, 1, 2); }
							if (InArea (47, 57, 47 + 13, 57 + 20) == 1)
								{ ChangeCustom (-1, 1, 2); }
							if (InArea (117, 57, 117 + 13, 57 + 20) == 1)
								{ ChangeCustom (1, 1, 2); }
							if (InArea (132, 57, 132 + 13, 57 + 20) == 1)
								{ ChangeCustom (16, 1, 2); }

							/*** object ***/
							if (InArea (164, 57, 164 + 13, 57 + 20) == 1)
								{ ChangeCustom (-1, 1, 3); }
							if (InArea (234, 57, 234 + 13, 57 + 20) == 1)
								{ ChangeCustom (1, 1, 3); }
						}

						if (iEditPoP != 3)
						{
							/*** foreground code ***/
							if (InArea (164, 109, 164 + 13, 109 + 20) == 1)
							{
								ChangeCustom (-1, 1, 1);
							}
							if (InArea (234, 109, 234 + 13, 109 + 20) == 1)
							{
								ChangeCustom (1, 1, 1);
							}
						} else {
							/*** attributes ***/
							iTemp = 0;
							if (InArea (183, 114, 183 + 14, 114 + 14) == 1)
								if (iChangeBlock[4] != 0x00)
								{ iChangeBlock[4] = 0x00; iTemp = 1; }
							if (InArea (198, 114, 198 + 14, 114 + 14) == 1)
								if (iChangeBlock[4] != 0x01)
								{ iChangeBlock[4] = 0x01; iTemp = 1; }
							if (InArea (213, 114, 213 + 14, 114 + 14) == 1)
								if (iChangeBlock[4] != 0x02)
								{ iChangeBlock[4] = 0x02; iTemp = 1; }
							if (iTemp == 1) { PlaySound ("wav/check_box.wav"); }
						}

						/*** modifier code 1 ***/
						if (iEditPoP != 3) { iPlusMinus = 10; } else { iPlusMinus = 16; }
						if (InArea (409, 109, 409 + 13, 109 + 20) == 1)
							{ ChangeCustom (0 - iPlusMinus, 2, 1); }
						if (InArea (424, 109, 424 + 13, 109 + 20) == 1)
							{ ChangeCustom (-1, 2, 1); }
						if (InArea (494, 109, 494 + 13, 109 + 20) == 1)
							{ ChangeCustom (1, 2, 1); }
						if (InArea (509, 109, 509 + 13, 109 + 20) == 1)
							{ ChangeCustom (iPlusMinus, 2, 1); }

						if (iEditPoP == 2)
						{
							/*** modifier code 2 ***/
							if (InArea (521, 22, 533, 41) == 1)
								{ ChangeCustom (-10, 2, 2); }
							if (InArea (536, 22, 548, 41) == 1)
								{ ChangeCustom (-1, 2, 2); }
							if (InArea (606, 22, 618, 41) == 1)
								{ ChangeCustom (1, 2, 2); }
							if (InArea (621, 22, 633, 41) == 1)
								{ ChangeCustom (10, 2, 2); }

							/*** modifier code 3 ***/
							if (InArea (521, 45, 533, 64) == 1)
								{ ChangeCustom (-10, 2, 3); }
							if (InArea (536, 45, 548, 64) == 1)
								{ ChangeCustom (-1, 2, 3); }
							if (InArea (606, 45, 618, 64) == 1)
								{ ChangeCustom (1, 2, 3); }
							if (InArea (621, 45, 633, 64) == 1)
								{ ChangeCustom (10, 2, 3); }

							/*** modifier code 4 ***/
							if (InArea (521, 68, 533, 87) == 1)
								{ ChangeCustom (-10, 2, 4); }
							if (InArea (536, 68, 548, 87) == 1)
								{ ChangeCustom (-1, 2, 4); }
							if (InArea (606, 68, 618, 87) == 1)
								{ ChangeCustom (1, 2, 4); }
							if (InArea (621, 68, 633, 87) == 1)
								{ ChangeCustom (10, 2, 4); }
						}

						/*** CLOSE ***/
						if (InArea (656, 0, 692, 387) == 1)
							{ iChangingCustom = 0; }

						/*** USE ***/
						if (InArea (656, 387, 692, 455) == 1)
						{
							ChangePosCustomAction ("use", iLocation);
							iChanged++;
							iChangingCustom = 0;
							iChanging = 0;
						}

						/*** native ***/
						if (iUsesNative != 0)
						{
							if (InArea (275, 14, 381, 147) == 1)
							{
								PlaySound ("wav/screen2or3.wav");
								iChangingCustom = Native (iLocation, screen, 1);
								if (iChangingCustom == 0) { iChanging = 0; }
							}
						}
					}

					ShowChangeCustom (screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowChangeCustom (screen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	if (iChanging == 1) { PlaySound ("wav/ok_close.wav"); }

	return (iChanging);
}
/*****************************************************************************/
void ApplyNewGuardType (int iGuardNr, int iGuardType)
/*****************************************************************************/
{
	switch (iGuardType)
	{
		case 1: /*** black guard ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 0;
			iStaticGuards_10_Colors[iCurRoom - 1][iGuardNr] = 1;
			break;
		case 2: /*** blue guard ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 0;
			iStaticGuards_10_Colors[iCurRoom - 1][iGuardNr] = 2;
			break;
		case 3: /*** red guard ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 0;
			iStaticGuards_10_Colors[iCurRoom - 1][iGuardNr] = 3;
			break;
		case 4: /*** skeleton wakes up; wobbly if jump ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 2;
			iStaticGuards_18_SkelAct1[iCurRoom - 1][iGuardNr] = 0;
			iStaticGuards_19_SkelAct2[iCurRoom - 1][iGuardNr] = 0;
			break;
		case 5: /*** skeleton already awake ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 2;
			iStaticGuards_18_SkelAct1[iCurRoom - 1][iGuardNr] = 1;
			iStaticGuards_19_SkelAct2[iCurRoom - 1][iGuardNr] = 0;
			break;
		case 6: /*** skeleton only sleeps ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 2;
			iStaticGuards_18_SkelAct1[iCurRoom - 1][iGuardNr] = 255;
			iStaticGuards_19_SkelAct2[iCurRoom - 1][iGuardNr] = 255;
			break;
		case 7: /*** skeleton wakes up; NOT wobbly if jump ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 2;
			iStaticGuards_18_SkelAct1[iCurRoom - 1][iGuardNr] = 255;
			iStaticGuards_19_SkelAct2[iCurRoom - 1][iGuardNr] = 0;
			break;
		case 8: /*** head, long hair ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 5;
			break;
		case 9: /*** head, short hair ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 6;
			break;
		case 10: /*** snake ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 8;
			break;
		case 11: /*** birdman ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 7;
			break;
		case 12: /*** sword ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 1;
			break;
		case 13: /*** fake prince ***/
			iStaticGuards_16_Type[iCurRoom - 1][iGuardNr] = 3;
			break;
		default: printf ("[ WARN ] Unknown iGuardType.\n"); break;
	}
}
/*****************************************************************************/
void ChangeGuards (SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iChangingGuards;
	int iGuardType;
	int iGuardY;
	int iGuardNrDir;
	int iGuardNr;
	int iGuardDir;
	int iGuardX;
	int iRowGuard, iRowTo;
	int iEntryGuard, iRow, iColumn;
	int iTempCoor;
	int iXJoy1, iYJoy1, iXJoy2, iYJoy2;

	iChangingGuards = 1;

	ShowChangeGuards (screen);
	while (iChangingGuards == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_A:
							iStaticGuards_4_Directions[iCurRoom - 1][iEditGuardNr] =
								iEditGuardDir;
							ApplyNewGuardType (iEditGuardNr, iEditGuardType);
							iChanged++;
							PlaySound ("wav/check_box.wav");
							break;
						case SDL_CONTROLLER_BUTTON_B:
							iChangingGuards = 0; break;
						case SDL_CONTROLLER_BUTTON_X:
							if (iStaticGuards_Amount[iCurRoom - 1] < 5)
								{ iStaticGuards_Amount[iCurRoom - 1]++; }
									else { iStaticGuards_Amount[iCurRoom - 1] = 0; }
							iChanged++; PlaySound ("wav/check_box.wav");
							break;
						case SDL_CONTROLLER_BUTTON_Y:
							if (iDynamicGuards_Sets[iCurRoom - 1] < 2)
								{ iDynamicGuards_Sets[iCurRoom - 1]++; }
									else { iDynamicGuards_Sets[iCurRoom - 1] = 0; }
							iChanged++; PlaySound ("wav/check_box.wav");
							break;
						case SDL_CONTROLLER_BUTTON_BACK:
							if (iStaticGuards_5_Skills[iCurRoom - 1][iEditGuardNr] > 0)
							{
								iStaticGuards_5_Skills[iCurRoom - 1][iEditGuardNr]--;
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_GUIDE:
							if (iStaticGuards_1_Locations[iCurRoom - 1][iEditGuardNr] < 10)
							{
								iStaticGuards_1_Locations[iCurRoom - 1][iEditGuardNr] = 10;
							} else if ((iStaticGuards_1_Locations[iCurRoom - 1]
								[iEditGuardNr] >= 10) &&
								(iStaticGuards_1_Locations[iCurRoom - 1][iEditGuardNr] < 20))
							{
								iStaticGuards_1_Locations[iCurRoom - 1][iEditGuardNr] = 20;
							} else {
								iStaticGuards_1_Locations[iCurRoom - 1][iEditGuardNr] = 0;
							}
							iChanged++;
							PlaySound ("wav/hum_adj.wav");
							break;
						case SDL_CONTROLLER_BUTTON_START:
							if (iStaticGuards_5_Skills[iCurRoom - 1][iEditGuardNr] < 255)
							{
								iStaticGuards_5_Skills[iCurRoom - 1][iEditGuardNr]++;
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
							if (iDynamicGuards_Skill[iCurRoom - 1] > 0)
							{
								iDynamicGuards_Skill[iCurRoom - 1]--;
								iChanged++; PlaySound ("wav/plus_minus.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
							if (iDynamicGuards_Skill[iCurRoom - 1] < 255)
							{
								iDynamicGuards_Skill[iCurRoom - 1]++;
								iChanged++; PlaySound ("wav/plus_minus.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							if (iEditGuardDir == 0) /*** right ***/
							{
								iEditGuardDir = 255;
							} else { /*** left ***/
								iEditGuardDir = 0;
								iEditGuardNr--;
								if (iEditGuardNr == -1) { iEditGuardNr = 4; }
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							if (iEditGuardDir == 255) /*** left ***/
							{
								iEditGuardDir = 0;
							} else { /*** right ***/
								iEditGuardDir = 255;
								iEditGuardNr++;
								if (iEditGuardNr == 5) { iEditGuardNr = 0; }
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							iEditGuardType--;
							if (iEditGuardType == 0) { iEditGuardType = 13; }
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							iEditGuardType++;
							if (iEditGuardType == 14) { iEditGuardType = 1; }
							break;
					}
					ShowChangeGuards (screen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iYJoy1 = SDL_JoystickGetAxis (joystick, 1);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					iYJoy2 = SDL_JoystickGetAxis (joystick, 4);
					if ((iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if ((SDL_GetTicks() - joyleft) > 300)
						{
							iTempCoor = IntsToHexToSSLittleEndian
								(iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
								iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
							if (iTempCoor > 0)
							{
								iTempCoor--;
								SSLittleEndianToHexToInts (iTempCoor,
									&iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
									&iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							joyleft = SDL_GetTicks();
						}
					}
					if ((iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if ((SDL_GetTicks() - joyright) > 300)
						{
							iTempCoor = IntsToHexToSSLittleEndian
								(iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
								iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
							if (iTempCoor < 608)
							{
								iTempCoor++;
								SSLittleEndianToHexToInts (iTempCoor,
									&iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
									&iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							joyright = SDL_GetTicks();
						}
					}
					if ((iYJoy1 < -30000) || (iYJoy2 < -30000)) /*** up ***/
					{
						if ((SDL_GetTicks() - joyup) > 300)
						{
							iTempCoor = IntsToHexToSSLittleEndian
								(iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
								iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
							if (iTempCoor < 608)
							{
								iTempCoor+=10; if (iTempCoor > 608) { iTempCoor = 608; }
								SSLittleEndianToHexToInts (iTempCoor,
									&iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
									&iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							joyup = SDL_GetTicks();
						}
					}
					if ((iYJoy1 > 30000) || (iYJoy2 > 30000)) /*** down ***/
					{
						if ((SDL_GetTicks() - joydown) > 300)
						{
							iTempCoor = IntsToHexToSSLittleEndian
								(iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
								iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
							if (iTempCoor > 0)
							{
								iTempCoor-=10; if (iTempCoor < 0) { iTempCoor = 0; }
								SSLittleEndianToHexToInts (iTempCoor,
									&iStaticGuards_3_Offsets2[iCurRoom - 1][iEditGuardNr],
									&iStaticGuards_2_Offsets1[iCurRoom - 1][iEditGuardNr]);
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							joydown = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT)
					{
						if ((SDL_GetTicks() - trigleft) > 300)
						{
							if (iStaticGuards_17_Hitpoints[iCurRoom - 1][iEditGuardNr] > 0)
							{
								iStaticGuards_17_Hitpoints[iCurRoom - 1][iEditGuardNr]--;
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							trigleft = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
					{
						if ((SDL_GetTicks() - trigright) > 300)
						{
							if (iStaticGuards_17_Hitpoints[iCurRoom - 1][iEditGuardNr] < 128)
							{
								iStaticGuards_17_Hitpoints[iCurRoom - 1][iEditGuardNr]++;
								iChanged++;
								PlaySound ("wav/plus_minus.wav");
							}
							trigright = SDL_GetTicks();
						}
					}
					ShowChangeGuards (screen);
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iChangingGuards = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							iStaticGuards_4_Directions[iCurRoom - 1][iEditGuardNr] =
								iEditGuardDir;
							ApplyNewGuardType (iEditGuardNr, iEditGuardType);
							iChanged++;
							PlaySound ("wav/check_box.wav");
							break;
						case SDLK_LEFT:
							if (iEditGuardDir == 0) /*** right ***/
							{
								iEditGuardDir = 255;
							} else { /*** left ***/
								iEditGuardDir = 0;
								iEditGuardNr--;
								if (iEditGuardNr == -1) { iEditGuardNr = 4; }
							}
							break;
						case SDLK_RIGHT:
							if (iEditGuardDir == 255) /*** left ***/
							{
								iEditGuardDir = 0;
							} else { /*** right ***/
								iEditGuardDir = 255;
								iEditGuardNr++;
								if (iEditGuardNr == 5) { iEditGuardNr = 0; }
							}
							break;
						case SDLK_UP:
							iEditGuardType--;
							if (iEditGuardType == 0) { iEditGuardType = 13; }
							break;
						case SDLK_DOWN:
							iEditGuardType++;
							if (iEditGuardType == 14) { iEditGuardType = 1; }
							break;
						default: break;
					}
					ShowChangeGuards (screen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;

					/*** X-coordinate tooltip ***/
					iGuardTooltipOld = iGuardTooltip;
					iGuardTooltip = 0;
					if (InArea (290, 119, 403, 152) == 1)
						{ iGuardTooltip = 1; }
					if (InArea (408, 119, 521, 152) == 1)
						{ iGuardTooltip = 2; }
					if (InArea (526, 119, 639, 152) == 1)
						{ iGuardTooltip = 3; }
					if (InArea (290, 260, 403, 293) == 1)
						{ iGuardTooltip = 4; }
					if (InArea (408, 260, 521, 293) == 1)
						{ iGuardTooltip = 5; }
					if (iGuardTooltip != iGuardTooltipOld)
						{ ShowChangeGuards (screen); }
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (656, 0, 692, 455) == 1) /*** close ***/
						{
							if (iCloseGuardsOn != 1) { iCloseGuardsOn = 1; }
							ShowChangeGuards (screen);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseGuardsOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** guards in room ***/
						if (InArea (544, 191, 556, 205) == 1)
						{
							iStaticGuards_Amount[iCurRoom - 1] = 0;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (559, 191, 571, 205) == 1)
						{
							iStaticGuards_Amount[iCurRoom - 1] = 1;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (573, 191, 587, 205) == 1)
						{
							iStaticGuards_Amount[iCurRoom - 1] = 2;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (588, 191, 602, 205) == 1)
						{
							iStaticGuards_Amount[iCurRoom - 1] = 3;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (603, 191, 617, 205) == 1)
						{
							iStaticGuards_Amount[iCurRoom - 1] = 4;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (618, 191, 632, 205) == 1)
						{
							iStaticGuards_Amount[iCurRoom - 1] = 5;
							iChanged++; PlaySound ("wav/check_box.wav");
						}

						/*** incoming sets ***/
						if (InArea (566, 233, 580, 247) == 1)
						{
							iDynamicGuards_Sets[iCurRoom - 1] = 0;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (581, 233, 595, 247) == 1)
						{
							iDynamicGuards_Sets[iCurRoom - 1] = 1;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (596, 233, 610, 247) == 1)
						{
							iDynamicGuards_Sets[iCurRoom - 1] = 2;
							iChanged++; PlaySound ("wav/check_box.wav");
						}

						/*** incoming skill ***/
						PlusMinus (&iDynamicGuards_Skill[iCurRoom - 1],
							546, 271, 0, 255, -1, 1);
						PlusMinus (&iDynamicGuards_Skill[iCurRoom - 1],
							616, 271, 0, 255, +1, 1);

						/*** rows ***/
						iRowGuard = -1;
						iRowTo = -1;
						/*** row 1st ***/
						if (InArea (366, 18, 366 + ROWW, 18 + ROWH) == 1)
							{ iRowGuard = 0; iRowTo = 0; }
						if (InArea (366, 25, 366 + ROWW, 25 + ROWH) == 1)
							{ iRowGuard = 0; iRowTo = 10; }
						if (InArea (366, 32, 366 + ROWW, 32 + ROWH) == 1)
							{ iRowGuard = 0; iRowTo = 20; }
						/*** row 2nd ***/
						if (InArea (484, 18, 484 + ROWW, 18 + ROWH) == 1)
							{ iRowGuard = 1; iRowTo = 0; }
						if (InArea (484, 25, 484 + ROWW, 25 + ROWH) == 1)
							{ iRowGuard = 1; iRowTo = 10; }
						if (InArea (484, 32, 484 + ROWW, 32 + ROWH) == 1)
							{ iRowGuard = 1; iRowTo = 20; }
						/*** row 3rd ***/
						if (InArea (602, 18, 602 + ROWW, 18 + ROWH) == 1)
							{ iRowGuard = 2; iRowTo = 0; }
						if (InArea (602, 25, 602 + ROWW, 25 + ROWH) == 1)
							{ iRowGuard = 2; iRowTo = 10; }
						if (InArea (602, 32, 602 + ROWW, 32 + ROWH) == 1)
							{ iRowGuard = 2; iRowTo = 20; }
						/*** row 4th ***/
						if (InArea (366, 159, 366 + ROWW, 159 + ROWH) == 1)
							{ iRowGuard = 3; iRowTo = 0; }
						if (InArea (366, 166, 366 + ROWW, 166 + ROWH) == 1)
							{ iRowGuard = 3; iRowTo = 10; }
						if (InArea (366, 173, 366 + ROWW, 173 + ROWH) == 1)
							{ iRowGuard = 3; iRowTo = 20; }
						/*** row 5th ***/
						if (InArea (484, 159, 484 + ROWW, 159 + ROWH) == 1)
							{ iRowGuard = 4; iRowTo = 0; }
						if (InArea (484, 166, 484 + ROWW, 166 + ROWH) == 1)
							{ iRowGuard = 4; iRowTo = 10; }
						if (InArea (484, 173, 484 + ROWW, 173 + ROWH) == 1)
							{ iRowGuard = 4; iRowTo = 20; }
						if (iRowGuard != -1)
						{
							iStaticGuards_1_Locations[iCurRoom - 1][iRowGuard] = iRowTo;
							iChanged++;
							PlaySound ("wav/hum_adj.wav");
						}

						/*** checkboxes ***/
						for (iGuardType = 1; iGuardType <= 13; iGuardType++)
						{
							switch (iGuardType)
							{
								case 1: iGuardY = GTYPE1; break;
								case 2: iGuardY = GTYPE2; break;
								case 3: iGuardY = GTYPE3; break;
								case 4: iGuardY = GTYPE4; break;
								case 5: iGuardY = GTYPE5; break;
								case 6: iGuardY = GTYPE6; break;
								case 7: iGuardY = GTYPE7; break;
								case 8: iGuardY = GTYPE8; break;
								case 9: iGuardY = GTYPE9; break;
								case 10: iGuardY = GTYPE10; break;
								case 11: iGuardY = GTYPE11; break;
								case 12: iGuardY = GTYPE12; break;
								case 13: iGuardY = GTYPE13; break;
								default: printf ("[ WARN ] Unknown iGuardType.\n"); break;
							}
							for (iGuardNrDir = 1; iGuardNrDir <= 10; iGuardNrDir++)
							{
								switch (iGuardNrDir)
								{
									case 1: iGuardX = G1LEFT; break;
									case 2: iGuardX = G1RIGHT; break;
									case 3: iGuardX = G2LEFT; break;
									case 4: iGuardX = G2RIGHT; break;
									case 5: iGuardX = G3LEFT; break;
									case 6: iGuardX = G3RIGHT; break;
									case 7: iGuardX = G4LEFT; break;
									case 8: iGuardX = G4RIGHT; break;
									case 9: iGuardX = G5LEFT; break;
									case 10: iGuardX = G5RIGHT; break;
									default: printf ("[ WARN ] Unknown iGuardNrDir.\n"); break;
								}
								if (InArea (iGuardX, iGuardY,
									iGuardX + 14, iGuardY + 14) == 1)
								{
									switch (iGuardNrDir)
									{
										case 1: iGuardNr = 0; iGuardDir = 255; break;
										case 2: iGuardNr = 0; iGuardDir = 0; break;
										case 3: iGuardNr = 1; iGuardDir = 255; break;
										case 4: iGuardNr = 1; iGuardDir = 0; break;
										case 5: iGuardNr = 2; iGuardDir = 255; break;
										case 6: iGuardNr = 2; iGuardDir = 0; break;
										case 7: iGuardNr = 3; iGuardDir = 255; break;
										case 8: iGuardNr = 3; iGuardDir = 0; break;
										case 9: iGuardNr = 4; iGuardDir = 255; break;
										case 10: iGuardNr = 4; iGuardDir = 0; break;
										default: printf ("[ WARN ] Unknown iGuardNrDir.\n"); break;
									}
									iStaticGuards_4_Directions[iCurRoom - 1][iGuardNr] =
										iGuardDir;
									ApplyNewGuardType (iGuardNr, iGuardType);
									iChanged++;
									PlaySound ("wav/check_box.wav");
								}
							}
						}

						/*** entry ***/
						iEntryGuard = -1;
						iRow = 0; iColumn = 0; /*** To prevent warnings. ***/
						/*** 1st ***/
						if (InArea (303, 367, 319, 373) == 1)
							{ iEntryGuard = 0; iRow = 0; iColumn = 0; }
						if (InArea (320, 367, 336, 373) == 1)
							{ iEntryGuard = 0; iRow = 0; iColumn = 9; }
						if (InArea (303, 374, 319, 380) == 1)
							{ iEntryGuard = 0; iRow = 1; iColumn = 0; }
						if (InArea (320, 374, 336, 380) == 1)
							{ iEntryGuard = 0; iRow = 1; iColumn = 9; }
						if (InArea (303, 381, 319, 387) == 1)
							{ iEntryGuard = 0; iRow = 2; iColumn = 0; }
						if (InArea (320, 381, 336, 387) == 1)
							{ iEntryGuard = 0; iRow = 2; iColumn = 9; }
						/*** 2nd ***/
						if (InArea (474, 367, 490, 373) == 1)
							{ iEntryGuard = 1; iRow = 0; iColumn = 0; }
						if (InArea (491, 367, 507, 373) == 1)
							{ iEntryGuard = 1; iRow = 0; iColumn = 9; }
						if (InArea (474, 374, 490, 380) == 1)
							{ iEntryGuard = 1; iRow = 1; iColumn = 0; }
						if (InArea (491, 374, 507, 380) == 1)
							{ iEntryGuard = 1; iRow = 1; iColumn = 9; }
						if (InArea (474, 381, 490, 387) == 1)
							{ iEntryGuard = 1; iRow = 2; iColumn = 0; }
						if (InArea (491, 381, 507, 387) == 1)
							{ iEntryGuard = 1; iRow = 2; iColumn = 9; }
						if (iEntryGuard != -1)
						{
							iDynamicGuards_3_Row[iCurRoom - 1][iEntryGuard] = iRow;
							iDynamicGuards_4_Column[iCurRoom - 1][iEntryGuard] = iColumn;
							iChanged++;
							PlaySound ("wav/hum_adj.wav");
						}

						/*** prince row ***/
						/*** 1st ***/
						if (InArea (341, 310, 376, 317) == 1)
						{
							iDynamicGuards_8_PrinceRow[iCurRoom - 1][0] = 0;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (341, 318, 376, 325) == 1)
						{
							iDynamicGuards_8_PrinceRow[iCurRoom - 1][0] = 1;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (341, 326, 376, 332) == 1)
						{
							iDynamicGuards_8_PrinceRow[iCurRoom - 1][0] = 2;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						/*** 2nd ***/
						if (InArea (512, 310, 547, 317) == 1)
						{
							iDynamicGuards_8_PrinceRow[iCurRoom - 1][1] = 0;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (512, 317, 547, 325) == 1)
						{
							iDynamicGuards_8_PrinceRow[iCurRoom - 1][1] = 1;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (512, 324, 547, 332) == 1)
						{
							iDynamicGuards_8_PrinceRow[iCurRoom - 1][1] = 2;
							iChanged++; PlaySound ("wav/check_box.wav");
						}

						/*** max alive ***/
						/*** 1st ***/
						if (InArea (438, 311, 452, 325) == 1)
						{
							iDynamicGuards_2_MaxTog[iCurRoom - 1][0] = 1;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (453, 311, 467, 325) == 1)
						{
							iDynamicGuards_2_MaxTog[iCurRoom - 1][0] = 2;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						/*** 2nd ***/
						if (InArea (609, 311, 623, 325) == 1)
						{
							iDynamicGuards_2_MaxTog[iCurRoom - 1][1] = 1;
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (624, 311, 638, 325) == 1)
						{
							iDynamicGuards_2_MaxTog[iCurRoom - 1][1] = 2;
							iChanged++; PlaySound ("wav/check_box.wav");
						}

						/*** can jump ***/
						/*** 1st ***/
						if (InArea (438, 331, 452, 345) == 1)
						{
							iDynamicGuards_7_CanJump[iCurRoom - 1][0] = 255; /*** N ***/
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (453, 331, 467, 345) == 1)
						{
							iDynamicGuards_7_CanJump[iCurRoom - 1][0] = 1; /*** Y ***/
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						/*** 2nd ***/
						if (InArea (609, 331, 623, 345) == 1)
						{
							iDynamicGuards_7_CanJump[iCurRoom - 1][1] = 255; /*** N ***/
							iChanged++; PlaySound ("wav/check_box.wav");
						}
						if (InArea (624, 331, 638, 345) == 1)
						{
							iDynamicGuards_7_CanJump[iCurRoom - 1][1] = 1; /*** Y ***/
							iChanged++; PlaySound ("wav/check_box.wav");
						}

						/*** hit points, dynamic ***/
						/*** 1st ***/
						PlusMinus (&iDynamicGuards_10_Hitpoints[iCurRoom - 1][0],
							385, 350, 0, 128, -1, 1);
						PlusMinus (&iDynamicGuards_10_Hitpoints[iCurRoom - 1][0],
							455, 350, 0, 128, 1, 1);
						/*** 2nd ***/
						PlusMinus (&iDynamicGuards_10_Hitpoints[iCurRoom - 1][1],
							556, 350, 0, 128, -1, 1);
						PlusMinus (&iDynamicGuards_10_Hitpoints[iCurRoom - 1][1],
							626, 350, 0, 128, 1, 1);

						/*** nr. of guards ***/
						/*** 1st ***/
						PlusMinus (&iDynamicGuards_9_Amount[iCurRoom - 1][0],
							385, 372, 0, 9, -1, 1);
						PlusMinus (&iDynamicGuards_9_Amount[iCurRoom - 1][0],
							455, 372, 0, 9, 1, 1);
						/*** 2nd ***/
						PlusMinus (&iDynamicGuards_9_Amount[iCurRoom - 1][1],
							556, 372, 0, 9, -1, 1);
						PlusMinus (&iDynamicGuards_9_Amount[iCurRoom - 1][1],
							626, 372, 0, 9, 1, 1);

						/*** before spawn ***/
						/*** 1st ***/
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][0],
							355, 394, 0, 255, -10, 1);
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][0],
							370, 394, 0, 255, -1, 1);
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][0],
							440, 394, 0, 255, 1, 1);
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][0],
							455, 394, 0, 255, 10, 1);
						/*** 2nd ***/
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][1],
							526, 394, 0, 255, -10, 1);
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][1],
							541, 394, 0, 255, -1, 1);
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][1],
							611, 394, 0, 255, 1, 1);
						PlusMinus (&iDynamicGuards_5_LatBefore[iCurRoom - 1][1],
							626, 394, 0, 255, 10, 1);

						/*** between spawns ***/
						/*** 1st ***/
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][0],
							355, 416, 0, 255, -10, 1);
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][0],
							370, 416, 0, 255, -1, 1);
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][0],
							440, 416, 0, 255, 1, 1);
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][0],
							455, 416, 0, 255, 10, 1);
						/*** 2nd ***/
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][1],
							526, 416, 0, 255, -10, 1);
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][1],
							541, 416, 0, 255, -1, 1);
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][1],
							611, 416, 0, 255, 1, 1);
						PlusMinus (&iDynamicGuards_6_LatBetween[iCurRoom - 1][1],
							626, 416, 0, 255, 10, 1);

						/*** skill ***/
						/*** 1st ***/
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][0],
							305, 56, 0, 255, -1, 1);
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][0],
							375, 56, 0, 255, 1, 1);
						/*** 2nd ***/
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][1],
							423, 56, 0, 255, -1, 1);
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][1],
							493, 56, 0, 255, 1, 1);
						/*** 3rd ***/
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][2],
							541, 56, 0, 255, -1, 1);
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][2],
							611, 56, 0, 255, 1, 1);
						/*** 4th ***/
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][3],
							305, 197, 0, 255, -1, 1);
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][3],
							375, 197, 0, 255, 1, 1);
						/*** 5th ***/
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][4],
							423, 197, 0, 255, -1, 1);
						PlusMinus (&iStaticGuards_5_Skills[iCurRoom - 1][4],
							493, 197, 0, 255, 1, 1);

						/*** hit points, static ***/
						/*** 1st ***/
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][0],
							305, 94, 0, 128, -1, 1);
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][0],
							375, 94, 0, 128, 1, 1);
						/*** 2nd ***/
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][1],
							423, 94, 0, 128, -1, 1);
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][1],
							493, 94, 0, 128, 1, 1);
						/*** 3rd ***/
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][2],
							541, 94, 0, 128, -1, 1);
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][2],
							611, 94, 0, 128, 1, 1);
						/*** 4th ***/
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][3],
							305, 235, 0, 128, -1, 1);
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][3],
							375, 235, 0, 128, 1, 1);
						/*** 5th ***/
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][4],
							423, 235, 0, 128, -1, 1);
						PlusMinus (&iStaticGuards_17_Hitpoints[iCurRoom - 1][4],
							493, 235, 0, 128, 1, 1);

						/*** X-coordinate ***/
						/*** 1st ***/
						iTempCoor = IntsToHexToSSLittleEndian
							(iStaticGuards_3_Offsets2[iCurRoom - 1][0],
							iStaticGuards_2_Offsets1[iCurRoom - 1][0]);
						PlusMinus (&iTempCoor, 290, 132, 0, 608, -10, 1);
						PlusMinus (&iTempCoor, 305, 132, 0, 608, -1, 1);
						PlusMinus (&iTempCoor, 375, 132, 0, 608, 1, 1);
						PlusMinus (&iTempCoor, 390, 132, 0, 608, 10, 1);
						SSLittleEndianToHexToInts (iTempCoor,
							&iStaticGuards_3_Offsets2[iCurRoom - 1][0],
							&iStaticGuards_2_Offsets1[iCurRoom - 1][0]);
						/*** 2nd ***/
						iTempCoor = IntsToHexToSSLittleEndian
							(iStaticGuards_3_Offsets2[iCurRoom - 1][1],
							iStaticGuards_2_Offsets1[iCurRoom - 1][1]);
						PlusMinus (&iTempCoor, 408, 132, 0, 608, -10, 1);
						PlusMinus (&iTempCoor, 423, 132, 0, 608, -1, 1);
						PlusMinus (&iTempCoor, 493, 132, 0, 608, 1, 1);
						PlusMinus (&iTempCoor, 508, 132, 0, 608, 10, 1);
						SSLittleEndianToHexToInts (iTempCoor,
							&iStaticGuards_3_Offsets2[iCurRoom - 1][1],
							&iStaticGuards_2_Offsets1[iCurRoom - 1][1]);
						/*** 3rd ***/
						iTempCoor = IntsToHexToSSLittleEndian
							(iStaticGuards_3_Offsets2[iCurRoom - 1][2],
							iStaticGuards_2_Offsets1[iCurRoom - 1][2]);
						PlusMinus (&iTempCoor, 526, 132, 0, 608, -10, 1);
						PlusMinus (&iTempCoor, 541, 132, 0, 608, -1, 1);
						PlusMinus (&iTempCoor, 611, 132, 0, 608, 1, 1);
						PlusMinus (&iTempCoor, 626, 132, 0, 608, 10, 1);
						SSLittleEndianToHexToInts (iTempCoor,
							&iStaticGuards_3_Offsets2[iCurRoom - 1][2],
							&iStaticGuards_2_Offsets1[iCurRoom - 1][2]);
						/*** 4th ***/
						iTempCoor = IntsToHexToSSLittleEndian
							(iStaticGuards_3_Offsets2[iCurRoom - 1][3],
							iStaticGuards_2_Offsets1[iCurRoom - 1][3]);
						PlusMinus (&iTempCoor, 290, 273, 0, 608, -10, 1);
						PlusMinus (&iTempCoor, 305, 273, 0, 608, -1, 1);
						PlusMinus (&iTempCoor, 375, 273, 0, 608, 1, 1);
						PlusMinus (&iTempCoor, 390, 273, 0, 608, 10, 1);
						SSLittleEndianToHexToInts (iTempCoor,
							&iStaticGuards_3_Offsets2[iCurRoom - 1][3],
							&iStaticGuards_2_Offsets1[iCurRoom - 1][3]);
						/*** 5th ***/
						iTempCoor = IntsToHexToSSLittleEndian
							(iStaticGuards_3_Offsets2[iCurRoom - 1][4],
							iStaticGuards_2_Offsets1[iCurRoom - 1][4]);
						PlusMinus (&iTempCoor, 408, 273, 0, 608, -10, 1);
						PlusMinus (&iTempCoor, 423, 273, 0, 608, -1, 1);
						PlusMinus (&iTempCoor, 493, 273, 0, 608, 1, 1);
						PlusMinus (&iTempCoor, 508, 273, 0, 608, 10, 1);
						SSLittleEndianToHexToInts (iTempCoor,
							&iStaticGuards_3_Offsets2[iCurRoom - 1][4],
							&iStaticGuards_2_Offsets1[iCurRoom - 1][4]);

						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
							{ iChangingGuards = 0; }
					}
					ShowChangeGuards (screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowChangeGuards (screen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	PlaySound ("wav/ok_close.wav");
}
/*****************************************************************************/
void ChangeMusicAction (char *sAction)
/*****************************************************************************/
{
	int iTile;

	if (strcmp (sAction, "all") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
			{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "none") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
			{ sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "left") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if (((iTile >= 0) && (iTile <= 4)) ||
				((iTile >= 10) && (iTile <= 14)) ||
				((iTile >= 20) && (iTile <= 24)))
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
					else { sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		}
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "right") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if (((iTile >= 5) && (iTile <= 9)) ||
				((iTile >= 15) && (iTile <= 19)) ||
				((iTile >= 25) && (iTile <= 29)))
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
					else { sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		}
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "top") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if ((iTile >= 0) && (iTile <= 9))
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
					else { sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		}
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "middle") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if ((iTile >= 10) && (iTile <= 19))
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
					else { sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		}
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "bottom") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if ((iTile >= 20) && (iTile <= 29))
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
					else { sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		}
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}

	if (strcmp (sAction, "invert") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if (sMusic[((iCurRoom - 1) * 30) + iTile] == 0)
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 1; }
					else { sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
		}
		PlaySound ("wav/screen2or3.wav");
		iChanged++;
	}
}
/*****************************************************************************/
void ChangeMusic (SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iChangingMusic;
	int iTemp;
	int iX1, iY1, iX2, iY2;
	int iXJoy1, iYJoy1, iXJoy2, iYJoy2;

	iChangingMusic = 1;

	ShowChangeMusic (screen);
	while (iChangingMusic == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_A:
							if (sMusic[((iCurRoom - 1) * 30) + iEditNote] == 0)
								{ sMusic[((iCurRoom - 1) * 30) + iEditNote] = 1; }
									else { sMusic[((iCurRoom - 1) * 30) + iEditNote] = 0; }
							PlaySound ("wav/check_box.wav");
							iChanged++;
							break;
						case SDL_CONTROLLER_BUTTON_B:
							iChangingMusic = 0; break;
						case SDL_CONTROLLER_BUTTON_X:
							ChangeMusicAction ("top"); break;
						case SDL_CONTROLLER_BUTTON_Y:
							ChangeMusicAction ("bottom"); break;
						case SDL_CONTROLLER_BUTTON_BACK:
							ChangeMusicAction ("middle"); break;
						case SDL_CONTROLLER_BUTTON_START:
							ChangeMusicAction ("invert"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							iEditNote--;
							switch (iEditNote)
							{
								case -1: iEditNote = 9; break;
								case 9: iEditNote = 19; break;
								case 19: iEditNote = 29; break;
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							iEditNote++;
							switch (iEditNote)
							{
								case 10: iEditNote = 0; break;
								case 20: iEditNote = 10; break;
								case 30: iEditNote = 20; break;
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							if (iEditNote >= 10) { iEditNote-=10; } else { iEditNote+=20; }
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							if (iEditNote <= 19) { iEditNote+=10; } else { iEditNote-=20; }
							break;
					}
					ShowChangeMusic (screen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iYJoy1 = SDL_JoystickGetAxis (joystick, 1);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					iYJoy2 = SDL_JoystickGetAxis (joystick, 4);
					if ((iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if ((SDL_GetTicks() - joyleft) > 300)
						{
							ChangeMusicAction ("left");
							joyleft = SDL_GetTicks();
						}
					}
					if ((iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if ((SDL_GetTicks() - joyright) > 300)
						{
							ChangeMusicAction ("right");
							joyright = SDL_GetTicks();
						}
					}
					if ((iYJoy1 < -30000) || (iYJoy2 < -30000)) /*** up ***/
					{
						if ((SDL_GetTicks() - joyup) > 300)
						{
							ChangeMusicAction ("all");
							joyup = SDL_GetTicks();
						}
					}
					if ((iYJoy1 > 30000) || (iYJoy2 > 30000)) /*** down ***/
					{
						if ((SDL_GetTicks() - joydown) > 300)
						{
							ChangeMusicAction ("none");
							joydown = SDL_GetTicks();
						}
					}
					ShowChangeMusic (screen);
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iChangingMusic = 0; break;
						case SDLK_LEFT:
							iEditNote--;
							switch (iEditNote)
							{
								case -1: iEditNote = 9; break;
								case 9: iEditNote = 19; break;
								case 19: iEditNote = 29; break;
							}
							break;
						case SDLK_RIGHT:
							iEditNote++;
							switch (iEditNote)
							{
								case 10: iEditNote = 0; break;
								case 20: iEditNote = 10; break;
								case 30: iEditNote = 20; break;
							}
							break;
						case SDLK_UP:
							if (iEditNote >= 10) { iEditNote-=10; } else { iEditNote+=20; }
							break;
						case SDLK_DOWN:
							if (iEditNote <= 19) { iEditNote+=10; } else { iEditNote-=20; }
							break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							if (sMusic[((iCurRoom - 1) * 30) + iEditNote] == 0)
								{ sMusic[((iCurRoom - 1) * 30) + iEditNote] = 1; }
									else { sMusic[((iCurRoom - 1) * 30) + iEditNote] = 0; }
							PlaySound ("wav/check_box.wav");
							iChanged++;
							break;
						case SDLK_1:
						case SDLK_KP_1:
							ChangeMusicAction ("all"); break;
						case SDLK_2:
						case SDLK_KP_2:
							ChangeMusicAction ("left"); break;
						case SDLK_3:
						case SDLK_KP_3:
							ChangeMusicAction ("none"); break;
						case SDLK_4:
						case SDLK_KP_4:
							ChangeMusicAction ("right"); break;
						case SDLK_5:
						case SDLK_KP_5:
							ChangeMusicAction ("top"); break;
						case SDLK_6:
						case SDLK_KP_6:
							ChangeMusicAction ("bottom"); break;
						case SDLK_7:
						case SDLK_KP_7:
							ChangeMusicAction ("middle"); break;
						case SDLK_8:
						case SDLK_KP_8:
							ChangeMusicAction ("invert"); break;
						default: break;
					}
					ShowChangeMusic (screen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (32, 115, 103, 144) == 1) /*** music all ***/
							{ if (iMAllOn != 1) { iMAllOn = 1; } }
						if (InArea (32, 145, 103, 174) == 1) /*** music none ***/
							{ if (iMNoneOn != 1) { iMNoneOn = 1; } }
						if (InArea (104, 115, 175, 144) == 1) /*** music left ***/
							{ if (iMLeftOn != 1) { iMLeftOn = 1; } }
						if (InArea (104, 145, 175, 174) == 1) /*** music right ***/
							{ if (iMRightOn != 1) { iMRightOn = 1; } }
						if (InArea (481, 115, 552, 144) == 1) /*** music top ***/
							{ if (iMTopOn != 1) { iMTopOn = 1; } }
						if (InArea (481, 145, 552, 174) == 1) /*** music middle ***/
							{ if (iMMiddleOn != 1) { iMMiddleOn = 1; } }
						if (InArea (553, 115, 624, 144) == 1) /*** music bottom ***/
							{ if (iMBottomOn != 1) { iMBottomOn = 1; } }
						if (InArea (553, 145, 624, 174) == 1) /*** music invert ***/
							{ if (iMInvertOn != 1) { iMInvertOn = 1; } }

						if (InArea (656, 0, 692, 455) == 1) /*** close ***/
						{
							if (iCloseMusicOn != 1) { iCloseMusicOn = 1; }
						}
						ShowChangeMusic (screen);
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseMusicOn = 0;
					iMAllOn = 0;
					iMNoneOn = 0;
					iMLeftOn = 0;
					iMRightOn = 0;
					iMTopOn = 0;
					iMMiddleOn = 0;
					iMBottomOn = 0;
					iMInvertOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** music checkboxes ***/
						for (iTemp = 0; iTemp < 30; iTemp++)
						{
							if ((iTemp >= 0) && (iTemp <= 9)) { iY1 = 130; }
							if ((iTemp >= 10) && (iTemp <= 19)) { iY1 = 145; }
							if ((iTemp >= 20) && (iTemp <= 29)) { iY1 = 160; }
							switch (iTemp)
							{
								case 0: case 10: case 20: iX1 = 253 + (0 * 15); break;
								case 1: case 11: case 21: iX1 = 253 + (1 * 15); break;
								case 2: case 12: case 22: iX1 = 253 + (2 * 15); break;
								case 3: case 13: case 23: iX1 = 253 + (3 * 15); break;
								case 4: case 14: case 24: iX1 = 253 + (4 * 15); break;
								case 5: case 15: case 25: iX1 = 253 + (5 * 15); break;
								case 6: case 16: case 26: iX1 = 253 + (6 * 15); break;
								case 7: case 17: case 27: iX1 = 253 + (7 * 15); break;
								case 8: case 18: case 28: iX1 = 253 + (8 * 15); break;
								case 9: case 19: case 29: iX1 = 253 + (9 * 15); break;
							}
							iX2 = iX1 + 14;
							iY2 = iY1 + 14;
							if (InArea (iX1, iY1, iX2, iY2) == 1)
							{
								if (sMusic[((iCurRoom - 1) * 30) + iTemp] == 1)
								{
									sMusic[((iCurRoom - 1) * 30) + iTemp] = 0;
								} else {
									sMusic[((iCurRoom - 1) * 30) + iTemp] = 1;
								}
								ShowChangeMusic (screen);
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
						}

						/*** music buttons ***/
						if (InArea (32, 115, 103, 144) == 1)
							{ ChangeMusicAction ("all"); }
						if (InArea (32, 145, 103, 174) == 1)
							{ ChangeMusicAction ("none"); }
						if (InArea (104, 115, 175, 144) == 1)
							{ ChangeMusicAction ("left"); }
						if (InArea (104, 145, 175, 174) == 1)
							{ ChangeMusicAction ("right"); }
						if (InArea (481, 115, 552, 144) == 1)
							{ ChangeMusicAction ("top"); }
						if (InArea (481, 145, 552, 174) == 1)
							{ ChangeMusicAction ("middle"); }
						if (InArea (553, 115, 624, 144) == 1)
							{ ChangeMusicAction ("bottom"); }
						if (InArea (553, 145, 624, 174) == 1)
							{ ChangeMusicAction ("invert"); }

						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
							{ iChangingMusic = 0; }
					}
					ShowChangeMusic (screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowChangeMusic (screen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	PlaySound ("wav/ok_close.wav");
}
/*****************************************************************************/
void ChangeBackgroundAction (char *sAction, int iLocation)
/*****************************************************************************/
{
	int iBackRow, iBackColumn;
	int iTile, iRoom;
	int iBackTo;

	if (strcmp (sAction, "right") == 0)
	{
		if (iEditPoP == 3)
		{
			BackRowAndColumnSNES (&iBackRow, &iBackColumn);
			if (iBackColumn == 20)
			{
				iModHi = (iBackRow * 20) - 19;
			} else if (iModHi - 1 == MaxBackSNES()) {
				iModHi = (iBackRow * 20) - 19;
			} else {
				iModHi++;
			}
		}
	}

	if (strcmp (sAction, "left") == 0)
	{
		BackRowAndColumnSNES (&iBackRow, &iBackColumn);
		if (iBackColumn == 1)
		{
			iModHi+=19;
			if (iModHi - 1 > MaxBackSNES()) { iModHi = MaxBackSNES() + 1; }
		} else {
			iModHi--;
		}
	}

	if (strcmp (sAction, "up") == 0)
	{
		BackRowAndColumnSNES (&iBackRow, &iBackColumn);
		if (iBackRow == 1)
		{
			iModHi+=200; /*** Lots (multiple of 20). ***/
			do {
				iModHi-=20;
			} while (iModHi - 1 > MaxBackSNES());
		} else {
			iModHi-=20;
		}
	}

	if (strcmp (sAction, "down") == 0)
	{
		BackRowAndColumnSNES (&iBackRow, &iBackColumn);
		if (iModHi + 20 - 1 > MaxBackSNES())
		{
			iModHi-=200; /*** Lots (multiple of 20). ***/
			do {
				iModHi+=20;
			} while (iModHi < 1);
		} else {
			iModHi+=20;
		}
	}

	iBackTo = iModHi - 1; /*** Outside the if, to prevent warnings. ***/
	if ((iEditPoP == 3) && (
		(strcmp (sAction, "entire room") == 0) ||
		(strcmp (sAction, "entire level") == 0) ||
		(strcmp (sAction, "single tile") == 0)))
	{
		if (((iEXEType == 1) || (iEXEType == 2)) &&
			(cCurType == 'f') &&
			((iBackTo >= 0x2b) && (iBackTo <= 0x42)))
		{
			/*** fawn cloud backgrounds for US and EU ***/
			iBackTo+=0x55;
		} else if ((cCurType == 'u') &&
			((iBackTo >= 0x54) && (iBackTo <= 0x59))) {
			/*** umber bus error occurred ***/
			iBackTo+=0xa5;
		}
	}

	if (strcmp (sAction, "entire room") == 0)
	{
		for (iTile = 0; iTile < 30; iTile++)
		{
			if (iEditPoP == 2)
			{
				iModifierA[iCurRoom][iTile][3] = iMod3Hi;
				iModifierA[iCurRoom][iTile][4] = iMod4Hi;
			} else {
				iBackA[iCurRoom][iTile] = iBackTo;
			}
		}
	}

	if (strcmp (sAction, "entire level") == 0)
	{
		for (iRoom = 1; iRoom <= iRooms; iRoom++)
		{
			for (iTile = 0; iTile < 30; iTile++)
			{
				if (iEditPoP == 2)
				{
					iModifierA[iRoom][iTile][3] = iMod3Hi;
					iModifierA[iRoom][iTile][4] = iMod4Hi;
				} else {
					iBackA[iRoom][iTile] = iBackTo;
				}
			}
		}
	}

	if (strcmp (sAction, "single tile") == 0)
	{
		if (iEditPoP == 2)
		{
			iModifierA[iCurRoom][iLocation - 1][3] = iMod3Hi;
			iModifierA[iCurRoom][iLocation - 1][4] = iMod4Hi;
		} else {
			iBackA[iCurRoom][iLocation - 1] = iBackTo;
		}
	}
}
/*****************************************************************************/
int ChangeBackground (int iLocation, SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iChangingBackground;
	int iChanging;
	int iBK;
	int iHeight, iWidth;
	int iBackValue;

	iChanging = 1;

	iChangingBackground = 1;

	ShowChangeBackground (iLocation, screen);
	while (iChangingBackground == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_B:
							iChangingBackground = 0; break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							ChangeBackgroundAction ("right", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							ChangeBackgroundAction ("left", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							ChangeBackgroundAction ("up", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							ChangeBackgroundAction ("down", iLocation); break;
						case SDL_CONTROLLER_BUTTON_X:
							ChangeBackgroundAction ("entire room", iLocation);
							iChanged++; iChangingBackground = 0; iChanging = 0; break;
						case SDL_CONTROLLER_BUTTON_Y:
							ChangeBackgroundAction ("entire level", iLocation);
							iChanged++; iChangingBackground = 0; iChanging = 0; break;
						case SDL_CONTROLLER_BUTTON_A:
							ChangeBackgroundAction ("single tile", iLocation);
							iChanged++; iChangingBackground = 0; iChanging = 0; break;
					}
					ShowChangeBackground (iLocation, screen);
					break;
				case SDL_KEYDOWN:
					iBK = 0;
					switch (event.key.keysym.sym)
					{
						case SDLK_RIGHT:
							ChangeBackgroundAction ("right", iLocation); break;
						case SDLK_LEFT:
							ChangeBackgroundAction ("left", iLocation); break;
						case SDLK_UP:
							ChangeBackgroundAction ("up", iLocation); break;
						case SDLK_DOWN:
							ChangeBackgroundAction ("down", iLocation); break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								ChangeBackgroundAction ("entire room", iLocation);
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								ChangeBackgroundAction ("entire level", iLocation);
							} else {
								ChangeBackgroundAction ("single tile", iLocation);
							}
							iChanged++; iChangingBackground = 0; iChanging = 0;
							break;

						case SDLK_PERIOD: case SDLK_KP_PERIOD:
							iBK = BackKey (event, '.', iLocation); break;
						case SDLK_a: iBK = BackKey (event, 'a', iLocation); break;
						case SDLK_b: iBK = BackKey (event, 'b', iLocation); break;
						case SDLK_c: iBK = BackKey (event, 'c', iLocation); break;
						case SDLK_d: iBK = BackKey (event, 'd', iLocation); break;
						case SDLK_e: iBK = BackKey (event, 'e', iLocation); break;
						case SDLK_f: iBK = BackKey (event, 'f', iLocation); break;
						case SDLK_g: iBK = BackKey (event, 'g', iLocation); break;
						case SDLK_h: iBK = BackKey (event, 'h', iLocation); break;
						case SDLK_i: iBK = BackKey (event, 'i', iLocation); break;
						case SDLK_j: iBK = BackKey (event, 'j', iLocation); break;
						case SDLK_k: iBK = BackKey (event, 'k', iLocation); break;
						case SDLK_l: iBK = BackKey (event, 'l', iLocation); break;
						case SDLK_m: iBK = BackKey (event, 'm', iLocation); break;
						case SDLK_n: iBK = BackKey (event, 'n', iLocation); break;
						case SDLK_o: iBK = BackKey (event, 'o', iLocation); break;
						case SDLK_p: iBK = BackKey (event, 'p', iLocation); break;
						case SDLK_q: iBK = BackKey (event, 'q', iLocation); break;
						case SDLK_r: iBK = BackKey (event, 'r', iLocation); break;
						case SDLK_s: iBK = BackKey (event, 's', iLocation); break;
						case SDLK_t: iBK = BackKey (event, 't', iLocation); break;
						case SDLK_u: iBK = BackKey (event, 'u', iLocation); break;
						case SDLK_v: iBK = BackKey (event, 'v', iLocation); break;
						case SDLK_w: iBK = BackKey (event, 'w', iLocation); break;
						case SDLK_x: iBK = BackKey (event, 'x', iLocation); break;
						case SDLK_y: iBK = BackKey (event, 'y', iLocation); break;
						case SDLK_z: iBK = BackKey (event, 'z', iLocation); break;
						case SDLK_0: case SDLK_KP_0:
							iBK = BackKey (event, '0', iLocation); break;
						case SDLK_1: case SDLK_KP_1:
							iBK = BackKey (event, '1', iLocation); break;
						case SDLK_2: case SDLK_KP_2:
							iBK = BackKey (event, '2', iLocation); break;
						case SDLK_3: case SDLK_KP_3:
							iBK = BackKey (event, '3', iLocation); break;
						case SDLK_4: case SDLK_KP_4:
							iBK = BackKey (event, '4', iLocation); break;
						case SDLK_5: case SDLK_KP_5:
							iBK = BackKey (event, '5', iLocation); break;
						case SDLK_6: case SDLK_KP_6:
							iBK = BackKey (event, '6', iLocation); break;
						case SDLK_7: case SDLK_KP_7:
							iBK = BackKey (event, '7', iLocation); break;
						case SDLK_8: case SDLK_KP_8:
							iBK = BackKey (event, '8', iLocation); break;
						case SDLK_9: case SDLK_KP_9:
							iBK = BackKey (event, '9', iLocation); break;

						case SDLK_ESCAPE:
							iChangingBackground = 0; break;
						default: break;
					}
					if (iBK == 1)
						{ iChanged++; iChangingBackground = 0; iChanging = 0; }
					ShowChangeBackground (iLocation, screen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (iEditPoP == 2)
					{
						HiSetBack (iLocation, 0);
					} else {
						for (iHeight = 0; iHeight <= 5; iHeight++)
						{
							for (iWidth = 0; iWidth <= 19; iWidth++)
							{
								if (InArea ((iWidth * 29) + 9, (iHeight * 69) + 9,
									(iWidth * 29) + 9 + 24, (iHeight * 69) + 9 + 64) == 1)
								{
									iBackValue = (iHeight * 20) + iWidth + 1;
									if ((iModHi != iBackValue) &&
										(iBackValue - 1 <= MaxBackSNES()))
									{
										iModHi = iBackValue;
										ShowChangeBackground (iLocation, screen);
									}
								}
							}
						}
					}
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
						{
							if (iCloseBackgroundOn != 1) { iCloseBackgroundOn = 1; }
							ShowChangeBackground (iLocation, screen);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseBackgroundOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						if (iEditPoP == 2)
						{
							if (HiSetBack (iLocation, 1) == 1)
								{ iChanged++; iChangingBackground = 0; iChanging = 0; }
						} else {
							if (InArea (9, 9, 584, 418) == 1)
							{
								ChangeBackgroundAction ("single tile", iLocation);
								iChanged++; iChangingBackground = 0; iChanging = 0;
							}
						}

						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
							{ iChangingBackground = 0; }
					}
					if (event.button.button == 2) /*** middle mouse button ***/
					{
						if (iEditPoP == 2)
						{
							if (HiSetBack (iLocation, 2) == 1)
								{ iChanged++; iChangingBackground = 0; iChanging = 0; }
						} else {
							if (InArea (9, 9, 584, 418) == 1)
							{
								ChangeBackgroundAction ("entire room", iLocation);
								iChanged++; iChangingBackground = 0; iChanging = 0;
							}
						}
					}
					if (event.button.button == 3) /*** right mouse button ***/
					{
						if (iEditPoP == 2)
						{
							if (HiSetBack (iLocation, 3) == 1)
								{ iChanged++; iChangingBackground = 0; iChanging = 0; }
						} else {
							if (InArea (9, 9, 584, 418) == 1)
							{
								ChangeBackgroundAction ("entire level", iLocation);
								iChanged++; iChangingBackground = 0; iChanging = 0;
							}
						}
					}
					ShowChangeBackground (iLocation, screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowChangeBackground (iLocation, screen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	if (iChanging == 1) { PlaySound ("wav/ok_close.wav"); }

	return (iChanging);
}
/*****************************************************************************/
void PickTemplateAction (char *sAction)
/*****************************************************************************/
{
	char sFileName[MAX_FILE + 2];
	char sLine[MAX_DATA + 2];
	int iLine;
	int iEOF;
	int iFd;
	char sB1[10 + 2], sB2[10 + 2], sB3[10 + 2];
	char sB4[10 + 2], sMod[10 + 2], sBack[10 + 2];
	int iB1, iB2, iB3, iB4, iMod, iBack;

	if (strcmp (sAction, "right") == 0)
	{
		switch (iTempHi)
		{
			case 1: iTempHi = 2; break;
			case 2: iTempHi = 3; break;
			case 3: iTempHi = 1; break;
			case 4: iTempHi = 5; break;
			case 5: iTempHi = 6; break;
			case 6: iTempHi = 4; break;
		}
	}

	if (strcmp (sAction, "left") == 0)
	{
		switch (iTempHi)
		{
			case 1: iTempHi = 3; break;
			case 2: iTempHi = 1; break;
			case 3: iTempHi = 2; break;
			case 4: iTempHi = 6; break;
			case 5: iTempHi = 4; break;
			case 6: iTempHi = 5; break;
		}
	}

	if ((strcmp (sAction, "up") == 0) ||
		(strcmp (sAction, "down") == 0))
	{
		switch (iTempHi)
		{
			case 1: iTempHi = 4; break;
			case 2: iTempHi = 5; break;
			case 3: iTempHi = 6; break;
			case 4: iTempHi = 1; break;
			case 5: iTempHi = 2; break;
			case 6: iTempHi = 3; break;
		}
	}

	if (strcmp (sAction, "apply") == 0)
	{
		/*** Open template file. ***/
		snprintf (sFileName, MAX_FILE, "%s%c%i.txt",
			TEMPLATES_SNES, cCurType, iTempHi);
		iFd = open (sFileName, O_RDONLY);
		if (iFd == -1)
		{
			printf ("[ WARN ] Cannot open template file \"%s\": %s!\n",
				sFileName, strerror (errno));
		} else {
			iLine = 1;
			do {
				iEOF = ReadLineFromFile (iFd, sLine, 0);
				if (iEOF == 0)
				{
					if ((int)strlen (sLine) != 17)
					{
						printf ("[ WARN ] Line %i of \"%s\" is not 17 characters!\n",
							iLine, sFileName);
					} else {
						if ((iLine >= 1) && (iLine <= 30))
						{
							snprintf (sB1, 10, "%c%c", sLine[0], sLine[1]);
							iB1 = (int)strtol (sB1, NULL, 16);
							snprintf (sB2, 10, "%c%c", sLine[3], sLine[4]);
							iB2 = (int)strtol (sB2, NULL, 16);
							snprintf (sB3, 10, "%c%c", sLine[6], sLine[7]);
							iB3 = (int)strtol (sB3, NULL, 16);
							snprintf (sB4, 10, "%c%c", sLine[9], sLine[10]);
							iB4 = (int)strtol (sB4, NULL, 16);
							snprintf (sMod, 10, "%c%c", sLine[12], sLine[13]);
							iMod = (int)strtol (sMod, NULL, 16);
							SetLocationSNES (iCurRoom, iLine, iB1, iB2, iB3, iB4, iMod, 0);

							/*** background ***/
							snprintf (sBack, 10, "%c%c", sLine[15], sLine[16]);
							iBack = (int)strtol (sBack, NULL, 16);
							if (((iEXEType == 1) || (iEXEType == 2)) &&
								(cCurType == 'f') &&
								((iBack >= 0x2b) && (iBack <= 0x42)))
							{
								/*** fawn cloud backgrounds for US and EU ***/
								iBack+=0x55;
							} else if ((cCurType == 'u') &&
								((iBack >= 0x54) && (iBack <= 0x59))) {
								/*** umber bus error occurred ***/
								iBack+=0xa5;
							}
							iBackA[iCurRoom][iLine - 1] = iBack;
						}
					}
					iLine++;
				}
			} while (iEOF == 0);
			if (iLine != 31)
			{
				printf ("[ WARN ] Strange line count for \"%s\": %i!\n",
					sFileName, iLine - 1);
			}
		}
	}
}
/*****************************************************************************/
int PickTemplate (SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iPickingTemplate;
	int iChanging;

	iChanging = 1;

	iPickingTemplate = 1;

	ShowPickTemplate (screen);
	while (iPickingTemplate == 1)
	{
		while (SDL_PollEvent (&event))
		{
			if (MapEvents (event) == 0)
			switch (event.type)
			{
				case SDL_CONTROLLERBUTTONDOWN:
					/*** Nothing for now. ***/
					break;
				case SDL_CONTROLLERBUTTONUP:
					switch (event.cbutton.button)
					{
						case SDL_CONTROLLER_BUTTON_B:
							iPickingTemplate = 0; break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							PickTemplateAction ("right"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							PickTemplateAction ("left"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							PickTemplateAction ("up"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							PickTemplateAction ("down"); break;
						case SDL_CONTROLLER_BUTTON_A:
							PickTemplateAction ("apply");
							iChanged++; iPickingTemplate = 0; iChanging = 0; break;
					}
					ShowPickTemplate (screen);
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_RIGHT:
							PickTemplateAction ("right"); break;
						case SDLK_LEFT:
							PickTemplateAction ("left"); break;
						case SDLK_UP:
							PickTemplateAction ("up"); break;
						case SDLK_DOWN:
							PickTemplateAction ("down"); break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							PickTemplateAction ("apply");
							iChanged++; iPickingTemplate = 0; iChanging = 0;
							break;
						case SDLK_ESCAPE:
							iPickingTemplate = 0; break;
						default: break;
					}
					ShowPickTemplate (screen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (InArea (9, 9, 219, 177) == 1)
						{ if (iTempHi != 1) { iTempHi = 1; ShowPickTemplate (screen); } }
					if (InArea (223, 9, 433, 177) == 1)
						{ if (iTempHi != 2) { iTempHi = 2; ShowPickTemplate (screen); } }
					if (InArea (437, 9, 647, 177) == 1)
						{ if (iTempHi != 3) { iTempHi = 3; ShowPickTemplate (screen); } }
					if (InArea (9, 181, 219, 349) == 1)
						{ if (iTempHi != 4) { iTempHi = 4; ShowPickTemplate (screen); } }
					if (InArea (223, 181, 433, 349) == 1)
						{ if (iTempHi != 5) { iTempHi = 5; ShowPickTemplate (screen); } }
					if (InArea (437, 181, 647, 349) == 1)
						{ if (iTempHi != 6) { iTempHi = 6; ShowPickTemplate (screen); } }
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
						{
							if (iCloseTemplateOn != 1) { iCloseTemplateOn = 1; }
							ShowPickTemplate (screen);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseTemplateOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						if (InArea (9, 9, 647, 349) == 1)
						{
							PickTemplateAction ("apply");
							iChanged++; iPickingTemplate = 0; iChanging = 0;
						}

						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
							{ iPickingTemplate = 0; }
					}
					ShowPickTemplate (screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowPickTemplate (screen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
			}
		}
		PreventCPUEating();
	}
	if (iChanging == 1) { PlaySound ("wav/ok_close.wav"); }

	return (iChanging);
}
/*****************************************************************************/
void ChangeEvent (int iAmount, int iChangePos)
/*****************************************************************************/
{
	int iChange;

	if (((iAmount > 0) && (iChangeEvent != 255)) ||
		((iAmount < 0) && (iChangeEvent != 0)))
	{
		switch (iAmount)
		{
			case -10: iChangeEvent-=10; break;
			case -1: iChangeEvent--; break;
			case 1: iChangeEvent++; break;
			case 10: iChangeEvent+=10; break;
		}
		if (iChangeEvent < 0) { iChangeEvent = 0; }
		if (iChangeEvent > 255) { iChangeEvent = 255; }
		if (iChangePos == 1)
		{
			iChange = 0;
			switch (iEditPoP)
			{
				case 1:
					if ((iThingA[iCurRoom][iSelected - 1] == 6) ||
						(iThingA[iCurRoom][iSelected - 1] == 15) ||
						(iThingA[iCurRoom][iSelected - 1] == 38) ||
						(iThingA[iCurRoom][iSelected - 1] == 47)) { iChange = 1; }
					break;
				case 2:
					if ((iThingA[iCurRoom][iSelected - 1] == 5) ||
						(iThingA[iCurRoom][iSelected - 1] == 6) ||
						(iThingA[iCurRoom][iSelected - 1] == 34)) { iChange = 1; }
					break;
				case 3:
					if ((iBlock3A[iCurRoom][iSelected - 1] == 0x04) ||
						(iBlock3A[iCurRoom][iSelected - 1] == 0x05) ||
						(iBlock3A[iCurRoom][iSelected - 1] == 0x23)) { iChange = 1; }
					break;
			}
			if (iChange == 1)
			{
				iModifierA[iCurRoom][iSelected - 1][1] = iChangeEvent;
				iChanged++;
			}
		}
		PlaySound ("wav/plus_minus.wav");
	}
}
/*****************************************************************************/
void ChangeCustom (int iAmount, int iForeModi, int iArNr)
/*****************************************************************************/
{
	switch (iForeModi)
	{
		case 1: /*** fore ***/
			if (iEditPoP != 3)
			{
				if (((iAmount == 1) && (iChangeFore != 31)) ||
					((iAmount == -1) && (iChangeFore != 0)))
				{
					switch (iAmount)
					{
						case -1: iChangeFore--; break;
						case 1: iChangeFore++; break;
					}
					PlaySound ("wav/plus_minus.wav");
				}
			} else {
				if (((iAmount > 0) && (iChangeBlock[iArNr] != 255)) ||
					((iAmount < 0) && (iChangeBlock[iArNr] != 0)))
				{
					iChangeBlock[iArNr] += iAmount;
					if (iChangeBlock[iArNr] < 0) { iChangeBlock[iArNr] = 0; }
					if (iChangeBlock[iArNr] > 255) { iChangeBlock[iArNr] = 255; }
					PlaySound ("wav/plus_minus.wav");
				}
			}
			break;
		case 2: /*** modi ***/
			if (((iAmount > 0) && (iChangeMod[iArNr] != 255)) ||
				((iAmount < 0) && (iChangeMod[iArNr] != 0)))
			{
				iChangeMod[iArNr] += iAmount;
				if (iChangeMod[iArNr] < 0) { iChangeMod[iArNr] = 0; }
				if (iChangeMod[iArNr] > 255) { iChangeMod[iArNr] = 255; }
				PlaySound ("wav/plus_minus.wav");
			}
			break;
	}
}
/*****************************************************************************/
int IsDisabled (int iTile)
/*****************************************************************************/
{
	if (iEditPoP != 1) { return (0); }

	if (((iTile >= 92) && (iTile <= 105)) && (iCurGuard != 0))
		{ PrIfDe ("[  OK  ] State of guards: disabled\n"); return (1); }
	else if (((iTile == 75) || (iTile == 76)) && (iCurGuard != 1))
		{ PrIfDe ("[  OK  ] State of fat guard: disabled\n"); return (1); }
	else if (((iTile == 77) || (iTile == 78)) && (iCurGuard != 2))
		{ PrIfDe ("[  OK  ] State of skeleton: disabled\n"); return (1); }
	else if (((iTile == 108) || (iTile == 109)) && (iCurGuard != 3))
		{ PrIfDe ("[  OK  ] State of jaffar: disabled\n"); return (1); }
	else if (((iTile == 73) || (iTile == 74)) && (iCurGuard != 4))
		{ PrIfDe ("[  OK  ] State of shadow: disabled\n"); return (1); }
	else { return (0); }
}
/*****************************************************************************/
void UseTile (int iTile, int iLocation, int iRoom, int iTileUnderMe)
/*****************************************************************************/
{
	int iTemp;
	int iB1, iB2, iB3, iB4, iMod;
	int iU;
	int iType, iDir;

	/*** Used for entrance, exit and teleport sets. ***/
	int iSetTL1, iSetTL2, iSetTL3, iSetTL4;
	int iSetTM1, iSetTM2, iSetTM3, iSetTM4;
	int iSetTR1, iSetTR2, iSetTR3, iSetTR4;
	int iSetTF1, iSetTF2, iSetTF3, iSetTF4;
	int iSetL1, iSetL2, iSetL3, iSetL4;
	int iSetR1, iSetR2, iSetR3, iSetR4;
	int iSetBackTL, iSetBackTM, iSetBackTR;
	int iSetBackL, iSetBackM, iSetBackR;

	/*** To prevent warnings. ***/
	iSetTL1 = -1; iSetTL2 = -1; iSetTL3 = -1; iSetTL4 = -1;
	iSetTM1 = -1; iSetTM2 = -1; iSetTM3 = -1; iSetTM4 = -1;
	iSetTR1 = -1; iSetTR2 = -1; iSetTR3 = -1; iSetTR4 = -1;
	iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
	iSetL1 = -1; iSetL2 = -1; iSetL3 = -1; iSetL4 = -1;
	iSetR1 = -1; iSetR2 = -1; iSetR3 = -1; iSetR4 = -1;
	iSetBackTL = -1; iSetBackTM = -1; iSetBackTR = -1;
	iSetBackL = -1; iSetBackM = -1; iSetBackR = -1;

	/*** Random tile. ***/
	if (iTile == -1)
	{
		switch (cCurType)
		{
			case 'd':
				do {
					iTile = 1 + (int) (72.0 * rand() / (RAND_MAX + 1.0));
				} while ((iTile == 48) || (iTile == 64) || (iTile == 65) ||
				(iTile == 67) || (iTile == 68) || (iTile == 69) || (iTile == 70));
				break;
			case 'p':
				do {
					iTile = 1 + (int) (72.0 * rand() / (RAND_MAX + 1.0));
				} while (iTile == 62);
				break;
			case 'o':
				iTemp = 1 + (int) (3.0 * rand() / (RAND_MAX + 1.0));
				switch (iTemp)
				{
					case 1: iTile = 17; break;
					case 2: iTile = 18; break;
					case 3: iTile = 19; break;
				}
				break;
			case 'c':
				do {
					iTile = 1 + (int) (57.0 * rand() / (RAND_MAX + 1.0));
				} while ((iTile == 36) || (iTile == 51));
				break;
			case 'r':
				iTile = 1 + (int) (55.0 * rand() / (RAND_MAX + 1.0));
				break;
			case 't':
				do {
					iTile = 1 + (int) (58.0 * rand() / (RAND_MAX + 1.0));
				} while (((iTile >= 27) && (iTile <= 31)) || ((iTile >= 40) &&
					(iTile <= 44)) || ((iTile >= 53) && (iTile <= 57)));
				break;
			case 'b': case 'f': case 'g': case 'h': case 'i':
			case 'j': case 'l': case 'm': case 's': case 'u':
				do {
					iTile = 1 + (int) (48.0 * rand() / (RAND_MAX + 1.0));
				} while ((iTile == 21) || (iTile == 23) || (iTile == 25));

				/*** Default background value. ***/
				switch (cCurType)
				{
					case 'b': iBackA[iRoom][iLocation - 1] = 0x01; break;
					case 'f': iBackA[iRoom][iLocation - 1] = 0x01; break;
					case 's': iBackA[iRoom][iLocation - 1] = 0x19; break;
					case 'l': iBackA[iRoom][iLocation - 1] = 0x29; break;
					case 'g': iBackA[iRoom][iLocation - 1] = 0x01; break;
					case 'u': iBackA[iRoom][iLocation - 1] = 0x33; break;
					case 'm': iBackA[iRoom][iLocation - 1] = 0x6c; break;
					case 'h': iBackA[iRoom][iLocation - 1] = 0x00; break;
					case 'j': iBackA[iRoom][iLocation - 1] = 0x00; break;
					case 'i': iBackA[iRoom][iLocation - 1] = 0x53; break;
				}
				break;
		}
	}

	/*** Make sure the disabled PoP1 guards can't be used. ***/
	if (iEditPoP == 1)
	{
		if (((iTile >= 92) && (iTile <= 105)) && (iCurGuard != 0)) { return; }
		if (((iTile == 75) || (iTile == 76)) && (iCurGuard != 1)) { return; }
		if (((iTile == 77) || (iTile == 78)) && (iCurGuard != 2)) { return; }
		if (((iTile == 108) || (iTile == 109)) && (iCurGuard != 3)) { return; }
		if (((iTile == 73) || (iTile == 74)) && (iCurGuard != 4)) { return; }
	}

	if (((iTile == 106) && (iEditPoP == 2)) || /*** kid, turned right ***/
		((iTile == 92) && (iEditPoP == 3)))
	{
		if ((arKidRoom[1] != iCurRoom) || (arKidPos[1] != iLocation) ||
			(arKidDir[1] != 0))
		{
			arKidRoom[1] = iCurRoom;
			arKidPos[1] = iLocation;
			arKidDir[1] = 0;
			PlaySound ("wav/hum_adj.wav");
		}
	}
	if (((iTile == 107) && (iEditPoP == 2)) || /*** kid, turned left ***/
		((iTile == 93) && (iEditPoP == 3)))
	{
		if ((arKidRoom[1] != iCurRoom) || (arKidPos[1] != iLocation) ||
			(arKidDir[1] != 255))
		{
			arKidRoom[1] = iCurRoom;
			arKidPos[1] = iLocation;
			arKidDir[1] = 255;
			PlaySound ("wav/hum_adj.wav");
		}
	}

	if ((cCurType == 'd') || (cCurType == 'p'))
	{
		switch (iTile)
		{
			case 1: SetLocation (iRoom, iLocation, 0, 0, -1, -1, -1); break;
			case 2: SetLocation (iRoom, iLocation, 0, 1, -1, -1, -1); break;
			case 3: SetLocation (iRoom, iLocation, 0, 2, -1, -1, -1); break;
			case 4: SetLocation (iRoom, iLocation, 0, 3, -1, -1, -1); break;
			case 5: SetLocation (iRoom, iLocation, 0, 255, -1, -1, -1); break;
			case 6: SetLocation (iRoom, iLocation, 1, 0, -1, -1, -1); break;
			case 7: SetLocation (iRoom, iLocation, 1, 1, -1, -1, -1); break;
			case 8: SetLocation (iRoom, iLocation, 1, 2, -1, -1, -1); break;
			case 9: SetLocation (iRoom, iLocation, 1, 3, -1, -1, -1); break;
			case 10: SetLocation (iRoom, iLocation, 1, 255, -1, -1, -1); break;
			case 11: SetLocation (iRoom, iLocation, 2, 0, -1, -1, -1); break;
			case 12: SetLocation (iRoom, iLocation, 2, 1, -1, -1, -1); break;
			case 13: SetLocation (iRoom, iLocation, 2, 2, -1, -1, -1); break;
			case 14: SetLocation (iRoom, iLocation, 2, 3, -1, -1, -1); break;
			case 15: SetLocation (iRoom, iLocation, 2, 4, -1, -1, -1); break;
			case 16: SetLocation (iRoom, iLocation, 2, 5, -1, -1, -1); break;
			case 17: SetLocation (iRoom, iLocation, 2, 6, -1, -1, -1); break;
			case 18: SetLocation (iRoom, iLocation, 2, 7, -1, -1, -1); break;
			case 19: SetLocation (iRoom, iLocation, 2, 8, -1, -1, -1); break;
			case 20: SetLocation (iRoom, iLocation, 2, 9, -1, -1, -1); break;
			case 21: SetLocation (iRoom, iLocation, 3, 0, -1, -1, -1); break;
			case 22: SetLocation (iRoom, iLocation, 4, 0, -1, -1, -1); break;
			case 23: SetLocation (iRoom, iLocation, 4, 1, -1, -1, -1); break;
			case 24: SetLocation (iRoom, iLocation, 5, 0, -1, -1, -1); break;
			case 25: SetLocation (iRoom, iLocation, 6,
				iChangeEvent, -1, -1, -1); break;
			case 26: SetLocation (iRoom, iLocation, 7, 0, -1, -1, -1); break;
			case 27: SetLocation (iRoom, iLocation, 7, 1, -1, -1, -1); break;
			case 28: SetLocation (iRoom, iLocation, 7, 2, -1, -1, -1); break;
			case 29: SetLocation (iRoom, iLocation, 7, 3, -1, -1, -1); break;
			case 30: SetLocation (iRoom, iLocation, 8, 0, -1, -1, -1); break;
			case 31: SetLocation (iRoom, iLocation, 9, 0, -1, -1, -1); break;
			case 32: SetLocation (iRoom, iLocation, 10, 0, -1, -1, -1); break;
			case 33: SetLocation (iRoom, iLocation, 10, 1, -1, -1, -1); break;
			case 34: SetLocation (iRoom, iLocation, 10, 2, -1, -1, -1); break;
			case 35: SetLocation (iRoom, iLocation, 10, 3, -1, -1, -1); break;
			case 36: SetLocation (iRoom, iLocation, 10, 4, -1, -1, -1); break;
			case 37: SetLocation (iRoom, iLocation, 10, 5, -1, -1, -1); break;
			case 38: SetLocation (iRoom, iLocation, 10, 6, -1, -1, -1); break;
			case 39: SetLocation (iRoom, iLocation, 11, 0, -1, -1, -1); break;
			case 40: SetLocation (iRoom, iLocation, 12, 0, -1, -1, -1); break;
			case 41: SetLocation (iRoom, iLocation, 12, 1, -1, -1, -1); break;
			case 42: SetLocation (iRoom, iLocation, 12, 2, -1, -1, -1); break;
			case 43: SetLocation (iRoom, iLocation, 12, 3, -1, -1, -1); break;
			case 44: SetLocation (iRoom, iLocation, 12, 4, -1, -1, -1); break;
			case 45: SetLocation (iRoom, iLocation, 12, 5, -1, -1, -1); break;
			case 46: SetLocation (iRoom, iLocation, 12, 6, -1, -1, -1); break;
			case 47: SetLocation (iRoom, iLocation, 12, 7, -1, -1, -1); break;
			case 48: SetLocation (iRoom, iLocation, 13, 0, -1, -1, -1); break;
			case 49: SetLocation (iRoom, iLocation, 14, 0, -1, -1, -1); break;
			case 50: SetLocation (iRoom, iLocation, 15,
				iChangeEvent, -1, -1, -1); break;
			case 51: SetLocation (iRoom, iLocation, 16, 0, -1, -1, -1); break;
			case 52: SetLocation (iRoom, iLocation, 17, 0, -1, -1, -1); break;
			case 53: SetLocation (iRoom, iLocation, 18, 0, -1, -1, -1); break;
			case 54: SetLocation (iRoom, iLocation, 18, 1, -1, -1, -1); break;
			case 55: SetLocation (iRoom, iLocation, 18, 2, -1, -1, -1); break;
			case 56: SetLocation (iRoom, iLocation, 18, 3, -1, -1, -1); break;
			case 57: SetLocation (iRoom, iLocation, 18, 4, -1, -1, -1); break;
			case 58: SetLocation (iRoom, iLocation, 18, 5, -1, -1, -1); break;
			case 59: SetLocation (iRoom, iLocation, 19, 0, -1, -1, -1); break;
			case 60: SetLocation (iRoom, iLocation, 20, 0, -1, -1, -1); break;
			case 61: SetLocation (iRoom, iLocation, 20, 1, -1, -1, -1); break;
			case 62: SetLocation (iRoom, iLocation, 21, 0, -1, -1, -1); break;
			case 63: SetLocation (iRoom, iLocation, 22, 0, -1, -1, -1); break;
			case 64: SetLocation (iRoom, iLocation, 23, 0, -1, -1, -1); break;
			case 65: SetLocation (iRoom, iLocation, 24, 0, -1, -1, -1); break;
			case 66: SetLocation (iRoom, iLocation, 25, 0, -1, -1, -1); break;
			case 67: SetLocation (iRoom, iLocation, 26, 0, -1, -1, -1); break;
			case 68: SetLocation (iRoom, iLocation, 27, 0, -1, -1, -1); break;
			case 69: SetLocation (iRoom, iLocation, 28, 0, -1, -1, -1); break;
			case 70: SetLocation (iRoom, iLocation, 29, 0, -1, -1, -1); break;
			case 71: SetLocation (iRoom, iLocation, 30, 0, -1, -1, -1); break;
			case 72: SetLocation (iRoom, iLocation, 43, 0, -1, -1, -1); break;
			case 73: /*** shadow, turned right ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 0))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 0, iGuardSkill, -1); } break;
			case 74: /*** shadow, turned left ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 255))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 255, iGuardSkill, -1); } break;
			case 75: /*** fat, turned right ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 0))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 0, iGuardSkill, -1); } break;
			case 76: /*** fat, turned left ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 255))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 255, iGuardSkill, -1); } break;
			case 77: /*** skeleton, turned right ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 0))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 0, iGuardSkill, -1); } break;
			case 78: /*** skeleton, turned left ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 255))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 255, iGuardSkill, -1); } break;
			case 108: /*** jaffar, turned right ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 0))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 0, iGuardSkill, -1); } break;
			case 109: /*** jaffar, turned left ***/
				if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
					&& (sGuardDirections[iCurRoom - 1] == 255))
					{ sGuardLocations[iCurRoom - 1] = 30; } else
					{ SetGuard (iLocation - 1, 255, iGuardSkill, -1); } break;
			case 92: /*** normal guards ***/
			case 93:
			case 94:
			case 95:
			case 96:
			case 97:
			case 98:
			case 99:
			case 100:
			case 101:
			case 102:
			case 103:
			case 104:
			case 105:
				switch (iTile) /*** store color ***/
				{
					case 92: case 93: iTemp = 1; break;
					case 94: case 95: iTemp = 2; break;
					case 96: case 97: iTemp = 3; break;
					case 98: case 99: iTemp = 4; break;
					case 100: case 101: iTemp = 5; break;
					case 102: case 103: iTemp = 6; break;
					case 104: case 105: iTemp = 7; break;
					default: iTemp = 1; break; /*** As a fallback. ***/
				}
				switch (iTile)
				{
					case 92: case 94: case 96: case 98: case 100: case 102: case 104:
						if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
							&& (sGuardDirections[iCurRoom - 1] == 0) &&
							(sGuardColors[iCurRoom - 1] == iTemp))
							{ sGuardLocations[iCurRoom - 1] = 30; } else
							{ SetGuard (iLocation - 1, 0, iGuardSkill, iTemp); } break;
					case 93: case 95: case 97: case 99: case 101: case 103: case 105:
						if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
							&& (sGuardDirections[iCurRoom - 1] == 255) &&
							(sGuardColors[iCurRoom - 1] == iTemp))
							sGuardLocations[iCurRoom - 1] = 30; else
							SetGuard (iLocation - 1, 255, iGuardSkill, iTemp);
						break;
				}
				break;
		}
	}
	if (cCurType == 'o')
	{
		switch (iTile)
		{
			case 17: SetLocation (iRoom, iLocation, 0, 0, -1, -1, -1); break;
			case 18: SetLocation (iRoom, iLocation, 1, 0, -1, -1, -1); break;
			case 19: SetLocation (iRoom, iLocation, 20, 0, -1, -1, -1); break;
			case 23: SetLocation (iRoom, iLocation, 3, 0, -1, -1, -1); break;
			case 24: SetLocation (iRoom, iLocation, 37, 0, -1, -1, -1); break;
			case 25: SetLocation (iRoom, iLocation, 38, 0, -1, -1, -1); break;
			case 26: SetLocation (iRoom, iLocation, 39, 0, -1, -1, -1); break;
			case 29: SetLocation (iRoom, iLocation, 4,
				PercentAsMod (iChangePercent, 4), -1, -1, -1); break;
			case 30: SetLocation (iRoom, iLocation, 28, 0, -1, -1, -1); break;
			case 31: SetLocation (iRoom, iLocation, 29, 0, -1, -1, -1); break;
			case 32: SetLocation (iRoom, iLocation, 30, 0, -1, -1, -1); break;
			case 36: SetLocation (iRoom, iLocation, 10, 32, -1, -1, -1); break;
			case 37: SetLocation (iRoom, iLocation, 31, 0, -1, -1, -1); break;
			case 38: SetLocation (iRoom, iLocation, 40, 0, -1, -1, -1); break;
			case 39: SetLocation (iRoom, iLocation, 41, 0, -1, -1, -1); break;
			case 40: SetLocation (iRoom, iLocation, 2, 0, -1, -1, -1); break;
			case 41: SetLocation (iRoom, iLocation, 5,
				iChangeEvent, -1, -1, -1); break;
			case 42: SetLocation (iRoom, iLocation, 6,
				iChangeEvent, -1, -1, -1); break;
			case 43: SetLocation (iRoom, iLocation, 7, 0, -1, -1, -1); break;
			case 44: SetLocation (iRoom, iLocation, 7, 1, -1, -1, -1); break;
			case 45: SetLocation (iRoom, iLocation, 7, 2, -1, -1, -1); break;
			case 46: SetLocation (iRoom, iLocation, 7, 3, -1, -1, -1); break;
			case 47: SetLocation (iRoom, iLocation, 8, 0, -1, -1, -1); break;
			case 48: SetLocation (iRoom, iLocation, 9, 0, -1, -1, -1); break;
			case 49: SetLocation (iRoom, iLocation, 10, 0, -1, -1, -1); break;
			case 50: SetLocation (iRoom, iLocation, 10, 64, -1, -1, -1); break;
			case 51: SetLocation (iRoom, iLocation, 10, 96, -1, -1, -1); break;
			case 52: SetLocation (iRoom, iLocation, 10, 128, -1, -1, -1); break;
			case 53: SetLocation (iRoom, iLocation, 10, 160, -1, -1, -1); break;
			case 54: SetLocation (iRoom, iLocation, 10, 192, -1, -1, -1); break;
			case 55: SetLocation (iRoom, iLocation, 10, 224, -1, -1, -1); break;
			case 56: SetLocation (iRoom, iLocation, 11, JumpsAsMod
				(iChangeJumps) + FrameAsMod (iChangeFrame), -1, -1, -1); break;
			case 57: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame), -1, -1, -1); break;
			case 58: SetLocation (iRoom, iLocation, 13, 0, -1, -1, -1); break;
			case 59: SetLocation (iRoom, iLocation, 14, 0, -1, -1, -1); break;
			case 60: SetLocation (iRoom, iLocation, 15, 0, -1, -1, -1); break;
			case 61: SetLocation (iRoom, iLocation, 16, 0, -1, -1, -1); break;
			case 62: SetLocation (iRoom, iLocation, 17,
				PercentAsMod (iChangePercent, 17), -1, -1, -1); break;
			case 66: SetLocation (iRoom, iLocation, 18, 0, -1, -1, -1); break;
			case 67: SetLocation (iRoom, iLocation, 19, 0, -1, -1, -1); break;
			case 68: SetLocation (iRoom, iLocation, 21, 0, -1, -1, -1); break;
			case 69: SetLocation (iRoom, iLocation, 22, 0, -1, -1, -1); break;
			case 70: SetLocation (iRoom, iLocation, 22, 1, -1, -1, -1); break;
			case 71: SetLocation (iRoom, iLocation, 23, 0, -1, -1, -1); break;
			case 72: SetLocation (iRoom, iLocation, 24, 0, -1, -1, -1); break;
			case 73: SetLocation (iRoom, iLocation, 25, 0, -1, -1, -1); break;
			case 74: SetLocation (iRoom, iLocation, 26, 0, -1, -1, -1); break;
			case 75: SetLocation (iRoom, iLocation, 27, 0, -1, -1, -1); break;
			case 79: SetLocation (iRoom, iLocation, 32, 0, -1, -1, -1); break;
			case 80: SetLocation (iRoom, iLocation, 33, 0, -1, -1, -1); break;
			case 81: SetLocation (iRoom, iLocation, 34,
				iChangeEvent, -1, -1, -1); break;
			case 82: SetLocation (iRoom, iLocation, 35, 0, -1, -1, -1); break;
			case 83: SetLocation (iRoom, iLocation, 36, FrameAsMod
				(iChangeFrame), -1, -1, -1); break;
			case 87: SetLocation (iRoom, iLocation, 43, 0, -1, -1, -1); break;
			case 88: SetLocation (iRoom, iLocation, 44, 0, -1, -1, -1); break;
		}
	}
	if (cCurType == 'c')
	{
		switch (iTile)
		{
			case 1: SetLocation (iRoom, iLocation, 0, 0,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 2: SetLocation (iRoom, iLocation, 0, 1,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 3: SetLocation (iRoom, iLocation, 0, 2,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 4: SetLocation (iRoom, iLocation, 0, 3,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 5: SetLocation (iRoom, iLocation, 0, 4,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 6: SetLocation (iRoom, iLocation, 1, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 7: SetLocation (iRoom, iLocation, 1, 1,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 8: SetLocation (iRoom, iLocation, 1, 2,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 9: SetLocation (iRoom, iLocation, 2, 0,
				ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 10: SetLocation (iRoom, iLocation, 2, 5,
				ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 11: SetLocation (iRoom, iLocation, 3, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 12: SetLocation (iRoom, iLocation, 4, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 13: SetLocation (iRoom, iLocation, 4, PercentAsMod
				(iChangePercent, 4), ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 14: SetLocation (iRoom, iLocation, 4, 200,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 15: SetLocation (iRoom, iLocation, 8, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 16: SetLocation (iRoom, iLocation, 8, 1,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 17: SetLocation (iRoom, iLocation, 8, 2,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 18: SetLocation (iRoom, iLocation, 9, 0,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 19: SetLocation (iRoom, iLocation, 10, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 20: SetLocation (iRoom, iLocation, 10, 32,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 21: SetLocation (iRoom, iLocation, 10, 64,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 22: SetLocation (iRoom, iLocation, 10, 96,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 23: SetLocation (iRoom, iLocation, 10, 128,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 24: SetLocation (iRoom, iLocation, 10, 160,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 25: SetLocation (iRoom, iLocation, 10, 192,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 26: SetLocation (iRoom, iLocation, 10, 224,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 27: SetLocation (iRoom, iLocation, 11, JumpsAsMod (iChangeJumps) +
				FrameAsMod (iChangeFrame), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 28: SetLocation (iRoom, iLocation, 11, JumpsAsMod (iChangeJumps) +
				FrameAsMod (iChangeFrame) + 128,
				ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 29: SetLocation (iRoom, iLocation, 14, 0,
				ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 30: SetLocation (iRoom, iLocation, 14, 1,
				ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 31: SetLocation (iRoom, iLocation, 14, 2,
				ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 32: SetLocation (iRoom, iLocation, 16, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 33: SetLocation (iRoom, iLocation, 17, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 34: SetLocation (iRoom, iLocation, 17, PercentAsMod
				(iChangePercent, 17), ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 35: SetLocation (iRoom, iLocation, 17, 42,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 36: SetLocation (iRoom, iLocation, 18, 0,
				ExtractedAsMod2 (' ', ' '), -1, -1); break;
			case 37: SetLocation (iRoom, iLocation, 19, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 38: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 0), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 39: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 1), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 40: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 2), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 41: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 3), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 42: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 4), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 43: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 5), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 44: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 6), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 45: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 7), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 46: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 8), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 47: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 9), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 48: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 10), ExtractedAsMod2 ('b', ' '), -1, -1); break;
			case 49: SetLocation (iRoom, iLocation, 23, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 50: SetLocation (iRoom, iLocation, 24, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 51: SetLocation (iRoom, iLocation, 28, 0,
				ExtractedAsMod2 (' ', ' '), -1, -1); break;
			case 52: SetLocation (iRoom, iLocation, 32, 0,
				ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 53: SetLocation (iRoom, iLocation, 33, 0,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 54: SetLocation (iRoom, iLocation, 34, iChangeEvent,
				ExtractedAsMod2 ('b', ' ') + 0, -1, -1); break;
			case 55: SetLocation (iRoom, iLocation, 34, iChangeEvent,
				ExtractedAsMod2 ('b', ' ') + 8, -1, -1); break;
			case 56: SetLocation (iRoom, iLocation, 35, 0,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 57: SetLocation (iRoom, iLocation, 36, FrameAsMod
				(iChangeFrame), ExtractedAsMod2 ('b', 's'), -1, -1); break;
			case 58: SetLocation (iRoom, iLocation, 44, 0,
				ExtractedAsMod2 (' ', ' '), -1, -1); break;
		}
	}
	if (cCurType == 'r')
	{
		switch (iTile)
		{
			case 1: SetLocation (iRoom, iLocation, 0, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 2: SetLocation (iRoom, iLocation, 1, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 3: SetLocation (iRoom, iLocation, 1, 1,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 4: SetLocation (iRoom, iLocation, 1, 2,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 5: SetLocation (iRoom, iLocation, 1, 3,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 6: SetLocation (iRoom, iLocation, 2, 0,
				ExtractedAsMod2 (' ', ' '), -1, -1); break;
			case 7: SetLocation (iRoom, iLocation, 3, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 8: SetLocation (iRoom, iLocation, 3, 1,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 9: SetLocation (iRoom, iLocation, 3, 2,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 10: SetLocation (iRoom, iLocation, 4, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 11: SetLocation (iRoom, iLocation, 4, PercentAsMod
				(iChangePercent, 4), ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 12: SetLocation (iRoom, iLocation, 4, 200,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 13: SetLocation (iRoom, iLocation, 5, iChangeEvent,
				ExtractedAsMod2 (' ', ' ') + 0, -1, -1); break;
			case 14: SetLocation (iRoom, iLocation, 5, iChangeEvent,
				ExtractedAsMod2 (' ', ' ') + 8, -1, -1); break;
			case 15: SetLocation (iRoom, iLocation, 6, iChangeEvent,
				ExtractedAsMod2 (' ', ' ') + 0, -1, -1); break;
			case 16: SetLocation (iRoom, iLocation, 6, iChangeEvent,
				ExtractedAsMod2 (' ', ' ') + 8, -1, -1); break;
			case 17: SetLocation (iRoom, iLocation, 7, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 18: SetLocation (iRoom, iLocation, 7, 1,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 19: SetLocation (iRoom, iLocation, 7, 2,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 20: SetLocation (iRoom, iLocation, 7, 3,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 21: SetLocation (iRoom, iLocation, 8, 0,
				ExtractedAsMod2 ('c', ' '), -1, -1); break;
			case 22: SetLocation (iRoom, iLocation, 9, 0,
				ExtractedAsMod2 ('c', ' '), -1, -1); break;
			case 23: SetLocation (iRoom, iLocation, 10, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 24: SetLocation (iRoom, iLocation, 10, 32,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 25: SetLocation (iRoom, iLocation, 10, 64,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 26: SetLocation (iRoom, iLocation, 10, 96,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 27: SetLocation (iRoom, iLocation, 10, 128,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 28: SetLocation (iRoom, iLocation, 10, 160,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 29: SetLocation (iRoom, iLocation, 10, 192,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 30: SetLocation (iRoom, iLocation, 10, 224,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 31: SetLocation (iRoom, iLocation, 11, JumpsAsMod
				(iChangeJumps) + FrameAsMod (iChangeFrame),
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 32: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 0, ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 33: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 32, ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 34: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 128, ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 35: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 160, ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 36: SetLocation (iRoom, iLocation, 13, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 37: SetLocation (iRoom, iLocation, 13, 32,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 38: SetLocation (iRoom, iLocation, 14, 16,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 39: SetLocation (iRoom, iLocation, 14, 32,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 40: SetLocation (iRoom, iLocation, 14, 64,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 41: SetLocation (iRoom, iLocation, 15, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 42: SetLocation (iRoom, iLocation, 15, 1,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 43: SetLocation (iRoom, iLocation, 15, 2,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 44: SetLocation (iRoom, iLocation, 15, 3,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 45: SetLocation (iRoom, iLocation, 16, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 46: SetLocation (iRoom, iLocation, 17, 0,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 47: SetLocation (iRoom, iLocation, 17, PercentAsMod
				(iChangePercent, 17), ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 48: SetLocation (iRoom, iLocation, 17, 42,
				ExtractedAsMod2 (' ', 's'), -1, -1); break;
			case 49: SetLocation (iRoom, iLocation, 18, 0,
				ExtractedAsMod2 (' ', ' '), -1, -1); break;
			case 50: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 0), ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 51: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 1), ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 52: SetLocation (iRoom, iLocation, 20, WallAsMod
				(iChangeWall, 2), ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 53: SetLocation (iRoom, iLocation, 21, 0,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 54: SetLocation (iRoom, iLocation, 22, 2,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
			case 55: SetLocation (iRoom, iLocation, 22, 1,
				ExtractedAsMod2 ('c', 's'), -1, -1); break;
		}
	}
	if (cCurType == 't')
	{
		switch (iTile)
		{
			case 1: SetLocation (iRoom, iLocation, 0, 0, 0, -1, -1); break;
			case 2: SetLocation (iRoom, iLocation, 1, 0, 0, -1, -1); break;
			case 3: SetLocation (iRoom, iLocation, 1, 1, 0, -1, -1); break;
			case 4: SetLocation (iRoom, iLocation, 2, 0, 0, -1, -1); break;
			case 5: SetLocation (iRoom, iLocation, 2, 5, 0, -1, -1); break;
			case 6: SetLocation (iRoom, iLocation, 3, 0, 0, -1, -1); break;
			case 7: SetLocation (iRoom, iLocation, 3, 1, 0, -1, -1); break;
			case 8: SetLocation (iRoom, iLocation, 4, 0, 0, -1, -1); break;
			case 9: SetLocation (iRoom, iLocation, 4,
				PercentAsMod (iChangePercent, 4), 0, -1, -1); break;
			case 10: SetLocation (iRoom, iLocation, 4, 200, 0, -1, -1); break;
			case 11: SetLocation (iRoom, iLocation, 5,
				iChangeEvent, 0, -1, -1); break;
			case 12: SetLocation (iRoom, iLocation, 5,
				iChangeEvent, 8, -1, -1); break;
			case 13: SetLocation (iRoom, iLocation, 6,
				iChangeEvent, 0, -1, -1); break;
			case 14: SetLocation (iRoom, iLocation, 6,
				iChangeEvent, 8, -1, -1); break;
			case 15: SetLocation (iRoom, iLocation, 8, 0, 0, -1, -1); break;
			case 16: SetLocation (iRoom, iLocation, 9, 0, 0, -1, -1); break;
			case 17: SetLocation (iRoom, iLocation, 10, 0, 0, -1, -1); break;
			case 18: SetLocation (iRoom, iLocation, 10, 32, 0, -1, -1); break;
			case 19: SetLocation (iRoom, iLocation, 10, 64, 0, -1, -1); break;
			case 20: SetLocation (iRoom, iLocation, 10, 96, 0, -1, -1); break;
			case 21: SetLocation (iRoom, iLocation, 10, 128, 0, -1, -1); break;
			case 22: SetLocation (iRoom, iLocation, 10, 160, 0, -1, -1); break;
			case 23: SetLocation (iRoom, iLocation, 10, 192, 0, -1, -1); break;
			case 24: SetLocation (iRoom, iLocation, 10, 224, 0, -1, -1); break;
			case 25: SetLocation (iRoom, iLocation, 11, JumpsAsMod
				(iChangeJumps) + FrameAsMod (iChangeFrame), 0, -1, -1); break;
			case 26: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 0, 0, -1, -1); break;
			case 32: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 32, 0, -1, -1); break;
			case 33: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 128, 0, -1, -1); break;
			case 34: SetLocation (iRoom, iLocation, 12, FrameAsMod
				(iChangeFrame) + 160, 0, -1, -1); break;
			case 35: SetLocation (iRoom, iLocation, 13, 0, 0, -1, -1); break;
			case 36: SetLocation (iRoom, iLocation, 13, 32, 0, -1, -1); break;
			case 37: SetLocation (iRoom, iLocation, 14, 0, 0, -1, -1); break;
			case 38: SetLocation (iRoom, iLocation, 14, 1, 0, -1, -1); break;
			case 39: SetLocation (iRoom, iLocation, 16, 0, 0, -1, -1); break;
			case 45: SetLocation (iRoom, iLocation, 17, 0, 0, -1, -1); break;
			case 46: SetLocation (iRoom, iLocation, 17,
				PercentAsMod (iChangePercent, 17), 0, -1, -1); break;
			case 47: SetLocation (iRoom, iLocation, 17, 42, 0, -1, -1); break;
			case 48: SetLocation (iRoom, iLocation, 18, 0, 0, -1, -1); break;
			case 49: SetLocation (iRoom, iLocation, 19, 0, 0, -1, -1); break;
			case 50: SetLocation (iRoom, iLocation, 20,
				WallAsMod (iChangeWall, 0), 0, -1, -1); break;
			case 51: SetLocation (iRoom, iLocation, 25,
				WallAsMod (iChangeWall, 0), 0, -1, -1); break;
			case 52: SetLocation (iRoom, iLocation, 26, 0, 0, -1, -1); break;
			case 58: SetLocation (iRoom, iLocation, 32, 0, 0, -1, -1); break;
		}
	}
	if (iEditPoP == 3)
	{
		iMod = 0x00; /*** Default. ***/
		CurTypeBlocks();
		iU = TileUnderMe (iRoom, iLocation, iTileUnderMe);
		switch (iTile)
		{
			/*********/
			/* Row 1 */
			/*********/
			case 1: /*** space ***/
				iB1 = 0x00; iB2 = 0x00; iB3 = 0x00; iB4 = 0x00; break;
			case 2: /*** floor ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x00; iB4 = 0x01; break;
			case 3: /*** wall ***/
				iB1 = iWallOne; iB2 = iWallTwo[iU]; iB3 = 0x00; iB4 = 0x02; break;
			case 4: /*** pillar ***/
				iB1 = iPillarOne; iB2 = iPillarTwo[iU]; iB3 = 0x00; iB4 = 0x01; break;
			case 5: /*** loose ***/
				iB1 = 0x00; iB2 = iSpaceTwo[iU]; iB3 = 0x02; iB4 = 0x00;
				iMod = StuckAsMod (iChangeStuck, 0x02);
				break;
			case 6: /*** debris ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x17; iB4 = 0x01; break;
			case 7: /*** fake floor; space ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x00; iB4 = 0x00; break;
			case 8: /*** fake floor; space; down only ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x1b; iB4 = 0x01; break;
			case 9: /*** fake wall; space ***/
				iB1 = iWallOne; iB2 = iWallTwo[iU]; iB3 = 0x00; iB4 = 0x00; break;
			case 10: /*** fake space; floor ***/
				iB1 = 0x00; iB2 = 0x00; iB3 = 0x00; iB4 = 0x01; break;
			case 11: /*** fake wall; floor ***/
				iB1 = iWallOne; iB2 = iWallTwo[iU]; iB3 = 0x00; iB4 = 0x01; break;
			case 12: /*** fake space; wall ***/
				iB1 = 0x00; iB2 = 0x00; iB3 = 0x00; iB4 = 0x02; break;
			case 13: /*** fake floor; wall ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x00; iB4 = 0x02; break;
			/*********/
			/* Row 2 */
			/*********/
			case 14: /*** raise ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x04; iB4 = 0x01;
				iMod = iChangeEvent;
				break;
			case 15: /*** drop ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x05; iB4 = 0x01;
				iMod = iChangeEvent;
				break;
			case 16: /*** gate; 0% (closed) ***/
				iB1 = iGateOne; iB2 = iGateTwo[iU]; iB3 = 0x06; iB4 = 0x01;
				iMod = 0x00;
				break;
			case 17: /*** gate; % ***/
				iB1 = iGateOne; iB2 = iGateTwo[iU]; iB3 = 0x06; iB4 = 0x01;
				iMod = PercentAsMod (iChangePercent, 6);
				break;
			case 18: /*** gate; 100% (open) ***/
				iB1 = iGateOne; iB2 = iGateTwo[iU]; iB3 = 0x06; iB4 = 0x01;
				iMod = 0xff;
				break;
			case 19: /*** gate top ***/
				iB1 = iDoorTopOne; iB2 = iDoorTopTwo[iU]; iB3 = 0x18; iB4 = 0x00;
				break;
			case 20: case 21: /*** level door begin (single and set) ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x24; iB4 = 0x01; break;
			case 22: case 23: /*** level door end (single and set) ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x07; iB4 = 0x01; break;
			case 24: case 25: /*** teleport (single and set) ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x23; iB4 = 0x01;
				iMod = iChangeEvent;
				break;
			case 26: /*** sword ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x0a; iB4 = 0x01; break;
			/*********/
			/* Row 3 */
			/*********/
			case 27: /*** chomper ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x0c; iB4 = 0x01;
				iMod = StuckAsMod (iChangeStuck, 0x0c);
				break;
			case 28: /*** spike ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x0e; iB4 = 0x01;
				iMod = StuckAsMod (iChangeStuck, 0x0e);
				break;
			case 29: /*** guillotine ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x0d; iB4 = 0x01;
				iMod = StuckAsMod (iChangeStuck, 0x0d);
				break;
			case 30: /*** crusher ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x10; iB4 = 0x01;
				iMod = StuckAsMod (iChangeStuck, 0x10);
				break;
			case 31: /*** lava ***/
				iB1 = iLavaOne; iB2 = iFloorTwo[iU]; iB3 = 0x27; iB4 = 0x01; break;
			case 32: /*** fire ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x19; iB4 = 0x01; break;
			case 33: /*** spinning log ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x1e; iB4 = 0x01;
				iMod = StuckAsMod (iChangeStuck, 0x1e);
				break;
			case 34: /*** stars ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x20; iB4 = 0x01; break;
			case 35: /*** mirror ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x08; iB4 = 0x01; break;
			case 36: /*** <<< ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x2b; iB4 = 0x01; break;
			case 37: /*** >>> ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x2a; iB4 = 0x01; break;
			case 38: /*** skeleton ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x09; iB4 = 0x01; break;
			case 39: /*** skeleton continue ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x28; iB4 = 0x01; break;
			/*********/
			/* Row 4 */
			/*********/
			case 40: /*** heal potion ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x12; iB4 = 0x01; break;
			case 41: /*** life potion ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x13; iB4 = 0x01; break;
			case 42: /*** hurt potion ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x14; iB4 = 0x01; break;
			case 43: /*** upside down potion ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x15; iB4 = 0x01; break;
			case 44: /*** slow fall potion ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x16; iB4 = 0x01; break;
			case 45: /*** potion of warp ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x1a; iB4 = 0x01; break;
			case 46: /*** kill potion ***/
				iB1 = 0x00; iB2 = iFloorTwo[iU]; iB3 = 0x1c; iB4 = 0x01; break;
			case 47: /*** torch (on floor) ***/
				iB1 = 0x00; iB2 = iTorchOFTwo[iU];
				iB3 = iTorchOFThree; iB4 = 0x01; break;
			case 48: /*** torch (on space) ***/
				iB1 = iTorchOnSpaceOne; iB2 = iTorchOnSpaceTwo;
				iB3 = iTorchOnSpaceThree; iB4 = 0x00; break;
			default:
				/*** To prevent warnings. Do not printf a WARN here. ***/
				iB1 = 0x00; iB2 = 0x00; iB3 = 0x00; iB4 = 0x00; break;
		}
		if ((iTile >= 1) && (iTile <= 48))
		{
			SetLocationSNES (iRoom, iLocation, iB1, iB2, iB3, iB4,
				iMod, iTileUnderMe);

			/*** jaffar background ***/
			if (cCurType == 'j')
			{
				if ((iTile == 1) || (iTile == 5) || (iTile == 10) ||
					(iTile == 12) || (iTile == 19) || (iTile == 48))
				{
					iBackA[iRoom][iLocation - 1] = 0x00;
				} else if ((iTile == 3) || (iTile == 9) || (iTile == 11)) {
					iBackA[iRoom][iLocation - 1] = 0x01;
				} else {
					iBackA[iRoom][iLocation - 1] = 0x04;
				}
			}
		}

		/*** guards ***/
		if ((iTile >= 94) && (iTile <= 129))
		{
			switch (iTile)
			{
				case 94: iType = 0x03; iDir = 0; break;
				case 95: iType = 0x03; iDir = 1; break;
				case 96: iType = 0x04; iDir = 0; break;
				case 97: iType = 0x04; iDir = 1; break;
				case 98: iType = 0x05; iDir = 0; break;
				case 99: iType = 0x05; iDir = 1; break;
				case 100: iType = 0x06; iDir = 0; break;
				case 101: iType = 0x06; iDir = 1; break;
				case 102: iType = 0x07; iDir = 0; break;
				case 103: iType = 0x07; iDir = 1; break;
				case 104: iType = 0x08; iDir = 0; break;
				case 105: iType = 0x08; iDir = 1; break;
				case 106: iType = 0x09; iDir = 0; break;
				case 107: iType = 0x09; iDir = 1; break;
				case 108: iType = 0x0a; iDir = 0; break;
				case 109: iType = 0x0a; iDir = 1; break;
				case 110: iType = 0x0b; iDir = 0; break;
				case 111: iType = 0x0b; iDir = 1; break;
				case 112: iType = 0x0c; iDir = 0; break;
				case 113: iType = 0x0c; iDir = 1; break;
				case 114: iType = 0x0d; iDir = 0; break;
				case 115: iType = 0x0d; iDir = 1; break;
				case 116: iType = 0x0e; iDir = 0; break;
				case 117: iType = 0x0e; iDir = 1; break;
				case 118: iType = 0x0f; iDir = 0; break;
				case 119: iType = 0x0f; iDir = 1; break;
				case 120: iType = 0x10; iDir = 0; break;
				case 121: iType = 0x10; iDir = 1; break;
				case 122: iType = 0x11; iDir = 0; break;
				case 123: iType = 0x11; iDir = 1; break;
				case 124: iType = 0x12; iDir = 0; break;
				case 125: iType = 0x12; iDir = 1; break;
				case 126: iType = 0x13; iDir = 0; break;
				case 127: iType = 0x13; iDir = 1; break;
				case 128: iType = 0x02; iDir = 0; break;
				case 129: iType = 0x02; iDir = 1; break;
			}
			if ((sGuardLocations[iCurRoom - 1] == iLocation - 1)
				&& (sGuardDirections[iCurRoom - 1] == iDir) &&
				(sGuardTypes[iCurRoom - 1] == iType))
				sGuardLocations[iCurRoom - 1] = 0xff; else
				SetGuardSNES (iLocation - 1, iDir, iGuardSkill, iType);
		}

		/*** Entrance, exit and teleport sets. ***/
		if ((iTile == 21) || (iTile == 23) || (iTile == 25))
		{
			switch (cCurType)
			{
				case 'b':
					iSetTL1 = 0x00; iSetTL2 = 0x3c; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x3d; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x00; iSetTR2 = 0x3e; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x1f; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x20; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x44; iSetBackTM = 0x45; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x19; iSetBackTM = 0x1a; iSetBackTR = -1;
						iSetBackL = 0x17; iSetBackM = 0x18; iSetBackR = -1;
					}
					break;
				case 'f':
					iSetTL1 = 0x00; iSetTL2 = 0x0e; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x0f; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x00; iSetTR2 = 0x10; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x11; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x11; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x0a; iSetBackTM = 0x0a; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x17; iSetBackTM = 0x18; iSetBackTR = -1;
						iSetBackL = 0x19; iSetBackM = 0x1a; iSetBackR = -1;
					}
					break;
				case 's':
					iSetTL1 = 0x00; iSetTL2 = 0x2b; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x2c; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x00; iSetTR2 = 0x2d; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x2a; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x2a; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x28; iSetBackTM = 0x30; iSetBackTR = -1;
						iSetBackL = 0x32; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x24; iSetBackTM = 0x25; iSetBackTR = -1;
						iSetBackL = 0x20; iSetBackM = 0x21; iSetBackR = -1;
					}
					break;
				case 'l':
					iSetTL1 = 0x00; iSetTL2 = 0x12; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x27; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x00; iSetTR2 = 0x13; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x10; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x10; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x33; iSetBackTM = 0x34; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x2e; iSetBackTM = 0x2f; iSetBackTR = -1;
						iSetBackL = 0x2c; iSetBackM = 0x2d; iSetBackR = -1;
					}
					break;
				case 'g':
					if ((iTile == 21) || (iTile == 23))
					{ /*** entrance, exit ***/
						iSetTL1 = 0x00; iSetTL2 = 0x24; iSetTL3 = 0x00; iSetTL4 = 0x00;
						iSetTM1 = 0x00; iSetTM2 = 0x26; iSetTM3 = 0x00; iSetTM4 = 0x00;
						iSetTR1 = 0x00; iSetTR2 = 0x25; iSetTR3 = 0x00; iSetTR4 = 0x00;
						iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
						iSetL1 = 0x00; iSetL2 = 0x23; iSetL3 = 0x00; iSetL4 = 0x01;
						iSetR1 = 0x00; iSetR2 = 0x23; iSetR3 = 0x00; iSetR4 = 0x01;
					} else { /*** teleport ***/
						iSetTL1 = 0x00; iSetTL2 = 0x0c; iSetTL3 = 0x00; iSetTL4 = 0x00;
						iSetTM1 = 0x00; iSetTM2 = iChangeMarker; iSetTM3 = 0x00;
							iSetTM4 = 0x00;
						iSetTR1 = 0x00; iSetTR2 = 0x0e; iSetTR3 = 0x00; iSetTR4 = 0x00;
						iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
						iSetL1 = 0x00; iSetL2 = 0x0f; iSetL3 = 0x00; iSetL4 = 0x01;
						iSetR1 = 0x00; iSetR2 = 0x10; iSetR3 = 0x00; iSetR4 = 0x01;
					}
					switch (iTile)
					{
						case 21: /*** entrance ***/
							iSetBackTL = 0x06; iSetBackTM = 0x06; iSetBackTR = -1;
							iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
							break;
						case 23: /*** exit ***/
							iSetBackTL = 0x0a; iSetBackTM = 0x0b; iSetBackTR = -1;
							iSetBackL = 0x08; iSetBackM = 0x09; iSetBackR = -1;
							break;
						case 25: /*** teleport ***/
							iSetBackTL = -1; iSetBackTM = 0x31; iSetBackTR = 0x32;
							iSetBackL = -1; iSetBackM = 0x10; iSetBackR = 0x11;
							break;
					}
					break;
				case 'u':
					iSetTL1 = 0x00; iSetTL2 = 0x36; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x00; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x00; iSetTR2 = 0x37; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x38; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x38; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x35; iSetBackTM = 0x36; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x3e; iSetBackTM = 0x3f; iSetBackTR = -1;
						iSetBackL = 0x40; iSetBackM = 0x41; iSetBackR = -1;
					}
					break;
				case 'm':
					iSetTL1 = 0x47; iSetTL2 = 0x10; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x1e; iSetTM2 = 0x00; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x1f; iSetTR2 = 0x10; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = 0x20; iSetTF2 = 0x00; iSetTF3 = 0x00; iSetTF4 = 0x00;
					iSetL1 = 0x00; iSetL2 = 0x0f; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x0f; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x71; iSetBackTM = 0x71; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x6f; iSetBackTM = 0x70; iSetBackTR = -1;
						iSetBackL = 0x6d; iSetBackM = 0x6e; iSetBackR = -1;
					}
					break;
				case 'h':
					iSetTL1 = 0x00; iSetTL2 = 0x0e; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x0f; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = -1; iSetTR2 = -1; iSetTR3 = -1; iSetTR4 = -1;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x0d; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = -1; iSetR2 = -1; iSetR3 = -1; iSetR4 = -1;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x00; iSetBackTM = 0x00; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x00; iSetBackTM = 0x00; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					}
					break;
				case 'j':
					iSetTL1 = 0x00; iSetTL2 = 0x00; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x00; iSetTM2 = 0x00; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x00; iSetTR2 = 0x00; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = -1; iSetTF2 = -1; iSetTF3 = -1; iSetTF4 = -1;
					iSetL1 = 0x00; iSetL2 = 0x00; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x00; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x00; iSetBackTM = 0x00; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x00; iSetBackTM = 0x00; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					}
					break;
				case 'i':
					iSetTL1 = 0x47; iSetTL2 = 0x10; iSetTL3 = 0x00; iSetTL4 = 0x00;
					iSetTM1 = 0x1e; iSetTM2 = 0x00; iSetTM3 = 0x00; iSetTM4 = 0x00;
					iSetTR1 = 0x1f; iSetTR2 = 0x10; iSetTR3 = 0x00; iSetTR4 = 0x00;
					iSetTF1 = 0x20; iSetTF2 = 0x00; iSetTF3 = 0x00; iSetTF4 = 0x00;
					iSetL1 = 0x00; iSetL2 = 0x0f; iSetL3 = 0x00; iSetL4 = 0x01;
					iSetR1 = 0x00; iSetR2 = 0x0f; iSetR3 = 0x00; iSetR4 = 0x01;
					if ((iTile == 21) || (iTile == 25)) /*** entrance, teleport ***/
					{
						iSetBackTL = 0x44; iSetBackTM = 0x44; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					} else { /*** exit ***/
						iSetBackTL = 0x44; iSetBackTM = 0x44; iSetBackTR = -1;
						iSetBackL = 0x00; iSetBackM = 0x00; iSetBackR = -1;
					}
					break;
			}

			/*** top left ***/
			if ((iLocation > 11) && (iLocation != 21))
			{
				if (iSetTL1 != -1)
				{
					SetLocationSNES (iRoom, iLocation - 11, iSetTL1, iSetTL2,
						iSetTL3, iSetTL4, 0x00, iTileUnderMe);
				}
				if (iSetBackTL != -1) { iBackA[iRoom][iLocation - 11] = iSetBackTL; }
			}

			/*** top middle ***/
			if (iLocation > 10)
			{
				if (iSetTM1 != -1)
				{
					SetLocationSNES (iRoom, iLocation - 10, iSetTM1, iSetTM2,
						iSetTM3, iSetTM4, 0x00, iTileUnderMe);
				}
				if (iSetBackTM != -1) { iBackA[iRoom][iLocation - 10] = iSetBackTM; }
			}

			/*** top right ***/
			if ((iLocation > 10) && (iLocation != 20) && (iLocation != 30))
			{
				if (iSetTR1 != -1)
				{
					SetLocationSNES (iRoom, iLocation - 9, iSetTR1, iSetTR2,
						iSetTR3, iSetTR4, 0x00, iTileUnderMe);
				}
				if (iSetBackTR != -1) { iBackA[iRoom][iLocation - 9] = iSetBackTR; }
			}

			/*** top far right ***/
			if ((iLocation > 10) && (iLocation != 19) && (iLocation != 20) &&
				(iLocation != 29) && (iLocation != 30))
			{
				if (iSetTF1 != -1)
				{
					SetLocationSNES (iRoom, iLocation - 8, iSetTF1, iSetTF2,
						iSetTF3, iSetTF4, 0x00, iTileUnderMe);
				}
				/*** Never any need to update the background here. ***/
			}

			/*** left ***/
			if ((iLocation != 1) && (iLocation != 11) && (iLocation != 21))
			{
				if (iSetL1 != -1)
				{
					SetLocationSNES (iRoom, iLocation - 1, iSetL1, iSetL2,
						iSetL3, iSetL4, 0x00, iTileUnderMe);
				}
				if (iSetBackL != -1) { iBackA[iRoom][iLocation - 1] = iSetBackL; }
			}

			/*** middle ***/
			if (cCurType == 'h') { iBlock2A[iRoom][iLocation - 1] = 0x10; }
			iBackA[iRoom][iLocation] = iSetBackM;

			/*** right ***/
			if ((iLocation != 10) && (iLocation != 20) && (iLocation != 30))
			{
				if (iSetR1 != -1)
				{
					SetLocationSNES (iRoom, iLocation + 1, iSetR1, iSetR2,
						iSetR3, iSetR4, 0x00, iTileUnderMe);
				}
				if (iSetBackR != -1) { iBackA[iRoom][iLocation + 1] = iSetBackR; }
			}
		}
	}
}
/*****************************************************************************/
void SetGuard (int iLoc, int iDirection, int iSkill, int iColor)
/*****************************************************************************/
{
	/* Give 'non-colored' guards a color, to prevent random colors from
	 * appearing (and game crashes from occurring) if we ever switch back
	 * to regular guards.
	 */
	if (iColor == -1) { iColor = 1; }

	sGuardLocations[iCurRoom - 1] = iLoc;
	sGuardDirections[iCurRoom - 1] = iDirection;
	sGuardSkills[iCurRoom - 1] = iSkill;
	sGuardColors[iCurRoom - 1] = iColor;
	/*** PoP1 for DOS does not use sGuardTypes. ***/
	PlaySound ("wav/hum_adj.wav");
}
/*****************************************************************************/
void SetGuardSNES (int iLoc, int iDirection, int iSkill, int iType)
/*****************************************************************************/
{
	sGuardLocations[iCurRoom - 1] = iLoc;
	sGuardDirections[iCurRoom - 1] = iDirection;
	sGuardSkills[iCurRoom - 1] = iSkill;
	sGuardTypes[iCurRoom - 1] = iType;
	/*** PoP1 for SNES does not use sGuardColors. ***/
	PlaySound ("wav/hum_adj.wav");
}
/*****************************************************************************/
void ShowChange (int iLocation, SDL_Renderer *screen)
/*****************************************************************************/
{
	int iDistort;
	int iMod;
	int iGuardL, iGuardR;
	SDL_Color skcolor;
	char sText[MAX_TEXT + 2];

	/*** Used for looping. ***/
	int iLoopPlayer;

	switch (cCurType)
	{
		/*** PoP1 ***/
		case 'd': iMod = 0; break;
		case 'p': iMod = 1; break;
		/*** PoP2 ***/
		case 'o': iMod = 20; break;
		case 'c': iMod = 21; break;
		case 'r': iMod = 22; break;
		case 't': iMod = 24; break;
		/*** PoP1 for SNES ***/
		case 'b': iMod = 58; break;
		case 'f': iMod = 59; break;
		case 'g': iMod = 60; break;
		case 'h': iMod = 61; break;
		case 'i': iMod = 62; break;
		case 'j': iMod = 63; break;
		case 'l': iMod = 64; break;
		case 'm': iMod = 65; break;
		case 's': iMod = 66; break;
		case 'u': iMod = 67; break;
		default:
			printf ("[FAILED] cCurType is weird: %c!\n", cCurType);
			exit (EXIT_ERROR); break;
	}
	ShowImage (-12, (int[]){iMod, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	switch (iCloseOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){2, 0, 0, 0}, screen, 47, 0, 0, 36, 387); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){3, 0, 0, 0}, screen, 47, 0, 0, 36, 387); break;
	}
	if ((cCurType == 'r') || (cCurType == 't') || (iEditPoP == 3))
	{
		switch (iBackgroundOn)
		{
			case 0: /*** off ***/
				ShowImage (-12, (int[]){26, 0, 0, 0},
					screen, 96, 0, 0, 148, 62); break;
			case 1: /*** on ***/
				ShowImage (-12, (int[]){27, 0, 0, 0},
					screen, 96, 0, 0, 148, 62); break;
		}
	}
	if (iEditPoP == 1)
	{
		/*** kid button ***/
		switch (iKidOn)
		{
			case 0: /*** off ***/
				ShowImageBasic (imgkid0, 354, 388, "imgkid0", screen, iScale, 1);
				break;
			case 1: /*** on ***/
				ShowImageBasic (imgkid1, 354, 388, "imgkid1", screen, iScale, 1);
				break;
		}
	}
	if (iEditPoP == 3)
	{
		/*** templates button ***/
		switch (iTemplatesOn)
		{
			case 0: /*** off ***/
				ShowImage (-12, (int[]){70, 0, 0, 0},
					screen, 190, 0, 0, 48, 62); break;
			case 1: /*** on ***/
				ShowImage (-12, (int[]){71, 0, 0, 0},
					screen, 190, 0, 0, 48, 62); break;
		}

		/*** kid colors button ***/
		switch (iColorsOn)
		{
			case 0: /*** off ***/
				ShowImage (-12, (int[]){75, 0, 0, 0},
					screen, 201, 0, 0, 48, 62); break;
			case 1: /*** on ***/
				ShowImage (-12, (int[]){76, 0, 0, 0},
					screen, 201, 0, 0, 48, 62); break;
		}
	}
	if (iEditPoP == 2)
	{
		switch (iGuardsOn)
		{
			case 0: /*** off ***/
				ShowImage (-12, (int[]){28, 0, 0, 0}, screen, 97, 0, 0, 98, 62); break;
			case 1: /*** on ***/
				ShowImage (-12, (int[]){29, 0, 0, 0}, screen, 97, 0, 0, 98, 62); break;
		}

		switch (iMusicOn)
		{
			case 0: /*** off ***/
				ShowImage (-12, (int[]){39, 0, 0, 0},
					screen, 119, 0, 0, 14, 24); break;
			case 1: /*** on ***/
				ShowImage (-12, (int[]){40, 0, 0, 0},
					screen, 119, 0, 0, 14, 24); break;
		}
	}
	if (iEditPoP == 1)
	{
		DisableSome();
	}
	if (iEditPoP == 2)
	{
		/*** In these levels, the prince always starts at a specific location. ***/
		if (((luLevelNr == 7) || (luLevelNr == 21)) &&
			((iCurRoom != 32) || (iLocation != 25)))
		{ /*** prince warning ***/
			ShowImage (-12, (int[]){46, 0, 0, 0}, screen, 123, 0, 0, 52, 66);
		}
	}
	if (iEditPoP == 3)
	{
		/*** In this level, the prince always starts at a specific location. ***/
		if (luLevelNr == 21)
		{ /*** prince warning ***/
			ShowImage (-12, (int[]){46, 0, 0, 0}, screen, 194, 0, 0, 52, 66);
		}

		/*** red prince ***/
		if ((luLevelNr >= 10) && (luLevelNr <= 12))
		{
			ShowImage (-12, (int[]){79, 0, 0, 0}, screen, 208, 0, 0, 48, 62);
		}
	}
	/*** old tile ***/
	ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 82, 0, 0, 52, 66);
	switch (iCustomOn)
	{
		case 0:
			if (iIsCustom == 1)
				ShowImage (-12, (int[]){13, 0, 0, 0}, screen, 88, 0, 0, 36, 68);
			if (iIsCustom == 0)
				ShowImage (-12, (int[]){14, 0, 0, 0}, screen, 88, 0, 0, 36, 68);
			break;
		case 1:
			if (iIsCustom == 1)
				ShowImage (-12, (int[]){15, 0, 0, 0}, screen, 88, 0, 0, 36, 68);
			if (iIsCustom == 0)
				ShowImage (-12, (int[]){16, 0, 0, 0}, screen, 88, 0, 0, 36, 68);
			break;
	}
	if (iEditPoP == 1)
	{
		for (iLoopPlayer = 1; iLoopPlayer <= 8; iLoopPlayer++)
		{
			if ((iCurRoom == arKidRoom[iLoopPlayer]) &&
				(iLocation == arKidPos[iLoopPlayer]))
			{
				ShowImageBasic (imgkidbb, 352, 386, "imgkidbb",
					ascreen, iScale, 1);
			}
		}
	} else {
		if ((iCurRoom == arKidRoom[1]) && (iLocation == arKidPos[1]))
		{
			switch (arKidDir[1])
			{
				case 0: ShowImage (-12, (int[]){10, 0, 0, 0},
					screen, 57, 0, 0, 27, 66); break;
				case 255: ShowImage (-12, (int[]){10, 0, 0, 0},
					screen, 58, 0, 0, 27, 66); break;
			}
		}
	}

	/* PoP1, if the current location has a guard, then add a green border
	 * around its image here. Also, set iGuardSkill to the skill of the guard.
	 */
	if ((iEditPoP == 1) && (iLocation == sGuardLocations[iCurRoom - 1] + 1))
	{
		iGuardSkill = sGuardSkills[iCurRoom - 1];
		switch (iCurGuard)
		{
			case 2: /*** skeleton ***/
				if (sGuardDirections[iCurRoom - 1] == 0)
					ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 73, 0, 0, 52, 66);
				if (sGuardDirections[iCurRoom - 1] == 255)
					ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 74, 0, 0, 52, 66);
				break;
			case 1: /*** fat ***/
				if (sGuardDirections[iCurRoom - 1] == 0)
					ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 75, 0, 0, 52, 66);
				if (sGuardDirections[iCurRoom - 1] == 255)
					ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 76, 0, 0, 52, 66);
				break;
			case 3: /*** jaffar ***/
				if (sGuardDirections[iCurRoom - 1] == 0)
					ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 77, 0, 0, 27, 66);
				if (sGuardDirections[iCurRoom - 1] == 255)
					ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 78, 0, 0, 27, 66);
				break;
			case 4: /*** shadow ***/
				if (sGuardDirections[iCurRoom - 1] == 0)
					ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 79, 0, 0, 52, 66);
				if (sGuardDirections[iCurRoom - 1] == 255)
					ShowImage (-12, (int[]){11, 0, 0, 0}, screen, 80, 0, 0, 52, 66);
				break;
			case 0: /*** regular ***/
				switch (sGuardColors[iCurRoom - 1] - 1)
				{
					case 0:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 59, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 60, 0, 0, 27, 66);
						break;
					case 1:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 61, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 62, 0, 0, 27, 66);
						break;
					case 2:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 63, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 64, 0, 0, 27, 66);
						break;
					case 3:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 65, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 66, 0, 0, 27, 66);
						break;
					case 4:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 67, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 68, 0, 0, 27, 66);
						break;
					case 5:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 69, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 70, 0, 0, 27, 66);
						break;
					case 6:
						if (sGuardDirections[iCurRoom - 1] == 0)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 71, 0, 0, 27, 66);
						if (sGuardDirections[iCurRoom - 1] == 255)
							ShowImage (-12, (int[]){10, 0, 0, 0}, screen, 72, 0, 0, 27, 66);
						break;
					default:
						/*** Do not show a small border. ***/
						if (iDebug == 1)
						{
							printf ("[ INFO ] Strange guard color: %i (jaffar, shadow, "
								"fat, skeleton?)\n", sGuardColors[iCurRoom - 1] - 1);
						}
						break;
				}
				break;
		}
	}
	/* PoP1 for SNES, if the current location has a guard, then add a green
	 * border around its image here. Also, set iGuardSkill to the skill of
	 * the guard.
	 */
	if ((iEditPoP == 3) && (iLocation == sGuardLocations[iCurRoom - 1] + 1))
	{
		iGuardSkill = sGuardSkills[iCurRoom - 1];
		switch (sGuardTypes[iCurRoom - 1])
		{
			case 0x02: iGuardL = 148; iGuardR = 149; break; /*** dead pink ***/
			case 0x03: iGuardL = 150; iGuardR = 151; break; /*** silver s ***/
			case 0x04: iGuardL = 152; iGuardR = 153; break; /*** bronze s ***/
			case 0x05: iGuardL = 154; iGuardR = 155; break; /*** golden s ***/
			case 0x06: iGuardL = 156; iGuardR = 157; break; /*** female ***/
			case 0x07: iGuardL = 158; iGuardR = 159; break; /*** fat ***/
			case 0x08: iGuardL = 160; iGuardR = 161; break; /*** shadow ***/
			case 0x09: iGuardL = 162; iGuardR = 163; break; /*** green g ***/
			case 0x0a: iGuardL = 164; iGuardR = 165; break; /*** greenish ***/
			case 0x0b: iGuardL = 166; iGuardR = 167; break; /*** blue g ***/
			case 0x0c: iGuardL = 168; iGuardR = 169; break; /*** red g ***/
			case 0x0d: iGuardL = 170; iGuardR = 171; break; /*** purple g ***/
			case 0x0e: iGuardL = 172; iGuardR = 173; break; /*** blue faced ***/
			case 0x0f: iGuardL = 174; iGuardR = 175; break; /*** red k ***/
			case 0x10: iGuardL = 176; iGuardR = 177; break; /*** blue k ***/
			case 0x11: iGuardL = 178; iGuardR = 179; break; /*** sinbad k ***/
			case 0x12: iGuardL = 180; iGuardR = 181; break; /*** jaffar ***/
			case 0x13: iGuardL = 182; iGuardR = 183; break; /*** dead white ***/
			default: iGuardL = 0; iGuardR = 0; break;
		}
		if ((iGuardL != 0) && (iGuardR != 0))
		{
			if (sGuardDirections[iCurRoom - 1] == 1)
				ShowImage (-12, (int[]){10, 0, 0, 0}, screen, iGuardL, 0, 0, 27, 66);
			if (sGuardDirections[iCurRoom - 1] == 0)
				ShowImage (-12, (int[]){10, 0, 0, 0}, screen, iGuardR, 0, 0, 27, 66);
		} else {
			printf ("[ WARN ] Strange guard type \"%i\"!\n",
				sGuardTypes[iCurRoom - 1]);
		}
	}
	/*** PoP1, guard skill ***/
	if (iEditPoP == 1)
		{ ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 81, 0, 0, 14, 14); }
	/*** PoP1 for SNES, guard skill ***/
	if (iEditPoP == 3)
	{
		/*** Red if the number is unused in the original game. ***/
		if (((iGuardSkill >= 1) && (iGuardSkill <= 11)) ||
			((iGuardSkill >= 13) && (iGuardSkill <= 15)))
		{ skcolor = color_bl; } else { skcolor = color_red; }

		CenterNumber (screen, iGuardSkill, 399, 424, skcolor, color_wh, 0);
	}

	/*** bright green border ***/
	if (iOnTile != 0)
		{ ShowImage (-12, (int[]){4, 0, 0, 0}, screen, 48, 0, 0, 52, 66); }

	/*** show event number ***/
	if (iEditPoP == 1)
	{
		CenterNumber (screen, iChangeEvent + 1, 562, 424, color_bl, color_wh, 0);
	} else {
		CenterNumber (screen, iChangeEvent + 1, 549, 424, color_bl, color_wh, 0);
	}

	if (iEditPoP == 2)
	{
		/*** jumps ***/
		ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 125, 0, 0, 14, 14);

		/*** frame ***/
		if (iChangeFrame != 0)
		{
			CenterNumber (screen, iChangeFrame, 576, 306, color_red, color_wh, 0);
		} else {
			CenterNumber (screen, iChangeFrame, 576, 306, color_bl, color_wh, 0);
		}

		/*** percent open ***/
		CenterNumber (screen, iChangePercent, 549, 364, color_bl, color_wh, 0);

		/*** alt wall ***/
		if (cCurType != 'o')
		{
			ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 130, 0, 0, 14, 14);
		}

		if (cCurType == 'c')
		{
			/*** stal ***/
			ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 131, 0, 0, 14, 14);
			/*** bot ***/
			ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 132, 0, 0, 14, 14);
		}

		if (cCurType == 'r')
		{
			/*** sym ***/
			ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 133, 0, 0, 14, 14);
			/*** crk ***/
			ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 134, 0, 0, 14, 14);
		}
	}

	if (iEditPoP == 3)
	{
		/*** percent open ***/
		CenterNumber (screen, iChangePercent, 399, 360, color_bl, color_wh, 0);

		/*** stuck tile ***/
		ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 188, 0, 0, 14, 14);

		/* This needs to happen after the old tile is shown, because that
		 * function also sets the teleport marker.
		 */
		if (cCurType != 'g')
		{
			/*** no teleport marker ***/
			ShowImage (-9, (int[]){20, 0, 0, 0}, ascreen, 197, 0, 0, 148, 62);
		} else {
			/*** teleport marker ***/
			ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 198, 0, 0, 14, 14);
		}
	}

	/*** distort ***/
	iDistort = 0;
	if (cCurType == 'd')
	{
		if ((iOnTile == 48) || (iOnTile == 64) || (iOnTile == 65) ||
			(iOnTile == 67) || (iOnTile == 68) || (iOnTile == 69) || (iOnTile == 70))
			{ iDistort = 1; }
	}
	if (cCurType == 'p')
	{
		if (iOnTile == 62) { iDistort = 1; }
	}
	if (cCurType == 'o')
	{
		if ((iOnTile == 25) || (iOnTile == 26) || (iOnTile == 31) ||
			(iOnTile == 32) || (iOnTile == 36) || (iOnTile == 38) ||
			(iOnTile == 39) || (iOnTile == 50) || (iOnTile == 51) ||
			(iOnTile == 52) || (iOnTile == 53) || (iOnTile == 54) ||
			(iOnTile == 55) || (iOnTile == 57) || (iOnTile == 58) ||
			(iOnTile == 60) || (iOnTile == 66) || (iOnTile == 87) ||
			(iOnTile == 88))
			{ iDistort = 1; }
	}
	if (cCurType == 'c')
	{
		if ((iOnTile == 36) || (iOnTile == 51) || (iOnTile == 58))
			{ iDistort = 1; }
	}
	if (iDistort == 1)
	{
		ShowImage (-12, (int[]){56, 0, 0, 0}, screen, 137, 0, 0, 648, 32);
	}

	/*** tooltip ***/
	iTooltip = 0;
	if (iEditPoP == 3)
	{
		if ((iOnTile == 24) || (iOnTile == 31) ||
			(iOnTile == 39) || (iOnTile == 45)) { iTooltip = 1; }
	}
	if (iTooltip == 1)
	{
		ShowImage (-12, (int[]){80, 0, 0, 0}, screen, 137,
			0, 32 - iTooltipHeight, 648, iTooltipHeight);
		if (iTooltipHeight == 32)
		{
			switch (iOnTile)
			{
				case 24:
					snprintf (sText, MAX_TEXT, "%s", "Entering triggers its N-W tile,"
						" exiting N. Don't place right of gate/wall."); break;
				case 31:
					snprintf (sText, MAX_TEXT, "%s", "Kills the prince if he falls"
						" on it from any height."); break;
				case 39:
					snprintf (sText, MAX_TEXT, "%s", "If a silver or bronze skeleton"
						" falls into this room, it will re-appear here."); break;
				case 45:
					snprintf (sText, MAX_TEXT, "%s", "The target destination can be"
						" changed on the EXE screen."); break;
			}
			DisplayTextLine (39, 11, sText, font1, color_bl, color_tooltip, 0);
		}
	}

	/*** skill tooltip ***/
	if (iEditPoP == 3)
	{
		if (iSkillTooltip == 1)
			{ ShowImage (-12, (int[]){77, 0, 0, 0}, screen, 204, 0, 0, 146, 30); }
	}

	/*** jaffar tooltip ***/
	if (cCurType == 'j')
	{
		if (iJaffarTooltip == 1)
			{ ShowImage (-18, (int[]){3, 0, 0, 0}, screen, 213, 0, 0, 656, 196); }
	}

	if (iEditPoP == 1)
	{
		if (iEventHover == 1)
			{ ShowImageBasic (imgeventh, 502, 66, "imgeventh", ascreen, iScale, 1); }
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void ShowChangeCustom (SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Rect remove;

	ShowImage (-12, (int[]){17, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	/*** custom snes ***/
	if (iEditPoP == 3)
	{
		ShowImage (-18, (int[]){1, 0, 0, 0}, ascreen, 147, 0, 0, 251, 133);
	}

	switch (iCloseCustomOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){2, 0, 0, 0}, screen, 47, 0, 0, 36, 387); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){3, 0, 0, 0}, screen, 47, 0, 0, 36, 387); break;
	}
	switch (iCustomUseOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){18, 0, 0, 0}, screen, 88, 0, 0, 36, 68); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){19, 0, 0, 0}, screen, 88, 0, 0, 36, 68); break;
	}

	if (iEditPoP != 3)
	{
		/*** foreground random ***/
		ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 89, 0, 0, 14, 14);
		/*** foreground mod ***/
		ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 90, 0, 0, 14, 14);
	}

	/*** foreground code and modifiers ***/
	if (iEditPoP != 3)
	{
		CenterNumber (screen, iChangeFore, 177, 109, color_wh, color_bl, 0);
	} else {
		/*** fore, lower left ***/
		CenterNumber (screen, iChangeBlock[1], 60, 109, color_wh, color_bl, 1);
		/*** back, upper left ***/
		CenterNumber (screen, iChangeBlock[2], 60, 57, color_wh, color_bl, 1);
		/*** object, upper right ***/
		CenterNumber (screen, iChangeBlock[3], 177, 57, color_wh, color_bl, 1);
		/*** attributes, lower right ***/
		ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 189, 0, 0, 14, 14);
	}
	if (iEditPoP != 3)
	{
		CenterNumber (screen, iChangeMod[1], 437, 109, color_wh, color_bl, 0);
	} else {
		CenterNumber (screen, iChangeMod[1], 437, 109, color_wh, color_bl, 1);
	}
	if (iEditPoP == 2)
	{
		CenterNumber (screen, iChangeMod[2], 549, 22, color_wh, color_bl, 0);
		CenterNumber (screen, iChangeMod[3], 549, 45, color_wh, color_bl, 0);
		CenterNumber (screen, iChangeMod[4], 549, 68, color_wh, color_bl, 0);
	}
	if (iEditPoP != 1)
	{
		/*** remove PoP1 suggestion ***/
		remove.x = 276 * iScale; remove.y = 287 * iScale;
		remove.w = 319 * iScale; remove.h = 33 * iScale;
		SDL_SetRenderDrawColor (screen, 0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE);
		SDL_RenderFillRect (screen, &remove);
	}
	if (iEditPoP != 2)
	{
		/*** remove PoP2 modifiers ***/
		remove.x = 517 * iScale; remove.y = 18 * iScale;
		remove.w = 121 * iScale; remove.h = 74 * iScale;
		SDL_SetRenderDrawColor (screen, 0x00, 0x00, 0x00, SDL_ALPHA_OPAQUE);
		SDL_RenderFillRect (screen, &remove);
	}

	/*** native ***/
	if (iEditPoP == 1)
	{
		if (iUsesNative == 0)
		{
			ShowImage (-3, (int[]){0, 0, 0, 0}, screen, 214, 0, 0, 106, 133);
			/*** Not found ***/
			ShowImage (-3, (int[]){3, 1, 0, 0}, screen, 215, 0, 0, 102, 15);
		} else {
			switch (iNativeOn)
			{
				case 0: /*** off ***/
					ShowImage (-3, (int[]){1, 0, 0, 0},
						screen, 214, 0, 0, 106, 133);
					if ((iUsesNative == 1) || (iUsesNative == 3) ||
						(iUsesNative == 5) || (iUsesNative == 9))
					{
						/*** Linux ELF ***/
						ShowImage (-3, (int[]){3, 2, 0, 0}, screen, 215, 0, 0, 102, 15);
					}
					if ((iUsesNative == 2) || (iUsesNative == 3))
					{
						/*** MS Windows: i386 32-bit ***/
						ShowImage (-3, (int[]){3, 3, 0, 0}, screen, 215, 0, 0, 102, 15);
					}
					if ((iUsesNative == 4) || (iUsesNative == 5))
					{
						/*** MS Windows: AMD64 64-bit ***/
						ShowImage (-3, (int[]){3, 4, 0, 0}, screen, 215, 0, 0, 102, 15);
					}
					if ((iUsesNative == 8) || (iUsesNative == 9))
					{
						/*** MS Windows: Other ***/
						ShowImage (-3, (int[]){3, 5, 0, 0}, screen, 215, 0, 0, 102, 15);
					}
					break;
				case 1: /*** on ***/
					ShowImage (-3, (int[]){2, 0, 0, 0},
						screen, 214, 0, 0, 106, 133); break;
			}
		}
	}

	/*** current custom ***/
	ShowCurrentCustom (screen);

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void ShowChangeGuards (SDL_Renderer *screen)
/*****************************************************************************/
{
	ShowImage (-12, (int[]){30, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	switch (iCloseGuardsOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){31, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){32, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
	}

	/*****************/
	/* Static Guards */
	/*****************/

	/*** guards in room ***/
	ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 98, 0, 0, 14, 14);
	/*** rows ***/
	ShowImage (-12, (int[]){33, 0, 0, 0}, screen, 100, 0, 0, 35, 8);
	ShowImage (-12, (int[]){33, 0, 0, 0}, screen, 101, 0, 0, 35, 8);
	ShowImage (-12, (int[]){33, 0, 0, 0}, screen, 102, 0, 0, 35, 8);
	ShowImage (-12, (int[]){33, 0, 0, 0}, screen, 103, 0, 0, 35, 8);
	ShowImage (-12, (int[]){33, 0, 0, 0}, screen, 104, 0, 0, 35, 8);
	/*** skills ***/
	if (iStaticGuards_5_Skills[iCurRoom - 1][0] > 11)
	{
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][0],
			318, 56, color_red, color_bl, 0);
	} else {
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][0],
			318, 56, color_wh, color_bl, 0);
	}
	if (iStaticGuards_5_Skills[iCurRoom - 1][1] > 11)
	{
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][1],
			436, 56, color_red, color_bl, 0);
	} else {
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][1],
			436, 56, color_wh, color_bl, 0);
	}
	if (iStaticGuards_5_Skills[iCurRoom - 1][2] > 11)
	{
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][2],
			554, 56, color_red, color_bl, 0);
	} else {
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][2],
			554, 56, color_wh, color_bl, 0);
	}
	if (iStaticGuards_5_Skills[iCurRoom - 1][3] > 11)
	{
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][3],
			318, 197, color_red, color_bl, 0);
	} else {
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][3],
			318, 197, color_wh, color_bl, 0);
	}
	if (iStaticGuards_5_Skills[iCurRoom - 1][4] > 11)
	{
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][4],
			436, 197, color_red, color_bl, 0);
	} else {
		CenterNumber (screen, iStaticGuards_5_Skills[iCurRoom - 1][4],
			436, 197, color_wh, color_bl, 0);
	}
	/*** hit points, static ***/
	CenterNumber (screen, iStaticGuards_17_Hitpoints[iCurRoom - 1][0],
		318, 94, color_wh, color_bl, 0);
	CenterNumber (screen, iStaticGuards_17_Hitpoints[iCurRoom - 1][1],
		436, 94, color_wh, color_bl, 0);
	CenterNumber (screen, iStaticGuards_17_Hitpoints[iCurRoom - 1][2],
		554, 94, color_wh, color_bl, 0);
	CenterNumber (screen, iStaticGuards_17_Hitpoints[iCurRoom - 1][3],
		318, 235, color_wh, color_bl, 0);
	CenterNumber (screen, iStaticGuards_17_Hitpoints[iCurRoom - 1][4],
		436, 235, color_wh, color_bl, 0);
	/*** X-coordinate ***/
	CenterNumber (screen, (int)IntsToHexToSSLittleEndian
		(iStaticGuards_3_Offsets2[iCurRoom - 1][0],
		iStaticGuards_2_Offsets1[iCurRoom - 1][0]),
		318, 132, color_wh, color_bl, 0);
	CenterNumber (screen, (int)IntsToHexToSSLittleEndian
		(iStaticGuards_3_Offsets2[iCurRoom - 1][1],
		iStaticGuards_2_Offsets1[iCurRoom - 1][1]),
		436, 132, color_wh, color_bl, 0);
	CenterNumber (screen, (int)IntsToHexToSSLittleEndian
		(iStaticGuards_3_Offsets2[iCurRoom - 1][2],
		iStaticGuards_2_Offsets1[iCurRoom - 1][2]),
		554, 132, color_wh, color_bl, 0);
	CenterNumber (screen, (int)IntsToHexToSSLittleEndian
		(iStaticGuards_3_Offsets2[iCurRoom - 1][3],
		iStaticGuards_2_Offsets1[iCurRoom - 1][3]),
		318, 273, color_wh, color_bl, 0);
	CenterNumber (screen, (int)IntsToHexToSSLittleEndian
		(iStaticGuards_3_Offsets2[iCurRoom - 1][4],
		iStaticGuards_2_Offsets1[iCurRoom - 1][4]),
		436, 273, color_wh, color_bl, 0);
	/*** checkboxes ***/
	ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 105, 0, 0, 14, 14);
	ShowImage (-10, (int[]){1, 1, 0, 0}, screen, 105, 0, 0, 14, 14);
	ShowImage (-10, (int[]){1, 2, 0, 0}, screen, 105, 0, 0, 14, 14);
	ShowImage (-10, (int[]){1, 3, 0, 0}, screen, 105, 0, 0, 14, 14);
	ShowImage (-10, (int[]){1, 4, 0, 0}, screen, 105, 0, 0, 14, 14);
	/*** selected ***/
	ShowImage (-12, (int[]){57, iEditGuardNr, 1, 0}, screen, 105, 0, 0, 16, 16);

	/******************/
	/* Dynamic Guards */
	/******************/

	/*** incoming sets ***/
	ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 99, 0, 0, 14, 14);
	/*** incoming skill ***/
	if ((iDynamicGuards_Skill[iCurRoom - 1] == 1) ||
		(iDynamicGuards_Skill[iCurRoom - 1] == 9) ||
		(iDynamicGuards_Skill[iCurRoom - 1] == 10) ||
		(iDynamicGuards_Skill[iCurRoom - 1] >= 12))
	{ /*** Unused in (the original) PoP2. ***/
		CenterNumber (screen, iDynamicGuards_Skill[iCurRoom - 1],
			559, 271, color_red, color_wh, 0);
	} else {
		CenterNumber (screen, iDynamicGuards_Skill[iCurRoom - 1],
			559, 271, color_bl, color_wh, 0);
	}
	/*** hit points, dynamic ***/
	CenterNumber (screen, iDynamicGuards_10_Hitpoints[iCurRoom - 1][0],
		398, 350, color_wh, color_bl, 0);
	CenterNumber (screen, iDynamicGuards_10_Hitpoints[iCurRoom - 1][1],
		569, 350, color_wh, color_bl, 0);
	/*** nr. of guards ***/
	CenterNumber (screen, iDynamicGuards_9_Amount[iCurRoom - 1][0],
		398, 372, color_wh, color_bl, 0);
	CenterNumber (screen, iDynamicGuards_9_Amount[iCurRoom - 1][1],
		569, 372, color_wh, color_bl, 0);
	/*** before spawn ***/
	CenterNumber (screen, iDynamicGuards_5_LatBefore[iCurRoom - 1][0],
		383, 394, color_wh, color_bl, 0);
	CenterNumber (screen, iDynamicGuards_5_LatBefore[iCurRoom - 1][1],
		554, 394, color_wh, color_bl, 0);
	/*** between spawns ***/
	CenterNumber (screen, iDynamicGuards_6_LatBetween[iCurRoom - 1][0],
		383, 416, color_wh, color_bl, 0);
	CenterNumber (screen, iDynamicGuards_6_LatBetween[iCurRoom - 1][1],
		554, 416, color_wh, color_bl, 0);
	/*** entry ***/
	ShowImage (-12, (int[]){34, 0, 0, 0}, screen, 106, 0, 0, 18, 8);
	ShowImage (-12, (int[]){34, 0, 0, 0}, screen, 107, 0, 0, 18, 8);
	/*** max alive ***/
	ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 108, 0, 0, 14, 14);
	ShowImage (-10, (int[]){1, 1, 0, 0}, screen, 108, 0, 0, 14, 14);
	/*** can jump ***/
	ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 109, 0, 0, 14, 14);
	ShowImage (-10, (int[]){1, 1, 0, 0}, screen, 109, 0, 0, 14, 14);
	/*** prince row ***/
	ShowImage (-12, (int[]){33, 0, 0, 0}, screen, 110, 0, 0, 35, 8);
	ShowImage (-12, (int[]){33, 1, 0, 0}, screen, 110, 0, 0, 35, 8);

	/************/
	/* Tooltips */
	/************/

	if (iGuardTooltip != 0)
	{
		ShowImage (-12, (int[]){38, iGuardTooltip - 1, 0, 0},
			screen, 115, 0, 0, 117, 99);
	}

	/************/
	/* Warnings */
	/************/

	/*** guard warning static ***/
	if (iEXEGuardTypePoP2 == 0x00)
	{
		ShowImage (-12, (int[]){52, 0, 0, 0}, screen, 124, 0, 0, 203, 373);
	}
	if (iEXEGuardTypePoP2 == 0xff)
	{
		ShowImage (-12, (int[]){48, 0, 0, 0}, screen, 124, 0, 0, 203, 373);
	}
	if (iEXEGuardTypePoP2 == 0x02)
	{
		ShowImage (-12, (int[]){49, 0, 0, 0}, screen, 124, 0, 0, 203, 373);
	}
	if (iEXEGuardTypePoP2 == 0x05)
	{
		ShowImage (-12, (int[]){50, 0, 0, 0}, screen, 124, 0, 0, 203, 373);
	}
	if (iEXEGuardTypePoP2 == 0x07)
	{
		ShowImage (-12, (int[]){51, 0, 0, 0}, screen, 124, 0, 0, 203, 373);
	}
	/*** guard warning dynamic ***/
	if ((iEXEGuardTypePoP2 == 0x05) || (iEXEGuardTypePoP2 == 0xff))
	{
		ShowImage (-12, (int[]){53, 0, 0, 0}, screen, 126, 0, 0, 347, 137);
	}

	/******************/
	/* Disable Guards */
	/******************/

	/*** disable static ***/
	if (iStaticGuards_Amount[iCurRoom - 1] < 1)
	{
		ShowImage (-12, (int[]){36, 0, 0, 0}, screen, 111, 0, 0, 43, 426);
		ShowImage (-12, (int[]){37, 0, 0, 0}, screen, 112, 0, 0, 119, 142);
	}
	if (iStaticGuards_Amount[iCurRoom - 1] < 2)
	{
		ShowImage (-12, (int[]){36, 1, 0, 0}, screen, 111, 0, 0, 43, 426);
		ShowImage (-12, (int[]){37, 1, 0, 0}, screen, 112, 0, 0, 119, 142);
	}
	if (iStaticGuards_Amount[iCurRoom - 1] < 3)
	{
		ShowImage (-12, (int[]){36, 2, 0, 0}, screen, 111, 0, 0, 43, 426);
		ShowImage (-12, (int[]){37, 2, 0, 0}, screen, 112, 0, 0, 119, 142);
	}
	if (iStaticGuards_Amount[iCurRoom - 1] < 4)
	{
		ShowImage (-12, (int[]){36, 3, 0, 0}, screen, 111, 0, 0, 43, 426);
		ShowImage (-12, (int[]){37, 3, 0, 0}, screen, 112, 0, 0, 119, 142);
	}
	if (iStaticGuards_Amount[iCurRoom - 1] < 5)
	{
		ShowImage (-12, (int[]){36, 4, 0, 0}, screen, 111, 0, 0, 43, 426);
		ShowImage (-12, (int[]){37, 4, 0, 0}, screen, 112, 0, 0, 119, 142);
	}

	/*** disable dynamic ***/
	if (iDynamicGuards_Sets[iCurRoom - 1] < 1)
		{ ShowImage (-12, (int[]){35, 0, 0, 0}, screen, 113, 0, 0, 172, 133); }
	if (iDynamicGuards_Sets[iCurRoom - 1] < 2)
		{ ShowImage (-12, (int[]){35, 0, 0, 0}, screen, 114, 0, 0, 172, 133); }

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void ShowChangeMusic (SDL_Renderer *screen)
/*****************************************************************************/
{
	int iTile;

	ShowImage (-12, (int[]){41, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	for (iTile = 0; iTile < 30; iTile++)
	{
		if (sMusic[((iCurRoom - 1) * 30) + iTile] == 1)
		{
			ShowImage (-10, (int[]){1, iTile, 0, 0}, screen, 120, 0, 0, 14, 14);
		}
		if (iEditNote == iTile)
		{
			ShowImage (-12, (int[]){57, iTile, 0, 0}, screen, 120, 0, 0, 16, 16);
		}
	}

	switch (iMAllOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){1, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){2, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMNoneOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){3, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){4, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMLeftOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){5, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){6, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMRightOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){7, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){8, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMTopOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){9, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){10, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMMiddleOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){11, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){12, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMBottomOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){13, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){14, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}
	switch (iMInvertOn)
	{
		case 0: /*** off ***/
			ShowImage (-17, (int[]){15, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
		case 1: /*** on ***/
			ShowImage (-17, (int[]){16, 0, 0, 0}, screen, 122, 0, 0, 71, 29); break;
	}

	switch (iCloseMusicOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){31, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){32, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void ShowChangeBackground (int iLocation, SDL_Renderer *screen)
/*****************************************************************************/
{
	char sText[MAX_TEXT + 2];
	int iBackRow, iBackColumn;
	int iX;
	int iWhat;
	int iTemp;

	if (cCurType == 'r')
		{ ShowImage (-12, (int[]){23, 0, 0, 0}, screen, 31, 0, 0, 692, 455); }
	if (cCurType == 't')
		{ ShowImage (-12, (int[]){25, 0, 0, 0}, screen, 31, 0, 0, 692, 455); }
	if (iEditPoP == 3)
	{
		ShowImage (-12, (int[]){68, 0, 0, 0}, screen, 31, 0, 0, 692, 455);
		ShowImage (-12, (int[]){69, 0, 0, 0}, screen, 184, 0, 0, 585, 419);

		/*** animated back ***/
		for (iTemp = 0; iTemp < 256; iTemp++)
		{
			if (arAnim[iTemp] != 0x00)
			{
				iWhat = iTemp;
				if (((iEXEType == 1) || (iEXEType == 2)) &&
					(cCurType == 'f') &&
					((iWhat >= 0x80) && (iWhat <= 0x97)))
				{
					/*** fawn cloud backgrounds for US and EU ***/
					iWhat-=0x55;
				} else if ((cCurType == 'u') &&
					((iWhat >= 0xf9) && (iWhat <= 0xfe))) {
					/*** umber bus error occurred ***/
					iWhat-=0xa5;
				}
				iWhat++;
				if (iWhat <= 120)
				{
					ShowImage (-12, (int[]){78, iWhat, arAnim[iTemp], 0},
						screen, 207, 0, 0, 30, 70);
				}
			}
		}
	}

	if ((cCurType == 'r') || (cCurType == 't'))
	{
		/*** sel back ***/
		ShowImage (-12, (int[]){54, 0,
			iModifierA[iCurRoom][iLocation - 1][3],
			iModifierA[iCurRoom][iLocation - 1][4]},
			screen, 129, 0, 0, 32, 63);

		/*** highlight back ***/
		ShowImage (-12, (int[]){55, 0, iMod3Hi, iMod4Hi},
			screen, 129, 0, 0, 32, 63);
	} else {
		/*** sel back ***/
		iWhat = iBackA[iCurRoom][iLocation - 1];
		if (BackOutOfBounds (iWhat) == 1) { iWhat = 0x00; /*** Black. ***/ }
		if (((iEXEType == 1) || (iEXEType == 2)) &&
			(cCurType == 'f') &&
			((iWhat >= 0x80) && (iWhat <= 0x97)))
		{
			/*** fawn cloud backgrounds for US and EU ***/
			iWhat-=0x55;
		} else if ((cCurType == 'u') &&
			((iWhat >= 0xf9) && (iWhat <= 0xfe))) {
			/*** umber bus error occurred ***/
			iWhat-=0xa5;
		}
		iWhat++;
		ShowImage (-12, (int[]){54, iWhat, 0, 0}, screen, 129, 0, 0, 24, 64);

		/*** highlight back ***/
		iWhat = iModHi;
		ShowImage (-12, (int[]){55, iWhat, 0, 0}, screen, 129, 0, 0, 24, 64);

		/*** preview ***/
		iWhat = iModHi - 1;
		if (((iEXEType == 1) || (iEXEType == 2)) &&
			(cCurType == 'f') &&
			((iModHi - 1 >= 0x2b) && (iModHi - 1 <= 0x42)))
		{
			/*** fawn cloud backgrounds for US and EU ***/
			iWhat+=0x55;
		} else if ((cCurType == 'u') &&
			((iModHi - 1 >= 0x54) && (iModHi - 1 <= 0x59))) {
			/*** umber bus error occurred ***/
			iWhat+=0xa5;
		}
		ShowBackground ((int[]){0, 0, iWhat, 0}, 102);

		/*** mouse/controller text ***/
		DisplayTextLine (35 + (iController * 13), 426,
			"single tile", font1, color_wh, color_g3, 0);
		DisplayTextLine (227 + (iController * 13), 426,
			"entire room", font1, color_wh, color_g3, 0);
		DisplayTextLine (419 + (iController * 13), 426,
			"entire level", font1, color_wh, color_g3, 0);

		/*** hex no. ***/
		iWhat = iModHi - 1;
		if (((iEXEType == 1) || (iEXEType == 2)) &&
			(cCurType == 'f') &&
			((iWhat >= 0x2b) && (iWhat <= 0x42)))
		{
			/*** fawn cloud backgrounds for US and EU ***/
			iWhat+=0x55;
		} else if ((cCurType == 'u') &&
			((iWhat >= 0x54) && (iWhat <= 0x59))) {
			/*** umber bus error occurred ***/
			iWhat+=0xa5;
		}
		snprintf (sText, MAX_TEXT, "%02x", iWhat);
		DisplayTextLine (608, 182, sText, font1, color_bl, color_gb, 0);

		/*** row and column ***/
		BackRowAndColumnSNES (&iBackRow, &iBackColumn);
		snprintf (sText, MAX_TEXT, "%i", iBackRow);
		if (iBackRow < 10) { iX = 613; } else { iX = 608; }
		DisplayTextLine (iX, 245, sText, font1, color_bl, color_gb, 0);
		snprintf (sText, MAX_TEXT, "%i", iBackColumn);
		if (iBackColumn < 10) { iX = 613; } else { iX = 608; }
		DisplayTextLine (iX, 308, sText, font1, color_bl, color_gb, 0);
	}

	switch (iCloseBackgroundOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){31, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){32, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void ShowPickTemplate (SDL_Renderer *screen)
/*****************************************************************************/
{
	ShowImage (-12, (int[]){72, 0, 0, 0}, screen, 31, 0, 0, 692, 455);
	ShowImage (-12, (int[]){73, 0, 0, 0}, screen, 191, 0, 0, 638, 340);

	/*** highlight ***/
	ShowImage (-12, (int[]){74, 0, 0, 0}, screen, 192, 0, 0, 218, 176);

	switch (iCloseTemplateOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){31, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){32, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void DisableSome (void)
/*****************************************************************************/
{
	if (iCurGuard != 0) /*** disable guards ***/
		{ ShowImage (-12, (int[]){9, 0, 0, 0}, ascreen, 56, 0, 0, 352, 66); }
	if (iCurGuard != 1) /*** disable fat guard ***/
		{ ShowImage (-12, (int[]){6, 0, 0, 0}, ascreen, 53, 0, 0, 102, 66); }
	if (iCurGuard != 2) /*** disable skeleton ***/
		{ ShowImage (-12, (int[]){5, 0, 0, 0}, ascreen, 52, 0, 0, 102, 66); }
	if (iCurGuard != 3) /*** disable jaffar ***/
		{ ShowImage (-12, (int[]){7, 0, 0, 0}, ascreen, 54, 0, 0, 52, 66); }
	if (iCurGuard != 4) /*** disable shadow ***/
		{ ShowImage (-12, (int[]){8, 0, 0, 0}, ascreen, 55, 0, 0, 102, 66); }
}
/*****************************************************************************/
int OnTile (void)
/*****************************************************************************/
{
	int iTempX;
	int iTempY;
	int iTempOn;
	int iLiving;

	/*** Take care of the special rows for the rooftops, desert and final. ***/
	if (cCurType == 'o')
	{
		/*** 1.5 row ***/
		if (InArea (154, 48, 154 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (17); }
		if (InArea (204, 48, 204 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (18); }
		if (InArea (254, 48, 254 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (19); }
		if (InArea (454, 48, 454 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (23); }
		if (InArea (504, 48, 504 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (24); }
		if (InArea (554, 48, 554 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (25); }
		if (InArea (604, 48, 604 + TILEWIDTH, 48 + TILEHEIGHT) == 1)
			{ return (26); }

		/*** 2.5 row ***/
		if (InArea (104, 122, 104 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (29); }
		if (InArea (154, 122, 154 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (30); }
		if (InArea (204, 122, 204 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (31); }
		if (InArea (254, 122, 254 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (32); }
		if (InArea (454, 122, 454 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (36); }
		if (InArea (504, 122, 504 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (37); }
		if (InArea (554, 122, 554 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (38); }
		if (InArea (604, 122, 604 + TILEWIDTH, 122 + TILEHEIGHT) == 1)
			{ return (39); }
	}

	/*** Regular large tiles. ***/
	for (iTempY = 0; iTempY < 7; iTempY++)
	{
		for (iTempX = 0; iTempX < 13; iTempX++)
		{
			if (InArea (4 + (iTempX * (TILEWIDTH + 2)),
				4 + (iTempY * (TILEHEIGHT + 2)),
				2 + ((iTempX + 1) * (TILEWIDTH + 2)),
				2 + ((iTempY + 1) * (TILEHEIGHT + 2))) == 1)
			{
				iTempOn = (iTempY * 13) + iTempX + 1;
				switch (cCurType)
				{
					case 'd':
					case 'p':
						if ((iTempOn >= 1) && (iTempOn <= 78)) { return (iTempOn); }
						break;
					case 'o':
						if ((iTempOn >= 40) && (iTempOn <= 62)) { return (iTempOn); }
						if ((iTempOn >= 66) && (iTempOn <= 75)) { return (iTempOn); }
						if ((iTempOn >= 79) && (iTempOn <= 83)) { return (iTempOn); }
						if ((iTempOn >= 87) && (iTempOn <= 88)) { return (iTempOn); }
						break;
					case 'c':
						if ((iTempOn >= 1) && (iTempOn <= 58)) { return (iTempOn); }
						break;
					case 'r':
						if ((iTempOn >= 1) && (iTempOn <= 55)) { return (iTempOn); }
						break;
					case 't':
						if ((iTempOn >= 1) && (iTempOn <= 26)) { return (iTempOn); }
						if ((iTempOn >= 32) && (iTempOn <= 39)) { return (iTempOn); }
						if ((iTempOn >= 45) && (iTempOn <= 52)) { return (iTempOn); }
						if (iTempOn == 58) { return (iTempOn); }
						break;
					default: /*** PoP1 for SNES ***/
						if ((iTempOn >= 1) && (iTempOn <= 48)) { return (iTempOn); }
						break;
				}
			}
		}
	}

	/*** PoP1, regular guards ***/
	if ((cCurType == 'd') || (cCurType == 'p'))
	{
		if (InArea (4 + (25 * 0), 388, 2 + (25 * 1), 450) == 1)
			{ return (92); }
		if (InArea (4 + (25 * 1), 388, 2 + (25 * 2), 450) == 1)
			{ return (93); }
		if (InArea (4 + (25 * 2), 388, 2 + (25 * 3), 450) == 1)
			{ return (94); }
		if (InArea (4 + (25 * 3), 388, 2 + (25 * 4), 450) == 1)
			{ return (95); }
		if (InArea (4 + (25 * 4), 388, 2 + (25 * 5), 450) == 1)
			{ return (96); }
		if (InArea (4 + (25 * 5), 388, 2 + (25 * 6), 450) == 1)
			{ return (97); }
		if (InArea (4 + (25 * 6), 388, 2 + (25 * 7), 450) == 1)
			{ return (98); }
		if (InArea (4 + (25 * 7), 388, 2 + (25 * 8), 450) == 1)
			{ return (99); }
		if (InArea (4 + (25 * 8), 388, 2 + (25 * 9), 450) == 1)
			{ return (100); }
		if (InArea (4 + (25 * 9), 388, 2 + (25 * 10), 450) == 1)
			{ return (101); }
		if (InArea (4 + (25 * 10), 388, 2 + (25 * 11), 450) == 1)
			{ return (102); }
		if (InArea (4 + (25 * 11), 388, 2 + (25 * 12), 450) == 1)
			{ return (103); }
		if (InArea (4 + (25 * 12), 388, 2 + (25 * 13), 450) == 1)
			{ return (104); }
		if (InArea (4 + (25 * 13), 388, 2 + (25 * 14), 450) == 1)
			{ return (105); }
	}

	/*** PoP2, prince ***/
	if (iEditPoP == 2)
	{
		/*** turned right ***/
		if (InArea (4 + (25 * 14), 388, 2 + (25 * 15), 450) == 1)
			{ return (106); }
		/*** turned left ***/
		if (InArea (4 + (25 * 15), 388, 2 + (25 * 16), 450) == 1)
			{ return (107); }
	}

	/*** PoP1, Jaffar ***/
	if ((cCurType == 'd') || (cCurType == 'p'))
	{
		/*** turned right ***/
		if (InArea (4 + (25 * 16), 388, 2 + (25 * 17), 450) == 1)
			{ return (108); }
		/*** turned left ***/
		if (InArea (4 + (25 * 17), 388, 2 + (25 * 18), 450) == 1)
			{ return (109); }
	}

	/*** PoP1 for SNES, living ***/
	if (iEditPoP == 3)
	{
		/*** top row ***/
		for (iLiving = 1; iLiving <= 26; iLiving++)
		{
			if (InArea (4 + (25 * (iLiving - 1)), 260, 2 + (25 * iLiving), 322) == 1)
				{ return (91 + iLiving); }
		}
		/*** bottom row ***/
		for (iLiving = 1; iLiving <= 12; iLiving++)
		{
			if (InArea (4 + (25 * (iLiving - 1)), 324, 2 + (25 * iLiving), 386) == 1)
				{ return (117 + iLiving); }
		}
	}

	return (0);
}
