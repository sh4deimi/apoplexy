/* Background, tile, and environment rendering. */
/*****************************************************************************/
int IntsToHexToSSLittleEndian (int iHexRight, int iHexLeft)
/*****************************************************************************/
{
	char sHex[MAX_HEX];
	int iValue;

	snprintf (sHex, MAX_HEX, "%02x%02x", iHexRight, iHexLeft);
	iValue = strtol (sHex, NULL, 16);
	if (iValue <= 32767)
	{
		return (iValue);
	} else {
		return ((65535 - iValue + 1) * -1);
	}
}
/*****************************************************************************/
void SSLittleEndianToHexToInts (int iValue, int *iHexRight, int *iHexLeft)
/*****************************************************************************/
{
	char sHex[MAX_HEX];
	char sHexRight[MAX_HEX];
	char sHexLeft[MAX_HEX];

	snprintf (sHex, MAX_HEX, "%04x", iValue);
	snprintf (sHexRight, MAX_HEX, "%c%c", sHex[0], sHex[1]);
	snprintf (sHexLeft, MAX_HEX, "%c%c", sHex[2], sHex[3]);
	*iHexLeft = (int)strtol(sHexLeft, NULL, 16);
	*iHexRight = (int)strtol(sHexRight, NULL, 16);
}
/*****************************************************************************/
int PlusMinus (int *iWhat, int iX, int iY,
	int iMin, int iMax, int iChange, int iAddChanged)
/*****************************************************************************/
{
	if ((InArea (iX, iY, iX + 13, iY + 20) == 1) &&
		(((iChange < 0) && (*iWhat > iMin)) ||
		((iChange > 0) && (*iWhat < iMax))))
	{
		*iWhat = *iWhat + iChange;
		if ((iChange < 0) && (*iWhat < iMin)) { *iWhat = iMin; }
		if ((iChange > 0) && (*iWhat > iMax)) { *iWhat = iMax; }
		if (iAddChanged == 1) { iChanged++; }
		PlaySound ("wav/plus_minus.wav");
		return (1);
	} else { return (0); }
}
/*****************************************************************************/
int WhichStaticGuard (int iGuardNr)
/*****************************************************************************/
{
	int iAct1, iAct2;

	switch (iStaticGuards_16_Type[iCurRoom - 1][iGuardNr])
	{
		case 0:
			switch (iStaticGuards_10_Colors[iCurRoom - 1][iGuardNr])
			{
				/*** Case 0 is only used for some skeletons in level 4. ***/
				case 1: return (1); break; /*** black guard ***/
				case 2: return (2); break; /*** blue guard ***/
				case 3: return (3); break; /*** red guard ***/
				default: return (1); break; /*** As a fallback. ***/
			}
			break;
		case 2:
			iAct1 = iStaticGuards_18_SkelAct1[iCurRoom - 1][iGuardNr];
			iAct2 = iStaticGuards_19_SkelAct2[iCurRoom - 1][iGuardNr];
			if ((iAct1 == 0) && (iAct2 == 0))
			{
				return (4); /*** skeleton wakes up; wobbly if jump ***/
			}
			if ((iAct1 == 1) && (iAct2 == 0))
			{
				return (5); /*** skeleton already awake ***/
			}
			if ((iAct1 == 255) && (iAct2 == 255))
			{
				return (6); /*** skeleton only sleeps ***/
			}
			if (((iAct1 == 255) && (iAct2 == 0)) ||
				((iAct1 == 0) && (iAct2 == 255)) ||
				((iAct1 == 1) && (iAct2 == 255)))
			{
				return (7); /*** skeleton wakes up; NOT wobbly if jump ***/
			}
			break;
		case 5: return (8); break; /*** head, long hair ***/
		case 6: return (9); break; /*** head, short hair ***/
		case 8: return (10); break; /*** snake ***/
		case 7: return (11); break; /*** birdman ***/
		case 1: return (12); break; /*** sword ***/
		case 3: return (13); break; /*** fake prince ***/
		default:
			if (iDebug == 1)
			{
				printf ("[ INFO ] Unknown guard type: %i\n",
					iStaticGuards_16_Type[iCurRoom - 1][iGuardNr]);
			}
			return (-1);
			break;
	}
	return (-1);
}
/*****************************************************************************/
void Backgrounds (void)
/*****************************************************************************/
{
	int iModifier[4 + 2];
	int iTemp;
	int iLoc;

	/*** left of this room ***/
	if ((iRoomConnections[iCurRoom][1] != 0) && (iEditPoP != 3))
	{
		if (iEditPoP != 3)
		{
			iModifier[0] = iModifierA[iRoomConnections[iCurRoom][1]][9][1];
			iModifier[1] = iModifierA[iRoomConnections[iCurRoom][1]][9][2];
			iModifier[2] = iModifierA[iRoomConnections[iCurRoom][1]][9][3];
			iModifier[3] = iModifierA[iRoomConnections[iCurRoom][1]][9][4];
			ShowBackground ((int[]){iModifier[0], iModifier[1],
				iModifier[2], iModifier[3]}, -1);
			iModifier[0] = iModifierA[iRoomConnections[iCurRoom][1]][19][1];
			iModifier[1] = iModifierA[iRoomConnections[iCurRoom][1]][19][2];
			iModifier[2] = iModifierA[iRoomConnections[iCurRoom][1]][19][3];
			iModifier[3] = iModifierA[iRoomConnections[iCurRoom][1]][19][4];
			ShowBackground ((int[]){iModifier[0], iModifier[1],
				iModifier[2], iModifier[3]}, -2);
			iModifier[0] = iModifierA[iRoomConnections[iCurRoom][1]][29][1];
			iModifier[1] = iModifierA[iRoomConnections[iCurRoom][1]][29][2];
			iModifier[2] = iModifierA[iRoomConnections[iCurRoom][1]][29][3];
			iModifier[3] = iModifierA[iRoomConnections[iCurRoom][1]][29][4];
			ShowBackground ((int[]){iModifier[0], iModifier[1],
				iModifier[2], iModifier[3]}, -3);
		} else {
			/*** Currently, the program never reaches this (see above). ***/
			iModifier[2] = iBackA[iRoomConnections[iCurRoom][1]][9];
			ShowBackground ((int[]){0, 0, iModifier[2], 0}, -1);
			iModifier[2] = iBackA[iRoomConnections[iCurRoom][1]][19];
			ShowBackground ((int[]){0, 0, iModifier[2], 0}, -2);
			iModifier[2] = iBackA[iRoomConnections[iCurRoom][1]][29];
			ShowBackground ((int[]){0, 0, iModifier[2], 0}, -3);
		}
	}

	/*** inside this room ***/
	for (iTemp = 1; iTemp <= 30; iTemp++)
	{
		iLoc = 0; /*** To prevent warnings. ***/
		if ((iTemp >= 1) && (iTemp <= 10)) { iLoc = 20 + iTemp; }
		if ((iTemp >= 11) && (iTemp <= 20)) { iLoc = iTemp; }
		if ((iTemp >= 21) && (iTemp <= 30)) { iLoc = -20 + iTemp; }

		if (iEditPoP != 3)
		{
			iModifier[0] = iModifierA[iCurRoom][iLoc - 1][1];
			iModifier[1] = iModifierA[iCurRoom][iLoc - 1][2];
			iModifier[2] = iModifierA[iCurRoom][iLoc - 1][3];
			iModifier[3] = iModifierA[iCurRoom][iLoc - 1][4];
			ShowBackground ((int[]){iModifier[0], iModifier[1],
				iModifier[2], iModifier[3]}, iLoc);
		} else {
			iModifier[2] = iBackA[iCurRoom][iLoc - 1];
			ShowBackground ((int[]){0, 0, iModifier[2], 0}, iLoc);
		}
	}

	/*** under this room ***/
	if ((iRoomConnections[iCurRoom][4] != 0) && (iEditPoP != 3))
	{
		for (iTemp = 1; iTemp <= 10; iTemp++)
		{
			if (iEditPoP != 3)
			{
				iModifier[0] = iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][1];
				iModifier[1] = iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][2];
				iModifier[2] = iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][3];
				iModifier[3] = iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][4];
				ShowBackground ((int[]){iModifier[0], iModifier[1],
					iModifier[2], iModifier[3]}, -4 - iTemp);
			} else {
				/*** Currently, the program never reaches this (see above). ***/
				iModifier[2] = iBackA[iRoomConnections[iCurRoom][4]][iTemp - 1];
				ShowBackground ((int[]){0, 0, iModifier[2], 0}, -4 - iTemp);
			}
		}
	}

	/*** selected ***/
	if (iEditPoP == 3)
	{
		ShowImage (-18, (int[]){0, 0, 0, 0}, ascreen, iSelected, 0, 0, 50, 130);
	}
}
/*****************************************************************************/
void ShowBackground (int iModifier[], int iLoc)
/*****************************************************************************/
{
	SDL_Rect dest;
	SDL_Rect loc;
	int iToSwitch;
	char sText[MAX_TEXT + 2];
	int iShow;

	if (((iLoc >= -14) && (iLoc <= -1)) ||
		((iLoc >= 1) && (iLoc <= 30)))
	{
		GetHorVer (iLoc, &dest.x, &dest.y);
	} else switch (iLoc) {
		case 100: /*** change custom ***/
			if (iEditPoP != 3)
			{
				dest.x = 127; dest.y = 242;
			} else {
				dest.x = 88; dest.y = 254;
			}
			break;
		case 101: /*** events screen ***/
			if (iEditPoP != 3)
			{
				dest.x = 128; dest.y = 147;
			} else {
				dest.x = 89; dest.y = 159;
			}
			break;
		case 102: /*** PoP1 for SNES backgrounds screen ***/
			dest.x = 594; dest.y = 14;
			break;
	}

	if (iEditPoP != 3)
	{
		switch (iModifier[3])
		{
			case 0: case 4: case 8: loc.x = 0; break;
			case 1: case 5: case 9: loc.x = 64; break;
			case 2: case 6: case 10: loc.x = 128; break;
			case 3: case 7: case 11: loc.x = 192; break;
		}
		iToSwitch = 0; /*** To prevent warnings. ***/
		if (cCurType == 'r') { iToSwitch = iRuinsBHeight[iModifier[2]]; }
		if (cCurType == 't') { iToSwitch = iTempleBHeight[iModifier[2]]; }
		switch (iModifier[3])
		{
			case 0: case 1: case 2: case 3:
				switch (iToSwitch)
				{
					case 1: loc.y = 0; break;
					case 2: loc.y = 126; break;
					case 3: loc.y = 252; break;
				}
				break;
			case 4: case 5: case 6: case 7:
				switch (iToSwitch)
				{
					case 2: loc.y = 0; break;
					case 3: loc.y = 126; break;
				}
				break;
			case 8: case 9: case 10: case 11:
				loc.y = 0;
				break;
		}
	} else {
		loc.x = 0; loc.y = 0;
	}

	/*** Background size (width, height). ***/
	if (iEditPoP != 3)
	{
		loc.w = 64;
		loc.h = 126;
	} else {
		loc.w = 48;
		loc.h = 128;
	}

	/* We are not using the following for change custom & events screen,
	 * nor for the PoP1 for SNES backgrounds screen,
	 * because those always have the same (static) dest.x and dest.y (see
	 * above).
	 */
	if ((iLoc != 100) && (iLoc != 101) && (iLoc != 102))
	{
		if (iEditPoP != 3)
		{
			dest.x+=51; /*** Tile (116) - back (64) - green border (1). ***/
			dest.y++; /*** Green border (1). ***/
		} else {
			dest.x++; dest.y++; /*** Green borders (1). ***/
		}
	}

	switch (cCurType)
	{
		case 'r':
			if (((iModifier[2] >= 0) && (iModifier[2] <= 10)) ||
				((iModifier[2] >= 12) && (iModifier[2] <= 20)) ||
				((iModifier[2] >= 22) && (iModifier[2] <= 26)) ||
				(iModifier[2] == 30) || (iModifier[2] == 31))
			{
				snprintf (sText, MAX_TEXT, "ruinsb[%i]", iModifier[2]);
				CustomRenderCopy (ruinsb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 't':
			if ((iModifier[2] >= 0) && (iModifier[2] <= 31))
			{
				snprintf (sText, MAX_TEXT, "templeb[%i]", iModifier[2]);
				CustomRenderCopy (templeb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'b':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x53))
			{
				snprintf (sText, MAX_TEXT, "blueb[%i]", iModifier[2]);
				CustomRenderCopy (blueb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'f':
			iShow = iModifier[2];
			if (BackOutOfBounds (iShow) != 1)
			{
				/*** fawn cloud backgrounds for US and EU ***/
				if (((iEXEType == 1) || (iEXEType == 2)) &&
					((iShow >= 0x80) && (iShow <= 0x97)))
					{ iShow-=0x55; }
				snprintf (sText, MAX_TEXT, "fawnb[%i]", iShow);
				CustomRenderCopy (fawnb[iShow], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iShow, iLoc); }
			break;
		case 's':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x36))
			{
				snprintf (sText, MAX_TEXT, "silverb[%i]", iModifier[2]);
				CustomRenderCopy (silverb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'l':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x36))
			{
				snprintf (sText, MAX_TEXT, "lavab[%i]", iModifier[2]);
				CustomRenderCopy (lavab[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'g':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x62))
			{
				snprintf (sText, MAX_TEXT, "greenb[%i]", iModifier[2]);
				CustomRenderCopy (greenb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'u':
			iShow = iModifier[2];
			if (BackOutOfBounds (iShow) != 1)
			{
				/*** umber bus error occurred ***/
				if ((iShow >= 0xf9) && (iShow <= 0xfe)) { iShow-=0xa5; }
				snprintf (sText, MAX_TEXT, "umberb[%i]", iShow);
				CustomRenderCopy (umberb[iShow], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iShow, iLoc); }
			break;
		case 'm':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x75))
			{
				snprintf (sText, MAX_TEXT, "marbleb[%i]", iModifier[2]);
				CustomRenderCopy (marbleb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'h':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x21))
			{
				snprintf (sText, MAX_TEXT, "hallwayb[%i]", iModifier[2]);
				CustomRenderCopy (hallwayb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'j':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x0f))
			{
				snprintf (sText, MAX_TEXT, "jaffarb[%i]", iModifier[2]);
				CustomRenderCopy (jaffarb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
		case 'i':
			if ((iModifier[2] >= 0x00) && (iModifier[2] <= 0x65))
			{
				snprintf (sText, MAX_TEXT, "introb[%i]", iModifier[2]);
				CustomRenderCopy (introb[iModifier[2]], sText, &loc, ascreen, &dest);
			} else { StrangeBack (iModifier[2], iLoc); }
			break;
	}
}
/*****************************************************************************/
void StrangeBack (int iModifier, int iLoc)
/*****************************************************************************/
{
	printf ("[ WARN ] Strange background: %i (0x%02x)",
		iModifier, iModifier);
	if ((iLoc != 100) && (iLoc != 101) && (iLoc != 102))
	{
		printf (" at location %i", iLoc);
	}
	printf ("!\n");
}
/*****************************************************************************/
void OpenURL (char *sURL)
/*****************************************************************************/
{
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
ShellExecute (NULL, "open", sURL, NULL, NULL, SW_SHOWNORMAL);
#else
pid_t pid;
pid = fork();
if (pid == 0)
{
	execl ("/usr/bin/xdg-open", "xdg-open", sURL, (char *)NULL);
	exit (EXIT_NORMAL);
}
#endif
}
/*****************************************************************************/
int ModAsJumps (int iModifier)
/*****************************************************************************/
{
	int iSMod;

	iSMod = iModifier;
	if (iSMod >= 128) { iSMod-=128; }
	if ((iSMod >= 0) && (iSMod <= 15)) { return (3); }
	if ((iSMod >= 16) && (iSMod <= 31)) { return (2); }
	if ((iSMod >= 32) && (iSMod <= 47)) { return (1); }
	if ((iSMod >= 48) && (iSMod <= 63)) { return (4); }
	if ((iSMod >= 64) && (iSMod <= 79)) { return (3); }
	if ((iSMod >= 80) && (iSMod <= 95)) { return (2); }
	if ((iSMod >= 96) && (iSMod <= 111)) { return (2); }
	if ((iSMod >= 112) && (iSMod <= 127)) { return (4); }
	return (3); /*** To prevent a -Wreturn-type warning. ***/
}
/*****************************************************************************/
int JumpsAsMod (int iJumps)
/*****************************************************************************/
{
	switch (iJumps)
	{
		case 1: return (32); break;
		case 2: return (16); break;
		case 3: return (0); break;
		case 4: return (48); break;
	}
	return (0); /*** To prevent a -Wreturn-type warning. ***/
}
/*****************************************************************************/
int ModAsFrame (int iModifier)
/*****************************************************************************/
{
	/*** Simple function, just to keep things consistent. ***/
	return (iModifier % 16);
}
/*****************************************************************************/
int FrameAsMod (int iFrame)
/*****************************************************************************/
{
	/*** Simple function, just to keep things consistent. ***/
	return (iFrame);
}
/*****************************************************************************/
int ModAsPercent (int iModifier, int iThing)
/*****************************************************************************/
{
	int iReturn;

	if (iModifier <= 0) { return (0); }
	if (iThing == 4) /*** PoP2 gate ***/
	{
		return (ceil (iModifier / 2)); /*** iModifier is 0-200 (50 pixels). ***/
	}
	if (iThing == 17) /*** PoP2 level door ***/
	{
		return (ceil (iModifier * 2.38)); /*** iModifier is 0-42. ***/
	}
	if (iThing == 6) /*** PoP1 for SNES gate ***/
	{
		/*** iModifier is 0-188 (47 pixels). ***/
		iReturn = ceil (iModifier * 0.53);
		if (iReturn > 100) { iReturn = 100; }
		return (iReturn);
	}
	return (0); /*** To prevent a -Wreturn-type warning. ***/
}
/*****************************************************************************/
int PercentAsMod (int iPercent, int iThing)
/*****************************************************************************/
{
	if (iThing == 4) /*** PoP2 gate ***/
	{
		return (iPercent * 2); /*** iModifier is 0-200 (50 pixels). ***/
	}
	if (iThing == 17) /*** PoP2 level door ***/
	{
		return (ceil (iPercent * 0.42)); /*** iModifier is 0-42. ***/
	}
	if (iThing == 6) /*** PoP1 for SNES gate ***/
	{
		return (ceil (iPercent * 1.88)); /*** iModifier is 0-188 (47 pixels). ***/
	}
	return (0); /*** To prevent a -Wreturn-type warning. ***/
}
/*****************************************************************************/
int ModAsWall (int iModifier)
/*****************************************************************************/
{
	if (cCurType == 'c')
	{
		if (iModifier >= 128) { return (2); } else { return (1); }
	}
	if (cCurType == 'r')
	{
		if ((iModifier >= 0) && (iModifier <= 3)) { return (1); }
		if ((iModifier >= 4) && (iModifier <= 7)) { return (2); }
		if ((iModifier >= 8) && (iModifier <= 11)) { return (3); }
		if ((iModifier >= 12) && (iModifier <= 15)) { return (4); }
	}
	if (cCurType == 't')
	{
		switch (iModifier % 8)
		{
			case 0: return (1);
			case 1: return (2);
			default: return (3);
		}
	}
	return (0); /*** To prevent a -Wreturn-type warning. ***/
}
/*****************************************************************************/
int WallAsMod (int iWall, int iModifier)
/*****************************************************************************/
{
	if (cCurType == 'c')
	{
		switch (iWall)
		{
			case 1: return (iModifier); break;
			case 2: return (128 + iModifier); break;
		}
	}
	if (cCurType == 'r')
	{
		switch (iWall)
		{
			case 1: return (iModifier); break;
			case 2: return (4 + iModifier); break;
			case 3: return (8 + iModifier); break;
			case 4: return (12 + iModifier); break;
		}
	}
	if (cCurType == 't')
	{
		switch (iWall)
		{
			case 1: return (0); break;
			case 2: return (1); break;
			case 3: return (2); break;
		}
	}
	return (iModifier); /*** To prevent a -Wreturn-type warning. ***/
}
/*****************************************************************************/
int ModAsStuck (int iModifier, int iType)
/*****************************************************************************/
{
	int iRet;

	iRet = 3; /*** unknown ***/
	if (iModifier == 0x00)
	{
		iRet = 0; /*** no ***/
	} else switch (iType) {
		case 0x02: /*** loose ***/
			/*** Never harmful. ***/
			if (iModifier == 0x01) { iRet = 2; } /*** harmless ***/
			break;
		case 0x0c: /*** chomper ***/
			if (iModifier == 0x02) { iRet = 1; } /*** harmful ***/
			if (iModifier == 0x05) { iRet = 2; } /*** harmless ***/
			break;
		case 0x0d: /*** guillotine ***/
			if (iModifier == 0x02) { iRet = 1; } /*** harmful ***/
			if (iModifier == 0x01) { iRet = 2; } /*** harmless ***/
			break;
		case 0x0e: /*** spike ***/
			if (iModifier == 0x04) { iRet = 1; } /*** harmful ***/
			if (iModifier == 0x09) { iRet = 2; } /*** harmless ***/
			break;
		case 0x10: /*** crusher ***/
			if (iModifier == 0x03) { iRet = 1; } /*** harmful ***/
			if (iModifier == 0x01) { iRet = 2; } /*** harmless ***/
			break;
		case 0x1e: /*** spinning log ***/
			if (iModifier == 0x03) { iRet = 1; } /*** harmful ***/
			if (iModifier == 0x01) { iRet = 2; } /*** harmless ***/
			break;
	}

	return (iRet);
}
/*****************************************************************************/
int StuckAsMod (int iStuck, int iType)
/*****************************************************************************/
{
	int iMod;

	iMod = 0x00; /*** As a fallback. ***/
	if (iStuck == 0) /*** no ***/
	{
		/*** iMod is already 0x00 (see the fallback above). ***/
	} else if (iStuck == 1) { /*** harmful ***/
		switch (iType)
		{
			case 0x02: iMod = 0x01; break; /*** loose; fallback! ***/
			case 0x0c: iMod = 0x02; break; /*** chomper ***/
			case 0x0d: iMod = 0x02; break; /*** guillotine ***/
			case 0x0e: iMod = 0x04; break; /*** spike ***/
			case 0x10: iMod = 0x03; break; /*** crusher ***/
			case 0x1e: iMod = 0x03; break; /*** spinning log ***/
		}
	} else if (iStuck == 2) { /*** harmless ***/
		switch (iType)
		{
			case 0x02: iMod = 0x01; break; /*** loose ***/
			case 0x0c: iMod = 0x05; break; /*** chomper ***/
			case 0x0d: iMod = 0x01; break; /*** guillotine ***/
			case 0x0e: iMod = 0x09; break; /*** spike ***/
			case 0x10: iMod = 0x01; break; /*** crusher ***/
			case 0x1e: iMod = 0x01; break; /*** spinning log ***/
		}
	} else {
		printf ("[ WARN ] Unknown stuck value: %i!\n", iStuck);
	}

	return (iMod);
}
/*****************************************************************************/
void PoP1Basics (void)
/*****************************************************************************/
{
	struct stat stStatus;
	int iNeedsWork;
	int iFd, iFdEXE;
	unsigned char sData[(8 * 16) + 2];
	int iTemp;
	unsigned char sBytes[1 + 2];
	char sToWrite[MAX_TOWRITE + 2];
	SDL_Thread *upackthread;
	int iThreadReturn;

	if (system (PR_EXECUTABLE " -x -f --resource=" PR_RESOURCES
		" " LEVELS_DAT " > " DEVNULL) == -1)
	{
		printf ("[FAILED] Could not export the levels: %s!\n", strerror (errno));
		exit (EXIT_ERROR);
	}
	iRooms = 24;
	iRoomLinks = 24 * 4;
	iTileW = 120; iTileH = 155;
	if ((iStartLevel < 0) || (iStartLevel > 15)) { iStartLevel = 1; }

	/*** Figure out the executable's type. ***/
	if (strcmp (sEXEType, "") == 0)
	{
		if (access (POP1_EXECUTABLE, R_OK|W_OK) == -1)
		{
			snprintf (sEXEType, MAX_EXETYPE, "%s", "missing");
		} else {
			/*** Try to upack the executable. ***/
			stat (POP1_EXECUTABLE, &stStatus);
			switch ((int)stStatus.st_size)
			{
				case 123335: /*** p0 ***/
				case 122135: /*** p1 ***/
				case 125115: /*** p3 ***/
				case 110855: /*** p4 ***/
					iFd = open ("upack.bat", O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
					snprintf (sToWrite, MAX_TOWRITE,
						"copy upack\\UPACKEXE.* prince\\\n");
					write (iFd, sToWrite, strlen (sToWrite));
					snprintf (sToWrite, MAX_TOWRITE, "cd prince\\\n");
					write (iFd, sToWrite, strlen (sToWrite));
					snprintf (sToWrite, MAX_TOWRITE, "UPACKEXE PRINCE.EXE\n");
					write (iFd, sToWrite, strlen (sToWrite));
					snprintf (sToWrite, MAX_TOWRITE, "del PRINCE.OLD\n");
					write (iFd, sToWrite, strlen (sToWrite));
					snprintf (sToWrite, MAX_TOWRITE, "del UPACKEXE.*\n");
					write (iFd, sToWrite, strlen (sToWrite));
					snprintf (sToWrite, MAX_TOWRITE, "exit\n");
					write (iFd, sToWrite, strlen (sToWrite));
					close (iFd);
					upackthread = SDL_CreateThread (UPack, "UPack", NULL);
					if (upackthread != NULL)
					{
						SDL_WaitThread (upackthread, &iThreadReturn);
					}
					printf ("[ INFO ] Tried to upack the executable.\n");
					break;
			}

			stat (POP1_EXECUTABLE, &stStatus);
			switch ((int)stStatus.st_size)
			{
				case 123335:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "p0");
					iEXEType = 0; iEXEPacked = 1; break;
				case 129504:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "u0");
					iEXEType = 1; iEXEPacked = 0; break;
				case 122135: /*** p1 ***/
				case 126304: /*** u1 ***/
					printf ("[ WARN ] This editor does not support PRINCE.EXE 1.1.\n");
					snprintf (sEXEType, MAX_EXETYPE, "%s", "unknown"); break;
				case 125115:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "p3");
					iEXEType = 2; iEXEPacked = 1; break;
				case 129472:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "u3");
					iEXEType = 3; iEXEPacked = 0; break;
				case 110855:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "p4");
					iEXEType = 4; iEXEPacked = 1; break;
				case 115008:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "u4");
					iEXEType = 5; iEXEPacked = 0; break;
				default:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "unknown"); break;
			}
		}
	}

	/*** Enable all resources or display a warning. ***/
	if ((strcmp (sEXEType, "missing") != 0) &&
		(strcmp (sEXEType, "unknown") != 0))
	{
		if (iEXEPacked == 0)
		{
			iNeedsWork = 0;
			iFdEXE = open (POP1_EXECUTABLE, O_RDONLY|O_BINARY);
			LSeek (iFdEXE, arResources[iEXEType]);
			ReadFromFile (iFdEXE, "", 8 * 16, sData);
			for (iTemp = 0; iTemp < 8 * 16; iTemp++)
			{
				if (sData[iTemp] != 0x01) { iNeedsWork = 1; }
			}
			close (iFdEXE);
			if (iNeedsWork == 1)
			{
				iFdEXE = open (POP1_EXECUTABLE, O_RDWR|O_BINARY);
				LSeek (iFdEXE, arResources[iEXEType]);
				sBytes[0] = 0x01;
				for (iTemp = 0; iTemp < 8 * 16; iTemp++)
				{
					WriteCharByChar (iFdEXE, sBytes, 1);
				}
				close (iFdEXE);
				printf ("[ INFO ] Enabled all resources.\n");
			}
		} else {
			printf ("[ WARN ] Packed executable. Some resources may be disabled!\n");
		}
	}

	/*** Custom cheat code? ***/
	if (iUserCode == 0)
	{
		if ((strcmp (sEXEType, "missing") != 0) &&
			(strcmp (sEXEType, "unknown") != 0))
		{
			int iCheatCode;
			static const unsigned long arCheatCode[6] =
				{ 0X1AACA, 0X1C60D, 0X1B85F, 0X1C462, 0X17C05, 0X18DE0 };
			if ((iEXEType == 0) || (iEXEType == 1))
				{ iCheatCode = 7; } else { iCheatCode = 8; }
			iFdEXE = open (POP1_EXECUTABLE, O_RDONLY|O_BINARY);
			LSeek (iFdEXE, arCheatCode[iEXEType]);
			ReadFromFile (iFdEXE, "", iCheatCode, sData);
			if (strcmp ((char *)sData, sCheat1) != 0)
			{
				printf ("[ INFO ] Using custom cheat code: %s\n", sData);
				snprintf (sCheat1, MAX_OPTION, "%s", sData);
			}
			close (iFdEXE);
		}
	}

	iTTP1 = TTPD_1; iTTPO = TTPD_O; iDX = DD_X; iDY = DD_Y;
	iHor0 = (iDX * -1) + OFFSETD_X; iHor1 = (iDX * 0) + OFFSETD_X;
	iHor2 = (iDX * 1) + OFFSETD_X; iHor3 = (iDX * 2) + OFFSETD_X;
	iHor4 = (iDX * 3) + OFFSETD_X; iHor5 = (iDX * 4) + OFFSETD_X;
	iHor6 = (iDX * 5) + OFFSETD_X; iHor7 = (iDX * 6) + OFFSETD_X;
	iHor8 = (iDX * 7) + OFFSETD_X; iHor9 = (iDX * 8) + OFFSETD_X;
	iHor10 = (iDX * 9) + OFFSETD_X;
	iVer1 = OFFSETD_Y - iTTP1 + (iDY * 0);
	iVer2 = OFFSETD_Y - iTTP1 + (iDY * 1);
	iVer3 = OFFSETD_Y - iTTP1 + (iDY * 2);
	iVer4 = OFFSETD_Y - iTTP1 + (iDY * 3);
}
/*****************************************************************************/
void PoP2Basics (void)
/*****************************************************************************/
{
	struct stat stStatus;

	if (system (PR_EXECUTABLE " -xlevels2 -f --resource=" PR_POP2
		" " PRINCE_DAT " > " DEVNULL) == -1)
	{
		printf ("[FAILED] Could not export the levels: %s!\n", strerror (errno));
		exit (EXIT_ERROR);
	}
	iRooms = 32;
	iRoomLinks = 32 * 4;
	iTileW = 116; iTileH = 154;
	if ((iStartLevel < 1) || (iStartLevel > 28)) { iStartLevel = 1; }

	/*** Figure out the executable's type. ***/
	if (strcmp (sEXEType, "") == 0)
	{
		if (access (POP2_EXECUTABLE, R_OK|W_OK) == -1)
		{
			snprintf (sEXEType, MAX_EXETYPE, "%s", "missing");
		} else {
			stat (POP2_EXECUTABLE, &stStatus);
			switch ((int)stStatus.st_size)
			{
				case 292865:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "F0");
					iEXEType = 0; iEXEPacked = 0; break;
				case 259583:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "F1");
					iEXEType = 1; iEXEPacked = 0; break;
				case 290415:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "IR");
					iEXEType = 2; iEXEPacked = 0; break;
				case 257567:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "D0");
					iEXEType = 3; iEXEPacked = 0; break;
				case 229961:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "D1");
					iEXEType = 4; iEXEPacked = 0; break;
				default:
					snprintf (sEXEType, MAX_EXETYPE, "%s", "unknown"); break;
			}
		}
	}

	iTTP1 = TTPD_1; iTTPO = TTPD_O; iDX = DD_X; iDY = DD_Y;
	iHor0 = (iDX * -1) + OFFSETD_X; iHor1 = (iDX * 0) + OFFSETD_X;
	iHor2 = (iDX * 1) + OFFSETD_X; iHor3 = (iDX * 2) + OFFSETD_X;
	iHor4 = (iDX * 3) + OFFSETD_X; iHor5 = (iDX * 4) + OFFSETD_X;
	iHor6 = (iDX * 5) + OFFSETD_X; iHor7 = (iDX * 6) + OFFSETD_X;
	iHor8 = (iDX * 7) + OFFSETD_X; iHor9 = (iDX * 8) + OFFSETD_X;
	iHor10 = (iDX * 9) + OFFSETD_X;
	iVer1 = OFFSETD_Y - iTTP1 + (iDY * 0);
	iVer2 = OFFSETD_Y - iTTP1 + (iDY * 1);
	iVer3 = OFFSETD_Y - iTTP1 + (iDY * 2);
	iVer4 = OFFSETD_Y - iTTP1 + (iDY * 3);
}
/*****************************************************************************/
void PoP1SNESBasics (void)
/*****************************************************************************/
{
	struct stat stStatus;
	int iFileSize, iRemainder;
	int iFd;
	unsigned char sRegion[1 + 2];

	iRooms = 24;
	iRoomLinks = 24 * 4;
	iTileW = 98; iTileH = 130;
	if ((iStartLevel < 1) || (iStartLevel > 27)) { iStartLevel = 1; }

	/*** Check for the header. ***/
	stat (sSNESFile, &stStatus);
	iFileSize = (int)stStatus.st_size;
	switch (iFileSize)
	{
		case 1048576: iSMCHeader = 0; break;
		case 1049088: iSMCHeader = 1; break;
		default:
			iRemainder = iFileSize % 1024;
			switch (iRemainder)
			{
				case 0: iSMCHeader = 0; break;
				case 512: iSMCHeader = 1; break;
				default:
					printf ("[FAILED] Strange size for %s: %i!\n", sSNESFile, iFileSize);
					exit (EXIT_ERROR); break;
			}
			break;
	}
	if (iDebug == 1)
	{
		if (iSMCHeader == 0) { printf ("[ INFO ] Has no header.\n"); }
		if (iSMCHeader == 1) { printf ("[ INFO ] Has a header.\n"); }
	}

	/*** Figure out the region. ***/
	if (strcmp (sEXEType, "") == 0)
	{
		iFd = open (sSNESFile, O_RDWR|O_BINARY, 0600);
		if (iFd == -1)
		{
			printf ("[FAILED] Could not open SMC file: %s!\n", strerror (errno));
			exit (EXIT_ERROR);
		}
		LSeek (iFd, 0x7FD9);
		ReadFromFile (iFd, "Region", 1, sRegion);
		close (iFd);
		switch (sRegion[0])
		{
			case 0x00:
				iEXEType = 0; iEXEPacked = 0;
				snprintf (sEXEType, MAX_EXETYPE, "%s", "JP");
				break;
			case 0x01:
				iEXEType = 1; iEXEPacked = 0;
				snprintf (sEXEType, MAX_EXETYPE, "%s", "US");
				break;
			case 0x02:
				iEXEType = 2; iEXEPacked = 0;
				snprintf (sEXEType, MAX_EXETYPE, "%s", "EU");
				break;
			default:
				snprintf (sEXEType, MAX_EXETYPE, "%s", "unknown"); break;
		}
		if (iDebug == 1)
		{
			printf ("[ INFO ] Region is: %s (%i)\n", sEXEType, iEXEType);
		}
	}

	iTTP1 = TTPS_1; iTTPO = TTPS_O; iDX = DS_X; iDY = DS_Y;
	iHor0 = (iDX * -1) + OFFSETS_X; iHor1 = (iDX * 0) + OFFSETS_X;
	iHor2 = (iDX * 1) + OFFSETS_X; iHor3 = (iDX * 2) + OFFSETS_X;
	iHor4 = (iDX * 3) + OFFSETS_X; iHor5 = (iDX * 4) + OFFSETS_X;
	iHor6 = (iDX * 5) + OFFSETS_X; iHor7 = (iDX * 6) + OFFSETS_X;
	iHor8 = (iDX * 7) + OFFSETS_X; iHor9 = (iDX * 8) + OFFSETS_X;
	iHor10 = (iDX * 9) + OFFSETS_X;
	iVer1 = OFFSETS_Y - iTTP1 + (iDY * 0);
	iVer2 = OFFSETS_Y - iTTP1 + (iDY * 1);
	iVer3 = OFFSETS_Y - iTTP1 + (iDY * 2);
	iVer4 = OFFSETS_Y - iTTP1 + (iDY * 3);
}
/*****************************************************************************/
int HiSetBackArea (int iX, int iY, int iLoc, int iMod3, int iMod4, int iType)
/*****************************************************************************/
{
	int iTile;
	int iRoom;

	if (InArea (iX, iY, iX + 32, iY + 63) == 1)
	{
		switch (iType)
		{
			case 0:
				if ((iMod3Hi != iMod3) || (iMod4Hi != iMod4))
				{
					iMod3Hi = iMod3;
					iMod4Hi = iMod4;
					ShowChangeBackground (iLoc, ascreen);
				}
				return (0); break;
			case 1: /*** one location ***/
				iModifierA[iCurRoom][iLoc - 1][3] = iMod3;
				iModifierA[iCurRoom][iLoc - 1][4] = iMod4;
				return (1); break;
			case 2: /*** entire room ***/
				for (iTile = 0; iTile < 30; iTile++)
				{
					iModifierA[iCurRoom][iTile][3] = iMod3;
					iModifierA[iCurRoom][iTile][4] = iMod4;
				}
				return (1); break;
			case 3: /*** entire level ***/
				for (iRoom = 1; iRoom <= iRooms; iRoom++)
				{
					for (iTile = 0; iTile < 30; iTile++)
					{
						iModifierA[iRoom][iTile][3] = iMod3;
						iModifierA[iRoom][iTile][4] = iMod4;
					}
				}
				return (1); break;
			default: return (0); break;
		}
	} else { return (0); }
}
/*****************************************************************************/
int HiSetBack (int iLoc, int iType)
/*****************************************************************************/
{
	if (cCurType == 'r')
	{
		if (HiSetBackArea (601, 159, iLoc, 0, 0, iType)) { return (1); }
		if (HiSetBackArea (23, 86, iLoc, 1, 0, iType)) { return (1); }
		if (HiSetBackArea (55, 86, iLoc, 1, 1, iType)) { return (1); }
		if (HiSetBackArea (23, 23, iLoc, 1, 4, iType)) { return (1); }
		if (HiSetBackArea (55, 23, iLoc, 1, 5, iType)) { return (1); }
		if (HiSetBackArea (97, 86, iLoc, 2, 0, iType)) { return (1); }
		if (HiSetBackArea (129, 86, iLoc, 2, 1, iType)) { return (1); }
		if (HiSetBackArea (97, 23, iLoc, 2, 4, iType)) { return (1); }
		if (HiSetBackArea (129, 23, iLoc, 2, 5, iType)) { return (1); }
		if (HiSetBackArea (171, 86, iLoc, 3, 0, iType)) { return (1); }
		if (HiSetBackArea (203, 86, iLoc, 3, 1, iType)) { return (1); }
		if (HiSetBackArea (171, 23, iLoc, 3, 4, iType)) { return (1); }
		if (HiSetBackArea (203, 23, iLoc, 3, 5, iType)) { return (1); }
		if (HiSetBackArea (245, 86, iLoc, 4, 0, iType)) { return (1); }
		if (HiSetBackArea (277, 86, iLoc, 4, 1, iType)) { return (1); }
		if (HiSetBackArea (245, 23, iLoc, 4, 4, iType)) { return (1); }
		if (HiSetBackArea (277, 23, iLoc, 4, 5, iType)) { return (1); }
		if (HiSetBackArea (319, 86, iLoc, 5, 0, iType)) { return (1); }
		if (HiSetBackArea (351, 86, iLoc, 5, 1, iType)) { return (1); }
		if (HiSetBackArea (383, 86, iLoc, 5, 2, iType)) { return (1); }
		if (HiSetBackArea (415, 86, iLoc, 5, 3, iType)) { return (1); }
		if (HiSetBackArea (319, 23, iLoc, 5, 4, iType)) { return (1); }
		if (HiSetBackArea (351, 23, iLoc, 5, 5, iType)) { return (1); }
		if (HiSetBackArea (383, 23, iLoc, 5, 6, iType)) { return (1); }
		if (HiSetBackArea (415, 23, iLoc, 5, 7, iType)) { return (1); }
		if (HiSetBackArea (467, 149, iLoc, 6, 0, iType)) { return (1); }
		if (HiSetBackArea (499, 149, iLoc, 6, 1, iType)) { return (1); }
		if (HiSetBackArea (467, 86, iLoc, 6, 4, iType)) { return (1); }
		if (HiSetBackArea (499, 86, iLoc, 6, 5, iType)) { return (1); }
		if (HiSetBackArea (467, 23, iLoc, 6, 8, iType)) { return (1); }
		if (HiSetBackArea (499, 23, iLoc, 6, 9, iType)) { return (1); }
		if (HiSetBackArea (23, 222, iLoc, 7, 0, iType)) { return (1); }
		if (HiSetBackArea (55, 222, iLoc, 7, 1, iType)) { return (1); }
		if (HiSetBackArea (23, 159, iLoc, 7, 4, iType)) { return (1); }
		if (HiSetBackArea (55, 159, iLoc, 7, 5, iType)) { return (1); }
		if (HiSetBackArea (97, 222, iLoc, 8, 0, iType)) { return (1); }
		if (HiSetBackArea (129, 222, iLoc, 8, 1, iType)) { return (1); }
		if (HiSetBackArea (161, 222, iLoc, 8, 2, iType)) { return (1); }
		if (HiSetBackArea (193, 222, iLoc, 8, 3, iType)) { return (1); }
		if (HiSetBackArea (97, 159, iLoc, 8, 4, iType)) { return (1); }
		if (HiSetBackArea (129, 159, iLoc, 8, 5, iType)) { return (1); }
		if (HiSetBackArea (161, 159, iLoc, 8, 6, iType)) { return (1); }
		if (HiSetBackArea (193, 159, iLoc, 8, 7, iType)) { return (1); }
		if (HiSetBackArea (235, 159, iLoc, 9, 0, iType)) { return (1); }
		if (HiSetBackArea (267, 159, iLoc, 9, 1, iType)) { return (1); }
		if (HiSetBackArea (309, 159, iLoc, 10, 0, iType)) { return (1); }
		if (HiSetBackArea (341, 159, iLoc, 10, 1, iType)) { return (1); }
		if (HiSetBackArea (383, 159, iLoc, 12, 0, iType)) { return (1); }
		if (HiSetBackArea (425, 159, iLoc, 13, 0, iType)) { return (1); }
		if (HiSetBackArea (23, 295, iLoc, 14, 0, iType)) { return (1); }
		if (HiSetBackArea (65, 295, iLoc, 15, 0, iType)) { return (1); }
		if (HiSetBackArea (107, 295, iLoc, 16, 0, iType)) { return (1); }
		if (HiSetBackArea (149, 295, iLoc, 17, 0, iType)) { return (1); }
		if (HiSetBackArea (191, 295, iLoc, 18, 0, iType)) { return (1); }
		if (HiSetBackArea (233, 295, iLoc, 19, 0, iType)) { return (1); }
		if (HiSetBackArea (275, 295, iLoc, 20, 0, iType)) { return (1); }
		if (HiSetBackArea (23, 368, iLoc, 22, 0, iType)) { return (1); }
		if (HiSetBackArea (65, 368, iLoc, 23, 0, iType)) { return (1); }
		if (HiSetBackArea (107, 368, iLoc, 24, 0, iType)) { return (1); }
		if (HiSetBackArea (149, 368, iLoc, 25, 0, iType)) { return (1); }
		if (HiSetBackArea (191, 368, iLoc, 26, 0, iType)) { return (1); }
		if (HiSetBackArea (233, 368, iLoc, 30, 0, iType)) { return (1); }
		if (HiSetBackArea (275, 368, iLoc, 31, 0, iType)) { return (1); }
	}
	if (cCurType == 't')
	{
		if (HiSetBackArea (344, 373, iLoc, 0, 0, iType)) { return (1); }
		if (HiSetBackArea (18, 18, iLoc, 1, 0, iType)) { return (1); }
		if (HiSetBackArea (60, 18, iLoc, 2, 0, iType)) { return (1); }
		if (HiSetBackArea (102, 18, iLoc, 3, 0, iType)) { return (1); }
		if (HiSetBackArea (144, 18, iLoc, 4, 0, iType)) { return (1); }
		if (HiSetBackArea (186, 18, iLoc, 5, 0, iType)) { return (1); }
		if (HiSetBackArea (228, 18, iLoc, 6, 0, iType)) { return (1); }
		if (HiSetBackArea (270, 18, iLoc, 7, 0, iType)) { return (1); }
		if (HiSetBackArea (60, 91, iLoc, 8, 0, iType)) { return (1); }
		if (HiSetBackArea (144, 91, iLoc, 9, 0, iType)) { return (1); }
		if (HiSetBackArea (102, 91, iLoc, 10, 0, iType)) { return (1); }
		if (HiSetBackArea (18, 91, iLoc, 11, 0, iType)) { return (1); }
		if (HiSetBackArea (186, 91, iLoc, 12, 0, iType)) { return (1); }
		if (HiSetBackArea (228, 91, iLoc, 13, 0, iType)) { return (1); }
		if (HiSetBackArea (270, 91, iLoc, 14, 0, iType)) { return (1); }
		if (HiSetBackArea (186, 164, iLoc, 15, 0, iType)) { return (1); }
		if (HiSetBackArea (228, 164, iLoc, 16, 0, iType)) { return (1); }
		if (HiSetBackArea (270, 164, iLoc, 17, 0, iType)) { return (1); }
		if (HiSetBackArea (312, 18, iLoc, 18, 0, iType)) { return (1); }
		if (HiSetBackArea (344, 18, iLoc, 18, 1, iType)) { return (1); }
		if (HiSetBackArea (18, 227, iLoc, 19, 0, iType)) { return (1); }
		if (HiSetBackArea (50, 227, iLoc, 19, 1, iType)) { return (1); }
		if (HiSetBackArea (18, 164, iLoc, 19, 4, iType)) { return (1); }
		if (HiSetBackArea (50, 164, iLoc, 19, 5, iType)) { return (1); }
		if (HiSetBackArea (102, 227, iLoc, 20, 0, iType)) { return (1); }
		if (HiSetBackArea (134, 227, iLoc, 20, 1, iType)) { return (1); }
		if (HiSetBackArea (102, 164, iLoc, 20, 4, iType)) { return (1); }
		if (HiSetBackArea (134, 164, iLoc, 20, 5, iType)) { return (1); }
		if (HiSetBackArea (102, 373, iLoc, 21, 0, iType)) { return (1); }
		if (HiSetBackArea (18, 300, iLoc, 22, 0, iType)) { return (1); }
		if (HiSetBackArea (60, 300, iLoc, 23, 0, iType)) { return (1); }
		if (HiSetBackArea (102, 300, iLoc, 24, 0, iType)) { return (1); }
		if (HiSetBackArea (144, 300, iLoc, 25, 0, iType)) { return (1); }
		if (HiSetBackArea (176, 300, iLoc, 25, 1, iType)) { return (1); }
		if (HiSetBackArea (218, 300, iLoc, 26, 0, iType)) { return (1); }
		if (HiSetBackArea (250, 300, iLoc, 26, 1, iType)) { return (1); }
		if (HiSetBackArea (292, 300, iLoc, 27, 0, iType)) { return (1); }
		if (HiSetBackArea (18, 373, iLoc, 28, 0, iType)) { return (1); }
		if (HiSetBackArea (60, 373, iLoc, 29, 0, iType)) { return (1); }
		if (HiSetBackArea (144, 373, iLoc, 30, 0, iType)) { return (1); }
		if (HiSetBackArea (186, 373, iLoc, 31, 0, iType)) { return (1); }
	}
	return (0);
}
/*****************************************************************************/
int BackKey (SDL_Event event, char cKey, int iLoc)
/*****************************************************************************/
{
	int iShift;
	char cRealKey;
	int iMod3, iMod4;

	iShift = 0;
	iMod3 = -1;
	iMod4 = -1;

	if ((event.key.keysym.mod & KMOD_LSHIFT) ||
		(event.key.keysym.mod & KMOD_RSHIFT))
	{
		iShift = 1;
	}
	if (iShift == 1) { cRealKey = toupper (cKey); } else { cRealKey = cKey; }
	if (cCurType == 'r')
	{
		switch (cRealKey)
		{
			case 'a': iMod3 = 1; iMod4 = 4; break;
			case 'b': iMod3 = 1; iMod4 = 5; break;
			case 'c': iMod3 = 1; iMod4 = 0; break;
			case 'd': iMod3 = 1; iMod4 = 1; break;
			case 'e': iMod3 = 2; iMod4 = 4; break;
			case 'f': iMod3 = 2; iMod4 = 5; break;
			case 'g': iMod3 = 2; iMod4 = 0; break;
			case 'h': iMod3 = 2; iMod4 = 1; break;
			case 'i': iMod3 = 3; iMod4 = 4; break;
			case 'j': iMod3 = 3; iMod4 = 5; break;
			case 'k': iMod3 = 3; iMod4 = 0; break;
			case 'l': iMod3 = 3; iMod4 = 1; break;
			case 'm': iMod3 = 4; iMod4 = 4; break;
			case 'n': iMod3 = 4; iMod4 = 5; break;
			case 'o': iMod3 = 4; iMod4 = 0; break;
			case 'p': iMod3 = 4; iMod4 = 1; break;
			case 'q': iMod3 = 5; iMod4 = 4; break;
			case 'r': iMod3 = 5; iMod4 = 5; break;
			case 's': iMod3 = 5; iMod4 = 6; break;
			case 't': iMod3 = 5; iMod4 = 7; break;
			case 'u': iMod3 = 5; iMod4 = 0; break;
			case 'v': iMod3 = 5; iMod4 = 1; break;
			case 'w': iMod3 = 5; iMod4 = 2; break;
			case 'x': iMod3 = 5; iMod4 = 3; break;
			case 'y': iMod3 = 6; iMod4 = 8; break;
			case 'z': iMod3 = 6; iMod4 = 9; break;
			case 'A': iMod3 = 6; iMod4 = 4; break;
			case 'B': iMod3 = 6; iMod4 = 5; break;
			case 'C': iMod3 = 6; iMod4 = 0; break;
			case 'D': iMod3 = 6; iMod4 = 1; break;
			case 'E': iMod3 = 7; iMod4 = 4; break;
			case 'F': iMod3 = 7; iMod4 = 5; break;
			case 'G': iMod3 = 7; iMod4 = 0; break;
			case 'H': iMod3 = 7; iMod4 = 1; break;
			case 'I': iMod3 = 8; iMod4 = 4; break;
			case 'J': iMod3 = 8; iMod4 = 5; break;
			case 'K': iMod3 = 8; iMod4 = 6; break;
			case 'L': iMod3 = 8; iMod4 = 7; break;
			case 'M': iMod3 = 8; iMod4 = 0; break;
			case 'N': iMod3 = 8; iMod4 = 1; break;
			case 'O': iMod3 = 8; iMod4 = 2; break;
			case 'P': iMod3 = 8; iMod4 = 3; break;
			case 'Q': iMod3 = 9; iMod4 = 0; break;
			case 'R': iMod3 = 9; iMod4 = 1; break;
			case 'S': iMod3 = 10; iMod4 = 0; break;
			case 'T': iMod3 = 10; iMod4 = 1; break;
			case 'U': iMod3 = 12; iMod4 = 0; break;
			case 'V': iMod3 = 13; iMod4 = 0; break;
			case 'W': iMod3 = 14; iMod4 = 0; break;
			case 'X': iMod3 = 15; iMod4 = 0; break;
			case 'Y': iMod3 = 16; iMod4 = 0; break;
			case 'Z': iMod3 = 17; iMod4 = 0; break;
			case '0': iMod3 = 18; iMod4 = 0; break;
			case '1': iMod3 = 19; iMod4 = 0; break;
			case '2': iMod3 = 20; iMod4 = 0; break;
			case '3': iMod3 = 22; iMod4 = 0; break;
			case '4': iMod3 = 23; iMod4 = 0; break;
			case '5': iMod3 = 24; iMod4 = 0; break;
			case '6': iMod3 = 25; iMod4 = 0; break;
			case '7': iMod3 = 26; iMod4 = 0; break;
			case '8': iMod3 = 30; iMod4 = 0; break;
			case '9': iMod3 = 31; iMod4 = 0; break;
			case '.': iMod3 = 0; iMod4 = 0; break;
		}
	}
	if (cCurType == 't')
	{
		switch (cRealKey)
		{
			case 'a': iMod3 = 1; iMod4 = 0; break;
			case 'b': iMod3 = 2; iMod4 = 0; break;
			case 'c': iMod3 = 3; iMod4 = 0; break;
			case 'd': iMod3 = 4; iMod4 = 0; break;
			case 'e': iMod3 = 5; iMod4 = 0; break;
			case 'f': iMod3 = 6; iMod4 = 0; break;
			case 'g': iMod3 = 7; iMod4 = 0; break;
			case 'h': iMod3 = 11; iMod4 = 0; break;
			case 'i': iMod3 = 8; iMod4 = 0; break;
			case 'j': iMod3 = 10; iMod4 = 0; break;
			case 'k': iMod3 = 9; iMod4 = 0; break;
			case 'l': iMod3 = 12; iMod4 = 0; break;
			case 'm': iMod3 = 13; iMod4 = 0; break;
			case 'n': iMod3 = 14; iMod4 = 0; break;
			case 'o': iMod3 = 15; iMod4 = 0; break;
			case 'p': iMod3 = 16; iMod4 = 0; break;
			case 'q': iMod3 = 17; iMod4 = 0; break;
			case 'r': iMod3 = 18; iMod4 = 0; break;
			case 's': iMod3 = 18; iMod4 = 1; break;
			case 't': iMod3 = 19; iMod4 = 4; break;
			case 'u': iMod3 = 19; iMod4 = 5; break;
			case 'v': iMod3 = 19; iMod4 = 0; break;
			case 'w': iMod3 = 19; iMod4 = 1; break;
			case 'x': iMod3 = 20; iMod4 = 4; break;
			case 'y': iMod3 = 20; iMod4 = 5; break;
			case 'z': iMod3 = 20; iMod4 = 0; break;
			case 'A': iMod3 = 20; iMod4 = 1; break;
			case 'B': iMod3 = 22; iMod4 = 0; break;
			case 'C': iMod3 = 23; iMod4 = 0; break;
			case 'D': iMod3 = 24; iMod4 = 0; break;
			case 'E': iMod3 = 25; iMod4 = 0; break;
			case 'F': iMod3 = 25; iMod4 = 1; break;
			case 'G': iMod3 = 26; iMod4 = 0; break;
			case 'H': iMod3 = 26; iMod4 = 1; break;
			case 'I': iMod3 = 27; iMod4 = 0; break;
			case 'J': iMod3 = 28; iMod4 = 0; break;
			case 'K': iMod3 = 29; iMod4 = 0; break;
			case 'L': iMod3 = 21; iMod4 = 0; break;
			case 'M': iMod3 = 30; iMod4 = 0; break;
			case 'N': iMod3 = 31; iMod4 = 0; break;
			case '.': iMod3 = 0; iMod4 = 0; break;
		}
	}

	if ((iMod3 != -1) && (iMod4 != -1))
	{
		iModifierA[iCurRoom][iLoc - 1][3] = iMod3;
		iModifierA[iCurRoom][iLoc - 1][4] = iMod4;
		return (1);
	} else { return (0); }
}
/*****************************************************************************/
void ApplyJumpsFrameIfNecessary (int iLoc)
/*****************************************************************************/
{
	if (iThingA[iCurRoom][iLoc - 1] == 11)
	{
		if (iModifierA[iCurRoom][iLoc - 1][1] <= 127)
		{
			iModifierA[iCurRoom][iLoc - 1][1] =
				JumpsAsMod (iChangeJumps) + FrameAsMod (iChangeFrame);
		} else {
			iModifierA[iCurRoom][iLoc - 1][1] =
				JumpsAsMod (iChangeJumps) + FrameAsMod (iChangeFrame) + 128;
		}
		iChanged++;
	}
	if (iThingA[iCurRoom][iLoc - 1] == 36)
	{
		iModifierA[iCurRoom][iLoc - 1][1] = FrameAsMod (iChangeFrame);
		iChanged++;
	}
	if (iThingA[iCurRoom][iLoc - 1] == 12)
	{
		if (iModifierA[iCurRoom][iLoc - 1][1] < 32)
		{
			iModifierA[iCurRoom][iLoc - 1][1] = FrameAsMod (iChangeFrame) + 0;
		} else if (iModifierA[iCurRoom][iLoc - 1][1] < 128) {
			iModifierA[iCurRoom][iLoc - 1][1] = FrameAsMod (iChangeFrame) + 32;
		} else if (iModifierA[iCurRoom][iLoc - 1][1] < 160) {
			iModifierA[iCurRoom][iLoc - 1][1] = FrameAsMod (iChangeFrame) + 128;
		} else {
			iModifierA[iCurRoom][iLoc - 1][1] = FrameAsMod (iChangeFrame) + 160;
		}
		iChanged++;
	}
}
/*****************************************************************************/
void ApplyPercentIfNecessary (int iLoc)
/*****************************************************************************/
{
	if (iThingA[iCurRoom][iLoc - 1] == 4) /*** PoP2 gate ***/
	{
		iModifierA[iCurRoom][iLoc - 1][1] = PercentAsMod (iChangePercent, 4);
		iChanged++;
	}
	if (iThingA[iCurRoom][iLoc - 1] == 17) /*** PoP2 level door ***/
	{
		iModifierA[iCurRoom][iLoc - 1][1] = PercentAsMod (iChangePercent, 17);
		iChanged++;
	}
	if (iBlock3A[iCurRoom][iLoc - 1] == 0x06) /*** PoP1 for SNES gate ***/
	{
		iModifierA[iCurRoom][iLoc - 1][1] = PercentAsMod (iChangePercent, 6);
		iChanged++;
	}
}
/*****************************************************************************/
void ApplyWallIfNecessary (int iLoc)
/*****************************************************************************/
{
	int iThing, iModifier;
	int iMod;

	iThing = iThingA[iCurRoom][iLoc - 1];
	iModifier = iModifierA[iCurRoom][iLoc - 1][1];

	if (((cCurType == 'c') && (iThing == 20)) ||
		((cCurType == 'r') && (iThing == 20)) ||
		((cCurType == 't') && ((iThing == 20) || (iThing == 25))))
	{
		iMod = 0; /*** To prevent warnings. ***/
		if (cCurType == 'c')
		{
			if (iModifier >= 128)
				{ iMod = iModifier - 128; }
					else { iMod = iModifier; }
		}
		if (cCurType == 'r')
		{
			if ((iModifier >= 0) && (iModifier <= 3)) { iMod = iModifier; }
			if ((iModifier >= 4) && (iModifier <= 7)) { iMod = iModifier - 4; }
			if ((iModifier >= 8) && (iModifier <= 11)) { iMod = iModifier - 8; }
			if ((iModifier >= 12) && (iModifier <= 15)) { iMod = iModifier - 12; }
		}
		if (cCurType == 't')
		{
			iMod = 0; /*** Anything will do. ***/
		}
		iModifierA[iCurRoom][iLoc - 1][1] = WallAsMod (iChangeWall, iMod);
		iChanged++;
	}
}
/*****************************************************************************/
void ApplySkillIfNecessary (int iLoc)
/*****************************************************************************/
{
	if (sGuardLocations[iCurRoom - 1] + 1 == iLoc)
	{
		sGuardSkills[iCurRoom - 1] = iGuardSkill;
		iChanged++;
	}
}
/*****************************************************************************/
void ApplyStuckIfNecessary (int iLoc)
/*****************************************************************************/
{
	int iB3;

	iB3 = iBlock3A[iCurRoom][iLoc - 1];

	if ((iB3 == 0x02) || (iB3 == 0x0c) || (iB3 == 0x0d) ||
		(iB3 == 0x0e) || (iB3 == 0x10) || (iB3 == 0x1e))
	{
		iModifierA[iCurRoom][iLoc - 1][1] = StuckAsMod (iChangeStuck, iB3);
		iChanged++;
	}
}
/*****************************************************************************/
void ApplyMarkerIfNecessary (int iLoc)
/*****************************************************************************/
{
	int iB2;

	iB2 = iBlock2A[iCurRoom][iLoc - 1];

	if ((iB2 == 0x0d) || (iB2 == 0x11) || (iB2 == 0x12) || (iB2 == 0x14) ||
		(iB2 == 0x15) || (iB2 == 0x16) || (iB2 == 0x17))
	{
		if (iB2 != iChangeMarker)
		{
			iBlock2A[iCurRoom][iLoc - 1] = iChangeMarker;
			iChanged++;
		}
	}
}
/*****************************************************************************/
void ExtractFromMod2 (int iMod2, char cCrackBot, char cSymbolStal)
/*****************************************************************************/
{
	int iMod;

	iMod = iMod2;

	if (cCurType == 'c')
	{
		if (cSymbolStal == 's')
		{
			if ((iMod >= 0) && (iMod < 8)) { iChangeStal = 0; }
			if ((iMod >= 8) && (iMod < 16)) { iChangeStal = 1; }
			if ((iMod >= 16) && (iMod < 24)) { iChangeStal = 2; }
			if ((iMod >= 24) && (iMod < 32)) { iChangeStal = 3; }
			if ((iMod >= 32) && (iMod < 40)) { iChangeStal = 4; }
			if ((iMod >= 40) && (iMod < 48)) { iChangeStal = 5; }
			if ((iMod >= 48) && (iMod < 56)) { iChangeStal = 6; }
			if ((iMod >= 56) && (iMod < 64)) { iChangeStal = 7; }
		} /*** Do not add: else { iChangeStal = 0; } ***/
		if (cCrackBot == 'b')
		{
			while (iMod >= 8) { iMod-=8; }
			iChangeBot = iMod;
		} /*** Do not add: else { iChangeBot = 0; } ***/
	}
	if (cCurType == 'r')
	{
		if (cSymbolStal == 's')
		{
			if ((iMod >= 0) && (iMod < 16)) { iChangeSym = 0; }
			if ((iMod >= 16) && (iMod < 32)) { iChangeSym = 1; }
			if ((iMod >= 32) && (iMod < 48)) { iChangeSym = 2; }
			if ((iMod >= 48) && (iMod < 64)) { iChangeSym = 3; }
		} /*** Do not add: else { iChangeSym = 0; } ***/
		if (cCrackBot == 'c')
		{
			while (iMod >= 16) { iMod-=16; }
			iChangeCrk = iMod;
			if ((iChangeCrk == 2) || (iChangeCrk == 13) ||
				(iChangeCrk == 14) || (iChangeCrk == 15))
			{
				printf ("[ WARN ] Strange crack value: %i\n", iChangeCrk);
				iChangeCrk = 0;
			}
		} /*** Do not add: else { iChangeCrk = 0; } ***/
	}
}
/*****************************************************************************/
int ExtractedAsMod2 (char cCrackBot, char cSymbolStal)
/*****************************************************************************/
{
	int iMod;

	iMod = 0;

	if (cCurType == 'c')
	{
		if (cSymbolStal == 's')
		{
			switch (iChangeStal)
			{
				case 0: iMod+=0; break;
				case 1: iMod+=8; break;
				case 2: iMod+=16; break;
				case 3: iMod+=24; break;
				case 4: iMod+=32; break;
				case 5: iMod+=40; break;
				case 6: iMod+=48; break;
				case 7: iMod+=56; break;
			}
		}
		if (cCrackBot == 'b') { iMod+=iChangeBot; }
	}
	if (cCurType == 'r')
	{
		if (cSymbolStal == 's')
		{
			switch (iChangeSym)
			{
				case 0: iMod+=0; break;
				case 1: iMod+=16; break;
				case 2: iMod+=32; break;
				case 3: iMod+=48; break;
			}
		}
		if (cCrackBot == 'c') { iMod+=iChangeCrk; }
	}

	return (iMod);
}
/*****************************************************************************/
void UpdateMod2IfNecessary (int iLoc)
/*****************************************************************************/
{
	int iNMod;

	iNMod = -1;

	if (cCurType == 'c')
	{
		switch (iThingA[iCurRoom][iLoc - 1])
		{
			case 0: iNMod = ExtractedAsMod2 (' ', 's'); break;
			case 1: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 2: iNMod = ExtractedAsMod2 ('b', ' '); break;
			case 3: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 4: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 8: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 9: iNMod = ExtractedAsMod2 (' ', 's'); break;
			case 10: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 11: iNMod = ExtractedAsMod2 ('b', ' '); break;
			case 14: iNMod = ExtractedAsMod2 ('b', ' '); break;
			case 16: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 17: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 18: iNMod = ExtractedAsMod2 (' ', ' '); break;
			case 19: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 20: iNMod = ExtractedAsMod2 ('b', ' '); break;
			case 23: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 24: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 28: iNMod = ExtractedAsMod2 (' ', ' '); break;
			case 32: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 33: iNMod = ExtractedAsMod2 (' ', 's'); break;
			case 34:
				if ((iModifierA[iCurRoom][iLoc - 1][2] >= 0) &&
					(iModifierA[iCurRoom][iLoc - 1][2] <= 7))
				{
					iNMod = ExtractedAsMod2 ('b', ' ') + 0;
				}
				if ((iModifierA[iCurRoom][iLoc - 1][2] >= 8) &&
					(iModifierA[iCurRoom][iLoc - 1][2] <= 15))
				{
					iNMod = ExtractedAsMod2 ('b', ' ') + 8;
				}
				break;
			case 35: iNMod = ExtractedAsMod2 (' ', 's'); break;
			case 36: iNMod = ExtractedAsMod2 ('b', 's'); break;
			case 44: iNMod = ExtractedAsMod2 (' ', ' '); break;
		}
	}

	if (cCurType == 'r')
	{
		switch (iThingA[iCurRoom][iLoc - 1])
		{
			case 0: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 1: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 2: iNMod = ExtractedAsMod2 (' ', ' '); break;
			case 3: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 4: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 5:
				if ((iModifierA[iCurRoom][iLoc - 1][2] >= 0) &&
					(iModifierA[iCurRoom][iLoc - 1][2] <= 7))
				{
					iNMod = ExtractedAsMod2 (' ', ' ') + 0;
				}
				if ((iModifierA[iCurRoom][iLoc - 1][2] >= 8) &&
					(iModifierA[iCurRoom][iLoc - 1][2] <= 15))
				{
					iNMod = ExtractedAsMod2 (' ', ' ') + 8;
				}
				break;
			case 6:
				if ((iModifierA[iCurRoom][iLoc - 1][2] >= 0) &&
					(iModifierA[iCurRoom][iLoc - 1][2] <= 7))
				{
					iNMod = ExtractedAsMod2 (' ', ' ') + 0;
				}
				if ((iModifierA[iCurRoom][iLoc - 1][2] >= 8) &&
					(iModifierA[iCurRoom][iLoc - 1][2] <= 15))
				{
					iNMod = ExtractedAsMod2 (' ', ' ') + 8;
				}
				break;
			case 7: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 8: iNMod = ExtractedAsMod2 ('c', ' '); break;
			case 9: iNMod = ExtractedAsMod2 ('c', ' '); break;
			case 10: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 11: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 12: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 13: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 14: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 15: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 16: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 17: iNMod = ExtractedAsMod2 (' ', 's'); break;
			case 18: iNMod = ExtractedAsMod2 (' ', ' '); break;
			case 20: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 21: iNMod = ExtractedAsMod2 ('c', 's'); break;
			case 22: iNMod = ExtractedAsMod2 ('c', 's'); break;
		}
	}

	if (iNMod != -1)
	{
		iModifierA[iCurRoom][iLoc - 1][2] = iNMod;
		iChanged++;
	}
}
/*****************************************************************************/
void substr (char *sString, int iStart, int iLength, char *sOutput)
/*****************************************************************************/
{
	memcpy (sOutput, &sString[iStart], iLength);
	sOutput[iLength] = '\0';
}
/*****************************************************************************/
void substru (unsigned char *sString, int iStart,
	int iLength, unsigned char *sOutput)
/*****************************************************************************/
{
	memcpy (sOutput, &sString[iStart], iLength);
	sOutput[iLength] = '\0';
}
/*****************************************************************************/
int strpos (char *sHaystack, char *sNeedle, int iOffset)
/*****************************************************************************/
{
	char sHaystackTemp[MAX_DATA + 2];
	char *sTemp;
	/*** sTemp = malloc (MAX_DATA + 2); ***/

	substr (sHaystack, iOffset, strlen (sHaystack) - iOffset, sHaystackTemp);
	sTemp = strstr (sHaystackTemp, sNeedle);
	if (sTemp == NULL) { return (-1); }
		else { return ((sTemp - sHaystackTemp) + iOffset); }
}
/*****************************************************************************/
void XMLValue (char *sLine, char *sKey, char *sValue)
/*****************************************************************************/
{
	int iKeyLocation;
	int iCheckLocation;
	char sRetTemp[MAX_DATA + 2];
	char cChar;
	int iEOV;

	iKeyLocation = strpos (sLine, sKey, 0);
	iCheckLocation = iKeyLocation + strlen (sKey) + 2;
	snprintf (sValue, MAX_DATA, "%s", "");
	iEOV = 0;
	do {
		cChar = sLine[iCheckLocation];
		if (cChar != '"')
		{
			snprintf (sRetTemp, MAX_DATA, "%s", sValue);
			snprintf (sValue, MAX_DATA, "%s%c", sRetTemp, cChar);
			iCheckLocation++;
		} else {
			iEOV = 1;
		}
	} while (iEOV != 1);
}
/*****************************************************************************/
void XMLTag (char *sLine, char *sTag)
/*****************************************************************************/
{
	int iCheckLocation;
	char sRetTemp[MAX_DATA + 2];
	char cChar;
	int iEOT;

	snprintf (sTag, MAX_DATA, "%s", "");
	iCheckLocation = 1;
	iEOT = 0;
	do {
		cChar = sLine[iCheckLocation];
		if ((cChar != ' ') && (cChar != '>'))
		{
			snprintf (sRetTemp, MAX_DATA, "%s", sTag);
			snprintf (sTag, MAX_DATA, "%s%c", sRetTemp, cChar);
			iCheckLocation++;
		} else {
			iEOT = 1;
		}
	} while (iEOT != 1);
}
/*****************************************************************************/
int Block (int iRoom, int iLocation, char *sBlock)
/*****************************************************************************/
{
	int iTile;

	switch (iLocation)
	{
		case -1: iTile = 9; break;
		case -2: iTile = 19; break;
		case -3: iTile = 29; break;
		case -4: iTile = 9; break;
		case -5: iTile = 0; break;
		case -6: iTile = 1; break;
		case -7: iTile = 2; break;
		case -8: iTile = 3; break;
		case -9: iTile = 4; break;
		case -10: iTile = 5; break;
		case -11: iTile = 6; break;
		case -12: iTile = 7; break;
		case -13: iTile = 8; break;
		case -14: iTile = 9; break;
		default: iTile = iLocation - 1; break;
	}

	snprintf (sBlock, 20, "%02x_%02x_%02x_%02x",
		iBlock1A[iRoom][iTile], iBlock2A[iRoom][iTile],
		iBlock3A[iRoom][iTile], iBlock4A[iRoom][iTile]);

	/*** Return the type. ***/
	return (iBlock3A[iRoom][iTile]);
}
/*****************************************************************************/
void ModifyForZSNES (int iLevel)
/*****************************************************************************/
{
	int iFd;
	char sToWrite[MAX_TOWRITE + 2];
	unsigned char sData[1 + 2];

	/*** Open file. ***/
	iFd = open (sSNESFile, O_RDWR|O_BINARY, 0600);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not open SMC file: %s!\n", strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** Store current values. ***/
	LSeek (iFd, arSkipToDemo[iEXEType]);
	ReadFromFile (iFd, "", 1, sData);
	cStore[0] = sData[0];
	LSeek (iFd, arDemoLevel[iEXEType]);
	ReadFromFile (iFd, "", 1, sData);
	cStore[1] = sData[0];

	/*** Skip to the demo. ***/
	LSeek (iFd, arSkipToDemo[iEXEType]);
	if ((iEXEType == 1) || (iEXEType == 2)) /*** US or EU ***/
	{
		snprintf (sToWrite, MAX_TOWRITE, "%c", 0x6b);
	} else { /*** JP ***/
		snprintf (sToWrite, MAX_TOWRITE, "%c", 0x71);
	}
	write (iFd, sToWrite, 1);

	/*** Make the current level the demo level. ***/
	LSeek (iFd, arDemoLevel[iEXEType]);
	snprintf (sToWrite, MAX_TOWRITE, "%c", iLevel - 1);
	write (iFd, sToWrite, 1);

	close (iFd);

	iModified = 1;
}
/*****************************************************************************/
void ModifyBack (void)
/*****************************************************************************/
{
	int iFd;
	char sToWrite[MAX_TOWRITE + 2];

	/*** Open file. ***/
	iFd = open (sSNESFile, O_RDWR|O_BINARY, 0600);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not open SMC file: %s!\n", strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** [Undo] Skip to the demo. ***/
	LSeek (iFd, arSkipToDemo[iEXEType]);
	/*** Default cStore[0] values are 0x7b (JP) and 0x75 (US and EU). ***/
	snprintf (sToWrite, MAX_TOWRITE, "%c", cStore[0]);
	write (iFd, sToWrite, 1);

	/*** [Undo] Make the current level the demo level. ***/
	LSeek (iFd, arDemoLevel[iEXEType]);
	/*** Default cStore[1] value is 0x15, which is level 21. ***/
	snprintf (sToWrite, MAX_TOWRITE, "%c", cStore[1]);
	write (iFd, sToWrite, 1);

	close (iFd);

	iModified = 0;
}
/*****************************************************************************/
int TileUnderMe (int iRoom, int iLocation, int iTileUnderMe)
/*****************************************************************************/
{
	int iTileType;

	/*** Used only for -t/--test. ***/
	if ((iTileUnderMe >= 1) && (iTileUnderMe <= 4)) { return (iTileUnderMe); }

	CurTypeBlocks();

	iTileType = 0x00; /*** Default. ***/
	if ((iLocation >= 1) && (iLocation <= 20))
	{
		iTileType = iBlock2A[iRoom][iLocation + 10 - 1];
	}
	if ((iLocation >= 21) && (iLocation <= 30))
	{
		if ((iRoomConnections[iRoom][4] != 254) &&
			(iRoomConnections[iRoom][4] != 255))
		{
			iTileType = iBlock2A[iRoomConnections[iRoom][4]][iLocation - 20 - 1];
		} else {
			iTileType = 0x00;
		}
	}

	/*** pillar ***/
	if ((iTileType == iPillarTwo[1]) || (iTileType == iPillarTwo[2]) ||
		(iTileType == iPillarTwo[3]) || (iTileType == iPillarTwo[4]))
		{ return (2); }

	/*** wall ***/
	if ((iTileType == iWallTwo[1]) || (iTileType == iWallTwo[2]) ||
		(iTileType == iWallTwo[3]) || (iTileType == iWallTwo[4]))
		{ return (3); }

	/*** gate ***/
	if ((iTileType == iGateTwo[1]) || (iTileType == iGateTwo[2]) ||
		(iTileType == iGateTwo[3]) || (iTileType == iGateTwo[4]))
		{ return (4); }

	/*** space ***/
	return (1);
}
/*****************************************************************************/
int BackOutOfBounds (int iV)
/*****************************************************************************/
{
	int iGood;

	iGood = 0;

	if ((cCurType == 'b') && (iV >= 0x00) && (iV <= 0x53)) { iGood = 1; }
	if ((cCurType == 'f') && (iV >= 0x00) && (iV <= 0x2a)) { iGood = 1; }
	if (iEXEType == 0) /*** JP ***/
	{
		/*** cloud backgrounds ***/
		if ((cCurType == 'f') && (iV >= 0x2b) && (iV <= 0x42)) { iGood = 1; }
	}
	if ((cCurType == 'f') && (iV >= 0x43) && (iV <= 0x60)) { iGood = 1; }
	if ((iEXEType == 1) || (iEXEType == 2)) /*** US or EU ***/
	{
		/*** cloud backgrounds ***/
		if ((cCurType == 'f') && (iV >= 0x80) && (iV <= 0x97)) { iGood = 1; }
	}
	if ((cCurType == 's') && (iV >= 0x00) && (iV <= 0x36)) { iGood = 1; }
	if ((cCurType == 'l') && (iV >= 0x00) && (iV <= 0x36)) { iGood = 1; }
	if ((cCurType == 'g') && (iV >= 0x00) && (iV <= 0x62)) { iGood = 1; }
	if ((cCurType == 'u') && (iV >= 0x00) && (iV <= 0x53)) { iGood = 1; }
	/*** bus error occurred ***/
	if ((cCurType == 'u') && (iV >= 0xf9) && (iV <= 0xfe)) { iGood = 1; }
	if ((cCurType == 'm') && (iV >= 0x00) && (iV <= 0x75)) { iGood = 1; }
	if ((cCurType == 'h') && (iV >= 0x00) && (iV <= 0x21)) { iGood = 1; }
	if ((cCurType == 'j') && (iV >= 0x00) && (iV <= 0x0f)) { iGood = 1; }
	if ((cCurType == 'i') && (iV >= 0x00) && (iV <= 0x65)) { iGood = 1; }

	switch (iGood)
	{
		case 0: return (1); break;
		case 1: return (0); break;
		default: return (1); break; /*** To prevent a -Wreturn-type warning. ***/
	}
}
/*****************************************************************************/
int MaxBackSNES (void)
/*****************************************************************************/
{
	switch (cCurType)
	{
		case 'b': return (0x53); break;
		case 'f': return (0x60); break;
		case 's': return (0x36); break;
		case 'l': return (0x36); break;
		case 'g': return (0x62); break;
		case 'u': return (0x59); break;
		case 'm': return (0x75); break;
		case 'h': return (0x21); break;
		case 'j': return (0x0f); break;
		case 'i': return (0x65); break;
		default:
			return (0x00); break; /*** To prevent a -Wreturn-type warning. ***/
	}
}
/*****************************************************************************/
void BackRowAndColumnSNES (int *iBackRow, int *iBackColumn)
/*****************************************************************************/
{
	*iBackColumn = iModHi % 20;
	if (*iBackColumn == 0) { *iBackColumn = 20; }
	*iBackRow = (int)((iModHi - 1) / 20) + 1;
}
/*****************************************************************************/
void LinkPlus (void)
/*****************************************************************************/
{
	int iCurrent, iNew;

	iCurrent = iRoomConnections[iChangingBrokenRoom][iChangingBrokenSide];
	switch (iCurrent)
	{
		case 254: iNew = 255; break; /*** SNES only. ***/
		case 255: iNew = 1; break; /*** SNES only. ***/
		default:
			if (iCurrent == iRooms)
			{
				if (iEditPoP != 3) { iNew = 0; } else { iNew = 254; }
			} else {
				iNew = iCurrent + 1;
			}
			break;
	}
	iRoomConnections[iChangingBrokenRoom][iChangingBrokenSide] = iNew;
	iChanged++;
	iBrokenRoomLinks = BrokenRoomLinks (0);
	PlaySound ("wav/hum_adj.wav");
}
/*****************************************************************************/
void LinkMinus (void)
/*****************************************************************************/
{
	int iCurrent, iNew;

	iCurrent = iRoomConnections[iChangingBrokenRoom][iChangingBrokenSide];
	switch (iCurrent)
	{
		case 0: iNew = iRooms; break; /*** Not used for SNES. ***/
		case 254: iNew = 24; break; /*** SNES only. ***/
		case 255: iNew = 254; break; /*** SNES only. ***/
		default:
			if ((iEditPoP == 3) && (iCurrent == 1))
			{
				iNew = 255;
			} else {
				iNew = iCurrent - 1;
			}
			break;
	}
	iRoomConnections[iChangingBrokenRoom][iChangingBrokenSide] = iNew;
	iChanged++;
	iBrokenRoomLinks = BrokenRoomLinks (0);
	PlaySound ("wav/hum_adj.wav");
}
/*****************************************************************************/
void CurTypeBlocks (void)
/*****************************************************************************/
{
	/* 1 = above space
	 * 2 = above pillar
	 * 3 = above wall
	 * 4 = above gate
	 */

	/*** blue (1, 2, 3, 23) ***/
	if (cCurType == 'b')
	{
		iPillarOne = 0x02;
		iWallOne = 0x04;
		iGateOne = 0x0d;
		iLavaOne = 0x00;
		iDoorTopOne = 0x0d;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x4c;
		iTorchOnSpaceThree = 0x1d;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x22;
		iSpaceTwo[3] = 0x33;
		iSpaceTwo[4] = 0x33;

		iFloorTwo[1] = 0x01;
		iFloorTwo[2] = 0x24;
		iFloorTwo[3] = 0x04;
		iFloorTwo[4] = 0x04;

		iPillarTwo[1] = 0x02;
		iPillarTwo[2] = 0x25;
		iPillarTwo[3] = 0x26;
		iPillarTwo[4] = 0x26;

		iWallTwo[1] = 0x03;
		iWallTwo[2] = 0x23;
		iWallTwo[3] = 0x06;
		iWallTwo[4] = 0x06;

		iGateTwo[1] = 0x0a;
		iGateTwo[2] = 0x0b;
		iGateTwo[3] = 0x0b;
		iGateTwo[4] = 0x0b;

		iTorchOFTwo[1] = 0x1e;
		iTorchOFTwo[2] = 0x53;
		iTorchOFTwo[3] = 0x35;
		iTorchOFTwo[4] = 0x35;

		iDoorTopTwo[1] = 0x03;
		iDoorTopTwo[2] = 0x23;
		iDoorTopTwo[3] = 0x06;
		iDoorTopTwo[4] = 0x06;
	}

	/*** fawn (4, 5, 6, 24) ***/
	if (cCurType == 'f')
	{
		iPillarOne = 0x07;
		iWallOne = 0x02;
		iGateOne = 0x08;
		iLavaOne = 0x00;
		iDoorTopOne = 0x15;
		iTorchOnSpaceOne = 0x1f;
		iTorchOnSpaceTwo = 0x00;
		iTorchOnSpaceThree = 0x1d;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0xff;
		iSpaceTwo[3] = 0xff;
		iSpaceTwo[4] = 0xff;

		iFloorTwo[1] = 0x01;
		iFloorTwo[2] = 0x1f;
		iFloorTwo[3] = 0x02;
		iFloorTwo[4] = 0x02;

		iPillarTwo[1] = 0x07;
		iPillarTwo[2] = 0x09;
		iPillarTwo[3] = 0x08;
		iPillarTwo[4] = 0x08;

		iWallTwo[1] = 0x06;
		iWallTwo[2] = 0x0b;
		iWallTwo[3] = 0x04;
		iWallTwo[4] = 0x1d;

		iGateTwo[1] = 0x0c;
		iGateTwo[2] = 0x1b;
		iGateTwo[3] = 0x1b;
		iGateTwo[4] = 0x1b;

		iTorchOFTwo[1] = 0x0d;
		iTorchOFTwo[2] = 0x28;
		iTorchOFTwo[3] = 0x3a;
		iTorchOFTwo[4] = 0x3a;

		iDoorTopTwo[1] = 0x06;
		iDoorTopTwo[2] = 0x0b;
		iDoorTopTwo[3] = 0x04;
		iDoorTopTwo[4] = 0x2a;
	}

	/*** silver (7, 8, 9, 25) ***/
	if (cCurType == 's')
	{
		iPillarOne = 0x1c;
		iWallOne = 0x30;
		iGateOne = 0x25;
		iLavaOne = 0x00;
		iDoorTopOne = 0x26;
		iTorchOnSpaceOne = 0x05;
		iTorchOnSpaceTwo = 0x00;
		iTorchOnSpaceThree = 0x21;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0xfe;
		iSpaceTwo[3] = 0xff;
		iSpaceTwo[4] = 0xff;

		iFloorTwo[1] = 0x19;
		iFloorTwo[2] = 0x1b;
		iFloorTwo[3] = 0x1d;
		iFloorTwo[4] = 0x1d;

		iPillarTwo[1] = 0x1a;
		iPillarTwo[2] = 0x1c;
		iPillarTwo[3] = 0x1e;
		iPillarTwo[4] = 0x1e;

		iWallTwo[1] = 0x1f;
		iWallTwo[2] = 0x22;
		iWallTwo[3] = 0x18;
		iWallTwo[4] = 0x33;

		iGateTwo[1] = 0x25;
		iGateTwo[2] = 0x27;
		iGateTwo[3] = 0x27;
		iGateTwo[4] = 0x27;

		iTorchOFTwo[1] = 0x23;
		iTorchOFTwo[2] = 0x24;
		iTorchOFTwo[3] = 0x31;
		iTorchOFTwo[4] = 0x31;

		iDoorTopTwo[1] = 0x1f;
		iDoorTopTwo[2] = 0x22;
		iDoorTopTwo[3] = 0x18;
		iDoorTopTwo[4] = 0x26;
	}

	/*** lava (10, 11, 12) ***/
	if (cCurType == 'l')
	{
		iPillarOne = 0x2e;
		iWallOne = 0x2a;
		iGateOne = 0x2f;
		iLavaOne = 0x09;
		iDoorTopOne = 0x30;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x27;
		iTorchOnSpaceThree = 0x1d;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0xff;
		iSpaceTwo[3] = 0xff;
		iSpaceTwo[4] = 0xff;

		iFloorTwo[1] = 0x0c;
		iFloorTwo[2] = 0x16;
		iFloorTwo[3] = 0x0e;
		iFloorTwo[4] = 0x0e;

		iPillarTwo[1] = 0x14;
		iPillarTwo[2] = 0x15;
		iPillarTwo[3] = 0x14;
		iPillarTwo[4] = 0x14;

		iWallTwo[1] = 0x0f;
		iWallTwo[2] = 0x17;
		iWallTwo[3] = 0x0d;
		iWallTwo[4] = 0x0d;

		iGateTwo[1] = 0x18;
		iGateTwo[2] = 0x18;
		iGateTwo[3] = 0x18;
		iGateTwo[4] = 0x18;

		iTorchOFTwo[1] = 0x1a;
		iTorchOFTwo[2] = 0x1a;
		iTorchOFTwo[3] = 0x1a;
		iTorchOFTwo[4] = 0x1a;

		iDoorTopTwo[1] = 0x0f;
		iDoorTopTwo[2] = 0x17;
		iDoorTopTwo[3] = 0x0d;
		iDoorTopTwo[4] = 0x0d;
	}

	/*** green (13, 14, 15) ***/
	if (cCurType == 'g')
	{
		iPillarOne = 0x14;
		iWallOne = 0x0e;
		iGateOne = 0x15;
		iLavaOne = 0x00;
		iDoorTopOne = 0x16;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x21;
		iTorchOnSpaceThree = 0x0b;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x32;
		iSpaceTwo[3] = 0x32;
		iSpaceTwo[4] = 0x32;

		iFloorTwo[1] = 0x01;
		iFloorTwo[2] = 0x09;
		iFloorTwo[3] = 0x02;
		iFloorTwo[4] = 0x02;

		iPillarTwo[1] = 0x08;
		iPillarTwo[2] = 0x07;
		iPillarTwo[3] = 0x08;
		iPillarTwo[4] = 0x08;

		iWallTwo[1] = 0x05;
		iWallTwo[2] = 0x06;
		iWallTwo[3] = 0x04;
		iWallTwo[4] = 0x1a;

		iGateTwo[1] = 0x19;
		iGateTwo[2] = 0x1b;
		iGateTwo[3] = 0x1b;
		iGateTwo[4] = 0x1b;

		iTorchOFTwo[1] = 0x0a;
		iTorchOFTwo[2] = 0x1c;
		iTorchOFTwo[3] = 0x0b;
		iTorchOFTwo[4] = 0x0b;

		iDoorTopTwo[1] = 0x05;
		iDoorTopTwo[2] = 0x06;
		iDoorTopTwo[3] = 0x04;
		iDoorTopTwo[4] = 0x1a;
	}

	/*** umber (16, 17, 18, 26) ***/
	if (cCurType == 'u')
	{
		iPillarOne = 0x06;
		iWallOne = 0x01;
		iGateOne = 0x25;
		iLavaOne = 0x00;
		iDoorTopOne = 0x26;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x44;
		iTorchOnSpaceThree = 0x0b;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x00;
		iSpaceTwo[3] = 0x00;
		iSpaceTwo[4] = 0x00;

		iFloorTwo[1] = 0x01;
		iFloorTwo[2] = 0x07;
		iFloorTwo[3] = 0x02;
		iFloorTwo[4] = 0x02;

		iPillarTwo[1] = 0x03;
		iPillarTwo[2] = 0x08;
		iPillarTwo[3] = 0x0c;
		iPillarTwo[4] = 0x0c;

		iWallTwo[1] = 0x06;
		iWallTwo[2] = 0x0b;
		iWallTwo[3] = 0x0a;
		iWallTwo[4] = 0x09;

		iGateTwo[1] = 0x3c;
		iGateTwo[2] = 0x43;
		iGateTwo[3] = 0x42;
		iGateTwo[4] = 0x42;

		iTorchOFTwo[1] = 0x3a;
		iTorchOFTwo[2] = 0x07;
		iTorchOFTwo[3] = 0x02;
		iTorchOFTwo[4] = 0x02;

		iDoorTopTwo[1] = 0x06;
		iDoorTopTwo[2] = 0x0b;
		iDoorTopTwo[3] = 0x0a;
		iDoorTopTwo[4] = 0x09;
	}

	/*** marble (19, 27) ***/
	if (cCurType == 'm')
	{
		iPillarOne = 0x1c;
		iWallOne = 0x0f;
		iGateOne = 0x1b;
		iLavaOne = 0x00;
		iDoorTopOne = 0x1b;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x12;
		iTorchOnSpaceThree = 0x22;
		iTorchOFThree = 0x22;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x39;
		iSpaceTwo[3] = 0x0e;
		iSpaceTwo[4] = 0x0e;

		iFloorTwo[1] = 0x01;
		iFloorTwo[2] = 0x03;
		iFloorTwo[3] = 0x02;
		iFloorTwo[4] = 0x02;

		iPillarTwo[1] = 0x0a;
		iPillarTwo[2] = 0x04;
		iPillarTwo[3] = 0x0a;
		iPillarTwo[4] = 0x0a;

		iWallTwo[1] = 0x06;
		iWallTwo[2] = 0x07;
		iWallTwo[3] = 0x05;
		iWallTwo[4] = 0x08;

		iGateTwo[1] = 0x09;
		iGateTwo[2] = 0x0b;
		iGateTwo[3] = 0x0b;
		iGateTwo[4] = 0x0b;

		iTorchOFTwo[1] = 0x0c;
		iTorchOFTwo[2] = 0x16;
		iTorchOFTwo[3] = 0x02;
		iTorchOFTwo[4] = 0x02;

		iDoorTopTwo[1] = 0x06;
		iDoorTopTwo[2] = 0x07;
		iDoorTopTwo[3] = 0x05;
		iDoorTopTwo[4] = 0x08;
	}

	/*** hallway (20) ***/
	if (cCurType == 'h')
	{
		iPillarOne = 0x06;
		iWallOne = 0x06;
		iGateOne = 0x06;
		iLavaOne = 0x00;
		iDoorTopOne = 0x06;
		iTorchOnSpaceOne = 0x11;
		iTorchOnSpaceTwo = 0x00;
		iTorchOnSpaceThree = 0x1d;
		iTorchOFThree = 0x0b;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x00;
		iSpaceTwo[3] = 0x00;
		iSpaceTwo[4] = 0x00;

		iFloorTwo[1] = 0x04;
		iFloorTwo[2] = 0x04;
		iFloorTwo[3] = 0x04;
		iFloorTwo[4] = 0x04;

		iPillarTwo[1] = 0x10;
		iPillarTwo[2] = 0x10;
		iPillarTwo[3] = 0x10;
		iPillarTwo[4] = 0x10;

		iWallTwo[1] = 0x0c;
		iWallTwo[2] = 0x0c;
		iWallTwo[3] = 0x0c;
		iWallTwo[4] = 0x0c;

		iGateTwo[1] = 0x10;
		iGateTwo[2] = 0x10;
		iGateTwo[3] = 0x10;
		iGateTwo[4] = 0x10;

		iTorchOFTwo[1] = 0x03;
		iTorchOFTwo[2] = 0x03;
		iTorchOFTwo[3] = 0x03;
		iTorchOFTwo[4] = 0x03;

		iDoorTopTwo[1] = 0x0c;
		iDoorTopTwo[2] = 0x0c;
		iDoorTopTwo[3] = 0x0c;
		iDoorTopTwo[4] = 0x0c;
	}

	/*** jaffar (21) ***/
	if (cCurType == 'j')
	{
		iPillarOne = 0x00;
		iWallOne = 0x00;
		iGateOne = 0x00;
		iLavaOne = 0x00;
		iDoorTopOne = 0x00;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x00;
		iTorchOnSpaceThree = 0x1d;
		iTorchOFThree = 0x1d;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x00;
		iSpaceTwo[3] = 0x00;
		iSpaceTwo[4] = 0x00;

		iFloorTwo[1] = 0x00;
		iFloorTwo[2] = 0x00;
		iFloorTwo[3] = 0x00;
		iFloorTwo[4] = 0x00;

		iPillarTwo[1] = 0x00;
		iPillarTwo[2] = 0x00;
		iPillarTwo[3] = 0x00;
		iPillarTwo[4] = 0x00;

		iWallTwo[1] = 0x00;
		iWallTwo[2] = 0x00;
		iWallTwo[3] = 0x00;
		iWallTwo[4] = 0x00;

		iGateTwo[1] = 0x00;
		iGateTwo[2] = 0x00;
		iGateTwo[3] = 0x00;
		iGateTwo[4] = 0x00;

		iTorchOFTwo[1] = 0x00;
		iTorchOFTwo[2] = 0x00;
		iTorchOFTwo[3] = 0x00;
		iTorchOFTwo[4] = 0x00;

		iDoorTopTwo[1] = 0x00;
		iDoorTopTwo[2] = 0x00;
		iDoorTopTwo[3] = 0x00;
		iDoorTopTwo[4] = 0x00;
	}

	/*** intro (22) ***/
	if (cCurType == 'i')
	{
		iPillarOne = 0x1c;
		iWallOne = 0x0f;
		iGateOne = 0x1b;
		iLavaOne = 0x00;
		iDoorTopOne = 0x1b;
		iTorchOnSpaceOne = 0x00;
		iTorchOnSpaceTwo = 0x14;
		iTorchOnSpaceThree = 0x0b;
		iTorchOFThree = 0x22;

		iSpaceTwo[1] = 0x00;
		iSpaceTwo[2] = 0x39;
		iSpaceTwo[3] = 0x0e;
		iSpaceTwo[4] = 0x0e;

		iFloorTwo[1] = 0x01;
		iFloorTwo[2] = 0x03;
		iFloorTwo[3] = 0x02;
		iFloorTwo[4] = 0x02;

		iPillarTwo[1] = 0x0a;
		iPillarTwo[2] = 0x04;
		iPillarTwo[3] = 0x0a;
		iPillarTwo[4] = 0x0a;

		iWallTwo[1] = 0x06;
		iWallTwo[2] = 0x07;
		iWallTwo[3] = 0x05;
		iWallTwo[4] = 0x08;

		iGateTwo[1] = 0x09;
		iGateTwo[2] = 0x0b;
		iGateTwo[3] = 0x0b;
		iGateTwo[4] = 0x0b;

		iTorchOFTwo[1] = 0x0c;
		iTorchOFTwo[2] = 0x16;
		iTorchOFTwo[3] = 0x11;
		iTorchOFTwo[4] = 0x11;

		iDoorTopTwo[1] = 0x06;
		iDoorTopTwo[2] = 0x07;
		iDoorTopTwo[3] = 0x05;
		iDoorTopTwo[4] = 0x08;
	}
}
/*****************************************************************************/
void ClearRoom (void)
/*****************************************************************************/
{
	int iTemp;
	int iTile;

	/*** Remove tiles. ***/
	for (iTemp = 1; iTemp <= 30; iTemp++)
	{
		switch (iEditPoP)
		{
			case 1:
				SetLocation (iCurRoom, iTemp, 0, 0, 0, 0, 0);
				break;
			case 2:
				if (cCurType == 'o')
					{ SetLocation (iCurRoom, iTemp, 0, 0, -1, -1, -1); }
						else { SetLocation (iCurRoom, iTemp, 0, 0, 0, 0, 0); }
				break;
			case 3:
				iBlock1A[iCurRoom][iTemp - 1] = 0x00;
				iBlock2A[iCurRoom][iTemp - 1] = 0x00;
				iBlock3A[iCurRoom][iTemp - 1] = 0x00;
				iBlock4A[iCurRoom][iTemp - 1] = 0x00;
				iBackA[iCurRoom][iTemp - 1] = 0x00;
				break;
		}
	}

	/*** Remove guards and music. ***/
	switch (iEditPoP)
	{
		case 1:
			sGuardLocations[iCurRoom - 1] = 30;
			break;
		case 2:
			for (iTile = 0; iTile < 30; iTile++)
				{ sMusic[((iCurRoom - 1) * 30) + iTile] = 0; }
			iStaticGuards_Amount[iCurRoom - 1] = 0;
			iDynamicGuards_Sets[iCurRoom - 1] = 0;
			break;
		case 3:
			sGuardLocations[iCurRoom - 1] = 0xff;
			break;
	}

	PlaySound ("wav/ok_close.wav");
	iChanged++;
}
/*****************************************************************************/
void ShowArrow (char *sWhat, char cDir)
/*****************************************************************************/
{
	int iSizeX, iSizeY;
	int iWhat;

	if ((cDir == 'l') || (cDir == 'r'))
	{
		iSizeX = 52; iSizeY = 41;
	} else {
		iSizeX = 41; iSizeY = 52;
	}

	iWhat = 0;

	if (strcmp (sWhat, "exit") == 0)
	{
		switch (cDir)
		{
			case 'l': iWhat = 7; break;
			case 'r': iWhat = 8; break;
			case 'u': iWhat = 9; break;
			case 'd': iWhat = 10; break;
		}
	}

	if (strcmp (sWhat, "checkp") == 0)
	{
		switch (cDir)
		{
			case 'l': iWhat = 11; break;
			case 'r': iWhat = 12; break;
			case 'u': iWhat = 13; break;
			case 'd': iWhat = 14; break;
		}
	}

	if (iWhat == 0)
	{
		printf ("[ WARN ] Strange arrow: %s %c!\n", sWhat, cDir);
	} else {
		ShowImage (-16, (int[]){iWhat, 0, 0, 0}, ascreen,
			118, 0, 0, iSizeX, iSizeY);
	}
}
/*****************************************************************************/
void PreLoadTilesSNES (char cType)
/*****************************************************************************/
{
	char sCurDir[MAX_CURDIR + 2];
	int iTiles;
	DIR *dDir;
	struct dirent *stDirent;
	char sTileBlocks[20 + 2];

	GetCurDir (cType, sCurDir);
	dDir = opendir (sCurDir);
	iTiles = 0;
	while ((stDirent = readdir (dDir)) != NULL)
	{
		if ((strcmp (stDirent->d_name, ".") != 0) &&
			(strcmp (stDirent->d_name, "..") != 0))
		{
			if (strlen (stDirent->d_name) == 17)
			{
				snprintf (sTileBlocks, 20, "%c%c_%c%c_%c%c_%c%c",
					stDirent->d_name[2], stDirent->d_name[3],
					stDirent->d_name[5], stDirent->d_name[6],
					stDirent->d_name[8], stDirent->d_name[9],
					stDirent->d_name[11], stDirent->d_name[12]);
				switch (cType)
				{
					case 'b':
						PreLoadSet (PNG_BLUE, 'b', sTileBlocks, imgtilesblue[iTiles]);
						snprintf (sTileBlocksBlue[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'f':
						PreLoadSet (PNG_FAWN, 'f', sTileBlocks, imgtilesfawn[iTiles]);
						snprintf (sTileBlocksFawn[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 's':
						PreLoadSet (PNG_SILVER, 's', sTileBlocks, imgtilessilver[iTiles]);
						snprintf (sTileBlocksSilver[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'l':
						PreLoadSet (PNG_LAVA, 'l', sTileBlocks, imgtileslava[iTiles]);
						snprintf (sTileBlocksLava[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'g':
						PreLoadSet (PNG_GREEN, 'g', sTileBlocks, imgtilesgreen[iTiles]);
						snprintf (sTileBlocksGreen[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'u':
						PreLoadSet (PNG_UMBER, 'u', sTileBlocks, imgtilesumber[iTiles]);
						snprintf (sTileBlocksUmber[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'm':
						PreLoadSet (PNG_MARBLE, 'm', sTileBlocks, imgtilesmarble[iTiles]);
						snprintf (sTileBlocksMarble[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'h':
						PreLoadSet (PNG_HALLWAY, 'h', sTileBlocks,
							imgtileshallway[iTiles]);
						snprintf (sTileBlocksHallway[iTiles], MAX_TILES, "%s",
							sTileBlocks);
						break;
					case 'j':
						PreLoadSet (PNG_JAFFAR, 'j', sTileBlocks, imgtilesjaffar[iTiles]);
						snprintf (sTileBlocksJaffar[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
					case 'i':
						PreLoadSet (PNG_INTRO, 'i', sTileBlocks, imgtilesintro[iTiles]);
						snprintf (sTileBlocksIntro[iTiles], MAX_TILES, "%s", sTileBlocks);
						break;
				}
				iTiles++;
			}
		}
	}
	closedir (dDir);

	switch (cType)
	{
		case 'b': iTilesBlue = iTiles; break;
		case 'f': iTilesFawn = iTiles; break;
		case 's': iTilesSilver = iTiles; break;
		case 'l': iTilesLava = iTiles; break;
		case 'g': iTilesGreen = iTiles; break;
		case 'u': iTilesUmber = iTiles; break;
		case 'm': iTilesMarble = iTiles; break;
		case 'h': iTilesHallway = iTiles; break;
		case 'j': iTilesJaffar = iTiles; break;
		case 'i': iTilesIntro = iTiles; break;
	}
}
/*****************************************************************************/
void GetCurDir (char cType, char *sCurDir)
/*****************************************************************************/
{
	switch (cType)
	{
		case 'b': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_BLUE); break;
		case 'f': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_FAWN); break;
		case 's': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_SILVER); break;
		case 'l': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_LAVA); break;
		case 'g': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_GREEN); break;
		case 'u': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_UMBER); break;
		case 'm': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_MARBLE); break;
		case 'h': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_HALLWAY); break;
		case 'j': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_JAFFAR); break;
		case 'i': snprintf (sCurDir, MAX_CURDIR, "%s", PNG_INTRO); break;
		default:
			printf ("[ WARN ] Strange cType: %c!\n", cType);
			snprintf (sCurDir, MAX_CURDIR, "%s", PNG_BLUE); /*** As a fallback. ***/
			break;
	}
}
/*****************************************************************************/
void UpdateTileAboveMe (int iRoom, int iLocation)
/*****************************************************************************/
{
	int iUpdate;
	int iAboveRoom, iAboveLoc;
	int iAboveBlock[4 + 2], iAboveMod1;
	int iTileNr;

	CurTypeBlocks();

	/*** This is only here to prevent compiler warnings. ***/
	iAboveRoom = 0;
	iAboveLoc = 0;
	iAboveBlock[1] = 0x00;
	iAboveBlock[2] = 0x00;
	iAboveBlock[3] = 0x00;
	iAboveBlock[4] = 0x00;
	iAboveMod1 = 0x00;

	iUpdate = 0;
	if ((iLocation >= 11) && (iLocation <= 30))
	{
		iAboveRoom = iRoom;
		iAboveLoc = iLocation - 10 - 1;
		iAboveBlock[1] = iBlock1A[iAboveRoom][iAboveLoc];
		iAboveBlock[2] = iBlock2A[iAboveRoom][iAboveLoc];
		iAboveBlock[3] = iBlock3A[iAboveRoom][iAboveLoc];
		iAboveBlock[4] = iBlock4A[iAboveRoom][iAboveLoc];
		iAboveMod1 = iModifierA[iAboveRoom][iAboveLoc][1];
		iUpdate = 1;
	}
	if ((iLocation >= 1) && (iLocation <= 10))
	{
		if ((iRoomConnections[iRoom][3] != 254) &&
			(iRoomConnections[iRoom][3] != 255))
		{
			iAboveRoom = iRoomConnections[iRoom][3];
			iAboveLoc = iLocation + 20 - 1;
			iAboveBlock[1] = iBlock1A[iAboveRoom][iAboveLoc];
			iAboveBlock[2] = iBlock2A[iAboveRoom][iAboveLoc];
			iAboveBlock[3] = iBlock3A[iAboveRoom][iAboveLoc];
			iAboveBlock[4] = iBlock4A[iAboveRoom][iAboveLoc];
			iAboveMod1 = iModifierA[iAboveRoom][iAboveLoc][1];
			iUpdate = 1;
		}
	}

	if (iUpdate == 1)
	{
		/*** No need for CurTypeBlocks() here. ***/
		iTileNr = GetTileNrSNES (iAboveBlock[1], iAboveBlock[2],
			iAboveBlock[3], iAboveBlock[4], iAboveMod1);
		if (iTileNr != 0) /*** If it is not a custom tile... ***/
		{
			UseTile (iTileNr, iAboveLoc + 1, iAboveRoom, -1);
		}
	}
}
/*****************************************************************************/
int GetTileNr (int iTileC, int iMod1)
/*****************************************************************************/
{
	/* For native tiles, this function returns 10000+.
	 * If this function returns 25 or 50, you may want to set iChangeEvent
	 * to iMod1.
	 */

	int iTile;

	iTile = iTileC;
	if (iTile >= 32) { iTile-=32; }

	/*** first row ***/
	if ((iTile == 0) && (iMod1 == 0)) { return (1); }
	if ((iTile == 0) && (iMod1 == 1)) { return (2); }
	if ((iTile == 0) && (iMod1 == 2)) { return (3); }
	if ((iTile == 0) && (iMod1 == 3)) { return (4); }
	if ((iTile == 0) && (iMod1 == 255)) { return (5); }
	if ((iTile == 1) && (iMod1 == 0)) { return (6); }
	if ((iTile == 1) && (iMod1 == 1)) { return (7); }
	if ((iTile == 1) && (iMod1 == 2)) { return (8); }
	if ((iTile == 1) && (iMod1 == 3)) { return (9); }
	if ((iTile == 1) && (iMod1 == 255)) { return (10); }
	if ((iTile == 2) && (iMod1 == 0)) { return (11); }
	if ((iTile == 2) && (iMod1 == 1)) { return (12); }
	if ((iTile == 2) && (iMod1 == 2)) { return (13); }

	/*** second row ***/
	if ((iTile == 2) && (iMod1 == 3)) { return (14); }
	if ((iTile == 2) && (iMod1 == 4)) { return (15); }
	if ((iTile == 2) && (iMod1 == 5)) { return (16); }
	if ((iTile == 2) && (iMod1 == 6)) { return (17); }
	if ((iTile == 2) && (iMod1 == 7)) { return (18); }
	if ((iTile == 2) && (iMod1 == 8)) { return (19); }
	if ((iTile == 2) && (iMod1 == 9)) { return (20); }
	if ((iTile == 3) && (iMod1 == 0)) { return (21); }
	/*** Closed gate per the docs (mod 0) and game (mod 2). ***/
	if ((iTile == 4) && ((iMod1 == 0) || (iMod1 == 2))) { return (22); }
	if ((iTile == 4) && (iMod1 == 1)) { return (23); }
	if ((iTile == 5) && (iMod1 == 0)) { return (24); }
	if (iTile == 6) { return (25); } /*** Drop button. ***/
	if ((iTile == 7) && (iMod1 == 0)) { return (26); }

	/*** third row ***/
	if ((iTile == 7) && (iMod1 == 1)) { return (27); }
	if ((iTile == 7) && (iMod1 == 2)) { return (28); }
	if ((iTile == 7) && (iMod1 == 3)) { return (29); }
	if ((iTile == 8) && (iMod1 == 0)) { return (30); }
	if ((iTile == 9) && (iMod1 == 0)) { return (31); }
	if ((iTile == 10) && (iMod1 == 0)) { return (32); }
	if ((iTile == 10) && (iMod1 == 1)) { return (33); }
	if ((iTile == 10) && (iMod1 == 2)) { return (34); }
	if ((iTile == 10) && (iMod1 == 3)) { return (35); }
	if ((iTile == 10) && (iMod1 == 4)) { return (36); }
	if ((iTile == 10) && (iMod1 == 5)) { return (37); }
	if ((iTile == 10) && (iMod1 == 6)) { return (38); }
	/*** Check against iTileC for the loose floor. ***/
	if ((iTileC == 11) && (iMod1 == 0)) { return (39); }

	/*** fourth row ***/
	if ((iTile == 12) && (iMod1 == 0)) { return (40); }
	if ((iTile == 12) && (iMod1 == 1)) { return (41); }
	if ((iTile == 12) && (iMod1 == 2)) { return (42); }
	if ((iTile == 12) && (iMod1 == 3)) { return (43); }
	if ((iTile == 12) && (iMod1 == 4)) { return (44); }
	if ((iTile == 12) && (iMod1 == 5)) { return (45); }
	if ((iTile == 12) && (iMod1 == 6)) { return (46); }
	if ((iTile == 12) && (iMod1 == 7)) { return (47); }
	if ((iTile == 13) && (iMod1 == 0)) { return (48); }
	if ((iTile == 14) && (iMod1 == 0)) { return (49); }
	if (iTile == 15) { return (50); } /*** Raise button. ***/
	if ((iTile == 16) && (iMod1 == 0)) { return (51); }
	if ((iTile == 17) && (iMod1 == 0)) { return (52); }

	/*** fifth row ***/
	if ((iTile == 18) && (iMod1 == 0)) { return (53); }
	if ((iTile == 18) && (iMod1 == 1)) { return (54); }
	if ((iTile == 18) && (iMod1 == 2)) { return (55); }
	if ((iTile == 18) && (iMod1 == 3)) { return (56); }
	if ((iTile == 18) && (iMod1 == 4)) { return (57); }
	if ((iTile == 18) && (iMod1 == 5)) { return (58); }
	if ((iTile == 19) && (iMod1 == 0)) { return (59); }
	if ((iTile == 20) && (iMod1 == 0)) { return (60); }
	if ((iTile == 20) && (iMod1 == 1)) { return (61); }
	if ((iTile == 21) && (iMod1 == 0)) { return (62); }
	if ((iTile == 22) && (iMod1 == 0)) { return (63); }
	if ((iTile == 23) && (iMod1 == 0)) { return (64); }
	if ((iTile == 24) && (iMod1 == 0)) { return (65); }

	/*** sixth row ***/
	if ((iTile == 25) && (iMod1 == 0)) { return (66); }
	if ((iTile == 26) && (iMod1 == 0)) { return (67); }
	if ((iTile == 27) && (iMod1 == 0)) { return (68); }
	if ((iTile == 28) && (iMod1 == 0)) { return (69); }
	if ((iTile == 29) && (iMod1 == 0)) { return (70); }
	if ((iTile == 30) && (iMod1 == 0)) { return (71); }
	/*** Check against iTileC for the stuck loose floor. ***/
	if ((iTileC == 43) && (iMod1 == 0)) { return (72); }

	/*** native, tab 01/12 ***/
	if ((iTile == 0) && (iMod1 == 12)) { return (10101); }
	if ((iTile == 0) && (iMod1 == 4)) { return (10102); }
	if ((iTile == 0) && (iMod1 == 13)) { return (10103); }
	if ((iTile == 0) && (iMod1 == 5)) { return (10104); }
	if ((iTile == 1) && (iMod1 == 6)) { return (10105); }
	if ((iTile == 1) && (iMod1 == 14)) { return (10106); }
	if ((iTile == 1) && (iMod1 == 13)) { return (10107); }
	if ((iTile == 1) && (iMod1 == 5)) { return (10108); }
	if ((iTile == 20) && (iMod1 == 6)) { return (10109); }
	if ((iTile == 20) && (iMod1 == 14)) { return (10110); }
	if ((iTile == 20) && (iMod1 == 12)) { return (10111); }
	if ((iTile == 20) && (iMod1 == 4)) { return (10112); }
	/***/
	/* The following tiles aren't actually shown on the tab.
	 * But they do exist, e.g. could have been added manually as custom tiles.
	 */
	if ((iTile == 0) && (iMod1 == 50)) { return (10141); }
	if ((iTile == 0) && (iMod1 == 51)) { return (10142); }
	if ((iTile == 0) && (iMod1 == 52)) { return (10143); }
	if ((iTile == 0) && (iMod1 == 53)) { return (10144); }
	if ((iTile == 1) && (iMod1 == 50)) { return (10145); }
	if ((iTile == 1) && (iMod1 == 51)) { return (10146); }
	if ((iTile == 1) && (iMod1 == 52)) { return (10147); }
	if ((iTile == 1) && (iMod1 == 53)) { return (10148); }

	/*** native, tab 02/12 ***/
	if ((iTile == 19) && ((iMod1 >= 1) && (iMod1 <= 63))) { return (10201); }
	if ((iTile == 30) && ((iMod1 >= 1) && (iMod1 <= 63))) { return (10202); }

	/*** native, tab 03/12 ***/
	if ((iTile == 23) && (iMod1 != 0)) { return (10301); }
	if ((iTile == 24) && (iMod1 == 1)) { return (10302); }

	/*** native, tab 12/12 ***/
	if ((iTile == 1) && (iMod1 == 4)) { return (11201); }
	if ((iTile == 1) && (iMod1 == 7)) { return (11202); }
	if ((iTile == 1) && (iMod1 == 8)) { return (11203); }
	if ((iTile == 1) && (iMod1 == 9)) { return (11204); }
	if ((iTile == 31) && (iMod1 == 0)) { return (11205); }

	return (0);
}
/*****************************************************************************/
int GetTileNrSNES (int iB1, int iB2, int iB3, int iB4, int iMod1)
/*****************************************************************************/
{
	int iRet;
	int iU;

	iRet = 0;
	for (iU = 1; iU <= 4; iU++)
	{
		/*********/
		/* Row 1 */
		/*********/
		if ((iB1 == 0x00) && (iB2 == 0x00) &&
			(iB3 == 0x00) && (iB4 == 0x00)) { iRet = 1; } /*** space ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x01)) { iRet = 2; } /*** floor ***/
		if ((iB1 == iWallOne) && (iB2 == iWallTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x02)) { iRet = 3; } /*** wall ***/
		if ((iB1 == iPillarOne) && (iB2 == iPillarTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x01)) { iRet = 4; } /*** pillar ***/
		if ((iB1 == 0x00) && (iB2 == iSpaceTwo[iU]) &&
			(iB3 == 0x02) && (iB4 == 0x00)) { iRet = 5; } /*** loose ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x17) && (iB4 == 0x01)) { iRet = 6; } /*** debris ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x00)) { iRet = 7; } /*** fake floor; space ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x1b) && (iB4 == 0x01)) { iRet = 8; } /*** fake floor; sdo ***/
		if ((iB1 == iWallOne) && (iB2 == iWallTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x00)) { iRet = 9; } /*** fake wall; space ***/
		if ((iB1 == 0x00) && (iB2 == 0x00) &&
			(iB3 == 0x00) && (iB4 == 0x01)) { iRet = 10; } /*** fake space; fl ***/
		if ((iB1 == iWallOne) && (iB2 == iWallTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x01)) { iRet = 11; } /*** fake wall; floor ***/
		if ((iB1 == 0x00) && (iB2 == 0x00) &&
			(iB3 == 0x00) && (iB4 == 0x02)) { iRet = 12; } /*** fake space; wall ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x00) && (iB4 == 0x02)) { iRet = 13; } /*** fake floor; wall ***/
		/*********/
		/* Row 2 */
		/*********/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x04) && (iB4 == 0x01)) { iRet = 14; } /*** raise ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x05) && (iB4 == 0x01)) { iRet = 15; } /*** drop ***/
		if ((iB1 == iGateOne) && (iB2 == iGateTwo[iU]) &&
			(iB3 == 0x06) && (iB4 == 0x01) && (iMod1 == 0))
			{ iRet = 16; } /*** gate; 0% (closed) ***/
		if ((iB1 == iGateOne) && (iB2 == iGateTwo[iU]) &&
			(iB3 == 0x06) && (iB4 == 0x01) && (iMod1 != 0) && (iMod1 < 188))
			{ iRet = 17; } /*** gate; % ***/
		if ((iB1 == iGateOne) && (iB2 == iGateTwo[iU]) &&
			(iB3 == 0x06) && (iB4 == 0x01) && (iMod1 >= 188))
			{ iRet = 18; } /*** gate; 100% (open) ***/
		if ((iB1 == iDoorTopOne) && (iB2 == iDoorTopTwo[iU]) &&
			(iB3 == 0x18) && (iB4 == 0x00)) { iRet = 19; } /*** gate top ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x24) && (iB4 == 0x01)) { iRet = 20; } /*** level door begin ***/
		/*** The level door begin set is never selected. ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x07) && (iB4 == 0x01)) { iRet = 22; } /*** level door end ***/
		/*** The level door end set is never selected. ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x23) && (iB4 == 0x01)) { iRet = 24; } /*** teleport ***/
		/*** The teleport set is never selected. ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x0a) && (iB4 == 0x01)) { iRet = 26; } /*** sword ***/
		/*********/
		/* Row 3 */
		/*********/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x0c) && (iB4 == 0x01)) { iRet = 27; } /*** chomper ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x0e) && (iB4 == 0x01)) { iRet = 28; } /*** spike ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x0d) && (iB4 == 0x01)) { iRet = 29; } /*** guillotine ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x10) && (iB4 == 0x01)) { iRet = 30; } /*** crusher ***/
		if ((iB1 == iLavaOne) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x27) && (iB4 == 0x01)) { iRet = 31; } /*** lava ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x19) && (iB4 == 0x01)) { iRet = 32; } /*** fire ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x1e) && (iB4 == 0x01)) { iRet = 33; } /*** spinning log ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x20) && (iB4 == 0x01)) { iRet = 34; } /*** stars ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x08) && (iB4 == 0x01)) { iRet = 35; } /*** mirror ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x2b) && (iB4 == 0x01)) { iRet = 36; } /*** <<< ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x2a) && (iB4 == 0x01)) { iRet = 37; } /*** >>> ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x09) && (iB4 == 0x01)) { iRet = 38; } /*** skeleton ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x28) && (iB4 == 0x01)) { iRet = 39; } /*** skeleton c ***/
		/*********/
		/* Row 4 */
		/*********/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x12) && (iB4 == 0x01)) { iRet = 40; } /*** heal potion ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x13) && (iB4 == 0x01)) { iRet = 41; } /*** life potion ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x14) && (iB4 == 0x01)) { iRet = 42; } /*** hurt potion ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x15) && (iB4 == 0x01)) { iRet = 43; } /*** upside down p ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x16) && (iB4 == 0x01)) { iRet = 44; } /*** slow fall potion ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x1a) && (iB4 == 0x01)) { iRet = 45; } /*** potion of warp ***/
		if ((iB1 == 0x00) && (iB2 == iFloorTwo[iU]) &&
			(iB3 == 0x1c) && (iB4 == 0x01)) { iRet = 46; } /*** kill potion ***/
		if ((iB1 == 0x00) && (iB2 == iTorchOFTwo[iU]) &&
			(iB3 == iTorchOFThree) && (iB4 == 0x01))
			{ iRet = 47; } /*** torch (on floor) ***/
		if ((iB1 == iTorchOnSpaceOne) && (iB2 == iTorchOnSpaceTwo) &&
			(iB3 == iTorchOnSpaceThree) && (iB4 == 0x00))
			{ iRet = 48; } /*** torch (on space) ***/
	}

	return (iRet);
}
/*****************************************************************************/
int GetTileNrSNESApprox (int iB3, int iB4, int iMod1)
/*****************************************************************************/
{
	int iThing;

	switch (iB3)
	{
		case 0x00: /*** no object ***/
			switch (iB4)
			{
				case 0x00: iThing = 1; break; /*** space ***/
				case 0x01: iThing = 2; break; /*** floor ***/
				case 0x02: iThing = 3; break; /*** wall ***/
			}
			break;
		/*** 0x01 = unused ***/
		case 0x02: iThing = 5; break; /*** loose (mod 1=hl) ***/
		/*** 0x03 = unused ***/
		case 0x04: iThing = 14; break; /*** raise ***/
		case 0x05: iThing = 15; break; /*** drop ***/
		case 0x06: /*** gate ***/
			switch (iMod1)
			{
				case 0x00: iThing = 16; break; /*** closed ***/
				case 0xff: iThing = 18; break; /*** open ***/
				default: iThing = 17; break; /*** % ***/
			}
			break;
		case 0x07: iThing = 22; break; /*** level door end (single) ***/
		case 0x08: iThing = 35; break; /*** mirror ***/
		case 0x09: iThing = 38; break; /*** skeleton ***/
		case 0x0a: iThing = 26; break; /*** sword ***/
		case 0x0b: case 0x1d: case 0x21: case 0x22:
			switch (iB4)
			{
				case 0x00: iThing = 48; break; /*** space ***/
				case 0x01: iThing = 47; break; /*** floor ***/
			}
			break;
		case 0x0c: iThing = 27; break; /*** chomper (mod 2=hf, 5=hl) ***/
		case 0x0d: iThing = 29; break; /*** guillotine (mod 1=hl, 2=hf) ***/
		case 0x0e: iThing = 28; break; /*** spike (mod 4=hf, 9=hl) ***/
		/*** 0x0f = unused ***/
		case 0x10: iThing = 30; break; /*** crusher (mod 1=hl, 3=hf) ***/
		/*** 0x11 = unused ***/
		case 0x12: iThing = 40; break; /*** heal potion ***/
		case 0x13: iThing = 41; break; /*** life potion ***/
		case 0x14: iThing = 42; break; /*** hurt potion ***/
		case 0x15: iThing = 43; break; /*** flip potion ***/
		case 0x16: iThing = 44; break; /*** float potion ***/
		case 0x17: iThing = 6; break; /*** debris ***/
		case 0x18: iThing = 19; break; /*** gate top ***/
		case 0x19: iThing = 32; break; /*** fire ***/
		case 0x1a: iThing = 45; break; /*** warp potion ***/
		case 0x1b: /*** down only ***/
			switch (iB4)
			{
				/*** Assumption: tile looks like a floor. ***/
				case 0x00: iThing = 8; break; /*** space ***/
			}
			break;
		case 0x1c: iThing = 46; break; /*** kill potion ***/
		/*** 0x1d: see case 0x0b ***/
		case 0x1e: iThing = 33; break; /*** spinning log (mod 1=hl, 3=hf) ***/
		/*** 0x1f = unused ***/
		case 0x20: iThing = 34; break; /*** stars ***/
		/*** 0x21: see case 0x0b ***/
		/*** 0x22: see case 0x0b ***/
		case 0x23: iThing = 24; break; /*** teleport ***/
		case 0x24: iThing = 20; break; /*** level door begin (single) ***/
		/*** 0x25 = unused ***/
		/*** 0x26 = unused ***/
		case 0x27: iThing = 31; break; /*** lava ***/
		case 0x28: iThing = 39; break; /*** skeleton continue ***/
		/*** 0x29 = ? ***/
		case 0x2a: iThing = 37; break; /*** >>> ***/
		case 0x2b: iThing = 36; break; /*** <<< ***/
	}

	return (iThing);
}
/*****************************************************************************/
int CompressedLevelSize (int iFd, int iLevel)
/*****************************************************************************/
{
	int iLevelAddress;
	char sWhat[100 + 2];
	unsigned char sGet[720 + 2];

	iLevelAddress = GetResourceAddress (iFd, iLevel + 40);
	LSeek (iFd, iLevelAddress);
	iReadFromFile = 0;
	snprintf (sWhat, 100, "Size Level %i", iLevel);

	Decompress (iFd, sWhat, 720, sGet);
	Decompress (iFd, sWhat, 720, sGet);
	Decompress (iFd, sWhat, 720, sGet);
	Decompress (iFd, sWhat, 256, sGet);
	Decompress (iFd, sWhat, 256, sGet);
	Decompress (iFd, sWhat, 256, sGet);
	Decompress (iFd, sWhat, 256, sGet);
	Decompress (iFd, sWhat, 244, sGet);
	Decompress (iFd, sWhat, 256, sGet);
	Decompress (iFd, sWhat, 256, sGet);

	return (iReadFromFile);
}
/*****************************************************************************/
void LSeek (int iFd, int iOffset)
/*****************************************************************************/
{
	if (iEditPoP != 3) { iSMCHeader = 0; }
	lseek (iFd, iOffset + (iSMCHeader * 0x200), SEEK_SET);
}
/*****************************************************************************/
void EnvNrAsName (int iEnvNr, char *sLevelName)
/*****************************************************************************/
{
	if (iEditPoP == 1)
	{
		switch (iEnvNr)
		{
			case 0:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "dungeon"); break;
			case 1:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "palace"); break;
		}
	}

	if (iEditPoP == 3)
	{
		switch (iEnvNr)
		{
			case 0x00:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "blue"); break;
			case 0x01:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "fawn"); break;
			case 0x02:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "silver"); break;
			case 0x03:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "lava"); break;
			case 0x04:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "green"); break;
			case 0x05:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "umber"); break;
			case 0x06:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "marble"); break;
			case 0x07:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "hallway"); break;
			case 0x08:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "jaffar"); break;
			case 0x09:
				snprintf (sLevelName, MAX_LEVELNAME, "%s", "intro"); break;
		}
	}
}
/*****************************************************************************/
void ForceSpecialsToMatchEnv (void)
/*****************************************************************************/
{
	char sBlock[20 + 2];

	/*** 255 ***/
	snprintf (sBlock, 20, "%02x_%02x_%02x_%02x",
		arSpecial255[0], arSpecial255[1], arSpecial255[2], arSpecial255[3]);
	switch (cCurType)
	{
		case 'b':
			if ((strcmp (sBlock, "01_06_00_02") != 0) &&
				(strcmp (sBlock, "03_06_00_02") != 0))
			{
				arSpecial255[0] = 0x01; arSpecial255[1] = 0x06;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 'f':
			if (strcmp (sBlock, "02_04_00_02") != 0)
			{
				arSpecial255[0] = 0x02; arSpecial255[1] = 0x04;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 's':
			if (strcmp (sBlock, "2b_18_00_02") != 0)
			{
				arSpecial255[0] = 0x2b; arSpecial255[1] = 0x18;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 'l':
			if ((strcmp (sBlock, "2a_0d_00_02") != 0) &&
				(strcmp (sBlock, "2b_0d_00_02") != 0))
			{
				arSpecial255[0] = 0x2a; arSpecial255[1] = 0x0d;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 'g':
			if (strcmp (sBlock, "ff_04_00_02") != 0)
			{
				arSpecial255[0] = 0xff; arSpecial255[1] = 0x04;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 'u':
			if (strcmp (sBlock, "01_0a_00_02") != 0)
			{
				arSpecial255[0] = 0x01; arSpecial255[1] = 0x0a;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 'm':
			if (strcmp (sBlock, "0f_05_00_02") != 0)
			{
				arSpecial255[0] = 0x0f; arSpecial255[1] = 0x05;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
		case 'h':
			if (strcmp (sBlock, "00_00_00_00") != 0)
			{
				arSpecial255[0] = 0x00; arSpecial255[1] = 0x00;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x00; /*** Or: 0x02 ***/
			}
			break;
		case 'j':
			if (strcmp (sBlock, "00_00_00_00") != 0)
			{
				arSpecial255[0] = 0x00; arSpecial255[1] = 0x00;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x00; /*** Or: 0x02 ***/
			}
			break;
		case 'i':
			if (strcmp (sBlock, "0f_05_00_02") != 0)
			{
				arSpecial255[0] = 0x0f; arSpecial255[1] = 0x05;
				arSpecial255[2] = 0x00; arSpecial255[3] = 0x02;
			}
			break;
	}

	/*** 254 ***/
	snprintf (sBlock, 20, "%02x_%02x_%02x_%02x",
		arSpecial254[0], arSpecial254[1], arSpecial254[2], arSpecial254[3]);
	switch (cCurType)
	{
		case 'b':
			if (strcmp (sBlock, "00_01_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x01;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 'f':
			if (strcmp (sBlock, "00_02_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x02;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 's':
			if (strcmp (sBlock, "00_1d_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x1d;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 'l':
			if (strcmp (sBlock, "00_0c_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x0c;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 'g':
			if (strcmp (sBlock, "00_02_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x02;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 'u':
			if (strcmp (sBlock, "00_01_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x01;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 'm':
			if (strcmp (sBlock, "00_02_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x02;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
		case 'h':
			if (strcmp (sBlock, "00_00_00_00") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x00;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x00;
			}
			break;
		case 'j':
			if (strcmp (sBlock, "00_00_00_00") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x00;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x00;
			}
			break;
		case 'i':
			if (strcmp (sBlock, "00_02_00_01") != 0)
			{
				arSpecial254[0] = 0x00; arSpecial254[1] = 0x02;
				arSpecial254[2] = 0x00; arSpecial254[3] = 0x01;
			}
			break;
	}
}
