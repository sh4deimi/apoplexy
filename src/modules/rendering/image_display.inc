/* Image rendering and texture display. */
/*****************************************************************************/
char cShowDirection (int iDirection)
/*****************************************************************************/
{
	switch (iDirection)
	{
		case 0: return ('r'); break;
		case 1: return ('l'); break; /*** PoP1 for SNES guards only. ***/
		case 255: return ('l'); break;
		default: return ('?'); break;
	}
}
/*****************************************************************************/
void ShowImage (int iThingOrRoom, int iModifier[], SDL_Renderer *screen,
	int iLocation, int iFromImageX, int iFromImageY,
	int iFromImageWidth, int iFromImageHeight)
/*****************************************************************************/
{
	/* When it comes to showing regular, full images, ShowImage() is deprecated.
	 * Wherever possible, try to call ShowImageBasic() instead.
	 */

	SDL_Rect dest;
	SDL_Rect loc;
	char sAdj[MAX_ADJ + 2];
	char sAdjR[MAX_ADJ + 2];
	char sAdjL[MAX_ADJ + 2];
	char sGrid[MAX_GRID + 2];
	char sGridX[MAX_GRID + 2];
	char sGridY[MAX_GRID + 2];
	char sText[MAX_TEXT + 2];
	char sCustomTile[MAX_CUSTOM + 2];
	int iTemp;
	int iTemp2;
	int iTile;
	int iMod1;
	int iMod2;
	int iDirection;
	int iBaseY;
	int iUseSprite;
	int iGuardSwitch;
	int iDAmount;
	int iInfoC;
	char arText[9 + 2][MAX_TEXT + 2];
	int iThing, iRoom;
	char sBlock[20 + 2];
	int iTargetRoom, iTargetTile;
	SDL_Texture *imgshow[2 + 2];
	int iBackValue, iBackAnim, iBackRow, iBackColumn;
	int iB1 = 0, iB2 = 0, iB3 = 0, iB4 = 0;
	int iType;
	int iArLX, iArLY, iArRX, iArRY, iArUX, iArUY, iArDX, iArDY;
	int iTileLoop;
	int iTileNr;
	char sAnimGroup[MAX_TEXT + 2];
	char sSFW[10 + 2];

	iThing = iThingOrRoom;
	iRoom = -1; /*** To prevent warnings. ***/
	if (iEditPoP == 3) { iRoom = iThingOrRoom; }

	loc.x = iFromImageX;
	loc.y = iFromImageY;
	loc.w = iFromImageWidth;
	loc.h = iFromImageHeight;

	switch (iLocation)
	{
		case -1: dest.x = iHor0; dest.y = iVer1; break;
		case -2: dest.x = iHor0; dest.y = iVer2; break;
		case -3: dest.x = iHor0; dest.y = iVer3; break;
		case -4: dest.x = iHor0; dest.y = iVer4; break;
		case -5: dest.x = iHor1; dest.y = iVer4; break;
		case -6: dest.x = iHor2; dest.y = iVer4; break;
		case -7: dest.x = iHor3; dest.y = iVer4; break;
		case -8: dest.x = iHor4; dest.y = iVer4; break;
		case -9: dest.x = iHor5; dest.y = iVer4; break;
		case -10: dest.x = iHor6; dest.y = iVer4; break;
		case -11: dest.x = iHor7; dest.y = iVer4; break;
		case -12: dest.x = iHor8; dest.y = iVer4; break;
		case -13: dest.x = iHor9; dest.y = iVer4; break;
		case -14: dest.x = iHor10; dest.y = iVer4; break;
		case 1:
			if (iThing >= 0) /*** A tile. ***/
			{
				if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
					(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
					(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
				{
					if (iEditPoP != 3)
						{ iThingOrRoom = iThingA[iRoomConnections[iCurRoom][1]][9]; }
							else { iThingOrRoom = iRoomConnections[iCurRoom][1]; }
					ShowImage (iThingOrRoom, (int[]){
						iModifierA[iRoomConnections[iCurRoom][1]][9][1],
						iModifierA[iRoomConnections[iCurRoom][1]][9][2],
						iModifierA[iRoomConnections[iCurRoom][1]][9][3],
						iModifierA[iRoomConnections[iCurRoom][1]][9][4]},
						screen, -1, 0, 0, iTileW, iTileH);
				} else {
					if (iEditPoP != 3)
					{
						ShowImage (20, (int[]){0, 0, 0, 0},
							screen, -1, 0, 0, iTileW, iTileH);
					} else {
						ShowImage (255, (int[]){0, 0, 0, 0},
							screen, -1, 0, 0, iTileW, iTileH);
					}
				}
				ShowImage (-11, (int[]){0, 0, 0, 0}, screen, -1, 0, 0, iTileW, iTileH);
			}
			dest.x = iHor1; dest.y = iVer1;
			break;
		case 2: dest.x = iHor2; dest.y = iVer1; break;
		case 3: dest.x = iHor3; dest.y = iVer1; break;
		case 4: dest.x = iHor4; dest.y = iVer1; break;
		case 5: dest.x = iHor5; dest.y = iVer1; break;
		case 6: dest.x = iHor6; dest.y = iVer1; break;
		case 7: dest.x = iHor7; dest.y = iVer1; break;
		case 8: dest.x = iHor8; dest.y = iVer1; break;
		case 9: dest.x = iHor9; dest.y = iVer1; break;
		case 10: dest.x = iHor10; dest.y = iVer1; break;

		case 11:
			if (iThing >= 0) /*** A tile. ***/
			{
				if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
					(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
					(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
				{
					if (iEditPoP != 3)
						{ iThingOrRoom = iThingA[iRoomConnections[iCurRoom][1]][19]; }
							else { iThingOrRoom = iRoomConnections[iCurRoom][1]; }
					ShowImage (iThingOrRoom, (int[]){
						iModifierA[iRoomConnections[iCurRoom][1]][19][1],
						iModifierA[iRoomConnections[iCurRoom][1]][19][2],
						iModifierA[iRoomConnections[iCurRoom][1]][19][3],
						iModifierA[iRoomConnections[iCurRoom][1]][19][4]},
						screen, -2, 0, 0, iTileW, iTileH);
				} else {
					if (iEditPoP != 3)
					{
						ShowImage (20, (int[]){0, 0, 0, 0},
							screen, -2, 0, 0, iTileW, iTileH);
					} else {
						ShowImage (255, (int[]){0, 0, 0, 0},
							screen, -2, 0, 0, iTileW, iTileH);
					}
				}
				ShowImage (-11, (int[]){0, 0, 0, 0}, screen, -2, 0, 0, iTileW, iTileH);
			}
			dest.x = iHor1; dest.y = iVer2;
			break;
		case 12: dest.x = iHor2; dest.y = iVer2; break;
		case 13: dest.x = iHor3; dest.y = iVer2; break;
		case 14: dest.x = iHor4; dest.y = iVer2; break;
		case 15: dest.x = iHor5; dest.y = iVer2; break;
		case 16: dest.x = iHor6; dest.y = iVer2; break;
		case 17: dest.x = iHor7; dest.y = iVer2; break;
		case 18: dest.x = iHor8; dest.y = iVer2; break;
		case 19: dest.x = iHor9; dest.y = iVer2; break;
		case 20: dest.x = iHor10; dest.y = iVer2; break;

		case 21:
			if (iThing >= 0) /*** A tile. ***/
			{
				/* One day, we could also do the following for rooms
				 * down,left in addition to the current left,down.
				 */
				if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
					(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
					(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
				{
					/*** DOS, SNES, SNES ***/
					if ((iRoomConnections[iRoomConnections[iCurRoom][1]][4] != 0) &&
						(iRoomConnections[iRoomConnections[iCurRoom][1]][4] != 254) &&
						(iRoomConnections[iRoomConnections[iCurRoom][1]][4] != 255))
					{
						if (iEditPoP != 3)
							{ iThingOrRoom = iThingA[iRoomConnections[iRoomConnections
								[iCurRoom][1]][4]][9]; }
								else { iThingOrRoom = iRoomConnections[iRoomConnections
									[iCurRoom][1]][4]; }
						ShowImage (iThingOrRoom, (int[]){
							iModifierA[iRoomConnections[iRoomConnections
								[iCurRoom][1]][4]][9][1],
							iModifierA[iRoomConnections[iRoomConnections
								[iCurRoom][1]][4]][9][2],
							iModifierA[iRoomConnections[iRoomConnections
								[iCurRoom][1]][4]][9][3],
							iModifierA[iRoomConnections[iRoomConnections
								[iCurRoom][1]][4]][9][4]},
							screen, -4, 0, 0, iTileW, iTileH);
					} else {
						if (iEditPoP != 3)
						{
							ShowImage (20, (int[]){0, 0, 0, 0},
								screen, -4, 0, 0, iTileW, iTileH);
						} else {
							ShowImage (255, (int[]){0, 0, 0, 0},
								screen, -4, 0, 0, iTileW, iTileH);
						}
					}
				}
				ShowImage (-11, (int[]){0, 0, 0, 0}, screen, -4, 0, 0, iTileW, iTileH);
				if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
					(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
					(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
				{
					if (iEditPoP != 3)
						{ iThingOrRoom = iThingA[iRoomConnections[iCurRoom][1]][29]; }
							else { iThingOrRoom = iRoomConnections[iCurRoom][1]; }
					ShowImage (iThingOrRoom, (int[]){
						iModifierA[iRoomConnections[iCurRoom][1]][29][1],
						iModifierA[iRoomConnections[iCurRoom][1]][29][2],
						iModifierA[iRoomConnections[iCurRoom][1]][29][3],
						iModifierA[iRoomConnections[iCurRoom][1]][29][4]},
						screen, -3, 0, 0, iTileW, iTileH);
				} else {
					if (iEditPoP != 3)
					{
						ShowImage (20, (int[]){0, 0, 0, 0},
							screen, -3, 0, 0, iTileW, iTileH);
					} else {
						ShowImage (255, (int[]){0, 0, 0, 0},
							screen, -3, 0, 0, iTileW, iTileH);
					}
				}
				ShowImage (-11, (int[]){0, 0, 0, 0}, screen, -3, 0, 0, iTileW, iTileH);
			}
			dest.x = iHor1; dest.y = iVer3;
			break;
		case 22: dest.x = iHor2; dest.y = iVer3; break;
		case 23: dest.x = iHor3; dest.y = iVer3; break;
		case 24: dest.x = iHor4; dest.y = iVer3; break;
		case 25: dest.x = iHor5; dest.y = iVer3; break;
		case 26: dest.x = iHor6; dest.y = iVer3; break;
		case 27: dest.x = iHor7; dest.y = iVer3; break;
		case 28: dest.x = iHor8; dest.y = iVer3; break;
		case 29: dest.x = iHor9; dest.y = iVer3; break;
		case 30: dest.x = iHor10; dest.y = iVer3; break;

		/*** black background & previous & faded background & changes & help ***/
		/*** & exe & PoP select background ***/
		case 31: dest.x = 0; dest.y = 0; break;
		case 32: dest.x = 0; dest.y = 50; break; /*** left ***/
		case 33: dest.x = 667; dest.y = 50; break; /*** right ***/
		case 34: dest.x = 25; dest.y = 25; break; /*** up ***/
		case 35: dest.x = 25; dest.y = 430; break; /*** down ***/
		case 36: dest.x = 0; dest.y = 25; break; /*** rooms ***/
		case 37: dest.x = 667; dest.y = 25; break; /*** events ***/
		case 38: dest.x = 0; dest.y = 430; break; /*** save ***/
		case 39: dest.x = 667; dest.y = 430; break; /*** quit ***/
		case 40: dest.x = 667; dest.y = 0; break; /*** next ***/
		case 41: dest.x = 25; dest.y = 0; break; /*** level bar ***/
		/*** room links and events and PoP2 backgrounds ***/
		case 42: dest.x = 25; dest.y = 50; break;
		case 43: dest.x = 590; dest.y = 405; break; /*** OK (help) ***/
		case 44: dest.x = 84; dest.y = 5; break; /*** popup ***/
		case 45: dest.x = 440; dest.y = 317; break; /*** OK ***/
		case 46: dest.x = 300; dest.y = 183; break; /*** hourglass ***/
		case 47: dest.x = 656; dest.y = 0; break; /*** close ***/
		case 48: /*** changing ***/
			if (iOnTile <= (7 * 13)) /*** Regular large tiles. ***/
			{
				/*** Was: (Modulo (iOnTile, 13, 1) - 1) ***/
				dest.x = 2 + (((iOnTile - 1) % 13) * 50);
				/*** Was: (Modulo (iOnTile, 13, 2) - 1) ***/
				dest.y = 2 + (((int)((iOnTile - 1) / 13)) * 64);
				if ((cCurType == 'o') && (iOnTile >= 14) && (iOnTile <= 26))
					{ dest.y-=20; } /*** 1.5 row ***/
				if ((cCurType == 'o') && (iOnTile >= 27) && (iOnTile <= 39))
					{ dest.y-=10; } /*** 2.5 row ***/
			} else { /*** Half sized tiles (humans). ***/
				if (iEditPoP != 3)
				{
					dest.x = 2 + ((iOnTile - (7 * 13) - 1) * 25);
					dest.y = 386;
				} else {
					if ((iOnTile >= (7 * 13) + 1) && (iOnTile <= (7 * 13) + 26))
					{
						/*** top row ***/
						dest.x = 2 + ((iOnTile - (7 * 13) - 1) * 25);
						dest.y = 258;
					} else {
						/*** bottom row ***/
						dest.x = 2 + ((iOnTile - (7 * 13) - 27) * 25);
						dest.y = 322;
					}
				}
			}
			break;
		case 49: /*** sel event, room ***/
			if (iEditPoP != 2)
			{
				dest.x = 282 + (EventInfo (iChangeEvent, 1) * 15);
				dest.y = 115;
			} else {
				if (iPoP2DoorRoom[iChangeEvent] <= 24)
				{
					dest.x = 282 + (iPoP2DoorRoom[iChangeEvent] * 15);
					dest.y = 115;
				} else {
					dest.x = -78 + (iPoP2DoorRoom[iChangeEvent] * 15);
					dest.y = 150;
				}
			}
			break;
		case 50: /*** sel event, location ***/
			if (iEditPoP != 2)
			{
				iTemp = EventInfo (iChangeEvent, 2);
			} else {
				iTemp = iPoP2DoorLocation[iChangeEvent] + 1;
			}
			if ((iTemp >= 1) && (iTemp <= 10))
			{
				dest.x = 447 + (iTemp * 15);
				dest.y = 155;
			}
			if ((iTemp >= 11) && (iTemp <= 20))
			{
				dest.x = 447 + ((iTemp - 10) * 15);
				dest.y = 170;
			}
			if ((iTemp >= 21) && (iTemp <= 30))
			{
				dest.x = 447 + ((iTemp - 20) * 15);
				dest.y = 185;
			}
			break;
		case 51: /*** sel event, next ***/
			if (iEditPoP != 2)
			{
				dest.x = 582 + (EventInfo (iChangeEvent, 3) * 15);
				dest.y = 225;
			} else {
				printf ("[ WARN ] PoP2 has left/right chains, no next.\n");
			}
			break;
		case 52: dest.x = 552; dest.y = 322; break;
		case 53: dest.x = 452; dest.y = 322; break;
		case 54: dest.x = 402; dest.y = 386; break;
		case 55: dest.x = 352; dest.y = 322; break;
		case 56: dest.x = 2; dest.y = 386; break;
		case 57: /*** kid, turned right ***/
			if (iEditPoP != 3)
			{
				dest.x = 352; dest.y = 386;
			} else {
				dest.x = 2; dest.y = 258;
			}
			break;
		case 58: /*** kid, turned left ***/
			if (iEditPoP != 3)
			{
				dest.x = 377; dest.y = 386;
			} else {
				dest.x = 27; dest.y = 258;
			}
			break;

		/*** guards ***/
		case 59: dest.x = 2; dest.y = 386; break;
		case 60: dest.x = 27; dest.y = 386; break;
		case 61: dest.x = 52; dest.y = 386; break;
		case 62: dest.x = 77; dest.y = 386; break;
		case 63: dest.x = 102; dest.y = 386; break;
		case 64: dest.x = 127; dest.y = 386; break;
		case 65: dest.x = 152; dest.y = 386; break;
		case 66: dest.x = 177; dest.y = 386; break;
		case 67: dest.x = 202; dest.y = 386; break;
		case 68: dest.x = 227; dest.y = 386; break;
		case 69: dest.x = 252; dest.y = 386; break;
		case 70: dest.x = 277; dest.y = 386; break;
		case 71: dest.x = 302; dest.y = 386; break;
		case 72: dest.x = 327; dest.y = 386; break;

		/*** skeleton, fat, jaffar, shadow ***/
		case 73: dest.x = 552; dest.y = 322; break;
		case 74: dest.x = 602; dest.y = 322; break;
		case 75: dest.x = 452; dest.y = 322; break;
		case 76: dest.x = 502; dest.y = 322; break;
		case 77: dest.x = 402; dest.y = 386; break;
		case 78: dest.x = 427; dest.y = 386; break;
		case 79: dest.x = 352; dest.y = 322; break;
		case 80: dest.x = 402; dest.y = 322; break;

		case 81:
			switch (iGuardSkill)
			{
				case 0: dest.x = 455; dest.y = 420; break;
				case 1: dest.x = 470; dest.y = 420; break;
				case 2: dest.x = 485; dest.y = 420; break;
				case 3: dest.x = 500; dest.y = 420; break;
				case 4: dest.x = 515; dest.y = 420; break;
				case 5: dest.x = 455; dest.y = 435; break;
				case 6: dest.x = 470; dest.y = 435; break;
				case 7: dest.x = 485; dest.y = 435; break;
				case 8: dest.x = 500; dest.y = 435; break;
				case 9: dest.x = 515; dest.y = 435; break;
				case 10: dest.x = 500; dest.y = 405; break;
				case 11: dest.x = 515; dest.y = 405; break;
			}
			break;
		case 82:
			iIsCustom = 0;
			if (iEditPoP != 3)
			{
				iTile = iThingA[iCurRoom][iSelected - 1];
			} else {
				iB1 = iBlock1A[iCurRoom][iSelected - 1];
				iB2 = iBlock2A[iCurRoom][iSelected - 1];
				iB3 = iBlock3A[iCurRoom][iSelected - 1];
				iB4 = iBlock4A[iCurRoom][iSelected - 1];
			}
			iMod1 = iModifierA[iCurRoom][iSelected - 1][1];
			if (iEditPoP == 2)
			{
				iMod2 = iModifierA[iCurRoom][iSelected - 1][2];
			} else { iMod2 = 0; } /*** To prevent an "uninitialized" warning. ***/

			if (iEditPoP == 1)
			{
				iTileNr = GetTileNr (iTile, iMod1);
				switch (iTileNr)
				{
					case 0: iIsCustom = 1; break;

					/*** first row ***/
					case 1: dest.x = TILESX1; dest.y = TILESY1; break;
					case 2: dest.x = TILESX2; dest.y = TILESY1; break;
					case 3: dest.x = TILESX3; dest.y = TILESY1; break;
					case 4: dest.x = TILESX4; dest.y = TILESY1; break;
					case 5: dest.x = TILESX5; dest.y = TILESY1; break;
					case 6: dest.x = TILESX6; dest.y = TILESY1; break;
					case 7: dest.x = TILESX7; dest.y = TILESY1; break;
					case 8: dest.x = TILESX8; dest.y = TILESY1; break;
					case 9: dest.x = TILESX9; dest.y = TILESY1; break;
					case 10: dest.x = TILESX10; dest.y = TILESY1; break;
					case 11: dest.x = TILESX11; dest.y = TILESY1; break;
					case 12: dest.x = TILESX12; dest.y = TILESY1; break;
					case 13: dest.x = TILESX13; dest.y = TILESY1; break;

					/*** second row ***/
					case 14: dest.x = TILESX1; dest.y = TILESY2; break;
					case 15: dest.x = TILESX2; dest.y = TILESY2; break;
					case 16: dest.x = TILESX3; dest.y = TILESY2; break;
					case 17: dest.x = TILESX4; dest.y = TILESY2; break;
					case 18: dest.x = TILESX5; dest.y = TILESY2; break;
					case 19: dest.x = TILESX6; dest.y = TILESY2; break;
					case 20: dest.x = TILESX7; dest.y = TILESY2; break;
					case 21: dest.x = TILESX8; dest.y = TILESY2; break;
					case 22: dest.x = TILESX9; dest.y = TILESY2; break;
					case 23: dest.x = TILESX10; dest.y = TILESY2; break;
					case 24: dest.x = TILESX11; dest.y = TILESY2; break;
					case 25: dest.x = TILESX12; dest.y = TILESY2; /*** Drop button. ***/
						iChangeEvent = iMod1; break;
					case 26: dest.x = TILESX13; dest.y = TILESY2; break;

					/*** third row ***/
					case 27: dest.x = TILESX1; dest.y = TILESY3; break;
					case 28: dest.x = TILESX2; dest.y = TILESY3; break;
					case 29: dest.x = TILESX3; dest.y = TILESY3; break;
					case 30: dest.x = TILESX4; dest.y = TILESY3; break;
					case 31: dest.x = TILESX5; dest.y = TILESY3; break;
					case 32: dest.x = TILESX6; dest.y = TILESY3; break;
					case 33: dest.x = TILESX7; dest.y = TILESY3; break;
					case 34: dest.x = TILESX8; dest.y = TILESY3; break;
					case 35: dest.x = TILESX9; dest.y = TILESY3; break;
					case 36: dest.x = TILESX10; dest.y = TILESY3; break;
					case 37: dest.x = TILESX11; dest.y = TILESY3; break;
					case 38: dest.x = TILESX12; dest.y = TILESY3; break;
					case 39: dest.x = TILESX13; dest.y = TILESY3; break;

					/*** fourth row ***/
					case 40: dest.x = TILESX1; dest.y = TILESY4; break;
					case 41: dest.x = TILESX2; dest.y = TILESY4; break;
					case 42: dest.x = TILESX3; dest.y = TILESY4; break;
					case 43: dest.x = TILESX4; dest.y = TILESY4; break;
					case 44: dest.x = TILESX5; dest.y = TILESY4; break;
					case 45: dest.x = TILESX6; dest.y = TILESY4; break;
					case 46: dest.x = TILESX7; dest.y = TILESY4; break;
					case 47: dest.x = TILESX8; dest.y = TILESY4; break;
					case 48: dest.x = TILESX9; dest.y = TILESY4; break;
					case 49: dest.x = TILESX10; dest.y = TILESY4; break;
					case 50: dest.x = TILESX11; dest.y = TILESY4; /*** Raise button. ***/
						iChangeEvent = iMod1; break;
					case 51: dest.x = TILESX12; dest.y = TILESY4; break;
					case 52: dest.x = TILESX13; dest.y = TILESY4; break;

					/*** fifth row ***/
					case 53: dest.x = TILESX1; dest.y = TILESY5; break;
					case 54: dest.x = TILESX2; dest.y = TILESY5; break;
					case 55: dest.x = TILESX3; dest.y = TILESY5; break;
					case 56: dest.x = TILESX4; dest.y = TILESY5; break;
					case 57: dest.x = TILESX5; dest.y = TILESY5; break;
					case 58: dest.x = TILESX6; dest.y = TILESY5; break;
					case 59: dest.x = TILESX7; dest.y = TILESY5; break;
					case 60: dest.x = TILESX8; dest.y = TILESY5; break;
					case 61: dest.x = TILESX9; dest.y = TILESY5; break;
					case 62: dest.x = TILESX10; dest.y = TILESY5; break;
					case 63: dest.x = TILESX11; dest.y = TILESY5; break;
					case 64: dest.x = TILESX12; dest.y = TILESY5; break;
					case 65: dest.x = TILESX13; dest.y = TILESY5; break;

					/*** sixth row ***/
					case 66: dest.x = TILESX1; dest.y = TILESY6; break;
					case 67: dest.x = TILESX2; dest.y = TILESY6; break;
					case 68: dest.x = TILESX3; dest.y = TILESY6; break;
					case 69: dest.x = TILESX4; dest.y = TILESY6; break;
					case 70: dest.x = TILESX5; dest.y = TILESY6; break;
					case 71: dest.x = TILESX6; dest.y = TILESY6; break;
					case 72: dest.x = TILESX7; dest.y = TILESY6; break;

					default:
						if (iTileNr >= 10000) /*** native ***/
						{
							iIsCustom = 1;
						} else {
							printf ("[ WARN ] Unknown tile: %i!\n", iTileNr);
							iIsCustom = 1; /*** Fallback. ***/
						}
						break;
				}
			}

			if (iEditPoP == 2)
			{
				/*** rooftops, desert, final ***/
				if (cCurType == 'o')
				{
					/*** 1.5 row ***/
					if (iTile == 0)
						{ dest.x = TILESX4; dest.y = TILESY15; }
					else if (iTile == 1)
						{ dest.x = TILESX5; dest.y = TILESY15; }
					else if (iTile == 20)
						{ dest.x = TILESX6; dest.y = TILESY15; }
					else if (iTile == 3)
						{ dest.x = TILESX10; dest.y = TILESY15; }
					else if (iTile == 37)
						{ dest.x = TILESX11; dest.y = TILESY15; }
					else if (iTile == 38)
						{ dest.x = TILESX12; dest.y = TILESY15; }
					else if (iTile == 39)
						{ dest.x = TILESX13; dest.y = TILESY15; }

					/*** 2.5 row ***/
					else if (iTile == 4)
					{
						dest.x = TILESX3; dest.y = TILESY25;
						iChangePercent = ModAsPercent (iMod1, 4);
					}
					else if (iTile == 28)
						{ dest.x = TILESX4; dest.y = TILESY25; }
					else if (iTile == 29)
						{ dest.x = TILESX5; dest.y = TILESY25; }
					else if (iTile == 30)
						{ dest.x = TILESX6; dest.y = TILESY25; }
					else if ((iTile == 10) && (iMod1 >= 32) && (iMod1 <= 63))
						{ dest.x = TILESX10; dest.y = TILESY25; }
					else if (iTile == 31)
						{ dest.x = TILESX11; dest.y = TILESY25; }
					else if (iTile == 40)
						{ dest.x = TILESX12; dest.y = TILESY25; }
					else if (iTile == 41)
						{ dest.x = TILESX13; dest.y = TILESY25; }

					/*** fourth row ***/
					else if (iTile == 2)
						{ dest.x = TILESX1; dest.y = TILESY4; }
					else if (iTile == 5)
						{ dest.x = TILESX2; dest.y = TILESY4; iChangeEvent = iMod1; }
					else if (iTile == 6)
						{ dest.x = TILESX3; dest.y = TILESY4; iChangeEvent = iMod1; }
					else if ((iTile == 7) && (iMod1 == 0))
						{ dest.x = TILESX4; dest.y = TILESY4; }
					else if ((iTile == 7) && (iMod1 == 1))
						{ dest.x = TILESX5; dest.y = TILESY4; }
					else if ((iTile == 7) && (iMod1 == 2))
						{ dest.x = TILESX6; dest.y = TILESY4; }
					else if ((iTile == 7) && (iMod1 == 3))
						{ dest.x = TILESX7; dest.y = TILESY4; }
					else if (iTile == 8)
						{ dest.x = TILESX8; dest.y = TILESY4; }
					else if (iTile == 9)
						{ dest.x = TILESX9; dest.y = TILESY4; }
					else if ((iTile == 10) && (iMod1 >= 0) && (iMod1 <= 31))
						{ dest.x = TILESX10; dest.y = TILESY4; }
					else if ((iTile == 10) && (iMod1 >= 64) && (iMod1 <= 95))
						{ dest.x = TILESX11; dest.y = TILESY4; }
					else if ((iTile == 10) && (iMod1 >= 96) && (iMod1 <= 127))
						{ dest.x = TILESX12; dest.y = TILESY4; }
					else if ((iTile == 10) && (iMod1 >= 128) && (iMod1 <= 159))
						{ dest.x = TILESX13; dest.y = TILESY4; }

					/*** fifth row ***/
					else if ((iTile == 10) && (iMod1 >= 160) && (iMod1 <= 191))
						{ dest.x = TILESX1; dest.y = TILESY5; }
					else if ((iTile == 10) && (iMod1 >= 192) && (iMod1 <= 223))
						{ dest.x = TILESX2; dest.y = TILESY5; }
					else if ((iTile == 10) && (iMod1 >= 224) && (iMod1 <= 255))
						{ dest.x = TILESX3; dest.y = TILESY5; }
					else if (iTile == 11)
					{
						dest.x = TILESX4; dest.y = TILESY5;
						iChangeJumps = ModAsJumps (iMod1);
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if (iTile == 12)
					{
						dest.x = TILESX5; dest.y = TILESY5;
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if (iTile == 13)
						{ dest.x = TILESX6; dest.y = TILESY5; }
					else if (iTile == 14)
						{ dest.x = TILESX7; dest.y = TILESY5; }
					else if (iTile == 15)
						{ dest.x = TILESX8; dest.y = TILESY5; }
					else if (iTile == 16)
						{ dest.x = TILESX9; dest.y = TILESY5; }
					else if (iTile == 17)
					{
						dest.x = TILESX10; dest.y = TILESY5;
						iChangePercent = ModAsPercent (iMod1, 17);
					}

					/*** sixth row ***/
					else if (iTile == 18)
						{ dest.x = TILESX1; dest.y = TILESY6; }
					else if (iTile == 19)
						{ dest.x = TILESX2; dest.y = TILESY6; }
					else if (iTile == 21)
						{ dest.x = TILESX3; dest.y = TILESY6; }
					else if ((iTile == 22) && (iMod1 == 0))
						{ dest.x = TILESX4; dest.y = TILESY6; }
					else if ((iTile == 22) && (iMod1 == 1))
						{ dest.x = TILESX5; dest.y = TILESY6; }
					else if (iTile == 23)
						{ dest.x = TILESX6; dest.y = TILESY6; }
					else if (iTile == 24)
						{ dest.x = TILESX7; dest.y = TILESY6; }
					else if (iTile == 25)
						{ dest.x = TILESX8; dest.y = TILESY6; }
					else if (iTile == 26)
						{ dest.x = TILESX9; dest.y = TILESY6; }
					else if (iTile == 27)
						{ dest.x = TILESX10; dest.y = TILESY6; }

					/*** seventh row ***/
					else if (iTile == 32)
						{ dest.x = TILESX1; dest.y = TILESY7; }
					else if (iTile == 33)
						{ dest.x = TILESX2; dest.y = TILESY7; }
					else if (iTile == 34)
						{ dest.x = TILESX3; dest.y = TILESY7; iChangeEvent = iMod1; }
					else if (iTile == 35)
						{ dest.x = TILESX4; dest.y = TILESY7; }
					else if (iTile == 36)
					{
						dest.x = TILESX5; dest.y = TILESY7;
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if (iTile == 43)
						{ dest.x = TILESX9; dest.y = TILESY7; }
					else if (iTile == 44)
						{ dest.x = TILESX10; dest.y = TILESY7; }

					else { iIsCustom = 1; }
				}
				/*** caverns ***/
				if (cCurType == 'c')
				{
					/*** first row ***/
					if ((iTile == 0) && (iMod1 == 0))
					{
						dest.x = TILESX1; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 0) && (iMod1 == 1))
					{
						dest.x = TILESX2; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 0) && (iMod1 == 2))
					{
						dest.x = TILESX3; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 0) && (iMod1 == 3))
					{
						dest.x = TILESX4; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 0) && (iMod1 == 4))
					{
						dest.x = TILESX5; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 1) && (iMod1 == 0))
					{
						dest.x = TILESX6; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 1) && (iMod1 == 1))
					{
						dest.x = TILESX7; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 1) && (iMod1 == 2))
					{
						dest.x = TILESX8; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 2) && (iMod1 == 0))
					{
						dest.x = TILESX9; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 2) && (iMod1 == 5))
					{
						dest.x = TILESX10; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if (iTile == 3)
					{
						dest.x = TILESX11; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 4) && (iMod1 == 0))
					{
						dest.x = TILESX12; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 4) && (iMod1 != 0) && (iMod1 != 200))
					{
						dest.x = TILESX13; dest.y = TILESY1;
						iChangePercent = ModAsPercent (iMod1, 4);
						ExtractFromMod2 (iMod2, 'b', 's');
					}

					/*** second row ***/
					else if ((iTile == 4) && (iMod1 == 200))
					{
						dest.x = TILESX1; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 8) && (iMod1 == 0))
					{
						dest.x = TILESX2; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 8) && ((iMod1 == 1) || (iMod1 == 5)))
					{
						dest.x = TILESX3; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 8) && (iMod1 == 2))
					{
						dest.x = TILESX4; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if (iTile == 9)
					{
						dest.x = TILESX5; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 0) && (iMod1 <= 31))
					{
						dest.x = TILESX6; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 32) && (iMod1 <= 63))
					{
						dest.x = TILESX7; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 64) && (iMod1 <= 95))
					{
						dest.x = TILESX8; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 96) && (iMod1 <= 127))
					{
						dest.x = TILESX9; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 128) && (iMod1 <= 159))
					{
						dest.x = TILESX10; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 160) && (iMod1 <= 191))
					{
						dest.x = TILESX11; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 192) && (iMod1 <= 223))
					{
						dest.x = TILESX12; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 224) && (iMod1 <= 255))
					{
						dest.x = TILESX13; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'b', 's');
					}

					/*** third row ***/
					else if ((iTile == 11) && (iMod1 <= 127))
					{
						dest.x = TILESX1; dest.y = TILESY3;
						iChangeJumps = ModAsJumps (iMod1);
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 11) && (iMod1 >= 128))
					{
						dest.x = TILESX2; dest.y = TILESY3;
						iChangeJumps = ModAsJumps (iMod1);
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 14) && (iMod1 == 0))
					{
						dest.x = TILESX3; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 14) && (iMod1 == 1))
					{
						dest.x = TILESX4; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 14) && (iMod1 == 2))
					{
						dest.x = TILESX5; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if (iTile == 16)
					{
						dest.x = TILESX6; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 17) && (iMod1 == 0))
					{
						dest.x = TILESX7; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 17) && (iMod1 != 0) && (iMod1 != 42))
					{
						dest.x = TILESX8; dest.y = TILESY3;
						iChangePercent = ModAsPercent (iMod1, 17);
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 17) && (iMod1 == 42))
					{
						dest.x = TILESX9; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if (iTile == 18)
					{
						dest.x = TILESX10; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if (iTile == 19)
					{
						dest.x = TILESX11; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if ((iTile == 20) && ((iMod1 == 0) || (iMod1 == 128)))
					{
						dest.x = TILESX12; dest.y = TILESY3;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 1) || (iMod1 == 129)))
					{
						dest.x = TILESX13; dest.y = TILESY3;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}

					/*** fourth row ***/
					else if ((iTile == 20) && ((iMod1 == 2) || (iMod1 == 130)))
					{
						dest.x = TILESX1; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 3) || (iMod1 == 131)))
					{
						dest.x = TILESX2; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 4) || (iMod1 == 132)))
					{
						dest.x = TILESX3; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 5) || (iMod1 == 133)))
					{
						dest.x = TILESX4; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 6) || (iMod1 == 134)))
					{
						dest.x = TILESX5; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 7) || (iMod1 == 135)))
					{
						dest.x = TILESX6; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 8) || (iMod1 == 136)))
					{
						dest.x = TILESX7; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 9) || (iMod1 == 137)))
					{
						dest.x = TILESX8; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 10) || (iMod1 == 138)))
					{
						dest.x = TILESX9; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if (iTile == 23)
					{
						dest.x = TILESX10; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if (iTile == 24)
					{
						dest.x = TILESX11; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if (iTile == 28)
					{
						dest.x = TILESX12; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if (iTile == 32)
					{
						dest.x = TILESX13; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'b', 's');
					}

					/*** fifth row ***/
					else if (iTile == 33)
					{
						dest.x = TILESX1; dest.y = TILESY5;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 34) && (iMod2 % 16 >= 0) &&
						(iMod2 % 16 <= 7)) /*** raise drop (reg) ***/
					{
						dest.x = TILESX2; dest.y = TILESY5;
						iChangeEvent = iMod1;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if ((iTile == 34) && (iMod2 % 16 >= 8) &&
						(iMod2 % 16 <= 15)) /*** raise drop (down) ***/
					{
						dest.x = TILESX3; dest.y = TILESY5;
						iChangeEvent = iMod1;
						ExtractFromMod2 (iMod2, 'b', ' ');
					}
					else if (iTile == 35)
					{
						dest.x = TILESX4; dest.y = TILESY5;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if (iTile == 36)
					{
						dest.x = TILESX5; dest.y = TILESY5;
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'b', 's');
					}
					else if (iTile == 44)
					{
						dest.x = TILESX6; dest.y = TILESY5;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}

					else { iIsCustom = 1; }
				}
				/*** ruins ***/
				if (cCurType == 'r')
				{
					/*** first row ***/
					if (iTile == 0)
					{
						dest.x = TILESX1; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 1) && (iMod1 == 0))
					{
						dest.x = TILESX2; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 1) && (iMod1 == 1))
					{
						dest.x = TILESX3; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 1) && (iMod1 == 2))
					{
						dest.x = TILESX4; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 1) && (iMod1 == 3))
					{
						dest.x = TILESX5; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if (iTile == 2)
					{
						dest.x = TILESX6; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if ((iTile == 3) && (iMod1 == 0))
					{
						dest.x = TILESX7; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 3) && (iMod1 == 1))
					{
						dest.x = TILESX8; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 3) && (iMod1 == 2))
					{
						dest.x = TILESX9; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 4) && (iMod1 == 0))
					{
						dest.x = TILESX10; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 4) && (iMod1 != 0) && (iMod1 != 200))
					{
						dest.x = TILESX11; dest.y = TILESY1;
						iChangePercent = ModAsPercent (iMod1, 4);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 4) && (iMod1 == 200))
					{
						dest.x = TILESX12; dest.y = TILESY1;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 5) && (iMod2 >= 0) && (iMod2 <= 7))
					{
						dest.x = TILESX13; dest.y = TILESY1;
						iChangeEvent = iMod1;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}

					/*** second row ***/
					else if ((iTile == 5) && (iMod2 >= 8) && (iMod2 <= 15))
					{
						dest.x = TILESX1; dest.y = TILESY2;
						iChangeEvent = iMod1;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if ((iTile == 6) && (iMod2 >= 0) && (iMod2 <= 7))
					{
						dest.x = TILESX2; dest.y = TILESY2;
						iChangeEvent = iMod1;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if ((iTile == 6) && (iMod2 >= 8) && (iMod2 <= 15))
					{
						dest.x = TILESX3; dest.y = TILESY2;
						iChangeEvent = iMod1;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if ((iTile == 7) && ((iMod1 == 0) || (iMod1 == 128)))
					{
						dest.x = TILESX4; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 7) && ((iMod1 == 1) || (iMod1 == 129)))
					{
						dest.x = TILESX5; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 7) && ((iMod1 == 2) || (iMod1 == 130)))
					{
						dest.x = TILESX6; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 7) && ((iMod1 == 3) || (iMod1 == 131)))
					{
						dest.x = TILESX7; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if (iTile == 8)
					{
						dest.x = TILESX8; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', ' ');
					}
					else if (iTile == 9)
					{
						dest.x = TILESX9; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', ' ');
					}
					else if ((iTile == 10) && (iMod1 >= 0) && (iMod1 <= 31))
					{
						dest.x = TILESX10; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 32) && (iMod1 <= 63))
					{
						dest.x = TILESX11; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 64) && (iMod1 <= 95))
					{
						dest.x = TILESX12; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 96) && (iMod1 <= 127))
					{
						dest.x = TILESX13; dest.y = TILESY2;
						ExtractFromMod2 (iMod2, 'c', 's');
					}

					/*** third row ***/
					else if ((iTile == 10) && (iMod1 >= 128) && (iMod1 <= 159))
					{
						dest.x = TILESX1; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 160) && (iMod1 <= 191))
					{
						dest.x = TILESX2; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 192) && (iMod1 <= 223))
					{
						dest.x = TILESX3; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 10) && (iMod1 >= 224) && (iMod1 <= 255))
					{
						dest.x = TILESX4; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if (iTile == 11)
					{
						dest.x = TILESX5; dest.y = TILESY3;
						iChangeJumps = ModAsJumps (iMod1);
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 12) && (iMod1 >= 0) && (iMod1 <= 31))
					{
						dest.x = TILESX6; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 12) && (iMod1 >= 32) && (iMod1 <= 63))
					{
						dest.x = TILESX7; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 12) && (iMod1 >= 128) && (iMod1 <= 159))
					{
						dest.x = TILESX8; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 12) && (iMod1 >= 160) && (iMod1 <= 191))
					{
						dest.x = TILESX9; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 13) && (iMod1 == 0))
					{
						dest.x = TILESX10; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 13) && (iMod1 == 32))
					{
						dest.x = TILESX11; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 14) && (iMod1 == 16))
					{
						dest.x = TILESX12; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 14) && (iMod1 == 32))
					{
						dest.x = TILESX13; dest.y = TILESY3;
						ExtractFromMod2 (iMod2, 'c', 's');
					}

					/*** fourth row ***/
					else if ((iTile == 14) && (iMod1 == 64))
					{
						dest.x = TILESX1; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 15) && (iMod1 == 0))
					{
						dest.x = TILESX2; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 15) && (iMod1 == 1))
					{
						dest.x = TILESX3; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 15) && (iMod1 == 2))
					{
						dest.x = TILESX4; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 15) && (iMod1 == 3))
					{
						dest.x = TILESX5; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if (iTile == 16)
					{
						dest.x = TILESX6; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 17) && (iMod1 == 0))
					{
						dest.x = TILESX7; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 17) && (iMod1 != 0) && (iMod1 != 42))
					{
						dest.x = TILESX8; dest.y = TILESY4;
						iChangePercent = ModAsPercent (iMod1, 17);
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if ((iTile == 17) && (iMod1 == 42))
					{
						dest.x = TILESX9; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, ' ', 's');
					}
					else if (iTile == 18)
					{
						dest.x = TILESX10; dest.y = TILESY4;
						ExtractFromMod2 (iMod2, ' ', ' ');
					}
					else if ((iTile == 20) && ((iMod1 == 0) ||
						(iMod1 == 4) || (iMod1 == 8) || (iMod1 == 12)))
					{
						dest.x = TILESX11; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 20) && ((iMod1 == 1) ||
						(iMod1 == 5) || (iMod1 == 9) || (iMod1 == 13)))
					{
						dest.x = TILESX12; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 20) && ((iMod1 == 2) ||
						(iMod1 == 6) || (iMod1 == 10) || (iMod1 == 14)))
					{
						dest.x = TILESX13; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
						ExtractFromMod2 (iMod2, 'c', 's');
					}

					/*** fifth row ***/
					else if (iTile == 21)
					{
						dest.x = TILESX1; dest.y = TILESY5;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 22) && (iMod1 == 2))
					{
						dest.x = TILESX2; dest.y = TILESY5;
						ExtractFromMod2 (iMod2, 'c', 's');
					}
					else if ((iTile == 22) && (iMod1 != 2))
					{
						dest.x = TILESX3; dest.y = TILESY5;
						ExtractFromMod2 (iMod2, 'c', 's');
					}

					else { iIsCustom = 1; }
				}
				/*** temple ***/
				if (cCurType == 't')
				{
					/*** first row ***/
					if (iTile == 0)
						{ dest.x = TILESX1; dest.y = TILESY1; }
					else if ((iTile == 1) && (iMod1 == 0))
						{ dest.x = TILESX2; dest.y = TILESY1; }
					else if ((iTile == 1) && (iMod1 == 1))
						{ dest.x = TILESX3; dest.y = TILESY1; }
					else if ((iTile == 2) && (iMod1 == 0))
						{ dest.x = TILESX4; dest.y = TILESY1; }
					else if ((iTile == 2) && (iMod1 == 5))
						{ dest.x = TILESX5; dest.y = TILESY1; }
					else if ((iTile == 3) && (iMod1 == 0))
						{ dest.x = TILESX6; dest.y = TILESY1; }
					else if ((iTile == 3) && (iMod1 == 1))
						{ dest.x = TILESX7; dest.y = TILESY1; }
					else if ((iTile == 4) && (iMod1 == 0))
						{ dest.x = TILESX8; dest.y = TILESY1; }
					else if ((iTile == 4) && (iMod1 != 0) && (iMod1 != 200))
					{
						dest.x = TILESX9; dest.y = TILESY1;
						iChangePercent = ModAsPercent (iMod1, 4);
					}
					else if ((iTile == 4) && (iMod1 == 200))
						{ dest.x = TILESX10; dest.y = TILESY1; }
					else if ((iTile == 5) && (iMod2 >= 0) && (iMod2 <= 7))
						{ dest.x = TILESX11; dest.y = TILESY1; iChangeEvent = iMod1; }
					else if ((iTile == 5) && (iMod2 >= 8) && (iMod2 <= 15))
						{ dest.x = TILESX12; dest.y = TILESY1; iChangeEvent = iMod1; }
					else if ((iTile == 6) && (iMod2 >= 0) && (iMod2 <= 7))
						{ dest.x = TILESX13; dest.y = TILESY1; iChangeEvent = iMod1; }

					/*** second row ***/
					else if ((iTile == 6) && (iMod2 >= 8) && (iMod2 <= 15))
						{ dest.x = TILESX1; dest.y = TILESY2; iChangeEvent = iMod1; }
					else if (iTile == 8)
						{ dest.x = TILESX2; dest.y = TILESY2; }
					else if (iTile == 9)
						{ dest.x = TILESX3; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 0) && (iMod1 <= 31))
						{ dest.x = TILESX4; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 32) && (iMod1 <= 63))
						{ dest.x = TILESX5; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 64) && (iMod1 <= 95))
						{ dest.x = TILESX6; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 96) && (iMod1 <= 127))
						{ dest.x = TILESX7; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 128) && (iMod1 <= 159))
						{ dest.x = TILESX8; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 160) && (iMod1 <= 191))
						{ dest.x = TILESX9; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 192) && (iMod1 <= 223))
						{ dest.x = TILESX10; dest.y = TILESY2; }
					else if ((iTile == 10) && (iMod1 >= 224) && (iMod1 <= 255))
						{ dest.x = TILESX11; dest.y = TILESY2; }
					else if (iTile == 11)
					{
						dest.x = TILESX12; dest.y = TILESY2;
						iChangeJumps = ModAsJumps (iMod1);
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if ((iTile == 12) && (iMod1 >= 0) && (iMod1 <= 31))
					{
						dest.x = TILESX13; dest.y = TILESY2;
						iChangeFrame = ModAsFrame (iMod1);
					}

					/*** third row ***/
					else if ((iTile == 12) && (iMod1 >= 32) && (iMod1 <= 63))
					{
						dest.x = TILESX6; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if ((iTile == 12) && (iMod1 >= 128) && (iMod1 <= 159))
					{
						dest.x = TILESX7; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if ((iTile == 12) && (iMod1 >= 160) && (iMod1 <= 191))
					{
						dest.x = TILESX8; dest.y = TILESY3;
						iChangeFrame = ModAsFrame (iMod1);
					}
					else if ((iTile == 13) && (iMod1 == 0))
						{ dest.x = TILESX9; dest.y = TILESY3; }
					else if ((iTile == 13) && (iMod1 == 32))
						{ dest.x = TILESX10; dest.y = TILESY3; }
					else if ((iTile == 14) && (iMod1 == 0))
						{ dest.x = TILESX11; dest.y = TILESY3; }
					else if ((iTile == 14) && (iMod1 == 1))
						{ dest.x = TILESX12; dest.y = TILESY3; }
					else if (iTile == 16)
						{ dest.x = TILESX13; dest.y = TILESY3; }

					/*** fourth row ***/
					else if ((iTile == 17) && (iMod1 == 0))
						{ dest.x = TILESX6; dest.y = TILESY4; }
					else if ((iTile == 17) && (iMod1 != 0) && (iMod1 != 42))
					{
						dest.x = TILESX7; dest.y = TILESY4;
						iChangePercent = ModAsPercent (iMod1, 17);
					}
					else if ((iTile == 17) && (iMod1 == 42))
						{ dest.x = TILESX8; dest.y = TILESY4; }
					else if (iTile == 18)
						{ dest.x = TILESX9; dest.y = TILESY4; }
					else if (iTile == 19)
						{ dest.x = TILESX10; dest.y = TILESY4; }
					else if (iTile == 20)
					{
						dest.x = TILESX11; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
					}
					else if (iTile == 25)
					{
						dest.x = TILESX12; dest.y = TILESY4;
						iChangeWall = ModAsWall (iMod1);
					}
					else if (iTile == 26)
						{ dest.x = TILESX13; dest.y = TILESY4; }

					/*** fifth row ***/
					else if (iTile == 32)
						{ dest.x = TILESX6; dest.y = TILESY5; }

					else { iIsCustom = 1; }
				}
			}

			if (iEditPoP == 3)
			{
				CurTypeBlocks();
				iTileNr = GetTileNrSNES (iB1, iB2, iB3, iB4, iMod1);
				if (iTileNr == 0)
				{
					iIsCustom = 1;

					/*** Set iChangeMarker. ***/
					if ((cCurType == 'g') && ((iB2 == 0x0d) || (iB2 == 0x11) ||
						(iB2 == 0x12) || (iB2 == 0x14) || (iB2 == 0x15) ||
						(iB2 == 0x16) || (iB2 == 0x17)))
						{ iChangeMarker = iB2; }
				} else {
					switch (iTileNr)
					{
						case 1: dest.x = TILESX1; dest.y = TILESY1; break;
						case 2: dest.x = TILESX2; dest.y = TILESY1; break;
						case 3: dest.x = TILESX3; dest.y = TILESY1; break;
						case 4: dest.x = TILESX4; dest.y = TILESY1; break;
						case 5: dest.x = TILESX5; dest.y = TILESY1; break;
						case 6: dest.x = TILESX6; dest.y = TILESY1; break;
						case 7: dest.x = TILESX7; dest.y = TILESY1; break;
						case 8: dest.x = TILESX8; dest.y = TILESY1; break;
						case 9: dest.x = TILESX9; dest.y = TILESY1; break;
						case 10: dest.x = TILESX10; dest.y = TILESY1; break;
						case 11: dest.x = TILESX11; dest.y = TILESY1; break;
						case 12: dest.x = TILESX12; dest.y = TILESY1; break;
						case 13: dest.x = TILESX13; dest.y = TILESY1; break;
						case 14: dest.x = TILESX1; dest.y = TILESY2; break;
						case 15: dest.x = TILESX2; dest.y = TILESY2; break;
						case 16: dest.x = TILESX3; dest.y = TILESY2; break;
						case 17: dest.x = TILESX4; dest.y = TILESY2; break;
						case 18: dest.x = TILESX5; dest.y = TILESY2; break;
						case 19: dest.x = TILESX6; dest.y = TILESY2; break;
						case 20: dest.x = TILESX7; dest.y = TILESY2; break;
						case 21: dest.x = TILESX8; dest.y = TILESY2; break;
						case 22: dest.x = TILESX9; dest.y = TILESY2; break;
						case 23: dest.x = TILESX10; dest.y = TILESY2; break;
						case 24: dest.x = TILESX11; dest.y = TILESY2; break;
						case 25: dest.x = TILESX12; dest.y = TILESY2; break;
						case 26: dest.x = TILESX13; dest.y = TILESY2; break;
						case 27: dest.x = TILESX1; dest.y = TILESY3; break;
						case 28: dest.x = TILESX2; dest.y = TILESY3; break;
						case 29: dest.x = TILESX3; dest.y = TILESY3; break;
						case 30: dest.x = TILESX4; dest.y = TILESY3; break;
						case 31: dest.x = TILESX5; dest.y = TILESY3; break;
						case 32: dest.x = TILESX6; dest.y = TILESY3; break;
						case 33: dest.x = TILESX7; dest.y = TILESY3; break;
						case 34: dest.x = TILESX8; dest.y = TILESY3; break;
						case 35: dest.x = TILESX9; dest.y = TILESY3; break;
						case 36: dest.x = TILESX10; dest.y = TILESY3; break;
						case 37: dest.x = TILESX11; dest.y = TILESY3; break;
						case 38: dest.x = TILESX12; dest.y = TILESY3; break;
						case 39: dest.x = TILESX13; dest.y = TILESY3; break;
						case 40: dest.x = TILESX1; dest.y = TILESY4; break;
						case 41: dest.x = TILESX2; dest.y = TILESY4; break;
						case 42: dest.x = TILESX3; dest.y = TILESY4; break;
						case 43: dest.x = TILESX4; dest.y = TILESY4; break;
						case 44: dest.x = TILESX5; dest.y = TILESY4; break;
						case 45: dest.x = TILESX6; dest.y = TILESY4; break;
						case 46: dest.x = TILESX7; dest.y = TILESY4; break;
						case 47: dest.x = TILESX8; dest.y = TILESY4; break;
						case 48: dest.x = TILESX9; dest.y = TILESY4; break;
					}
				}
				/*** Set iChangeEvent, iChangePercent and iChangeStuck. ***/
				if ((iB3 == 0x04) || (iB3 == 0x05) || (iB3 == 0x23))
					{ iChangeEvent = iMod1; }
				if ((iB3 == 0x06) && (iMod1 != 0) && (iMod1 < 188))
					{ iChangePercent = ModAsPercent (iMod1, 6); }
				if ((iB3 == 0x02) || (iB3 == 0x0c) || (iB3 == 0x0d) ||
					(iB3 == 0x0e) || (iB3 == 0x10) || (iB3 == 0x1e))
					{ iChangeStuck = ModAsStuck (iMod1, iB3); }
			}
			break;
		case 83:
			/*** mouse cursor doesn't need scaling ***/
			dest.x = (iXPos + 10) / iScale;
			dest.y = (iYPos + 10) / iScale;
			break;
		case 84: dest.x = 150; dest.y = 89; break; /*** popup_yn ***/
		case 85: dest.x = 440; dest.y = 317; break; /*** Yes ***/
		case 86: dest.x = 167; dest.y = 317; break; /*** No ***/
		case 87: dest.x = 629; dest.y = 63; break; /*** rooms broken ***/
		case 88: dest.x = 656; dest.y = 387; break; /*** custom ***/
		case 89:
			switch (iChangeForeRand)
			{
				case 0: dest.x = 33; break;
				case 1: dest.x = 48; break;
				case 2: dest.x = 63; break;
				case 3: dest.x = 78; break;
			}
			dest.y = 114;
			break;
		case 90:
			if (iChangeForeMod == 0) { dest.x = 114; dest.y = 114; }
			if (iChangeForeMod == 1) { dest.x = 129; dest.y = 114; }
			break;
		case 91: /*** current custom ***/
			if (iEditPoP != 3)
			{
				dest.x = 76; dest.y = 241;
			} else {
				dest.x = 87; dest.y = 253;
			}
			break;
		case 92: /*** event target ***/
			if (iEditPoP != 3)
			{
				dest.x = 77; dest.y = 146;
			} else {
				dest.x = 88; dest.y = 158;
			}
			break;
		case 93: dest.x = 459; dest.y = 3; break; /*** extras ***/
		case 94: dest.x = 17; dest.y = 17; break; /*** PoP1, problems ***/
		case 95: dest.x = 241; dest.y = 17; break; /*** PoP2 ***/
		case 96: /*** background button ***/
			switch (iEditPoP)
			{
				case 2: dest.x = 254; dest.y = 324; break;
				case 3: dest.x = 504; dest.y = 196; break;
			}
			break;
		case 97: dest.x = 254; dest.y = 388; break; /*** guards ***/
		case 98: /*** guards in room ***/
			switch (iStaticGuards_Amount[iCurRoom - 1])
			{
				case 0: dest.x = 543; break;
				case 1: dest.x = 558; break;
				case 2: dest.x = 573; break;
				case 3: dest.x = 588; break;
				case 4: dest.x = 603; break;
				case 5: dest.x = 618; break;
			}
			dest.y = 191;
			break;
		case 99: /*** incoming sets ***/
			switch (iDynamicGuards_Sets[iCurRoom - 1])
			{
				case 0: dest.x = 566; break;
				case 1: dest.x = 581; break;
				case 2: dest.x = 596; break;
			}
			dest.y = 233;
			break;
		case 100: /*** 1st guard row ***/
			dest.x = 365;
			if (iStaticGuards_1_Locations[iCurRoom - 1][0] < 10) { dest.y = 17; }
			if ((iStaticGuards_1_Locations[iCurRoom - 1][0] >= 10) &&
				(iStaticGuards_1_Locations[iCurRoom - 1][0] < 20)) { dest.y = 24; }
			if (iStaticGuards_1_Locations[iCurRoom - 1][0] >= 20) { dest.y = 31; }
			break;
		case 101: /*** 2nd guard row ***/
			dest.x = 483;
			if (iStaticGuards_1_Locations[iCurRoom - 1][1] < 10) { dest.y = 17; }
			if ((iStaticGuards_1_Locations[iCurRoom - 1][1] >= 10) &&
				(iStaticGuards_1_Locations[iCurRoom - 1][1] < 20)) { dest.y = 24; }
			if (iStaticGuards_1_Locations[iCurRoom - 1][1] >= 20) { dest.y = 31; }
			break;
		case 102: /*** 3rd guard row ***/
			dest.x = 601;
			if (iStaticGuards_1_Locations[iCurRoom - 1][2] < 10) { dest.y = 17; }
			if ((iStaticGuards_1_Locations[iCurRoom - 1][2] >= 10) &&
				(iStaticGuards_1_Locations[iCurRoom - 1][2] < 20)) { dest.y = 24; }
			if (iStaticGuards_1_Locations[iCurRoom - 1][2] >= 20) { dest.y = 31; }
			break;
		case 103: /*** 4th guard row ***/
			dest.x = 365;
			if (iStaticGuards_1_Locations[iCurRoom - 1][3] < 10) { dest.y = 158; }
			if ((iStaticGuards_1_Locations[iCurRoom - 1][3] >= 10) &&
				(iStaticGuards_1_Locations[iCurRoom - 1][3] < 20)) { dest.y = 165; }
			if (iStaticGuards_1_Locations[iCurRoom - 1][3] >= 20) { dest.y = 172; }
			break;
		case 104: /*** 5th guard row ***/
			dest.x = 483;
			if (iStaticGuards_1_Locations[iCurRoom - 1][4] < 10) { dest.y = 158; }
			if ((iStaticGuards_1_Locations[iCurRoom - 1][4] >= 10) &&
				(iStaticGuards_1_Locations[iCurRoom - 1][4] < 20)) { dest.y = 165; }
			if (iStaticGuards_1_Locations[iCurRoom - 1][4] >= 20) { dest.y = 172; }
			break;
		case 105: /*** static guard checkboxes ***/
			/*** dest.x ***/
			if (iModifier[2] == 0)
			{
				iGuardSwitch =
					iStaticGuards_4_Directions[iCurRoom - 1][iModifier[1]];
			} else {
				iGuardSwitch = iEditGuardDir;
			}
			switch (iGuardSwitch)
			{
				case 0: /*** right ***/
					switch (iModifier[1])
					{
						case 0: dest.x = G1RIGHT; break;
						case 1: dest.x = G2RIGHT; break;
						case 2: dest.x = G3RIGHT; break;
						case 3: dest.x = G4RIGHT; break;
						case 4: dest.x = G5RIGHT; break;
					}
					break;
				case 255: /*** left ***/
					switch (iModifier[1])
					{
						case 0: dest.x = G1LEFT; break;
						case 1: dest.x = G2LEFT; break;
						case 2: dest.x = G3LEFT; break;
						case 3: dest.x = G4LEFT; break;
						case 4: dest.x = G5LEFT; break;
					}
					break;
			}
			/*** dest.y ***/
			if (iModifier[2] == 0)
			{
				iGuardSwitch = WhichStaticGuard (iModifier[1]);
			} else {
				iGuardSwitch = iEditGuardType;
			}
			switch (iGuardSwitch)
			{
				case 1: dest.y = GTYPE1; break;
				case 2: dest.y = GTYPE2; break;
				case 3: dest.y = GTYPE3; break;
				case 4: dest.y = GTYPE4; break;
				case 5: dest.y = GTYPE5; break;
				case 6: dest.y = GTYPE6; break;
				case 7: dest.y = GTYPE7; break;
				case 8: dest.y = GTYPE8; break;
				case 9: dest.y = GTYPE9; break;
				case 10: dest.y = GTYPE10; break;
				case 11: dest.y = GTYPE11; break;
				case 12: dest.y = GTYPE12; break;
				case 13: dest.y = GTYPE13; break;
				default: dest.y = GTYPE1; break; /*** As a fallback. ***/
			}
			if (iThing == -12) { dest.y--; dest.x--; } /*** Guard selection. ***/
			break;
		case 106: /*** entry 1st ***/
			switch (iDynamicGuards_3_Row[iCurRoom - 1][0])
			{
				case 0:
					/*** top left ***/
					if ((iDynamicGuards_4_Column[iCurRoom - 1][0] >= 0) &&
						(iDynamicGuards_4_Column[iCurRoom - 1][0] <= 5))
					{
						dest.x = 302; dest.y = 366;
					} else { /*** top right ***/
						dest.x = 319; dest.y = 366;
					}
					break;
				case 1:
					/*** middle left ***/
					if ((iDynamicGuards_4_Column[iCurRoom - 1][0] >= 0) &&
						(iDynamicGuards_4_Column[iCurRoom - 1][0] <= 5))
					{
						dest.x = 302; dest.y = 373;
					} else { /*** middle right ***/
						dest.x = 319; dest.y = 373;
					}
					break;
				case 2:
					/*** lower left ***/
					if ((iDynamicGuards_4_Column[iCurRoom - 1][0] >= 0) &&
						(iDynamicGuards_4_Column[iCurRoom - 1][0] <= 5))
					{
						dest.x = 302; dest.y = 380;
					} else { /*** lower right ***/
						dest.x = 319; dest.y = 380;
					}
					break;
			}
			break;
		case 107: /*** entry 2nd ***/
			switch (iDynamicGuards_3_Row[iCurRoom - 1][1])
			{
				case 0:
					/*** top left ***/
					if ((iDynamicGuards_4_Column[iCurRoom - 1][1] >= 0) &&
						(iDynamicGuards_4_Column[iCurRoom - 1][1] <= 5))
					{
						dest.x = 473; dest.y = 366;
					} else { /*** top right ***/
						dest.x = 490; dest.y = 366;
					}
					break;
				case 1:
					/*** middle left ***/
					if ((iDynamicGuards_4_Column[iCurRoom - 1][1] >= 0) &&
						(iDynamicGuards_4_Column[iCurRoom - 1][1] <= 5))
					{
						dest.x = 473; dest.y = 373;
					} else { /*** middle right ***/
						dest.x = 490; dest.y = 373;
					}
					break;
				case 2:
					/*** lower left ***/
					if ((iDynamicGuards_4_Column[iCurRoom - 1][1] >= 0) &&
						(iDynamicGuards_4_Column[iCurRoom - 1][1] <= 5))
					{
						dest.x = 473; dest.y = 380;
					} else { /*** lower right ***/
						dest.x = 490; dest.y = 380;
					}
					break;
			}
			break;
		case 108: /*** max alive ***/
			if (iModifier[1] == 0)
			{
				switch (iDynamicGuards_2_MaxTog[iCurRoom - 1][0])
				{
					case 1: dest.x = 438; dest.y = 311; break; /*** 1 ***/
					case 2: dest.x = 453; dest.y = 311; break; /*** 2 ***/
					default: dest.x = -100; dest.y = -100; break; /*** hide ***/
				}
			}
			if (iModifier[1] == 1)
			{
				switch (iDynamicGuards_2_MaxTog[iCurRoom - 1][1])
				{
					case 1: dest.x = 609; dest.y = 311; break; /*** 1 ***/
					case 2: dest.x = 624; dest.y = 311; break; /*** 2 ***/
					default: dest.x = -100; dest.y = -100; break; /*** hide ***/
				}
			}
			break;
		case 109: /*** can jump ***/
			if (iModifier[1] == 0)
			{
				switch (iDynamicGuards_7_CanJump[iCurRoom - 1][0])
				{
					case 255: dest.x = 438; dest.y = 331; break; /*** no ***/
					case 1: dest.x = 453; dest.y = 331; break; /*** yes ***/
					default: dest.x = -100; dest.y = -100; break; /*** hide ***/
				}
			}
			if (iModifier[1] == 1)
			{
				switch (iDynamicGuards_7_CanJump[iCurRoom - 1][1])
				{
					case 255: dest.x = 609; dest.y = 331; break; /*** no ***/
					case 1: dest.x = 624; dest.y = 331; break; /*** yes ***/
					default: dest.x = -100; dest.y = -100; break; /*** hide ***/
				}
			}
			break;
		case 110: /*** prince row ***/
			if (iModifier[1] == 0)
			{
				switch (iDynamicGuards_8_PrinceRow[iCurRoom - 1][0])
				{
					case 0: dest.x = 341; dest.y = 310; break;
					case 1: dest.x = 341; dest.y = 317; break;
					case 2: dest.x = 341; dest.y = 324; break;
				}
			}
			if (iModifier[1] == 1)
			{
				switch (iDynamicGuards_8_PrinceRow[iCurRoom - 1][1])
				{
					case 0: dest.x = 512; dest.y = 310; break;
					case 1: dest.x = 512; dest.y = 317; break;
					case 2: dest.x = 512; dest.y = 324; break;
				}
			}
			break;
		case 111: /*** static left ***/
			switch (iModifier[1])
			{
				case 0: dest.x = 14; dest.y = 14; break;
				case 1: dest.x = 56; dest.y = 14; break;
				case 2: dest.x = 98; dest.y = 14; break;
				case 3: dest.x = 140; dest.y = 14; break;
				case 4: dest.x = 182; dest.y = 14; break;
			}
			break;
		case 112: /*** static right ***/
			switch (iModifier[1])
			{
				case 0: dest.x = 287; dest.y = 14; break;
				case 1: dest.x = 405; dest.y = 14; break;
				case 2: dest.x = 523; dest.y = 14; break;
				case 3: dest.x = 287; dest.y = 155; break;
				case 4: dest.x = 405; dest.y = 155; break;
			}
			break;
		case 113: dest.x = 299; dest.y = 307; break; /*** 1st dynamic ***/
		case 114: dest.x = 470; dest.y = 307; break; /*** 2nd dynamic ***/
		case 115: /*** X-coordinate tooltip ***/
			switch (iModifier[1])
			{
				case 0: dest.x = 288; dest.y = 15; break;
				case 1: dest.x = 406; dest.y = 15; break;
				case 2: dest.x = 524; dest.y = 15; break;
				case 3: dest.x = 288; dest.y = 156; break;
				case 4: dest.x = 406; dest.y = 156; break;
			}
			break;
		case 116: /*** incoming arrow ***/
			if ((iDynamicGuards_4_Column[iCurRoom - 1][iModifier[1]] >= 0) &&
				(iDynamicGuards_4_Column[iCurRoom - 1][iModifier[1]] <= 5))
			{
				dest.x = 25;
			} else {
				dest.x = 654;
			}
			switch (iDynamicGuards_3_Row[iCurRoom - 1][iModifier[1]])
			{
				case 0: dest.y = 100; break;
				case 1: dest.y = 226; break;
				case 2: dest.y = 352; break;
			}
			break;
		case 117: /*** static guard location ***/
			dest.x = 25 + ((IntsToHexToSSLittleEndian (iStaticGuards_3_Offsets2
				[iCurRoom - 1][iModifier[1]], iStaticGuards_2_Offsets1
				[iCurRoom - 1][iModifier[1]]) - 144) * 2);
			switch (WhichStaticGuard (iModifier[1]))
			{
				case 1: case 2: case 3: iBaseY = 76; break; /*** guards ***/
				case 4: iBaseY = 121; break; /*** s. wakes up; wobbly if jump ***/
				case 5: iBaseY = 87; break; /*** skeleton already awake ***/
				case 6: iBaseY = 147; break; /*** skeleton only sleeps ***/
				case 7: iBaseY = 121; break; /*** s. wakes up; NOT wobbly if jump ***/
				case 8: iBaseY = 93; break; /*** head, long hair ***/
				case 9: iBaseY = 95; break; /*** head, short hair ***/
				case 10: iBaseY = 147; break; /*** snake ***/
				case 11: iBaseY = 75; break; /*** birdman ***/
				case 12: iBaseY = 152; break; /*** sword ***/
				case 13: iBaseY = 78; break; /*** fake prince ***/
				default: iBaseY = 76; break; /*** As a fallback. ***/
			}
			if (iStaticGuards_1_Locations[iCurRoom - 1][iModifier[1]] < 10)
			{
				dest.y = iBaseY;
			}
			if ((iStaticGuards_1_Locations[iCurRoom - 1][iModifier[1]] >= 10) &&
				(iStaticGuards_1_Locations[iCurRoom - 1][iModifier[1]] < 20))
			{
				dest.y = iBaseY + 126;
			}
			if (iStaticGuards_1_Locations[iCurRoom - 1][iModifier[1]] >= 20)
			{
				dest.y = iBaseY + 126 + 126;
			}
			break;
		case 118: /*** foreground elements ***/
			iArLX = 38; iArLY = 218;
			iArRX = 602; iArRY = 218;
			iArUX = 325; iArUY = 63;
			iArDX = 325; iArDY = 365;
			if (iEditPoP == 3) { iArLX+=81; iArRX-=81; } /*** Curtain width. ***/
			switch (iModifier[0])
			{
				case 1: dest.x = 264; dest.y = 248; break; /*** horse ***/
				case 2: dest.x = iArLX; dest.y = iArLY; break; /*** level 6 arrow ***/
				case 3: dest.x = 30; dest.y = 409; break; /*** invisible ***/
				case 6: dest.x = 111; dest.y = 409; break; /*** gates ***/
				case 7: dest.x = iArLX; dest.y = iArLY; break; /*** exit left ***/
				case 8: dest.x = iArRX; dest.y = iArRY; break; /*** exit right ***/
				case 9: dest.x = iArUX; dest.y = iArUY; break; /*** exit up ***/
				case 10: dest.x = iArDX; dest.y = iArDY; break; /*** exit down ***/
				case 11: dest.x = iArLX; dest.y = iArLY; break; /*** checkp left ***/
				case 12: dest.x = iArRX; dest.y = iArRY; break; /*** checkp right ***/
				case 13: dest.x = iArUX; dest.y = iArUY; break; /*** checkp up ***/
				case 14: dest.x = iArDX; dest.y = iArDY; break; /*** checkp down ***/
			}
			break;
		case 119: dest.x = 637; dest.y = 305; break; /*** music ***/
		case 120: /*** music checkboxes ***/
			if ((iModifier[1] >= 0) && (iModifier[1] <= 9)) { dest.y = 130; }
			if ((iModifier[1] >= 10) && (iModifier[1] <= 19)) { dest.y = 145; }
			if ((iModifier[1] >= 20) && (iModifier[1] <= 29)) { dest.y = 160; }
			switch (iModifier[1])
			{
				case 0: case 10: case 20: dest.x = 253 + (0 * 15); break;
				case 1: case 11: case 21: dest.x = 253 + (1 * 15); break;
				case 2: case 12: case 22: dest.x = 253 + (2 * 15); break;
				case 3: case 13: case 23: dest.x = 253 + (3 * 15); break;
				case 4: case 14: case 24: dest.x = 253 + (4 * 15); break;
				case 5: case 15: case 25: dest.x = 253 + (5 * 15); break;
				case 6: case 16: case 26: dest.x = 253 + (6 * 15); break;
				case 7: case 17: case 27: dest.x = 253 + (7 * 15); break;
				case 8: case 18: case 28: dest.x = 253 + (8 * 15); break;
				case 9: case 19: case 29: dest.x = 253 + (9 * 15); break;
			}
			if (iThing == -12) { dest.y--; dest.x--; } /*** Note selection. ***/
			break;
		case 121: /*** edit/end for left/right ***/
			switch (iModifier[1])
			{
				case 1: dest.x = 251; break;
				case 2: dest.x = 346; break;
				case 3: dest.x = 476; break;
				case 4: dest.x = 571; break;
			}
			dest.y = 254;
			break;
		case 122: /*** music buttons ***/
			switch (iModifier[0])
			{
				case 1: case 2: dest.x = 32; dest.y = 115; break;
				case 3: case 4: dest.x = 32; dest.y = 145; break;
				case 5: case 6: dest.x = 104; dest.y = 115; break;
				case 7: case 8: dest.x = 104; dest.y = 145; break;
				case 9: case 10: dest.x = 481; dest.y = 115; break;
				case 11: case 12: dest.x = 481; dest.y = 145; break;
				case 13: case 14: dest.x = 553; dest.y = 115; break;
				case 15: case 16: dest.x = 553; dest.y = 145; break;
			}
			break;
		case 123: /*** PoP2 prince ***/
			dest.x = TILESX8; dest.y = TILESY7; break;
		case 124: /*** guard warning static ***/
			dest.x = 18; dest.y = 47; break;
		case 125: /*** jumps ***/
			switch (iChangeJumps)
			{
				case 1: dest.x = 588; break;
				case 2: dest.x = 603; break;
				case 3: dest.x = 618; break;
				case 4: dest.x = 633; break;
			}
			dest.y = 265;
			break;
		case 126: /*** guard warning dynamic ***/
			dest.x = 297; dest.y = 305; break;
		case 127: /*** broken room links 25-32 ***/
			dest.x = 34; dest.y = 282; break;
		case 128: /*** room links 25-32 ***/
			dest.x = 175; dest.y = 290; break;
		case 129: /*** sel back ***/
			if (cCurType == 'r')
			{
				dest.x = 601; dest.y = 159; /*** Default to 0. ***/
				switch (iModifier[2])
				{
					case 1:
						switch (iModifier[3])
						{
							case 0: dest.x = 23; dest.y = 86; break;
							case 1: dest.x = 55; dest.y = 86; break;
							case 4: dest.x = 23; dest.y = 23; break;
							case 5: dest.x = 55; dest.y = 23; break;
						}
						break;
					case 2:
						switch (iModifier[3])
						{
							case 0: dest.x = 97; dest.y = 86; break;
							case 1: dest.x = 129; dest.y = 86; break;
							case 4: dest.x = 97; dest.y = 23; break;
							case 5: dest.x = 129; dest.y = 23; break;
						}
						break;
					case 3:
						switch (iModifier[3])
						{
							case 0: dest.x = 171; dest.y = 86; break;
							case 1: dest.x = 203; dest.y = 86; break;
							case 4: dest.x = 171; dest.y = 23; break;
							case 5: dest.x = 203; dest.y = 23; break;
						}
						break;
					case 4:
						switch (iModifier[3])
						{
							case 0: dest.x = 245; dest.y = 86; break;
							case 1: dest.x = 277; dest.y = 86; break;
							case 4: dest.x = 245; dest.y = 23; break;
							case 5: dest.x = 277; dest.y = 23; break;
						}
						break;
					case 5:
						switch (iModifier[3])
						{
							case 0: dest.x = 319; dest.y = 86; break;
							case 1: dest.x = 351; dest.y = 86; break;
							case 2: dest.x = 383; dest.y = 86; break;
							case 3: dest.x = 415; dest.y = 86; break;
							case 4: dest.x = 319; dest.y = 23; break;
							case 5: dest.x = 351; dest.y = 23; break;
							case 6: dest.x = 383; dest.y = 23; break;
							case 7: dest.x = 415; dest.y = 23; break;
						}
						break;
					case 6:
						switch (iModifier[3])
						{
							case 0: dest.x = 467; dest.y = 149; break;
							case 1: dest.x = 499; dest.y = 149; break;
							case 4: dest.x = 467; dest.y = 86; break;
							case 5: dest.x = 499; dest.y = 86; break;
							case 8: dest.x = 467; dest.y = 23; break;
							case 9: dest.x = 499; dest.y = 23; break;
						}
						break;
					case 7:
						switch (iModifier[3])
						{
							case 0: dest.x = 23; dest.y = 222; break;
							case 1: dest.x = 55; dest.y = 222; break;
							case 4: dest.x = 23; dest.y = 159; break;
							case 5: dest.x = 55; dest.y = 159; break;
						}
						break;
					case 8:
						switch (iModifier[3])
						{
							case 0: dest.x = 97; dest.y = 222; break;
							case 1: dest.x = 129; dest.y = 222; break;
							case 2: dest.x = 161; dest.y = 222; break;
							case 3: dest.x = 193; dest.y = 222; break;
							case 4: dest.x = 97; dest.y = 159; break;
							case 5: dest.x = 129; dest.y = 159; break;
							case 6: dest.x = 161; dest.y = 159; break;
							case 7: dest.x = 193; dest.y = 159; break;
						}
						break;
					case 9:
						switch (iModifier[3])
						{
							case 0: dest.x = 235; dest.y = 159; break;
							case 1: dest.x = 267; dest.y = 159; break;
						}
						break;
					case 10:
						switch (iModifier[3])
						{
							case 0: dest.x = 309; dest.y = 159; break;
							case 1: dest.x = 341; dest.y = 159; break;
						}
						break;
					case 12: dest.x = 383; dest.y = 159; break;
					case 13: dest.x = 425; dest.y = 159; break;
					case 14: dest.x = 23; dest.y = 295; break;
					case 15: dest.x = 65; dest.y = 295; break;
					case 16: dest.x = 107; dest.y = 295; break;
					case 17: dest.x = 149; dest.y = 295; break;
					case 18: dest.x = 191; dest.y = 295; break;
					case 19: dest.x = 233; dest.y = 295; break;
					case 20: dest.x = 275; dest.y = 295; break;
					case 22: dest.x = 23; dest.y = 368; break;
					case 23: dest.x = 65; dest.y = 368; break;
					case 24: dest.x = 107; dest.y = 368; break;
					case 25: dest.x = 149; dest.y = 368; break;
					case 26: dest.x = 191; dest.y = 368; break;
					case 30: dest.x = 233; dest.y = 368; break;
					case 31: dest.x = 275; dest.y = 368; break;
				}
			}
			if (cCurType == 't')
			{
				dest.x = 344; dest.y = 373; /*** Default to 0. ***/
				switch (iModifier[2])
				{
					case 1: dest.x = 18; dest.y = 18; break;
					case 2: dest.x = 60; dest.y = 18; break;
					case 3: dest.x = 102; dest.y = 18; break;
					case 4: dest.x = 144; dest.y = 18; break;
					case 5: dest.x = 186; dest.y = 18; break;
					case 6: dest.x = 228; dest.y = 18; break;
					case 7: dest.x = 270; dest.y = 18; break;
					case 8: dest.x = 60; dest.y = 91; break;
					case 9: dest.x = 144; dest.y = 91; break;
					case 10: dest.x = 102; dest.y = 91; break;
					case 11: dest.x = 18; dest.y = 91; break;
					case 12: dest.x = 186; dest.y = 91; break;
					case 13: dest.x = 228; dest.y = 91; break;
					case 14: dest.x = 270; dest.y = 91; break;
					case 15: dest.x = 186; dest.y = 164; break;
					case 16: dest.x = 228; dest.y = 164; break;
					case 17: dest.x = 270; dest.y = 164; break;
					case 18:
						switch (iModifier[3])
						{
							case 0: dest.x = 312; dest.y = 18; break;
							case 1: dest.x = 344; dest.y = 18; break;
						}
						break;
					case 19:
						switch (iModifier[3])
						{
							case 0: dest.x = 18; dest.y = 227; break;
							case 1: dest.x = 50; dest.y = 227; break;
							case 4: dest.x = 18; dest.y = 164; break;
							case 5: dest.x = 50; dest.y = 164; break;
						}
						break;
					case 20:
						switch (iModifier[3])
						{
							case 0: dest.x = 102; dest.y = 227; break;
							case 1: dest.x = 134; dest.y = 227; break;
							case 4: dest.x = 102; dest.y = 164; break;
							case 5: dest.x = 134; dest.y = 164; break;
						}
						break;
					case 21: dest.x = 102; dest.y = 373; break;
					case 22: dest.x = 18; dest.y = 300; break;
					case 23: dest.x = 60; dest.y = 300; break;
					case 24: dest.x = 102; dest.y = 300; break;
					case 25:
						switch (iModifier[3])
						{
							case 0: dest.x = 144; dest.y = 300; break;
							case 1: dest.x = 176; dest.y = 300; break;
						}
						break;
					case 26:
						switch (iModifier[3])
						{
							case 0: dest.x = 218; dest.y = 300; break;
							case 1: dest.x = 250; dest.y = 300; break;
						}
						break;
					case 27: dest.x = 292; dest.y = 300; break;
					case 28: dest.x = 18; dest.y = 373; break;
					case 29: dest.x = 60; dest.y = 373; break;
					case 30: dest.x = 144; dest.y = 373; break;
					case 31: dest.x = 186; dest.y = 373; break;
				}
			}
			if (iEditPoP == 3)
			{
				iBackValue = iModifier[1];

				iBackColumn = iBackValue % 20;
				if (iBackColumn == 0) { iBackColumn = 20; }
				iBackRow = (int)((iBackValue - 1) / 20) + 1;

				dest.x = 9 + ((iBackColumn - 1) * 29);
				dest.y = 9 + ((iBackRow - 1) * 69);
			}
			break;
		case 130: /*** alt wall ***/
			dest.y = 287;
			if (cCurType == 'c')
			{
				switch (iChangeWall)
				{
					case 1: dest.x = 618; break;
					case 2: dest.x = 633; break;
				}
			}
			if (cCurType == 'r')
			{
				switch (iChangeWall)
				{
					case 1: dest.x = 588; break;
					case 2: dest.x = 603; break;
					case 3: dest.x = 618; break;
					case 4: dest.x = 633; break;
				}
			}
			if (cCurType == 't')
			{
				switch (iChangeWall)
				{
					case 1: dest.x = 603; break;
					case 2: dest.x = 618; break;
					case 3: dest.x = 633; break;
				}
			}
			break;
		case 131: /*** stal ***/
			switch (iChangeStal)
			{
				case 0: dest.x = 231; dest.y = 393; break;
				case 1: dest.x = 11; dest.y = 347; break;
				case 2: dest.x = 67; dest.y = 347; break;
				case 3: dest.x = 117; dest.y = 347; break;
				case 4: dest.x = 185; dest.y = 347; break;
				case 5: dest.x = 11; dest.y = 393; break;
				case 6: dest.x = 95; dest.y = 393; break;
				case 7: dest.x = 145; dest.y = 393; break;
				default: printf ("[ WARN ] iChangeStal is: %i\n", iChangeStal); break;
			}
			break;
		case 132: /*** bot ***/
			switch (iChangeBot)
			{
				case 0: dest.x = 411; dest.y = 283; break;
				case 1: dest.x = 411; dest.y = 304; break;
				case 2: dest.x = 411; dest.y = 325; break;
				case 3: dest.x = 411; dest.y = 346; break;
				case 4: dest.x = 411; dest.y = 367; break;
				case 5: dest.x = 411; dest.y = 388; break;
				case 6: dest.x = 411; dest.y = 409; break;
				case 7: dest.x = 411; dest.y = 430; break;
				default: printf ("[ WARN ] iChangeBot is: %i\n", iChangeBot); break;
			}
			break;
		case 133: /*** sym ***/
			switch (iChangeSym)
			{
				case 0: dest.x = 411; dest.y = 429; break;
				case 1: dest.x = 411; dest.y = 304; break;
				case 2: dest.x = 411; dest.y = 362; break;
				case 3: dest.x = 411; dest.y = 404; break;
				default:
					printf ("[ WARN ] iChangeSym is: %i\n", iChangeSym);
					break;
			}
			break;
		case 134: /*** crk ***/
			switch (iChangeCrk)
			{
				case 0: dest.x = 231; dest.y = 415; break;
				case 1: dest.x = 11; dest.y = 352; break;
				case 3: dest.x = 115; dest.y = 331; break;
				case 4: dest.x = 161; dest.y = 331; break;
				case 5: dest.x = 202; dest.y = 331; break;
				case 6: dest.x = 11; dest.y = 380; break;
				case 7: dest.x = 85; dest.y = 380; break;
				case 8: dest.x = 85; dest.y = 415; break;
				case 9: dest.x = 11; dest.y = 415; break;
				case 10: dest.x = 143; dest.y = 415; break;
				case 11: dest.x = 143; dest.y = 380; break;
				case 12: dest.x = 231; dest.y = 380; break;
				default:
					printf ("[ WARN ] iChangeCrk is: %i\n", iChangeCrk);
					break;
			}
			break;
		case 135: dest.x = 327; dest.y = 183; break; /*** hourglass sprite ***/
		case 136: dest.x = 345; dest.y = 215; break; /*** sand sprite ***/
		case 137: dest.x = 4; dest.y = 4; break; /*** distort, tooltip ***/
		case 138: dest.x = 188; dest.y = 394; break; /*** controller ***/
		case 139: /*** Allow triggering of any tile. ***/
			if (iEXETriggering == 0)
			{
				dest.x = 261;
			} else {
				dest.x = 276;
			}
			dest.y = 129;
			break;
		case 140: /*** Prince has sword. ***/
			switch (iEXESword)
			{
				case -1: dest.x = 253; break;
				case 0: dest.x = 268; break;
				case 1: dest.x = 283; break;
			}
			switch (iEditPoP)
			{
				case 1: dest.y = 153; break;
				case 3: dest.y = 247; break;
			}
			break;
		case 141: /*** (environments) ***/
			/*** D ***/
			if ((iModifier[1] == 0) && (iModifier[2] >= 1) && (iModifier[2] <= 8))
				{ dest.x = 35; }
			if ((iModifier[1] == 0) && ((iModifier[2] >= 9) || (iModifier[2] == 0)))
				{ dest.x = 208; }
			/*** P ***/
			if ((iModifier[1] == 1) && (iModifier[2] >= 1) && (iModifier[2] <= 8))
				{ dest.x = 50; }
			if ((iModifier[1] == 1) && ((iModifier[2] >= 9) || (iModifier[2] == 0)))
				{ dest.x = 223; }
			/*** dest.y ***/
			switch (iModifier[2])
			{
				case 1: case 9: dest.y = 241 + (0 * 17); break;
				case 2: case 10: dest.y = 241 + (1 * 17); break;
				case 3: case 11: dest.y = 241 + (2 * 17); break;
				case 4: case 12: dest.y = 241 + (3 * 17); break;
				case 5: case 13: dest.y = 241 + (4 * 17); break;
				case 6: case 14: dest.y = 241 + (5 * 17); break;
				case 7: case 15: dest.y = 241 + (6 * 17); break;
				case 8: case 0: dest.y = 241 + (7 * 17); break;
			}
			break;
		case 142: /*** (enemy resources) ***/
			/*** dest.x ***/
			if ((iModifier[2] >= 1) && (iModifier[2] <= 8))
			{
				switch (iModifier[1])
				{
					case 0: dest.x = 69 + (0 * 15); break; /* guard (G) */
					case 1: dest.x = 69 + (1 * 15); break; /* fat (F) */
					case 2: dest.x = 69 + (2 * 15); break; /* skeleton (S) */
					case 3: dest.x = 69 + (3 * 15); break; /* jaffar (J) */
					case 4: dest.x = 69 + (4 * 15); break; /* mirror (M) */
					case 65535: dest.x = 69 + (5 * 15); break; /* nothing (N) */
				}
			} else {
				switch (iModifier[1])
				{
					case 0: dest.x = 242 + (0 * 15); break; /* guard (G) */
					case 1: dest.x = 242 + (1 * 15); break; /* fat (F) */
					case 2: dest.x = 242 + (2 * 15); break; /* skeleton (S) */
					case 3: dest.x = 242 + (3 * 15); break; /* jaffar (J) */
					case 4: dest.x = 242 + (4 * 15); break; /* mirror (M) */
					case 65535: dest.x = 242 + (5 * 15); break; /* nothing (N) */
				}
			}
			/*** dest.y ***/
			switch (iModifier[2])
			{
				case 1: case 9: dest.y = 241 + (0 * 17); break;
				case 2: case 10: dest.y = 241 + (1 * 17); break;
				case 3: case 11: dest.y = 241 + (2 * 17); break;
				case 4: case 12: dest.y = 241 + (3 * 17); break;
				case 5: case 13: dest.y = 241 + (4 * 17); break;
				case 6: case 14: dest.y = 241 + (5 * 17); break;
				case 7: case 15: dest.y = 241 + (6 * 17); break;
				case 8: case 0: dest.y = 241 + (7 * 17); break;
			}
			break;
		case 143: dest.x = 68; dest.y = 240; break; /*** packed ***/
		case 144: dest.x = 465; dest.y = 17; break; /*** PoP1 for SNES ***/
		case 145: dest.x = 25; dest.y = 50; break; /*** curtain left ***/
		case 146: dest.x = 586; dest.y = 50; break; /*** curtain right ***/
		case 147: dest.x = 14; dest.y = 14; break; /*** custom snes ***/

		/*** PoP1 for SNES guards ***/
		case 148: dest.x = 277; dest.y = 322; break; /*** dead pink (l) ***/
		case 149: dest.x = 252; dest.y = 322; break; /*** dead pink (r) ***/
		case 150: dest.x = 77; dest.y = 258; break; /*** silver s (l) ***/
		case 151: dest.x = 52; dest.y = 258; break; /*** silver s (r) ***/
		case 152: dest.x = 127; dest.y = 258; break; /*** bronze s (l) ***/
		case 153: dest.x = 102; dest.y = 258; break; /*** bronze s (r) ***/
		case 154: dest.x = 177; dest.y = 258; break; /*** golden s (l) ***/
		case 155: dest.x = 152; dest.y = 258; break; /*** golden s (r) ***/
		case 156: dest.x = 227; dest.y = 258; break; /*** female (l) ***/
		case 157: dest.x = 202; dest.y = 258; break; /*** female (r) ***/
		case 158: dest.x = 277; dest.y = 258; break; /*** fat (l) ***/
		case 159: dest.x = 252; dest.y = 258; break; /*** fat (r) ***/
		case 160: dest.x = 327; dest.y = 258; break; /*** shadow (l) ***/
		case 161: dest.x = 302; dest.y = 258; break; /*** shadow (r) ***/
		case 162: dest.x = 377; dest.y = 258; break; /*** green g (l) ***/
		case 163: dest.x = 352; dest.y = 258; break; /*** green g (r) ***/
		case 164: dest.x = 427; dest.y = 258; break; /*** greenish (l) ***/
		case 165: dest.x = 402; dest.y = 258; break; /*** greenish (r) ***/
		case 166: dest.x = 477; dest.y = 258; break; /*** blue g (l) ***/
		case 167: dest.x = 452; dest.y = 258; break; /*** blue g (r) ***/
		case 168: dest.x = 527; dest.y = 258; break; /*** red g (l) ***/
		case 169: dest.x = 502; dest.y = 258; break; /*** red g (r) ***/
		case 170: dest.x = 577; dest.y = 258; break; /*** purple g (l) ***/
		case 171: dest.x = 552; dest.y = 258; break; /*** purple g (r) ***/
		case 172: dest.x = 627; dest.y = 258; break; /*** blue faced (l) ***/
		case 173: dest.x = 602; dest.y = 258; break; /*** blue faced (r) ***/
		case 174: dest.x = 27; dest.y = 322; break; /*** red k (l) ***/
		case 175: dest.x = 2; dest.y = 322; break; /*** red k (r) ***/
		case 176: dest.x = 77; dest.y = 322; break; /*** blue k (l) ***/
		case 177: dest.x = 52; dest.y = 322; break; /*** blue k (r) ***/
		case 178: dest.x = 127; dest.y = 322; break; /*** sinbad k (l) ***/
		case 179: dest.x = 102; dest.y = 322; break; /*** sinbad k (r) ***/
		case 180: dest.x = 177; dest.y = 322; break; /*** jaffar (l) ***/
		case 181: dest.x = 152; dest.y = 322; break; /*** jaffar (r) ***/
		case 182: dest.x = 227; dest.y = 322; break; /*** dead white (l) ***/
		case 183: dest.x = 202; dest.y = 322; break; /*** dead white (r) ***/
		case 184: dest.x = 4; dest.y = 4; break; /*** PoP1 for SNES back tiles ***/
		case 185: dest.x = 69; dest.y = 138; break; /*** event unused ***/
		case 186: dest.x = 242; dest.y = 198; break; /*** outdoor (no ceiling) ***/
		case 187: dest.x = 195; dest.y = 76; break; /*** exe, SNES music ***/
		case 188:
			switch (iChangeStuck)
			{
				case 0: dest.x = 163; break; /*** no ***/
				case 1: dest.x = 206; break; /*** harmful ***/
				case 2: dest.x = 278; break; /*** harmless ***/
			}
			dest.y = 427;
			break;
		case 189:
			switch (iChangeBlock[4])
			{
				case 0: dest.x = 183; break; /*** S ***/
				case 1: dest.x = 198; break; /*** F ***/
				case 2: dest.x = 213; break; /*** W ***/
				case 3: dest.x = 213; break; /*** Floor + wall = wall. ***/
			}
			dest.y = 114;
			break;
		case 190: dest.x = 454; dest.y = 196; break; /*** templates button ***/
		case 191: dest.x = 9; dest.y = 9; break; /*** PoP1 for SNES templates ***/
		case 192: /*** highlighted template ***/
			switch (iTempHi)
			{
				case 1: dest.x = 5; dest.y = 5; break;
				case 2: dest.x = 219; dest.y = 5; break;
				case 3: dest.x = 433; dest.y = 5; break;
				case 4: dest.x = 5; dest.y = 177; break;
				case 5: dest.x = 219; dest.y = 177; break;
				case 6: dest.x = 433; dest.y = 177; break;
			}
			break;
		case 193: dest.x = 195; dest.y = 147; break; /*** exe, SNES haze ***/
		case 194: dest.x = TILESX1; dest.y = TILESY5; break; /*** SNES prince ***/
		case 195: dest.x = 219; dest.y = 270; break; /*** JP ***/
		case 196: /*** Intro (level 22) is playable. ***/
			switch (iEXEDemoPlayableS)
			{
				case 0: dest.x = 261; break;
				case 1: dest.x = 276; break;
			}
			dest.y = 271;
			break;
		case 197: dest.x = 4; dest.y = 388; break; /*** no teleport marker ***/
		case 198: /*** teleport marker ***/
			switch (iChangeMarker)
			{
				case 0x0d: dest.x = 14; break;
				case 0x11: dest.x = 33; break;
				case 0x12: dest.x = 52; break;
				case 0x14: dest.x = 71; break;
				case 0x15: dest.x = 90; break;
				case 0x16: dest.x = 109; break;
				case 0x17: dest.x = 128; break;
			}
			dest.y = 427;
			break;
		case 199: /*** Warp potion (face). ***/
			switch (iEXEWarpFace)
			{
				case 0x00: dest.x = 126; break; /*** right ***/
				case 0xff: dest.x = 111; break; /*** left ***/
			}
			dest.y = 336;
			break;
		case 200: /*** Warp potion (col, row). ***/
			dest.x = 182 + (iEXEWarpCol * 15);
			dest.y = 330 + (iEXEWarpRow * 15);
			break;
		case 201: dest.x = 304; dest.y = 324; break; /*** kid colors button ***/
		case 202: dest.x = 42; dest.y = 164; break; /*** colors (black, white) ***/
		case 203: dest.x = 286; dest.y = 129; break; /*** Preview on black. ***/
		case 204: dest.x = 355; dest.y = 389; break; /*** skill tooltip ***/
		case 205: dest.x = 361; dest.y = 76; break; /*** unchangeable skel. ***/
		case 206: /*** guard tab ***/
			switch (iEXETab)
			{
				case 1: dest.x = 361; dest.y = 302; break; /*** strike prob. ***/
				case 2: dest.x = 463; dest.y = 302; break; /*** re-strike prob. ***/
				case 3: dest.x = 565; dest.y = 302; break; /*** block prob. ***/
				case 4: dest.x = 361; dest.y = 329; break; /*** imp. block prob. ***/
				case 5: dest.x = 463; dest.y = 329; break; /*** advance prob. ***/
				case 6: dest.x = 565; dest.y = 329; break; /*** refractory timer ***/
				case 7: dest.x = 361; dest.y = 356; break; /*** hit points ***/
				case 8: dest.x = 463; dest.y = 356; break; /*** palette ***/
				case 9: dest.x = 565; dest.y = 356; break; /*** sprite ***/
			}
			break;
		case 207: /*** animated back ***/
			iBackAnim = iModifier[1];

			iBackColumn = iBackAnim % 20;
			if (iBackColumn == 0) { iBackColumn = 20; }
			iBackRow = (int)((iBackAnim - 1) / 20) + 1;

			dest.x = 6 + ((iBackColumn - 1) * 29);
			dest.y = 6 + ((iBackRow - 1) * 69);
			break;
		case 208: dest.x = 4; dest.y = 260; break; /*** red prince ***/
		case 209: dest.x = 23; dest.y = 411; break; /*** status bar bulb ***/
		case 210: /*** guard sprites ***/
			dest.x = iModifier[1];
			dest.y = iModifier[2];
			break;
		case 211: /*** kid colors (r, l, f) ***/
			switch (iModifier[2])
			{
				/*** top row ***/
				case 0: dest.x = 6 + (36 * 1); dest.y = 90 + (74 * 1); break;
				case 1: dest.x = 6 + (36 * 2); dest.y = 90 + (74 * 1); break;
				case 2: dest.x = 6 + (36 * 3); dest.y = 90 + (74 * 1); break;
				case 3: dest.x = 6 + (36 * 4); dest.y = 90 + (74 * 1); break;
				case 8: dest.x = 6 + (36 * 5); dest.y = 90 + (74 * 1); break;
				case 9: dest.x = 6 + (36 * 6); dest.y = 90 + (74 * 1); break;
				case 10: dest.x = 6 + (36 * 7); dest.y = 90 + (74 * 1); break;
				case 11: dest.x = 6 + (36 * 8); dest.y = 90 + (74 * 1); break;
				case 12: dest.x = 6 + (36 * 9); dest.y = 90 + (74 * 1); break;
				case 13: dest.x = 6 + (36 * 10); dest.y = 90 + (74 * 1); break;
				case 15: dest.x = 6 + (36 * 11); dest.y = 90 + (74 * 1); break;
				case 16: dest.x = 6 + (36 * 12); dest.y = 90 + (74 * 1); break;
				case 17: dest.x = 6 + (36 * 13); dest.y = 90 + (74 * 1); break;
				case 18: dest.x = 6 + (36 * 14); dest.y = 90 + (74 * 1); break;
				case 20: dest.x = 6 + (36 * 15); dest.y = 90 + (74 * 1); break;
				case 23: dest.x = 6 + (36 * 16); dest.y = 90 + (74 * 1); break;
				case 25: dest.x = 6 + (36 * 17); dest.y = 90 + (74 * 1); break;

				/*** middle row ***/
				case 35: dest.x = 6 + (36 * 1); dest.y = 90 + (74 * 2); break;
				case 39: dest.x = 6 + (36 * 2); dest.y = 90 + (74 * 2); break;
				case 41: dest.x = 6 + (36 * 3); dest.y = 90 + (74 * 2); break;
				case 43: dest.x = 6 + (36 * 4); dest.y = 90 + (74 * 2); break;
				case 44: dest.x = 6 + (36 * 5); dest.y = 90 + (74 * 2); break;
				case 47: dest.x = 6 + (36 * 6); dest.y = 90 + (74 * 2); break;
				case 49: dest.x = 6 + (36 * 7); dest.y = 90 + (74 * 2); break;
				case 53: dest.x = 6 + (36 * 8); dest.y = 90 + (74 * 2); break;
				case 56: dest.x = 6 + (36 * 9); dest.y = 90 + (74 * 2); break;
				case 57: dest.x = 6 + (36 * 10); dest.y = 90 + (74 * 2); break;
				case 58: dest.x = 6 + (36 * 11); dest.y = 90 + (74 * 2); break;
				case 59: dest.x = 6 + (36 * 12); dest.y = 90 + (74 * 2); break;
				case 63: dest.x = 6 + (36 * 13); dest.y = 90 + (74 * 2); break;
				case 74: dest.x = 6 + (36 * 14); dest.y = 90 + (74 * 2); break;
				case 92: dest.x = 6 + (36 * 15); dest.y = 90 + (74 * 2); break;
				case 101: dest.x = 6 + (36 * 16); dest.y = 90 + (74 * 2); break;
				case 107: dest.x = 6 + (36 * 17); dest.y = 90 + (74 * 2); break;

				/*** bottom row ***/
				case 113: dest.x = 6 + (36 * 1); dest.y = 90 + (74 * 3); break;
				case 115: dest.x = 6 + (36 * 2); dest.y = 90 + (74 * 3); break;
				case 122: dest.x = 6 + (36 * 3); dest.y = 90 + (74 * 3); break;
				case 123: dest.x = 6 + (36 * 4); dest.y = 90 + (74 * 3); break;
				case 124: dest.x = 6 + (36 * 5); dest.y = 90 + (74 * 3); break;
				case 146: dest.x = 6 + (36 * 6); dest.y = 90 + (74 * 3); break;
				case 155: dest.x = 6 + (36 * 7); dest.y = 90 + (74 * 3); break;
				case 161: dest.x = 6 + (36 * 8); dest.y = 90 + (74 * 3); break;
				case 162: dest.x = 6 + (36 * 9); dest.y = 90 + (74 * 3); break;
				case 173: dest.x = 6 + (36 * 10); dest.y = 90 + (74 * 3); break;
				case 184: dest.x = 6 + (36 * 11); dest.y = 90 + (74 * 3); break;
				case 187: dest.x = 6 + (36 * 12); dest.y = 90 + (74 * 3); break;
				case 188: dest.x = 6 + (36 * 13); dest.y = 90 + (74 * 3); break;
				case 192: dest.x = 6 + (36 * 14); dest.y = 90 + (74 * 3); break;
				case 207: dest.x = 6 + (36 * 15); dest.y = 90 + (74 * 3); break;
				case 229: dest.x = 6 + (36 * 16); dest.y = 90 + (74 * 3); break;
				default: dest.x = 6 + (36 * 17); dest.y = 90 + (74 * 3); break;
			}
			break;
		case 212: dest.x = 25; dest.y = 50; break; /*** ZSNES ***/
		case 213: dest.x = 0; dest.y = 258; break; /*** jaffar tooltip ***/
		case 214: dest.x = 275; dest.y = 14; break; /*** native button ***/
		case 215:
			dest.x = 277;
			switch (iModifier[1])
			{
				case 1: dest.y = 50; break; /*** Not found ***/
				case 2: dest.y = 65; break; /*** Linux ELF ***/
				case 3: dest.y = 95; break; /*** MS Windows: i386 32-bit ***/
				case 4: dest.y = 110; break; /*** MS Windows: AMD64 64-bit ***/
				case 5: dest.y = 125; break; /*** MS Windows: Other ***/
			}
			break;
		case 216: /*** native changing ***/
			dest.x = 2 + (((iOnTileNative - 1) % 13) * 50);
			dest.y = 2 + (((int)((iOnTileNative - 1) / 13)) * 64);
			break;
		case 217: /*** native old tile ***/
			dest.x = iNativeOldX;
			dest.y = iNativeOldY;
			break;
		/*** case 218 ***/
		case 219: dest.x = 518; dest.y = 18; break; /*** native preview ***/
		case 220: /*** native color cross ***/
			/*** Start at 0x01, NOT 0x00. ***/
			if ((iNativeColor >= 0x01) && (iNativeColor <= 0x0f))
				{ dest.x = 5 + (15 * (iNativeColor - 0x00)); dest.y = 262; }
			if ((iNativeColor >= 0x10) && (iNativeColor <= 0x1f))
				{ dest.x = 5 + (15 * (iNativeColor - 0x10)); dest.y = 277; }
			if ((iNativeColor >= 0x20) && (iNativeColor <= 0x2f))
				{ dest.x = 5 + (15 * (iNativeColor - 0x20)); dest.y = 292; }
			if ((iNativeColor >= 0x30) && (iNativeColor <= 0x3f))
				{ dest.x = 5 + (15 * (iNativeColor - 0x30)); dest.y = 307; }
			break;
	}
	if ((iLocation >= 2010) && (iLocation <= 2324)) /*** adjacent rooms ***/
	{
		snprintf (sAdj, MAX_ADJ, "%i", iLocation);
		snprintf (sAdjR, MAX_ADJ, "%c%c", sAdj[1], sAdj[2]);
		snprintf (sAdjL, MAX_ADJ, "%c", sAdj[3]);

		switch (atoi (sAdjL))
		{
			case 0:
				dest.x = BROKEN_ROOM_X;
				dest.y = BROKEN_ROOM_Y;
				break;
			case 1:
				dest.x = BROKEN_LEFT_X;
				dest.y = BROKEN_LEFT_Y;
				break;
			case 2:
				dest.x = BROKEN_RIGHT_X;
				dest.y = BROKEN_RIGHT_Y;
				break;
			case 3:
				dest.x = BROKEN_UP_X;
				dest.y = BROKEN_UP_Y;
				break;
			case 4:
				dest.x = BROKEN_DOWN_X;
				dest.y = BROKEN_DOWN_Y;
				break;
		}

		switch (atoi (sAdjR))
		{
			case 1: dest.x += (63 * 0); dest.y += (63 * 0); break;
			case 2: dest.x += (63 * 1); dest.y += (63 * 0); break;
			case 3: dest.x += (63 * 2); dest.y += (63 * 0); break;
			case 4: dest.x += (63 * 3); dest.y += (63 * 0); break;
			case 5: dest.x += (63 * 0); dest.y += (63 * 1); break;
			case 6: dest.x += (63 * 1); dest.y += (63 * 1); break;
			case 7: dest.x += (63 * 2); dest.y += (63 * 1); break;
			case 8: dest.x += (63 * 3); dest.y += (63 * 1); break;
			case 9: dest.x += (63 * 0); dest.y += (63 * 2); break;
			case 10: dest.x += (63 * 1); dest.y += (63 * 2); break;
			case 11: dest.x += (63 * 2); dest.y += (63 * 2); break;
			case 12: dest.x += (63 * 3); dest.y += (63 * 2); break;
			case 13: dest.x += (63 * 0); dest.y += (63 * 3); break;
			case 14: dest.x += (63 * 1); dest.y += (63 * 3); break;
			case 15: dest.x += (63 * 2); dest.y += (63 * 3); break;
			case 16: dest.x += (63 * 3); dest.y += (63 * 3); break;
			case 17: dest.x += (63 * 0); dest.y += (63 * 4); break;
			case 18: dest.x += (63 * 1); dest.y += (63 * 4); break;
			case 19: dest.x += (63 * 2); dest.y += (63 * 4); break;
			case 20: dest.x += (63 * 3); dest.y += (63 * 4); break;
			case 21: dest.x += (63 * 0); dest.y += (63 * 5); break;
			case 22: dest.x += (63 * 1); dest.y += (63 * 5); break;
			case 23: dest.x += (63 * 2); dest.y += (63 * 5); break;
			case 24: dest.x += (63 * 3); dest.y += (63 * 5); break;
			case 25: dest.x -= (63 * 4); dest.y += (63 * 4); break;
			case 26: dest.x -= (63 * 3); dest.y += (63 * 4); break;
			case 27: dest.x -= (63 * 2); dest.y += (63 * 4); break;
			case 28: dest.x -= (63 * 1); dest.y += (63 * 4); break;
			case 29: dest.x -= (63 * 4); dest.y += (63 * 5); break;
			case 30: dest.x -= (63 * 3); dest.y += (63 * 5); break;
			case 31: dest.x -= (63 * 2); dest.y += (63 * 5); break;
			case 32: dest.x -= (63 * 1); dest.y += (63 * 5); break;
		}
	}
	if ((iLocation >= 10101) && (iLocation <= 12532)) /*** room grid ***/
	{
		snprintf (sGrid, MAX_GRID, "%i", iLocation);
		snprintf (sGridX, MAX_GRID, "%c%c", sGrid[1], sGrid[2]);
		snprintf (sGridY, MAX_GRID, "%c%c", sGrid[3], sGrid[4]);

		/*** save room location ***/
		if (iThing != -7)
		{
			iRoomArray[atoi (sGridX)][atoi (sGridY)] = iModifier[0];
		}

		if (strcmp (sGridX, "25") == 0) /*** side pane ***/
		{
			if (atoi (sGridY) <= 24)
			{
				dest.x = 272; /*** right pane ***/
			} else {
				dest.x = 247; /*** left pane ***/
			}
		} else {
			dest.x = 282 + (atoi (sGridX) * 15); /*** grid, 24x24 ***/
		}
		if (atoi (sGridY) <= 24)
		{
			dest.y = 46 + (atoi (sGridY) * 15); /*** grid, 24x24 & right pane ***/
		} else {
			dest.y = 286 + ((atoi (sGridY) - 24) * 15); /*** left pane ***/
		}
	}

	/*** We set dest.w and dest.h in CustomRenderCopy. ***/

	if (iThing == -4)
	{
		switch (iModifier[0])
		{
			case 1: /*** black background ***/
				CustomRenderCopy (imgblack, "imgblack", &loc,
					screen, &dest); break;
			case 2: /*** hourglass ***/
				CustomRenderCopy (imghourglass, "imghourglass", &loc,
					screen, &dest); break;
			case 3: /*** hourglass sprite ***/
				loc.x = iHourglassFrame * 38;
				CustomRenderCopy (imghourglasssprite, "imghourglasssprite", &loc,
					screen, &dest); break;
			case 4: /*** sand sprite ***/
				loc.x = (iSandFrame - 1) * 2;
				CustomRenderCopy (imgsandsprite, "imgsandsprite", &loc,
					screen, &dest); break;
		}
	}

	/*** room links selections ***/
	if (iThing == -7)
	{
		switch (iModifier[0])
		{
			case 0: /*** green stripes ***/
				CustomRenderCopy (imgsrc, "imgsrc", &loc,
					screen, &dest); break;
			case 1: /*** blue border ***/
				CustomRenderCopy (imgsrs, "imgsrs", &loc,
					screen, &dest); break;
			case 2: /*** red stripes ***/
				CustomRenderCopy (imgsrm, "imgsrm", &loc,
					screen, &dest); break;
			case 3: /*** white cross ***/
				CustomRenderCopy (imgsrp, "imgsrp", &loc,
					screen, &dest); break;
			case 4: /*** blue square ***/
				CustomRenderCopy (imgsrb, "imgsrb", &loc,
					screen, &dest); break;
			case 5: /*** yellow square ***/
				CustomRenderCopy (imgsro, "imgsro", &loc,
					screen, &dest); break;
		}
	}

	/*** rooms ***/
	if (iThing == -6)
	{
		switch (iModifier[0])
		{
			case 0:
				CustomRenderCopy (imgrl, "imgrl", &loc,
					screen, &dest); break;
			case 1:
				CustomRenderCopy (imgroom1, "imgroom1", &loc,
					screen, &dest); break;
			case 2:
				CustomRenderCopy (imgroom2, "imgroom2", &loc,
					screen, &dest); break;
			case 3:
				CustomRenderCopy (imgroom3, "imgroom3", &loc,
					screen, &dest); break;
			case 4:
				CustomRenderCopy (imgroom4, "imgroom4", &loc,
					screen, &dest); break;
			case 5:
				CustomRenderCopy (imgroom5, "imgroom5", &loc,
					screen, &dest); break;
			case 6:
				CustomRenderCopy (imgroom6, "imgroom6", &loc,
					screen, &dest); break;
			case 7:
				CustomRenderCopy (imgroom7, "imgroom7", &loc,
					screen, &dest); break;
			case 8:
				CustomRenderCopy (imgroom8, "imgroom8", &loc,
					screen, &dest); break;
			case 9:
				CustomRenderCopy (imgroom9, "imgroom9", &loc,
					screen, &dest); break;
			case 10:
				CustomRenderCopy (imgroom10, "imgroom10", &loc,
					screen, &dest); break;
			case 11:
				CustomRenderCopy (imgroom11, "imgroom11", &loc,
					screen, &dest); break;
			case 12:
				CustomRenderCopy (imgroom12, "imgroom12", &loc,
					screen, &dest); break;
			case 13:
				CustomRenderCopy (imgroom13, "imgroom13", &loc,
					screen, &dest); break;
			case 14:
				CustomRenderCopy (imgroom14, "imgroom14", &loc,
					screen, &dest); break;
			case 15:
				CustomRenderCopy (imgroom15, "imgroom15", &loc,
					screen, &dest); break;
			case 16:
				CustomRenderCopy (imgroom16, "imgroom16", &loc,
					screen, &dest); break;
			case 17:
				CustomRenderCopy (imgroom17, "imgroom17", &loc,
					screen, &dest); break;
			case 18:
				CustomRenderCopy (imgroom18, "imgroom18", &loc,
					screen, &dest); break;
			case 19:
				CustomRenderCopy (imgroom19, "imgroom19", &loc,
					screen, &dest); break;
			case 20:
				CustomRenderCopy (imgroom20, "imgroom20", &loc,
					screen, &dest); break;
			case 21:
				CustomRenderCopy (imgroom21, "imgroom21", &loc,
					screen, &dest); break;
			case 22:
				CustomRenderCopy (imgroom22, "imgroom22", &loc,
					screen, &dest); break;
			case 23:
				CustomRenderCopy (imgroom23, "imgroom23", &loc,
					screen, &dest); break;
			case 24:
				CustomRenderCopy (imgroom24, "imgroom24", &loc,
					screen, &dest); break;
			case 25:
				CustomRenderCopy (imgroom25, "imgroom25", &loc,
					screen, &dest); break;
			case 26:
				CustomRenderCopy (imgroom26, "imgroom26", &loc,
					screen, &dest); break;
			case 27:
				CustomRenderCopy (imgroom27, "imgroom27", &loc,
					screen, &dest); break;
			case 28:
				CustomRenderCopy (imgroom28, "imgroom28", &loc,
					screen, &dest); break;
			case 29:
				CustomRenderCopy (imgroom29, "imgroom29", &loc,
					screen, &dest); break;
			case 30:
				CustomRenderCopy (imgroom30, "imgroom30", &loc,
					screen, &dest); break;
			case 31:
				CustomRenderCopy (imgroom31, "imgroom31", &loc,
					screen, &dest); break;
			case 32:
				CustomRenderCopy (imgroom32, "imgroom32", &loc,
					screen, &dest); break;
			case 33:
				CustomRenderCopy (imgbrl, "imgbrl", &loc,
					screen, &dest); break;
			case 34:
				CustomRenderCopy (imgbrl2, "imgbrl2", &loc,
					screen, &dest); break;
			case 35:
				CustomRenderCopy (imgrl2, "imgrl2", &loc,
					screen, &dest); break;
			case 36:
				CustomRenderCopy (imgbrl3, "imgbrl3", &loc,
					screen, &dest); break;
		}
	}

	/*** events ***/
	if (iThing == -10)
	{
		switch (iModifier[0])
		{
			case 0:
				CustomRenderCopy (imgevents, "imgevents", &loc,
					screen, &dest); break;
			case 1:
				CustomRenderCopy (imgchkg, "imgchkg", &loc,
					screen, &dest); break;
			case 2:
				CustomRenderCopy (imgeventu, "imgeventu", &loc,
					screen, &dest); break;
		}
	}

	/*** faded tile ***/
	if (iThing == -11)
	{
		if (iModifier[0] == 0)
			{ CustomRenderCopy (imgfadeds, "imgfadeds", &loc,
				screen, &dest); }
	}

	/*** changing ***/
	if (iThing == -12)
	{
		switch (iModifier[0])
		{
			case 0:
				CustomRenderCopy (imgdungeon, "imgdungeon", &loc,
					screen, &dest); break;
			case 1:
				CustomRenderCopy (imgpalace, "imgpalace", &loc,
					screen, &dest); break;
			case 2:
				CustomRenderCopy (imgclose_0, "imgclose_0", &loc,
					screen, &dest); break;
			case 3:
				CustomRenderCopy (imgclose_1, "imgclose_1", &loc,
					screen, &dest); break;
			case 4:
				if (IsDisabled (iOnTile) == 0)
				{
					/*** Show bright green border. ***/
					if (iOnTile <= (7 * 13))
						CustomRenderCopy (imgborderb, "imgborderb", &loc,
							screen, &dest);
					else CustomRenderCopy (imgborders, "imgborders", &loc,
						screen, &dest);
				}
				break;
			case 5:
				CustomRenderCopy (imgdother, "imgdother", &loc,
					screen, &dest); break;
			case 6:
				CustomRenderCopy (imgdother, "imgdother", &loc,
					screen, &dest); break;
			case 7:
				CustomRenderCopy (imgdjaffar, "imgdjaffar", &loc,
					screen, &dest); break;
			case 8:
				CustomRenderCopy (imgdother, "imgdother", &loc,
					screen, &dest); break;
			case 9:
				CustomRenderCopy (imgdguards, "imgdguards", &loc,
					screen, &dest); break;
			case 10:
				CustomRenderCopy (imgbordersl, "imgbordersl", &loc,
					screen, &dest); break;
			case 11:
				if (iIsCustom == 0)
					CustomRenderCopy (imgborderbl, "imgborderbl", &loc,
						screen, &dest);
				break;
			case 12:
				CustomRenderCopy (imgchkb, "imgchkb", &loc,
					screen, &dest); break;
			case 13:
				CustomRenderCopy (imgcustoma0, "imgcustoma0", &loc,
					screen, &dest); break;
			case 14:
				CustomRenderCopy (imgcustomi0, "imgcustomi0", &loc,
					screen, &dest); break;
			case 15:
				CustomRenderCopy (imgcustoma1, "imgcustoma1", &loc,
					screen, &dest); break;
			case 16:
				CustomRenderCopy (imgcustomi1, "imgcustomi1", &loc,
					screen, &dest); break;
			case 17:
				CustomRenderCopy (imgcustom, "imgcustom", &loc,
					screen, &dest); break;
			case 18:
				CustomRenderCopy (imgcustom_0, "imgcustom_0", &loc,
					screen, &dest); break;
			case 19:
				CustomRenderCopy (imgcustom_1, "imgcustom_1", &loc,
					screen, &dest); break;
			case 20:
				CustomRenderCopy (imgoth, "imgoth", &loc,
					screen, &dest); break;
			case 21:
				CustomRenderCopy (imgcaverns, "imgcaverns", &loc,
					screen, &dest); break;
			case 22:
				CustomRenderCopy (imgruins, "imgruins", &loc,
					screen, &dest); break;
			case 23:
				CustomRenderCopy (imgruins_back, "imgruins_back", &loc,
					screen, &dest); break;
			case 24:
				CustomRenderCopy (imgtemple, "imgtemple", &loc,
					screen, &dest); break;
			case 25:
				CustomRenderCopy (imgtemple_back, "imgtemple_back", &loc,
					screen, &dest); break;
			case 26:
				CustomRenderCopy (imgback_0, "imgback_0", &loc,
					screen, &dest); break;
			case 27:
				CustomRenderCopy (imgback_1, "imgback_1", &loc,
					screen, &dest); break;
			case 28:
				CustomRenderCopy (imgguards_0, "imgguards_0", &loc,
					screen, &dest); break;
			case 29:
				CustomRenderCopy (imgguards_1, "imgguards_1", &loc,
					screen, &dest); break;
			case 30:
				CustomRenderCopy (imgguards, "imgguards", &loc,
					screen, &dest); break;
			case 31:
				CustomRenderCopy (imgclosebig_0, "imgclosebig_0", &loc,
					screen, &dest); break;
			case 32:
				CustomRenderCopy (imgclosebig_1, "imgclosebig_1", &loc,
					screen, &dest); break;
			case 33:
				CustomRenderCopy (imgguard_row, "imgguard_row", &loc,
					screen, &dest); break;
			case 34:
				CustomRenderCopy (imgguard_entry, "imgguard_entry", &loc,
					screen, &dest); break;
			case 35:
				CustomRenderCopy (imgfadeddg, "imgfadeddg", &loc,
					screen, &dest); break;
			case 36:
				CustomRenderCopy (imgfadedsgl, "imgfadedsgl", &loc,
					screen, &dest); break;
			case 37:
				CustomRenderCopy (imgfadedsgr, "imgfadedsgr", &loc,
					screen, &dest); break;
			case 38:
				CustomRenderCopy (imgxtooltip, "imgxtooltip", &loc,
					screen, &dest); break;
			case 39:
				CustomRenderCopy (imgmusic_0, "imgmusic_0", &loc,
					screen, &dest); break;
			case 40:
				CustomRenderCopy (imgmusic_1, "imgmusic_1", &loc,
					screen, &dest); break;
			case 41:
				CustomRenderCopy (imgmusic, "imgmusic", &loc,
					screen, &dest); break;
			case 42:
				CustomRenderCopy (imgee_0, "imgee_0", &loc,
					screen, &dest); break;
			case 43:
				CustomRenderCopy (imgee_1, "imgee_1", &loc,
					screen, &dest); break;
			case 44:
				CustomRenderCopy (imgec_0, "imgec_0", &loc,
					screen, &dest); break;
			case 45:
				CustomRenderCopy (imgec_1, "imgec_1", &loc,
					screen, &dest); break;
			case 46:
				CustomRenderCopy (imgprincew, "imgprincew", &loc,
					screen, &dest); break;
			case 47: break; /*** Was imggw_rooftops. ***/
			case 48:
				CustomRenderCopy (imggw_255, "imggw_255", &loc,
					screen, &dest); break;
			case 49:
				CustomRenderCopy (imggw_2, "imggw_2", &loc,
					screen, &dest); break;
			case 50:
				CustomRenderCopy (imggw_5, "imggw_5", &loc,
					screen, &dest); break;
			case 51:
				CustomRenderCopy (imggw_7, "imggw_7", &loc,
					screen, &dest); break;
			case 52:
				CustomRenderCopy (imggw_0, "imggw_0", &loc,
					screen, &dest); break;
			case 53:
				CustomRenderCopy (imggw_dynamic, "imggw_dynamic", &loc,
					screen, &dest); break;
			case 54:
				CustomRenderCopy (imgsb, "imgsb", &loc,
					screen, &dest); break;
			case 55:
				CustomRenderCopy (imghb, "imghb", &loc,
					screen, &dest); break;
			case 56:
				CustomRenderCopy (imgdistort, "imgdistort", &loc,
					screen, &dest); break;
			case 57:
				CustomRenderCopy (imghc, "imghc", &loc, screen, &dest); break;
			case 58:
				CustomRenderCopy (imgblue, "imgblue", &loc, screen, &dest); break;
			case 59:
				CustomRenderCopy (imgfawn, "imgfawn", &loc, screen, &dest); break;
			case 60:
				CustomRenderCopy (imggreen, "imggreen", &loc, screen, &dest); break;
			case 61:
				CustomRenderCopy (imghallway, "imghallway", &loc,
					screen, &dest); break;
			case 62:
				CustomRenderCopy (imgintro, "imgintro", &loc, screen, &dest); break;
			case 63:
				CustomRenderCopy (imgjaffart, "imgjaffart", &loc,
					screen, &dest); break;
			case 64:
				CustomRenderCopy (imglava, "imglava", &loc, screen, &dest); break;
			case 65:
				CustomRenderCopy (imgmarble, "imgmarble", &loc, screen, &dest); break;
			case 66:
				CustomRenderCopy (imgsilver, "imgsilver", &loc, screen, &dest); break;
			case 67:
				CustomRenderCopy (imgumber, "imgumber", &loc, screen, &dest); break;
			case 68:
				CustomRenderCopy (imgsnesback, "imgsnesback", &loc,
					screen, &dest); break;
			case 69:
				switch (cCurType)
				{
					case 'b':
						CustomRenderCopy (imgblueb, "imgblueb", &loc,
							screen, &dest); break;
					case 'f':
						CustomRenderCopy (imgfawnb, "imgfawnb", &loc,
							screen, &dest); break;
					case 's':
						CustomRenderCopy (imgsilverb, "imgsilverb", &loc,
							screen, &dest); break;
					case 'l':
						CustomRenderCopy (imglavab, "imglavab", &loc,
							screen, &dest); break;
					case 'g':
						CustomRenderCopy (imggreenb, "imggreenb", &loc,
							screen, &dest); break;
					case 'u':
						CustomRenderCopy (imgumberb, "imgumberb", &loc,
							screen, &dest); break;
					case 'm':
						CustomRenderCopy (imgmarbleb, "imgmarbleb", &loc,
							screen, &dest); break;
					case 'h':
						CustomRenderCopy (imghallwayb, "imghallwayb", &loc,
							screen, &dest); break;
					case 'j':
						CustomRenderCopy (imgjaffarb, "imgjaffarb", &loc,
							screen, &dest); break;
					case 'i':
						CustomRenderCopy (imgintrob, "imgintrob", &loc,
							screen, &dest); break;
				}
				break;
			case 70:
				CustomRenderCopy (imgtemp_0, "imgtemp_0", &loc, screen, &dest); break;
			case 71:
				CustomRenderCopy (imgtemp_1, "imgtemp_1", &loc, screen, &dest); break;
			case 72:
				CustomRenderCopy (imgsnestemp, "imgsnestemp", &loc,
					screen, &dest); break;
			case 73:
				switch (cCurType)
				{
					case 'b':
						CustomRenderCopy (imgtempb, "imgtempb", &loc,
							screen, &dest); break;
					case 'f':
						CustomRenderCopy (imgtempf, "imgtempf", &loc,
							screen, &dest); break;
					case 's':
						CustomRenderCopy (imgtemps, "imgtemps", &loc,
							screen, &dest); break;
					case 'l':
						CustomRenderCopy (imgtempl, "imgtempl", &loc,
							screen, &dest); break;
					case 'g':
						CustomRenderCopy (imgtempg, "imgtempg", &loc,
							screen, &dest); break;
					case 'u':
						CustomRenderCopy (imgtempu, "imgtempu", &loc,
							screen, &dest); break;
					case 'm':
						CustomRenderCopy (imgtempm, "imgtempm", &loc,
							screen, &dest); break;
					case 'h':
						CustomRenderCopy (imgtemph, "imgtemph", &loc,
							screen, &dest); break;
					case 'j':
						CustomRenderCopy (imgtempj, "imgtempj", &loc,
							screen, &dest); break;
					case 'i':
						CustomRenderCopy (imgtempi, "imgtempi", &loc,
							screen, &dest); break;
				}
				break;
			case 74:
				CustomRenderCopy (imgborderr, "imgborderr", &loc,
					screen, &dest); break;
			case 75:
				CustomRenderCopy (imgcolor_0, "imgcolor_0", &loc,
					screen, &dest); break;
			case 76:
				CustomRenderCopy (imgcolor_1, "imgcolor_1", &loc,
					screen, &dest); break;
			case 77:
				CustomRenderCopy (imgstooltip, "imgstooltip", &loc,
					screen, &dest); break;
			case 78: /*** animated back ***/
				CustomRenderCopy (imganimback, "imganimback", &loc,
					screen, &dest);
				snprintf (sAnimGroup, MAX_TEXT, "%i", iModifier[2]);
				DisplayTextLine (dest.x + 6, dest.y + 4, sAnimGroup, font2,
					color_wh, color_bl, 0);
				break;
			case 79: /*** red prince ***/
				CustomRenderCopy (imgredp, "imgredp", &loc, screen, &dest); break;
			case 80: /*** tooltip ***/
				CustomRenderCopy (imgtooltip, "imgtooltip", &loc,
					screen, &dest); break;
		}
	}

	/*** PoP select ***/
	if (iThing == -13)
	{
		switch (iModifier[0])
		{
			case 1:
				CustomRenderCopy (imgpop, "imgpop", &loc,
					screen, &dest); break;
			case 2:
				CustomRenderCopy (imgpop1dis, "imgpop1dis", &loc,
					screen, &dest); break;
			case 3:
				CustomRenderCopy (imgpop1off, "imgpop1off", &loc,
					screen, &dest); break;
			case 4:
				CustomRenderCopy (imgpop1on, "imgpop1on", &loc,
					screen, &dest); break;
			case 5:
				CustomRenderCopy (imgpop2dis, "imgpop2dis", &loc,
					screen, &dest); break;
			case 6:
				CustomRenderCopy (imgpop2off, "imgpop2off", &loc,
					screen, &dest); break;
			case 7:
				CustomRenderCopy (imgpop2on, "imgpop2on", &loc,
					screen, &dest); break;
			case 8:
				CustomRenderCopy (imgprprob, "imgprprob", &loc,
					screen, &dest); break;
			/*** case 9: ***/
			case 10:
				CustomRenderCopy (imgcontroller, "imgcontroller", &loc,
					screen, &dest); break;
			case 11:
				CustomRenderCopy (imgpop1snesdis, "imgpop1snesdis", &loc,
					screen, &dest); break;
			case 12:
				CustomRenderCopy (imgpop1snesoff, "imgpop1snesoff", &loc,
					screen, &dest); break;
			case 13:
				CustomRenderCopy (imgpop1sneson, "imgpop1sneson", &loc,
					screen, &dest); break;
		}
	}

	/*** PoP2 backgrounds ***/
	if (iThing == -14)
	{
		if ((iModifier[0] == 1) && (iModifier[1] == 1))
			CustomRenderCopy (backl1r1, "backl1r1", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 2))
			CustomRenderCopy (backl1r2, "backl1r2", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 3))
			CustomRenderCopy (backl1r3, "backl1r3", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 4))
			CustomRenderCopy (backl1r4, "backl1r4", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 5))
			CustomRenderCopy (backl1r5, "backl1r5", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 10))
			CustomRenderCopy (backl1r10, "backl1r10", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 11))
			CustomRenderCopy (backl1r11, "backl1r11", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 12))
			CustomRenderCopy (backl1r12, "backl1r12", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 15))
			CustomRenderCopy (backl1r15, "backl1r15", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 16))
			CustomRenderCopy (backl1r16, "backl1r16", &loc, screen, &dest);
		if ((iModifier[0] == 1) && (iModifier[1] == 19))
			CustomRenderCopy (backl1r19, "backl1r19", &loc, screen, &dest);
		if ((iModifier[0] == 2) && (iModifier[1] == 1))
			CustomRenderCopy (backl2r1, "backl2r1", &loc, screen, &dest);
		if ((iModifier[0] == 2) && (iModifier[1] == 2))
			CustomRenderCopy (backl2r2, "backl2r2", &loc, screen, &dest);
		if ((iModifier[0] == 2) && (iModifier[1] == 3))
			CustomRenderCopy (backl2r3, "backl2r3", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 1))
			CustomRenderCopy (backl14r1, "backl14r1", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 2))
			CustomRenderCopy (backl14r2, "backl14r2", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 3))
			CustomRenderCopy (backl14r3, "backl14r3", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 4))
			CustomRenderCopy (backl14r4, "backl14r4", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 5))
			CustomRenderCopy (backl14r5, "backl14r5", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 6))
			CustomRenderCopy (backl14r6, "backl14r6", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 7))
			CustomRenderCopy (backl14r7, "backl14r7", &loc, screen, &dest);
		if ((iModifier[0] == 14) && (iModifier[1] == 8))
			CustomRenderCopy (backl14r8, "backl14r8", &loc, screen, &dest);
		if ((iModifier[0] == 6) && (iModifier[1] == 27))
			CustomRenderCopy (backl6r27, "backl6r27", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 2))
			CustomRenderCopy (backl9r2, "backl9r2", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 11))
			CustomRenderCopy (backl9r11, "backl9r11", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 12))
			CustomRenderCopy (backl9r12, "backl9r12", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 13))
			CustomRenderCopy (backl9r13, "backl9r13", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 14))
			CustomRenderCopy (backl9r14, "backl9r14", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 15))
			CustomRenderCopy (backl9r15, "backl9r15", &loc, screen, &dest);
		if ((iModifier[0] == 9) && (iModifier[1] == 16))
			CustomRenderCopy (backl9r16, "backl9r16", &loc, screen, &dest);
		if ((iModifier[0] == 13) && (iModifier[1] == 4))
			CustomRenderCopy (backl13r4, "backl13r4", &loc, screen, &dest);
		if ((iModifier[0] == 8) && (iModifier[1] == 9))
			CustomRenderCopy (backl8r9, "backl8r9", &loc, screen, &dest);
	}

	/*** details ***/
	if (iThing == -15)
	{
		/*** For cracks and symbols in the ruins. ***/
		if ((iModifier[2] == -54) && (iModifier[3] == -38))
		{
			dest.x-=54;
			dest.y-=38;
		}

		/*** stalactites ***/
		if ((iModifier[0] == 0) && (iModifier[1] == 8))
			ShowDetail (stalactite8, loc, screen, dest, iLocation);
		if ((iModifier[0] == 0) && (iModifier[1] == 16))
			ShowDetail (stalactite16, loc, screen, dest, iLocation);
		if ((iModifier[0] == 0) && (iModifier[1] == 24))
			ShowDetail (stalactite24, loc, screen, dest, iLocation);
		if ((iModifier[0] == 0) && (iModifier[1] == 32))
			ShowDetail (stalactite32, loc, screen, dest, iLocation);
		if ((iModifier[0] == 0) && (iModifier[1] == 40))
			ShowDetail (stalactite40, loc, screen, dest, iLocation);
		if ((iModifier[0] == 0) && (iModifier[1] == 48))
			ShowDetail (stalactite48, loc, screen, dest, iLocation);
		if ((iModifier[0] == 0) && (iModifier[1] == 56))
			ShowDetail (stalactite56, loc, screen, dest, iLocation);

		/*** bottoms ***/
		if ((iModifier[0] == 1) && (iModifier[1] == 1))
			ShowDetail (bottom1, loc, screen, dest, iLocation);
		if ((iModifier[0] == 1) && (iModifier[1] == 2))
			ShowDetail (bottom2, loc, screen, dest, iLocation);
		if ((iModifier[0] == 1) && (iModifier[1] == 3))
			ShowDetail (bottom3, loc, screen, dest, iLocation);
		if ((iModifier[0] == 1) && (iModifier[1] == 4))
			ShowDetail (bottom4, loc, screen, dest, iLocation);
		if ((iModifier[0] == 1) && (iModifier[1] == 5))
			ShowDetail (bottom5, loc, screen, dest, iLocation);
		if ((iModifier[0] == 1) && (iModifier[1] == 6))
			ShowDetail (bottom6, loc, screen, dest, iLocation);
		if ((iModifier[0] == 1) && (iModifier[1] == 7))
			ShowDetail (bottom7, loc, screen, dest, iLocation);

		/*** cracks ***/
		if ((iModifier[0] == 2) && (iModifier[1] == 1))
			ShowDetail (crack1, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 3))
			ShowDetail (crack3, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 4))
			ShowDetail (crack4, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 5))
			ShowDetail (crack5, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 6))
			ShowDetail (crack6, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 7))
			ShowDetail (crack7, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 8))
			ShowDetail (crack8, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 9))
			ShowDetail (crack9, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 10))
			ShowDetail (crack10, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 11))
			ShowDetail (crack11, loc, screen, dest, iLocation);
		if ((iModifier[0] == 2) && (iModifier[1] == 12))
			ShowDetail (crack12, loc, screen, dest, iLocation);

		/*** symbols ***/
		if ((iModifier[0] == 3) && (iModifier[1] == 16))
			ShowDetail (symbol16, loc, screen, dest, iLocation);
		if ((iModifier[0] == 3) && (iModifier[1] == 32))
			ShowDetail (symbol32, loc, screen, dest, iLocation);
		if ((iModifier[0] == 3) && (iModifier[1] == 48))
			ShowDetail (symbol48, loc, screen, dest, iLocation);
	}

	/*** foreground elements ***/
	if (iThing == -16)
	{
		switch (iModifier[0])
		{
			case 1: /*** horse ***/
				CustomRenderCopy (imghorse, "imghorse", &loc,
					screen, &dest); break;
			case 2: /*** level 6 arrow ***/
				CustomRenderCopy (imgarrow, "imgarrow", &loc,
					screen, &dest); break;
			case 3: /*** invisible ***/
				CustomRenderCopy (imginvisible, "imginvisible", &loc,
					screen, &dest); break;
			case 4: /*** curtain left ***/
				CustomRenderCopy (imgcurtainl, "imgcurtainl", &loc,
					screen, &dest); break;
			case 5: /*** curtain right ***/
				CustomRenderCopy (imgcurtainr, "imgcurtainr", &loc,
					screen, &dest); break;
			case 6: /*** gates ***/
				CustomRenderCopy (imggates, "imggates", &loc, screen, &dest); break;
			case 7: /*** exit arrow left ***/
				CustomRenderCopy (imgexitl, "imgexitl", &loc, screen, &dest); break;
			case 8: /*** exit arrow right ***/
				CustomRenderCopy (imgexitr, "imgexitr", &loc, screen, &dest); break;
			case 9: /*** exit arrow up ***/
				CustomRenderCopy (imgexitu, "imgexitu", &loc, screen, &dest); break;
			case 10: /*** exit arrow down ***/
				CustomRenderCopy (imgexitd, "imgexitd", &loc, screen, &dest); break;
			case 11: /*** checkp arrow left ***/
				CustomRenderCopy (imgcheckpl, "imgcheckpl", &loc,
					screen, &dest); break;
			case 12: /*** checkp arrow right ***/
				CustomRenderCopy (imgcheckpr, "imgcheckpr", &loc,
					screen, &dest); break;
			case 13: /*** checkp arrow up ***/
				CustomRenderCopy (imgcheckpu, "imgcheckpu", &loc,
					screen, &dest); break;
			case 14: /*** checkp arrow down ***/
				CustomRenderCopy (imgcheckpd, "imgcheckpd", &loc,
					screen, &dest); break;
		}
	}

	/*** music note and buttons ***/
	if (iThing == -17)
	{
		switch (iModifier[0])
		{
			case 0:
				CustomRenderCopy (imgmusic_note, "imgmusic_note", &loc,
					screen, &dest); break;
			case 1:
				CustomRenderCopy (imgm_all_0, "imgm_all_0", &loc,
					screen, &dest); break;
			case 2:
				CustomRenderCopy (imgm_all_1, "imgm_all_1", &loc,
					screen, &dest); break;
			case 3:
				CustomRenderCopy (imgm_none_0, "imgm_none_0", &loc,
					screen, &dest); break;
			case 4:
				CustomRenderCopy (imgm_none_1, "imgm_none_1", &loc,
					screen, &dest); break;
			case 5:
				CustomRenderCopy (imgm_left_0, "imgm_left_0", &loc,
					screen, &dest); break;
			case 6:
				CustomRenderCopy (imgm_left_1, "imgm_left_1", &loc,
					screen, &dest); break;
			case 7:
				CustomRenderCopy (imgm_right_0, "imgm_right_0", &loc,
					screen, &dest); break;
			case 8:
				CustomRenderCopy (imgm_right_1, "imgm_right_1", &loc,
					screen, &dest); break;
			case 9:
				CustomRenderCopy (imgm_top_0, "imgm_top_0", &loc,
					screen, &dest); break;
			case 10:
				CustomRenderCopy (imgm_top_1, "imgm_top_1", &loc,
					screen, &dest); break;
			case 11:
				CustomRenderCopy (imgm_middle_0, "imgm_middle_0", &loc,
					screen, &dest); break;
			case 12:
				CustomRenderCopy (imgm_middle_1, "imgm_middle_1", &loc,
					screen, &dest); break;
			case 13:
				CustomRenderCopy (imgm_bottom_0, "imgm_bottom_0", &loc,
					screen, &dest); break;
			case 14:
				CustomRenderCopy (imgm_bottom_1, "imgm_bottom_1", &loc,
					screen, &dest); break;
			case 15:
				CustomRenderCopy (imgm_invert_0, "imgm_invert_0", &loc,
					screen, &dest); break;
			case 16:
				CustomRenderCopy (imgm_invert_1, "imgm_invert_1", &loc,
					screen, &dest); break;
		}
	}

	/*** PoP1 for SNES ***/
	if (iThing == -18)
	{
		switch (iModifier[0])
		{
			case 0:
				CustomRenderCopy (imgsbs, "imgsbs", &loc, screen, &dest);
				break;
			case 1:
				CustomRenderCopy (imgcustoms, "imgcustoms", &loc, screen, &dest);
				break;
			case 2:
				CustomRenderCopy (imgzsnes, "imgzsnes", &loc, screen, &dest);
				break;
			case 3:
				CustomRenderCopy (imgjtooltip, "imgjtooltip", &loc, screen, &dest);
				break;
		}
	}

	/*** native ***/
	if (iThing == -3)
	{
		switch (iModifier[0])
		{
			case 0:
				CustomRenderCopy (imgnativeoff, "imgnativeoff", &loc, screen, &dest);
				break;
			case 1:
				CustomRenderCopy (imgnativeon_0, "imgnativeon_0", &loc,
					screen, &dest); break;
			case 2:
				CustomRenderCopy (imgnativeon_1, "imgnativeon_1", &loc,
					screen, &dest); break;
			case 3:
				CustomRenderCopy (imgnative_f, "imgnative_f", &loc, screen, &dest);
				break;
			/*** case 4: ***/
			/*** case 5: ***/
			/*** case 6: ***/
			case 7:
				CustomRenderCopy (imgnative, "imgnative", &loc, screen, &dest);
				break;
			case 8:
				CustomRenderCopy (imgnative_bb, "imgnative_bb", &loc, screen, &dest);
				break;
			case 9:
				if (iIsCustom == 0)
					CustomRenderCopy (imgnative_bbl, "imgnative_bbl", &loc,
						screen, &dest);
				break;
			case 10:
				snprintf (sText, MAX_TEXT, "imgnative_d[%i]", iModifier[1]);
				CustomRenderCopy (imgnative_d[iModifier[1]], sText, &loc,
					screen, &dest);
				break;
			case 11:
				snprintf (sText, MAX_TEXT, "imgnative_p[%i]", iModifier[1]);
				CustomRenderCopy (imgnative_p[iModifier[1]], sText, &loc,
					screen, &dest);
				break;
		}
	}

	/*** arrows ***/
	if (iThing == -1)
	{
		switch (iModifier[0])
		{
			case 1:
				if (iDownAt == 1)
				{
					CustomRenderCopy (imgleft_1, "imgleft_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgleft_0, "imgleft_0", &loc,
						screen, &dest);
				}
				break;
			case 2:
				if (iDownAt == 2)
				{
					CustomRenderCopy (imgright_1, "imgright_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgright_0, "imgright_0", &loc,
						screen, &dest);
				}
				break;
			case 3:
				if (iDownAt == 3)
				{
					CustomRenderCopy (imgup_1, "imgup_1", &loc, screen, &dest);
				} else {
					CustomRenderCopy (imgup_0, "imgup_0", &loc, screen, &dest);
				}
				break;
			case 4:
				if (iDownAt == 4)
				{
					CustomRenderCopy (imgdown_1, "imgdown_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgdown_0, "imgdown_0", &loc,
						screen, &dest);
				}
				break;
			case 5:
				CustomRenderCopy (imgudno, "imgudno", &loc,
					screen, &dest); break;
			case 6:
				CustomRenderCopy (imglrno, "imglrno", &loc,
					screen, &dest); break;
			case 7:
				CustomRenderCopy (imgudnonfo, "imgudnonfo", &loc,
					screen, &dest); break;
		}
	}

	/*** buttons ***/
	if (iThing == -2)
	{
		switch (iModifier[0])
		{
			case 1: /*** rooms on ***/
				if (iDownAt == 5)
				{
					CustomRenderCopy (imgroomson_1, "imgroomson_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgroomson_0, "imgroomson_0", &loc,
						screen, &dest);
				}
				break;
			case 8: /*** rooms broken on ***/
				if (iDownAt == 11)
				{
					CustomRenderCopy (imgbroomson_1, "imgbroomson_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgbroomson_0, "imgbroomson_0", &loc,
						screen, &dest);
				}
				break;
			case 6: /*** rooms off ***/
				CustomRenderCopy (imgroomsoff, "imgroomsoff", &loc,
					screen, &dest); break;
			case 9: /*** rooms broken off ***/
				CustomRenderCopy (imgbroomsoff, "imgbroomsoff", &loc,
					screen, &dest); break;
			case 2: /*** events on ***/
				if (iDownAt == 6)
				{
					CustomRenderCopy (imgeventson_1, "imgeventson_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgeventson_0, "imgeventson_0", &loc,
						screen, &dest);
				}
				break;
			case 7: /*** events off ***/
				CustomRenderCopy (imgeventsoff, "imgeventsoff", &loc,
					screen, &dest); break;
			case 3: /*** save on ***/
				if (iDownAt == 7)
				{
					CustomRenderCopy (imgsaveon_1, "imgsaveon_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgsaveon_0, "imgsaveon_0", &loc,
						screen, &dest);
				}
				break;
			case 4: /*** quit ***/
				if (iDownAt == 8)
				{
					CustomRenderCopy (imgquit_1, "imgquit_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgquit_0, "imgquit_0", &loc,
						screen, &dest);
				}
				break;
			case 5: /*** save off ***/
				CustomRenderCopy (imgsaveoff, "imgsaveoff", &loc,
					screen, &dest); break;
			case 10: /*** save off perm ***/
				CustomRenderCopy (imgsoffp, "imgsoffp", &loc, screen, &dest); break;
		}
	}

	/*** previous and next ***/
	if (iThing == -5)
	{
		switch (iModifier[0])
		{
			case 1:
				if (iDownAt == 9)
				{
					CustomRenderCopy (imgprevon_1, "imgprevon_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgprevon_0, "imgprevon_0", &loc,
						screen, &dest);
				}
				break;
			case 2:
				if (iDownAt == 10)
				{
					CustomRenderCopy (imgnexton_1, "imgnexton_1", &loc,
						screen, &dest);
				} else {
					CustomRenderCopy (imgnexton_0, "imgnexton_0", &loc,
						screen, &dest);
				}
				break;
			case 3:
				CustomRenderCopy (imgbar, "imgbar", &loc,
					screen, &dest); break;
			case 4:
				CustomRenderCopy (imgprevoff, "imgprevoff", &loc,
					screen, &dest); break;
			case 5:
				CustomRenderCopy (imgnextoff, "imgnextoff", &loc,
					screen, &dest); break;
			case 10:
				CustomRenderCopy (extras_0, "extras_0", &loc,
					screen, &dest); break;
			case 11:
				CustomRenderCopy (extras_1, "extras_1", &loc,
					screen, &dest); break;
			case 12:
				CustomRenderCopy (extras_2, "extras_2", &loc,
					screen, &dest); break;
			case 13:
				CustomRenderCopy (extras_3, "extras_3", &loc,
					screen, &dest); break;
			case 14:
				CustomRenderCopy (extras_4, "extras_4", &loc,
					screen, &dest); break;
			case 15:
				CustomRenderCopy (extras_5, "extras_5", &loc,
					screen, &dest); break;
			case 16:
				CustomRenderCopy (extras_6, "extras_6", &loc,
					screen, &dest); break;
			case 17:
				CustomRenderCopy (extras_7, "extras_7", &loc,
					screen, &dest); break;
			case 18:
				CustomRenderCopy (extras_8, "extras_8", &loc,
					screen, &dest); break;
			case 19:
				CustomRenderCopy (extras_9, "extras_9", &loc,
					screen, &dest); break;
			case 20:
				CustomRenderCopy (extras_10, "extras_10", &loc,
					screen, &dest); break;
			case 21:
				CustomRenderCopy (imgl10warn, "imgl10warn", &loc,
					screen, &dest); break;
			case 22:
				CustomRenderCopy (imgl21warn, "imgl21warn", &loc,
					screen, &dest); break;
		}
	}

	/*** positions ***/
	if (iThing >= 0)
	{
		iPosShown = 0;

		if (iEditPoP == 1)
		{
			iTileNr = GetTileNr (iThing, iModifier[0]);
			switch (iTileNr)
			{
				/*** first row ***/
				case 1:
					ShowPos (loc, dest, iLocation, imgd0_0, imgp0_0, ""); break;
				case 2:
					ShowPos (loc, dest, iLocation, imgd0_1, imgp0_1, ""); break;
				case 3:
					ShowPos (loc, dest, iLocation, imgd0_2, imgp0_2, ""); break;
				case 4:
					ShowPos (loc, dest, iLocation, imgd0_3, imgp0_3, ""); break;
				case 5:
					ShowPos (loc, dest, iLocation, imgd0_255, imgp0_255, ""); break;
				case 6:
					ShowPos (loc, dest, iLocation, imgd1_0, imgp1_0, ""); break;
				case 7:
					ShowPos (loc, dest, iLocation, imgd1_1, imgp1_1, ""); break;
				case 8:
					ShowPos (loc, dest, iLocation, imgd1_2, imgp1_2, ""); break;
				case 9:
					ShowPos (loc, dest, iLocation, imgd1_3, imgp1_3, ""); break;
				case 10:
					ShowPos (loc, dest, iLocation, imgd1_255, imgp1_255, ""); break;
				case 11:
					ShowPos (loc, dest, iLocation, imgd2_0, imgp2_0, ""); break;
				case 12:
					ShowPos (loc, dest, iLocation, imgd2_1, imgp2_1, ""); break;
				case 13:
					ShowPos (loc, dest, iLocation, imgd2_2, imgp2_2, ""); break;

				/*** second row ***/
				case 14:
					ShowPos (loc, dest, iLocation, imgd2_3, imgp2_3, ""); break;
				case 15:
					ShowPos (loc, dest, iLocation, imgd2_4, imgp2_4, ""); break;
				case 16:
					ShowPos (loc, dest, iLocation, imgd2_5, imgp2_5, ""); break;
				case 17:
					ShowPos (loc, dest, iLocation, imgd2_6, imgp2_6, ""); break;
				case 18:
					ShowPos (loc, dest, iLocation, imgd2_7, imgp2_7, ""); break;
				case 19:
					ShowPos (loc, dest, iLocation, imgd2_8, imgp2_8, ""); break;
				case 20:
					ShowPos (loc, dest, iLocation, imgd2_9, imgp2_9, ""); break;
				case 21:
					ShowPos (loc, dest, iLocation, imgd3_0, imgp3_0, ""); break;
				case 22:
					ShowPos (loc, dest, iLocation, imgd4_0, imgp4_0, ""); break;
				case 23:
					ShowPos (loc, dest, iLocation, imgd4_1, imgp4_1, ""); break;
				case 24:
					ShowPos (loc, dest, iLocation, imgd5_0, imgp5_0, ""); break;
				case 25: /*** drop button ***/
					snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
					ShowPos (loc, dest, iLocation, imgd6, imgp6, sText);
					break;
				case 26:
					ShowPos (loc, dest, iLocation, imgd7_0, imgp7_0, ""); break;

				/*** third row ***/
				case 27:
					ShowPos (loc, dest, iLocation, imgd7_1, imgp7_1, ""); break;
				case 28:
					ShowPos (loc, dest, iLocation, imgd7_2, imgp7_2, ""); break;
				case 29:
					ShowPos (loc, dest, iLocation, imgd7_3, imgp7_3, ""); break;
				case 30:
					ShowPos (loc, dest, iLocation, imgd8_0, imgp8_0, ""); break;
				case 31:
					ShowPos (loc, dest, iLocation, imgd9_0, imgp9_0, ""); break;
				case 32:
					ShowPos (loc, dest, iLocation, imgd10_0, imgp10_0, ""); break;
				case 33:
					ShowPos (loc, dest, iLocation, imgd10_1, imgp10_1, ""); break;
				case 34:
					ShowPos (loc, dest, iLocation, imgd10_2, imgp10_2, ""); break;
				case 35:
					ShowPos (loc, dest, iLocation, imgd10_3, imgp10_3, ""); break;
				case 36:
					ShowPos (loc, dest, iLocation, imgd10_4, imgp10_4, ""); break;
				case 37:
					ShowPos (loc, dest, iLocation, imgd10_5, imgp10_5, ""); break;
				case 38:
					ShowPos (loc, dest, iLocation, imgd10_6, imgp10_6, ""); break;
				case 39:
					ShowPos (loc, dest, iLocation, imgd11_0, imgp11_0, ""); break;

				/*** fourth row ***/
				case 40:
					ShowPos (loc, dest, iLocation, imgd12_0, imgp12_0, ""); break;
				case 41:
					ShowPos (loc, dest, iLocation, imgd12_1, imgp12_1, ""); break;
				case 42:
					ShowPos (loc, dest, iLocation, imgd12_2, imgp12_2, ""); break;
				case 43:
					ShowPos (loc, dest, iLocation, imgd12_3, imgp12_3, ""); break;
				case 44:
					ShowPos (loc, dest, iLocation, imgd12_4, imgp12_4, ""); break;
				case 45:
					ShowPos (loc, dest, iLocation, imgd12_5, imgp12_5, ""); break;
				case 46:
					ShowPos (loc, dest, iLocation, imgd12_6, imgp12_6, ""); break;
				case 47:
					ShowPos (loc, dest, iLocation, imgd12_3, imgp12_7, ""); break;
				case 48:
					ShowPos (loc, dest, iLocation, imgd13_0, imgp13_0, ""); break;
				case 49:
					ShowPos (loc, dest, iLocation, imgd14_0, imgp14_0, ""); break;
				case 50: /*** raise button ***/
					snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
					ShowPos (loc, dest, iLocation, imgd15, imgp15, sText);
					break;
				case 51:
					ShowPos (loc, dest, iLocation, imgd16_0, imgp16_0, ""); break;
				case 52:
					ShowPos (loc, dest, iLocation, imgd17_0, imgp17_0, ""); break;

				/*** fifth row ***/
				case 53: /*** chomper ***/
					if (iNoAnim == 0)
					{
						switch (iChomperFrameDP)
						{
							case 10: iUseSprite = 1; break;
							case 11:
								iUseSprite = 2;
								if (iChomped == 0)
								{
									if ((iNoChomp != 1) && (iLocation >= 1))
									{
										PlaySound ("wav/chomper.wav");
										iChomped = 1;
									}
								}
								break;
							case 12: iUseSprite = 3; iChomped = 0; break;
							case 13: iUseSprite = 4; break;
							default: iUseSprite = 0; break; /*** 1-9 ***/
						}
						loc.x = iUseSprite * 120;
						if (cCurType == 'd')
						{
							CustomRenderCopy (spritechomperd, "spritechomperd", &loc,
								screen, &dest);
						} else {
							CustomRenderCopy (spritechomperp, "spritechomperp", &loc,
								screen, &dest);
						}
						if (iSelected == iLocation)
						{
							if (cCurType == 'd')
							{
								CustomRenderCopy (spritechomperdsel, "spritechomperdsel", &loc,
									screen, &dest);
							} else {
								CustomRenderCopy (spritechomperpsel, "spritechomperpsel", &loc,
									screen, &dest);
							}
						}
						iPosShown = 1;
					} else {
						ShowPos (loc, dest, iLocation, imgd18_0, imgp18_0, "");
					}
					break;
				case 54:
					ShowPos (loc, dest, iLocation, imgd18_1, imgp18_1, ""); break;
				case 55:
					ShowPos (loc, dest, iLocation, imgd18_2, imgp18_2, ""); break;
				case 56:
					ShowPos (loc, dest, iLocation, imgd18_3, imgp18_3, ""); break;
				case 57:
					ShowPos (loc, dest, iLocation, imgd18_4, imgp18_4, ""); break;
				case 58:
					ShowPos (loc, dest, iLocation, imgd18_5, imgp18_5, ""); break;
				case 59:
					if (iNoAnim == 0)
					{
						loc.x = (iFlameFrameDP - 1) * 120;
						if (cCurType == 'd')
						{
							CustomRenderCopy (spriteflamed1, "spriteflamed1", &loc,
								screen, &dest);
						} else {
							CustomRenderCopy (spriteflamep1, "spriteflamep1", &loc,
								screen, &dest);
						}
						if (iSelected == iLocation)
						{
							loc.x = iFromImageX * iScale;
							if (cCurType == 'd')
							{
								CustomRenderCopy (imgd19_0[2], "imgd19_0[2]", &loc,
									screen, &dest);
							} else {
								CustomRenderCopy (imgp19_0[2], "imgp19_0[2]", &loc,
									screen, &dest);
							}
						}
						iPosShown = 1;
					} else {
						ShowPos (loc, dest, iLocation, imgd19_0, imgp19_0, "");
					}
					break;
				case 60:
					ShowPos (loc, dest, iLocation, imgd20_0, imgp20_0, ""); break;
				case 61:
					ShowPos (loc, dest, iLocation, imgd20_1, imgp20_1, ""); break;
				case 62:
					ShowPos (loc, dest, iLocation, imgd21_0, imgp21_0, ""); break;
				case 63:
					if (iNoAnim == 0)
					{
						switch (iSwordFrameDP)
						{
							case 48: iUseSprite = 1; break;
							default: iUseSprite = 0; break; /*** 1-47 ***/
						}
						loc.x = iUseSprite * 120;
						if (cCurType == 'd')
						{
							CustomRenderCopy (spriteswordd, "spriteswordd", &loc,
								screen, &dest);
						} else {
							CustomRenderCopy (spriteswordp, "spriteswordp", &loc,
								screen, &dest);
						}
						if (iSelected == iLocation)
						{
							if (cCurType == 'd')
							{
								CustomRenderCopy (spritesworddsel, "spritesworddsel", &loc,
									screen, &dest);
							} else {
								CustomRenderCopy (spriteswordpsel, "spriteswordpsel", &loc,
									screen, &dest);
							}
						}
						iPosShown = 1;
					} else {
						ShowPos (loc, dest, iLocation, imgd22_0, imgp22_0, "");
					}
					break;
				case 64:
					ShowPos (loc, dest, iLocation, imgd23_0, imgp23_0, ""); break;
				case 65:
					ShowPos (loc, dest, iLocation, imgd24_0, imgp24_0, ""); break;

				/*** sixth row ***/
				case 66:
					ShowPos (loc, dest, iLocation, imgd25_0, imgp25_0, ""); break;
				case 67:
					/* The game changes tapestries when the lattice top is to the left
					 * of them (to SDLPoP's res206.png). This editor, instead, visually
					 * modifies the lattice top. This is easier (multiple tapestry
					 * tiles vs. single lattice top tile).
					 */
					if ((iThingA[iCurRoom][iLocation] == 12) && /*** NOT iLoc. + 1 ***/
						(((iLocation >= 1) && (iLocation <= 9)) ||
						((iLocation >= 11) && (iLocation <= 19)) ||
						((iLocation >= 21) && (iLocation <= 29))))
					{
						ShowPos (loc, dest, iLocation, imgd26_0, imgp26_0_wl, "");
					} else {
						ShowPos (loc, dest, iLocation, imgd26_0, imgp26_0, "");
					}
					break;
				case 68:
					ShowPos (loc, dest, iLocation, imgd27_0, imgp27_0, ""); break;
				case 69:
					ShowPos (loc, dest, iLocation, imgd28_0, imgp28_0, ""); break;
				case 70:
					ShowPos (loc, dest, iLocation, imgd29_0, imgp29_0, ""); break;
				case 71:
					if (iNoAnim == 0)
					{
						loc.x = (iFlameFrameDP - 1) * 120;
						if (cCurType == 'd')
						{
							CustomRenderCopy (spriteflamed2, "spriteflamed2", &loc,
								screen, &dest);
						} else {
							CustomRenderCopy (spriteflamep2, "spriteflamep2", &loc,
								screen, &dest);
						}
						if (iSelected == iLocation)
						{
							loc.x = iFromImageX * iScale;
							if (cCurType == 'd')
							{
								CustomRenderCopy (imgd30_0[2], "imgd30_0[2]", &loc,
									screen, &dest);
							} else {
								CustomRenderCopy (imgp30_0[2], "imgp30_0[2]", &loc,
									screen, &dest);
							}
						}
						iPosShown = 1;
					} else {
						ShowPos (loc, dest, iLocation, imgd30_0, imgp30_0, "");
					}
					break;
				case 72:
					ShowPos (loc, dest, iLocation, imgd43_0, imgp43_0, ""); break;

				/*** native, tab 01/12 ***/
				case 10101:
					ShowPos (loc, dest, iLocation, imgd0_12, imgp0_12, "SDLPoP"); break;
				case 10102:
					ShowPos (loc, dest, iLocation, imgd0_4, imgp0_4, "SDLPoP"); break;
				case 10103:
					ShowPos (loc, dest, iLocation, imgd0_13, imgp0_13, "SDLPoP"); break;
				case 10104:
					ShowPos (loc, dest, iLocation, imgd0_5, imgp0_5, "SDLPoP"); break;
				case 10105:
					ShowPos (loc, dest, iLocation, imgd1_6, imgp1_6, "SDLPoP"); break;
				case 10106:
					ShowPos (loc, dest, iLocation, imgd1_14, imgp1_14, "SDLPoP"); break;
				case 10107:
					ShowPos (loc, dest, iLocation, imgd1_13, imgp1_13, "SDLPoP"); break;
				case 10108:
					ShowPos (loc, dest, iLocation, imgd1_5, imgp1_5, "SDLPoP"); break;
				case 10109:
					ShowPos (loc, dest, iLocation, imgd20_6, imgp20_6, "SDLPoP"); break;
				case 10110:
					ShowPos (loc, dest, iLocation, imgd20_14, imgp20_14, "SDLPoP"); break;
				case 10111:
					ShowPos (loc, dest, iLocation, imgd20_12, imgp20_12, "SDLPoP"); break;
				case 10112:
					ShowPos (loc, dest, iLocation, imgd20_4, imgp20_4, "SDLPoP"); break;
				/***/
				case 10141:
					ShowPos (loc, dest, iLocation, imgd0_50, imgp0_50, "SDLPoP"); break;
				case 10142:
					ShowPos (loc, dest, iLocation, imgd0_51, imgp0_51, "SDLPoP"); break;
				case 10143:
					ShowPos (loc, dest, iLocation, imgd0_52, imgp0_52, "SDLPoP"); break;
				case 10144:
					ShowPos (loc, dest, iLocation, imgd0_53, imgp0_53, "SDLPoP"); break;
				case 10145:
					ShowPos (loc, dest, iLocation, imgd1_50, imgp1_50, "SDLPoP"); break;
				case 10146:
					ShowPos (loc, dest, iLocation, imgd1_51, imgp1_51, "SDLPoP"); break;
				case 10147:
					ShowPos (loc, dest, iLocation, imgd1_52, imgp1_52, "SDLPoP"); break;
				case 10148:
					ShowPos (loc, dest, iLocation, imgd1_53, imgp1_53, "SDLPoP"); break;

				/*** native, tab 02/12 ***/
				case 10201:
					if (iNoAnim == 0)
					{
						loc.x = (iFlameFrameDP - 1) * 120;
						if (cCurType == 'd')
						{
							CustomRenderCopy (spriteflamed3, "spriteflamed3", &loc,
								screen, &dest);
						} else {
							CustomRenderCopy (spriteflamep3, "spriteflamep3", &loc,
								screen, &dest);
						}
						ShowImageBasic (imgnative_s, dest.x + 22, dest.y + 32,
							"imgnative_s", ascreen, iScale, 1);
						ShowImageBasic (six_bit_rgb[(iModifier[0] & 0x3F)], dest.x + 90,
							dest.y + 48, "six_bit_rgb[...]", ascreen, iScale, 1);
						if (iSelected == iLocation)
						{
							loc.x = iFromImageX * iScale;
							if (cCurType == 'd')
							{
								CustomRenderCopy (imgd19[2], "imgd19[2]", &loc,
									screen, &dest);
							} else {
								CustomRenderCopy (imgp19[2], "imgp19[2]", &loc,
									screen, &dest);
							}
						}
						iPosShown = 1;
					} else {
						ShowPos (loc, dest, iLocation, imgd19, imgp19, "SDLPoP");
						ShowImageBasic (six_bit_rgb[(iModifier[0] & 0x3F)], dest.x + 90,
							dest.y + 48, "six_bit_rgb[...]", ascreen, iScale, 1);
					}
					break;
				case 10202:
					if (iNoAnim == 0)
					{
						loc.x = (iFlameFrameDP - 1) * 120;
						if (cCurType == 'd')
						{
							CustomRenderCopy (spriteflamed4, "spriteflamed4", &loc,
								screen, &dest);
						} else {
							CustomRenderCopy (spriteflamep4, "spriteflamep4", &loc,
								screen, &dest);
						}
						ShowImageBasic (imgnative_s, dest.x + 22, dest.y + 32,
							"imgnative_s", ascreen, iScale, 1);
						ShowImageBasic (six_bit_rgb[(iModifier[0] & 0x3F)], dest.x + 90,
							dest.y + 48, "six_bit_rgb[...]", ascreen, iScale, 1);
						if (iSelected == iLocation)
						{
							loc.x = iFromImageX * iScale;
							if (cCurType == 'd')
							{
								CustomRenderCopy (imgd30[2], "imgd30[2]", &loc,
									screen, &dest);
							} else {
								CustomRenderCopy (imgp30[2], "imgp30[2]", &loc,
									screen, &dest);
							}
						}
						iPosShown = 1;
					} else {
						ShowPos (loc, dest, iLocation, imgd30, imgp30, "SDLPoP");
						ShowImageBasic (six_bit_rgb[(iModifier[0] & 0x3F)], dest.x + 90,
							dest.y + 48, "six_bit_rgb[...]", ascreen, iScale, 1);
					}
					break;

				/*** native, tab 03/12 ***/
				case 10301:
					ShowPos (loc, dest, iLocation, imgd23, imgp23, "SDLPoP");
					snprintf (sText, MAX_TEXT, "T:%i", iModifier[0]);
					DisplayTextLine (dest.x + 7, dest.y + 145 - FONT_SIZE_11,
						sText, font2, color_bl, color_wh, 0);
					break;
				case 10302:
					ShowPos (loc, dest, iLocation, imgd24, imgp24, "SDLPoP"); break;

				/*** native, tab 12/12 ***/
				case 11201:
					ShowPos (loc, dest, iLocation, imgd1_4, imgp1_4, "Puny Prince");
					break;
				case 11202:
					ShowPos (loc, dest, iLocation, imgd1_7, imgp1_7, "Puny Prince");
					break;
				case 11203:
					ShowPos (loc, dest, iLocation, imgd1_8, imgp1_8, "Puny Prince");
					break;
				case 11204:
					ShowPos (loc, dest, iLocation, imgd1_9, imgp1_9, "Puny Prince");
					break;
				case 11205:
					ShowPos (loc, dest, iLocation, imgd31_0, imgp31_0, "Puny Prince");
					break;
			}
		}

		if (iEditPoP == 2)
		{
			switch (cCurType)
			{
				case 'o':
					if (iThing == 0)
						ShowPosPoP2 (loc, dest, iLocation, imgo0, "");
					if (iThing == 1)
						ShowPosPoP2 (loc, dest, iLocation, imgo1, "");
					if (iThing == 2)
						ShowPosPoP2 (loc, dest, iLocation, imgo2, "");
					if (iThing == 3)
						ShowPosPoP2 (loc, dest, iLocation, imgo3, "");
					if (iThing == 4)
					{
						snprintf (sText, MAX_TEXT, "%i%%", ModAsPercent (iModifier[0], 4));
						ShowPosPoP2 (loc, dest, iLocation, imgo4, sText);
					}
					if (iThing == 5) /*** raise button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgo5, sText);
					}
					if (iThing == 6) /*** drop button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgo6, sText);
					}
					if ((iThing == 7) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgo7_0, "");
					if ((iThing == 7) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgo7_1, "");
					if ((iThing == 7) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgo7_2, "");
					if ((iThing == 7) && (iModifier[0] == 3))
						ShowPosPoP2 (loc, dest, iLocation, imgo7_3, "");
					if (iThing == 8)
						ShowPosPoP2 (loc, dest, iLocation, imgo8, "");
					if (iThing == 9)
						ShowPosPoP2 (loc, dest, iLocation, imgo9, "");
					if ((iThing == 10) && (iModifier[0] >= 0) && (iModifier[0] <= 31))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_0, "");
					if ((iThing == 10) && (iModifier[0] >= 32) && (iModifier[0] <= 63))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_32, "");
					if ((iThing == 10) && (iModifier[0] >= 64) && (iModifier[0] <= 95))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_64, "");
					if ((iThing == 10) && (iModifier[0] >= 96) && (iModifier[0] <= 127))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_96, "");
					if ((iThing == 10) && (iModifier[0] >= 128) && (iModifier[0] <= 159))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_128, "");
					if ((iThing == 10) && (iModifier[0] >= 160) && (iModifier[0] <= 191))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_160, "");
					if ((iThing == 10) && (iModifier[0] >= 192) && (iModifier[0] <= 223))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_192, "");
					if ((iThing == 10) && (iModifier[0] >= 224) && (iModifier[0] <= 255))
						ShowPosPoP2 (loc, dest, iLocation, imgo10_224, "");
					if (iThing == 11)
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							snprintf (sText, MAX_TEXT, "J:%i", ModAsJumps (iModifier[0]));
						} else {
							snprintf (sText, MAX_TEXT, "J:%i|F:%i",
								ModAsJumps (iModifier[0]), ModAsFrame (iModifier[0]));
						}
						ShowPosPoP2 (loc, dest, iLocation, imgo11, sText);
					}
					if (iThing == 12)
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgo12, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgo12, sText);
						}
					}
					if (iThing == 13)
						ShowPosPoP2 (loc, dest, iLocation, imgo13, "");
					if (iThing == 14)
						ShowPosPoP2 (loc, dest, iLocation, imgo14, "");
					if (iThing == 15)
						ShowPosPoP2 (loc, dest, iLocation, imgo15, "");
					if (iThing == 16)
						ShowPosPoP2 (loc, dest, iLocation, imgo16, "");
					if (iThing == 17)
					{
						snprintf (sText, MAX_TEXT, "%i%%",
							ModAsPercent (iModifier[0], 17));
						ShowPosPoP2 (loc, dest, iLocation, imgo17, sText);
					}
					if (iThing == 18)
						ShowPosPoP2 (loc, dest, iLocation, imgo18, "");
					if (iThing == 19)
						ShowPosPoP2 (loc, dest, iLocation, imgo19, "");
					if (iThing == 20)
						ShowPosPoP2 (loc, dest, iLocation, imgo20, "");
					if (iThing == 21)
						ShowPosPoP2 (loc, dest, iLocation, imgo21, "");
					if ((iThing == 22) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgo22_0, "");
					if ((iThing == 22) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgo22_1, "");
					if (iThing == 23)
						ShowPosPoP2 (loc, dest, iLocation, imgo23, "");
					if (iThing == 24)
						ShowPosPoP2 (loc, dest, iLocation, imgo24, "");
					if (iThing == 25)
						ShowPosPoP2 (loc, dest, iLocation, imgo25, "");
					if (iThing == 26)
						ShowPosPoP2 (loc, dest, iLocation, imgo26, "");
					if (iThing == 27)
						ShowPosPoP2 (loc, dest, iLocation, imgo27, "");
					if (iThing == 28)
						ShowPosPoP2 (loc, dest, iLocation, imgo28, "");
					if (iThing == 29)
						ShowPosPoP2 (loc, dest, iLocation, imgo29, "");
					if (iThing == 30)
						ShowPosPoP2 (loc, dest, iLocation, imgo30, "");
					if (iThing == 31)
						ShowPosPoP2 (loc, dest, iLocation, imgo31, "");
					if (iThing == 32)
						ShowPosPoP2 (loc, dest, iLocation, imgo32, "");
					if (iThing == 33)
						ShowPosPoP2 (loc, dest, iLocation, imgo33, "");
					if (iThing == 34) /*** raise drop ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgo34, sText);
					}
					if (iThing == 35)
						ShowPosPoP2 (loc, dest, iLocation, imgo35, "");
					if (iThing == 36)
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgo36, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgo36, sText);
						}
					}
					if (iThing == 37)
						ShowPosPoP2 (loc, dest, iLocation, imgo37, "");
					if (iThing == 38)
						ShowPosPoP2 (loc, dest, iLocation, imgo38, "");
					if (iThing == 39)
						ShowPosPoP2 (loc, dest, iLocation, imgo39, "");
					if (iThing == 40)
						ShowPosPoP2 (loc, dest, iLocation, imgo40, "");
					if (iThing == 41)
						ShowPosPoP2 (loc, dest, iLocation, imgo41, "");
					if (iThing == 43)
						ShowPosPoP2 (loc, dest, iLocation, imgo43, "");
					if (iThing == 44)
						ShowPosPoP2 (loc, dest, iLocation, imgo44, "");
					break;
				case 'c':
					if ((iThing == 0) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc0_0, "");
					if ((iThing == 0) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgc0_1, "");
					if ((iThing == 0) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgc0_2, "");
					if ((iThing == 0) && (iModifier[0] == 3))
						ShowPosPoP2 (loc, dest, iLocation, imgc0_3, "");
					if ((iThing == 0) && (iModifier[0] == 4))
						ShowPosPoP2 (loc, dest, iLocation, imgc0_4, "");
					if ((iThing == 1) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc1_0, "");
					if ((iThing == 1) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgc1_1, "");
					if ((iThing == 1) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgc1_2, "");
					if ((iThing == 2) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc2_0, "");
					if ((iThing == 2) && (iModifier[0] == 5))
						ShowPosPoP2 (loc, dest, iLocation, imgc2_5, "");
					if (iThing == 3)
						ShowPosPoP2 (loc, dest, iLocation, imgc3, "");
					if ((iThing == 4) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc4_0, "");
					if ((iThing == 4) && (iModifier[0] != 0) && (iModifier[0] != 200))
					{
						snprintf (sText, MAX_TEXT, "%i%%", ModAsPercent (iModifier[0], 4));
						ShowPosPoP2 (loc, dest, iLocation, imgc4_100, sText);
					}
					if ((iThing == 4) && (iModifier[0] == 200))
						ShowPosPoP2 (loc, dest, iLocation, imgc4_200, "");
					if ((iThing == 8) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc8_0, "");
					if ((iThing == 8) && ((iModifier[0] == 1) || (iModifier[0] == 5)))
						ShowPosPoP2 (loc, dest, iLocation, imgc8_1, "");
					if ((iThing == 8) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgc8_2, "");
					if (iThing == 9)
						ShowPosPoP2 (loc, dest, iLocation, imgc9, "");
					if ((iThing == 10) && (iModifier[0] >= 0) && (iModifier[0] <= 31))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_0, "");
					if ((iThing == 10) && (iModifier[0] >= 32) && (iModifier[0] <= 63))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_32, "");
					if ((iThing == 10) && (iModifier[0] >= 64) && (iModifier[0] <= 95))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_64, "");
					if ((iThing == 10) && (iModifier[0] >= 96) && (iModifier[0] <= 127))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_96, "");
					if ((iThing == 10) && (iModifier[0] >= 128) && (iModifier[0] <= 159))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_128, "");
					if ((iThing == 10) && (iModifier[0] >= 160) && (iModifier[0] <= 191))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_160, "");
					if ((iThing == 10) && (iModifier[0] >= 192) && (iModifier[0] <= 223))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_192, "");
					if ((iThing == 10) && (iModifier[0] >= 224) && (iModifier[0] <= 255))
						ShowPosPoP2 (loc, dest, iLocation, imgc10_224, "");
					if ((iThing == 11) && (iModifier[0] >= 0) && (iModifier[0] <= 127))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							snprintf (sText, MAX_TEXT, "J:%i", ModAsJumps (iModifier[0]));
						} else {
							snprintf (sText, MAX_TEXT, "J:%i|F:%i",
								ModAsJumps (iModifier[0]), ModAsFrame (iModifier[0]));
						}
						ShowPosPoP2 (loc, dest, iLocation, imgc11_0, sText);
					}
					if ((iThing == 11) && (iModifier[0] >= 128) && (iModifier[0] <= 255))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							snprintf (sText, MAX_TEXT, "J:%i", ModAsJumps (iModifier[0]));
						} else {
							snprintf (sText, MAX_TEXT, "J:%i|F:%i",
								ModAsJumps (iModifier[0]), ModAsFrame (iModifier[0]));
						}
						ShowPosPoP2 (loc, dest, iLocation, imgc11_128, sText);
					}
					if ((iThing == 14) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc14_0, "");
					if ((iThing == 14) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgc14_1, "");
					if ((iThing == 14) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgc14_2, "");
					if (iThing == 16)
						ShowPosPoP2 (loc, dest, iLocation, imgc16, "");
					if ((iThing == 17) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc17_0, "");
					if ((iThing == 17) && (iModifier[0] != 0) && (iModifier[0] != 42))
					{
						snprintf (sText, MAX_TEXT, "%i%%",
							ModAsPercent (iModifier[0], 17));
						ShowPosPoP2 (loc, dest, iLocation, imgc17_21, sText);
					}
					if ((iThing == 17) && (iModifier[0] == 42))
						ShowPosPoP2 (loc, dest, iLocation, imgc17_42, "");
					if (iThing == 18)
						ShowPosPoP2 (loc, dest, iLocation, imgc18, "");
					if (iThing == 19)
					{
						if (iNoAnim == 0)
						{
							loc.x = (iFlameFrameC - 1) * 116;
							CustomRenderCopy (spriteflamec1, "spriteflamec1", &loc,
								screen, &dest);
							if (iSelected == iLocation)
							{
								loc.x = iFromImageX * iScale;
								CustomRenderCopy (imgc19[2], "imgc19[2]", &loc,
									screen, &dest);
							}
							iPosShown = 1;
						} else {
							ShowPosPoP2 (loc, dest, iLocation, imgc19, "");
						}
					}
					if ((iThing == 20) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_0, "");
					if ((iThing == 20) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_1, "");
					if ((iThing == 20) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_2, "");
					if ((iThing == 20) && (iModifier[0] == 3))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_3, "");
					if ((iThing == 20) && (iModifier[0] == 4))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_4, "");
					if ((iThing == 20) && (iModifier[0] == 5))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_5, "");
					if ((iThing == 20) && (iModifier[0] == 6))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_6, "");
					if ((iThing == 20) && (iModifier[0] == 7))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_7, "");
					if ((iThing == 20) && (iModifier[0] == 8))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_8, "");
					if ((iThing == 20) && (iModifier[0] == 9))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_9, "");
					if ((iThing == 20) && (iModifier[0] == 10))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_10, "");
					if ((iThing == 20) && (iModifier[0] == 128))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_128, "");
					if ((iThing == 20) && (iModifier[0] == 129))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_129, "");
					if ((iThing == 20) && (iModifier[0] == 130))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_130, "");
					if ((iThing == 20) && (iModifier[0] == 131))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_131, "");
					if ((iThing == 20) && (iModifier[0] == 132))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_132, "");
					if ((iThing == 20) && (iModifier[0] == 133))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_133, "");
					if ((iThing == 20) && (iModifier[0] == 134))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_134, "");
					if ((iThing == 20) && (iModifier[0] == 135))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_135, "");
					if ((iThing == 20) && (iModifier[0] == 136))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_136, "");
					if ((iThing == 20) && (iModifier[0] == 137))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_137, "");
					if ((iThing == 20) && (iModifier[0] == 138))
						ShowPosPoP2 (loc, dest, iLocation, imgc20_138, "");
					if (iThing == 23)
						ShowPosPoP2 (loc, dest, iLocation, imgc23, "");
					if (iThing == 24)
						ShowPosPoP2 (loc, dest, iLocation, imgc24, "");
					if (iThing == 28)
						ShowPosPoP2 (loc, dest, iLocation, imgc28, "");
					if (iThing == 32)
					{
						if (iNoAnim == 0)
						{
							loc.x = (iFlameFrameC - 1) * 116;
							CustomRenderCopy (spriteflamec2, "spriteflamec2", &loc,
								screen, &dest);
							if (iSelected == iLocation)
							{
								loc.x = iFromImageX * iScale;
								CustomRenderCopy (imgc32[2], "imgc32[2]", &loc,
									screen, &dest);
							}
							iPosShown = 1;
						} else {
							ShowPosPoP2 (loc, dest, iLocation, imgc32, "");
						}
					}
					if (iThing == 33)
						ShowPosPoP2 (loc, dest, iLocation, imgc33, "");
					if ((iThing == 34) && (iModifier[1] % 16 >= 0) &&
						(iModifier[1] % 16 <= 7)) /*** raise drop (reg) ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgc34_E_0, sText);
					}
					if ((iThing == 34) && (iModifier[1] % 16 >= 8) &&
						(iModifier[1] % 16 <= 15)) /*** raise drop (down) ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgc34_E_8, sText);
					}
					if (iThing == 35)
						ShowPosPoP2 (loc, dest, iLocation, imgc35, "");
					if (iThing == 36)
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgc36, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgc36, sText);
						}
					}
					if (iThing == 44)
						ShowPosPoP2 (loc, dest, iLocation, imgc44, "");

					/*** stalactites ***/
					if ((iThing == 0) || (iThing == 1) || (iThing == 3) ||
						(iThing == 4) || (iThing == 8) || (iThing == 9) ||
						(iThing == 10) || (iThing == 16) || (iThing == 17) ||
						(iThing == 19) || (iThing == 23) || (iThing == 24) ||
						(iThing == 32) || (iThing == 33) || (iThing == 35) ||
						(iThing == 36))
					{
						if ((iModifier[1] >= 8) && (iModifier[1] <= 15))
						{
							ShowImage (-15, (int[]){0, 8, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
						if ((iModifier[1] >= 16) && (iModifier[1] <= 23))
						{
							ShowImage (-15, (int[]){0, 16, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
						if ((iModifier[1] >= 24) && (iModifier[1] <= 31))
						{
							ShowImage (-15, (int[]){0, 24, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
						if ((iModifier[1] >= 32) && (iModifier[1] <= 39))
						{
							ShowImage (-15, (int[]){0, 32, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
						if ((iModifier[1] >= 40) && (iModifier[1] <= 47))
						{
							ShowImage (-15, (int[]){0, 40, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
						if ((iModifier[1] >= 48) && (iModifier[1] <= 55))
						{
							ShowImage (-15, (int[]){0, 48, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
						if ((iModifier[1] >= 56) && (iModifier[1] <= 63))
						{
							ShowImage (-15, (int[]){0, 56, 0, 0}, screen,
								iLocation, 0, 0, 116, 164);
						}
					}

					/*** bottoms ***/
					if ((iThing == 1) || (iThing == 2) || (iThing == 3) ||
						(iThing == 4) || (iThing == 8) || (iThing == 10) ||
						(iThing == 11) || (iThing == 14) || (iThing == 16) ||
						(iThing == 17) || (iThing == 19) || (iThing == 20) ||
						(iThing == 23) || (iThing == 24) || (iThing == 32) ||
						(iThing == 34) || (iThing == 36))
					{
						switch (iModifier[1] % 8)
						{
							case 0: break; /*** no bottom ***/
							case 1:
								ShowImage (-15, (int[]){1, 1, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
							case 2:
								ShowImage (-15, (int[]){1, 2, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
							case 3:
								ShowImage (-15, (int[]){1, 3, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
							case 4:
								ShowImage (-15, (int[]){1, 4, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
							case 5:
								ShowImage (-15, (int[]){1, 5, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
							case 6:
								ShowImage (-15, (int[]){1, 6, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
							case 7:
								ShowImage (-15, (int[]){1, 7, 0, 0}, screen,
									iLocation, 0, 0, 116, 164); break;
						}
					}
					break;
				case 'r':
					if (iThing == 0)
						ShowPosPoP2 (loc, dest, iLocation, imgr0, "");
					if ((iThing == 1) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr1_0, "");
					if ((iThing == 1) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgr1_1, "");
					if ((iThing == 1) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgr1_2, "");
					if ((iThing == 1) && (iModifier[0] == 3))
						ShowPosPoP2 (loc, dest, iLocation, imgr1_3, "");
					if (iThing == 2)
						ShowPosPoP2 (loc, dest, iLocation, imgr2, "");
					if ((iThing == 3) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr3_0, "");
					if ((iThing == 3) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgr3_1, "");
					if ((iThing == 3) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgr3_2, "");
					if ((iThing == 4) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr4_0, "");
					if ((iThing == 4) && (iModifier[0] != 0) && (iModifier[0] != 200))
					{
						snprintf (sText, MAX_TEXT, "%i%%", ModAsPercent (iModifier[0], 4));
						ShowPosPoP2 (loc, dest, iLocation, imgr4_100, sText);
					}
					if ((iThing == 4) && (iModifier[0] == 200))
						ShowPosPoP2 (loc, dest, iLocation, imgr4_200, "");
					if ((iThing == 5) && (iModifier[1] == 0)) /*** raise button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgr5_E_0, sText);
					}
					if ((iThing == 5) && (iModifier[1] == 8)) /*** raise button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgr5_E_8, sText);
					}
					if ((iThing == 6) && (iModifier[1] == 0)) /*** drop button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgr6_E_0, sText);
					}
					if ((iThing == 6) && (iModifier[1] == 8)) /*** drop button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgr6_E_8, sText);
					}
					if ((iThing == 7) && ((iModifier[0] == 0) || (iModifier[0] == 128)))
						ShowPosPoP2 (loc, dest, iLocation, imgr7_0, "");
					if ((iThing == 7) && ((iModifier[0] == 1) || (iModifier[0] == 129)))
						ShowPosPoP2 (loc, dest, iLocation, imgr7_1, "");
					if ((iThing == 7) && ((iModifier[0] == 2) || (iModifier[0] == 130)))
						ShowPosPoP2 (loc, dest, iLocation, imgr7_2, "");
					if ((iThing == 7) && ((iModifier[0] == 3) || (iModifier[0] == 131)))
						ShowPosPoP2 (loc, dest, iLocation, imgr7_3, "");
					if (iThing == 8)
						ShowPosPoP2 (loc, dest, iLocation, imgr8, "");
					if (iThing == 9)
						ShowPosPoP2 (loc, dest, iLocation, imgr9, "");
					if ((iThing == 10) && (iModifier[0] >= 0) && (iModifier[0] <= 31))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_0, "");
					if ((iThing == 10) && (iModifier[0] >= 32) && (iModifier[0] <= 63))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_32, "");
					if ((iThing == 10) && (iModifier[0] >= 64) && (iModifier[0] <= 95))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_64, "");
					if ((iThing == 10) && (iModifier[0] >= 96) && (iModifier[0] <= 127))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_96, "");
					if ((iThing == 10) && (iModifier[0] >= 128) && (iModifier[0] <= 159))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_128, "");
					if ((iThing == 10) && (iModifier[0] >= 160) && (iModifier[0] <= 191))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_160, "");
					if ((iThing == 10) && (iModifier[0] >= 192) && (iModifier[0] <= 223))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_192, "");
					if ((iThing == 10) && (iModifier[0] >= 224) && (iModifier[0] <= 255))
						ShowPosPoP2 (loc, dest, iLocation, imgr10_224, "");
					if (iThing == 11)
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							snprintf (sText, MAX_TEXT, "J:%i", ModAsJumps (iModifier[0]));
						} else {
							snprintf (sText, MAX_TEXT, "J:%i|F:%i",
								ModAsJumps (iModifier[0]), ModAsFrame (iModifier[0]));
						}
						ShowPosPoP2 (loc, dest, iLocation, imgr11, sText);
					}
					if ((iThing == 12) && (iModifier[0] >= 0) && (iModifier[0] <= 31))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgr12_0, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgr12_0, sText);
						}
					}
					if ((iThing == 12) && (iModifier[0] >= 32) && (iModifier[0] <= 63))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgr12_32, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgr12_32, sText);
						}
					}
					if ((iThing == 12) && (iModifier[0] >= 128) && (iModifier[0] <= 159))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgr12_128, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgr12_128, sText);
						}
					}
					if ((iThing == 12) && (iModifier[0] >= 160) && (iModifier[0] <= 191))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgr12_160, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgr12_160, sText);
						}
					}
					if ((iThing == 13) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr13_0, "");
					if ((iThing == 13) && (iModifier[0] == 32))
						ShowPosPoP2 (loc, dest, iLocation, imgr13_32, "");
					if ((iThing == 14) && (iModifier[0] == 16))
						ShowPosPoP2 (loc, dest, iLocation, imgr14_16, "");
					if ((iThing == 14) && (iModifier[0] == 32))
						ShowPosPoP2 (loc, dest, iLocation, imgr14_32, "");
					if ((iThing == 14) && (iModifier[0] == 64))
						ShowPosPoP2 (loc, dest, iLocation, imgr14_64, "");
					if ((iThing == 15) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr15_0, "");
					if ((iThing == 15) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgr15_1, "");
					if ((iThing == 15) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgr15_2, "");
					if ((iThing == 15) && (iModifier[0] == 3))
						ShowPosPoP2 (loc, dest, iLocation, imgr15_3, "");
					if (iThing == 16)
						ShowPosPoP2 (loc, dest, iLocation, imgr16, "");
					if ((iThing == 17) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr17_0, "");
					if ((iThing == 17) && (iModifier[0] != 0) && (iModifier[0] != 42))
					{
						snprintf (sText, MAX_TEXT, "%i%%",
							ModAsPercent (iModifier[0], 17));
						ShowPosPoP2 (loc, dest, iLocation, imgr17_21, sText);
					}
					if ((iThing == 17) && (iModifier[0] == 42))
						ShowPosPoP2 (loc, dest, iLocation, imgr17_42, "");
					if (iThing == 18)
						ShowPosPoP2 (loc, dest, iLocation, imgr18, "");
					if ((iThing == 20) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_0, "");
					if ((iThing == 20) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_1, "");
					if ((iThing == 20) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_2, "");
					if ((iThing == 20) && (iModifier[0] == 4))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_4, "");
					if ((iThing == 20) && (iModifier[0] == 5))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_5, "");
					if ((iThing == 20) && (iModifier[0] == 6))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_6, "");
					if ((iThing == 20) && (iModifier[0] == 8))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_8, "");
					if ((iThing == 20) && (iModifier[0] == 9))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_9, "");
					if ((iThing == 20) && (iModifier[0] == 10))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_10, "");
					if ((iThing == 20) && (iModifier[0] == 12))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_12, "");
					if ((iThing == 20) && (iModifier[0] == 13))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_13, "");
					if ((iThing == 20) && (iModifier[0] == 14))
						ShowPosPoP2 (loc, dest, iLocation, imgr20_14, "");
					if (iThing == 21)
						ShowPosPoP2 (loc, dest, iLocation, imgr21, "");
					if ((iThing == 22) && (iModifier[0] != 2)) /*** big sword ***/
						ShowPosPoP2 (loc, dest, iLocation, imgr22_1, "");
					if ((iThing == 22) && (iModifier[0] == 2)) /*** small sword ***/
						ShowPosPoP2 (loc, dest, iLocation, imgr22_2, "");

					/*** symbols ***/
					if ((iThing == 0) || (iThing == 1) || (iThing == 3) ||
						(iThing == 4) || (iThing == 7) || (iThing == 10) ||
						(iThing == 11) || (iThing == 12) || (iThing == 13) ||
						(iThing == 14) || (iThing == 15) || (iThing == 16) ||
						(iThing == 17) || (iThing == 20) || (iThing == 21) ||
						(iThing == 22))
					{
						if ((iModifier[1] >= 16) && (iModifier[1] <= 31))
						{
							ShowImage (-15, (int[]){3, 16, -54, -38}, screen,
								iLocation, 0, 0, 182, 254);
						}
						if ((iModifier[1] >= 32) && (iModifier[1] <= 47))
						{
							ShowImage (-15, (int[]){3, 32, -54, -38}, screen,
								iLocation, 0, 0, 182, 254);
						}
						if ((iModifier[1] >= 48) && (iModifier[1] <= 63))
						{
							ShowImage (-15, (int[]){3, 48, -54, -38}, screen,
								iLocation, 0, 0, 182, 254);
						}
					}

					/*** cracks ***/
					if ((iThing == 0) || (iThing == 1) || (iThing == 3) ||
						(iThing == 4) || (iThing == 7) || (iThing == 8) ||
						(iThing == 9) || (iThing == 10) || (iThing == 11) ||
						(iThing == 12) || (iThing == 13) || (iThing == 14) ||
						(iThing == 15) || (iThing == 16) || (iThing == 20) ||
						(iThing == 21) || (iThing == 22))
					{
						switch (iModifier[1] % 16)
						{
							case 0: break; /*** no crack ***/
							case 1:
								ShowImage (-15, (int[]){2, 1, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 2: break; /*** no crack ***/
							case 3:
								ShowImage (-15, (int[]){2, 3, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 4:
								ShowImage (-15, (int[]){2, 4, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 5:
								ShowImage (-15, (int[]){2, 5, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 6:
								ShowImage (-15, (int[]){2, 6, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 7:
								ShowImage (-15, (int[]){2, 7, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 8:
								ShowImage (-15, (int[]){2, 8, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 9:
								ShowImage (-15, (int[]){2, 9, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 10:
								ShowImage (-15, (int[]){2, 10, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 11:
								ShowImage (-15, (int[]){2, 11, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 12:
								ShowImage (-15, (int[]){2, 12, -54, -38}, screen,
									iLocation, 0, 0, 182, 254); break;
							case 13: case 14: case 15: break; /*** no crack ***/
						}
					}

					break;
				case 't':
					if (iThing == 0)
						ShowPosPoP2 (loc, dest, iLocation, imgt0, "");
					if ((iThing == 1) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt1_0, "");
					if ((iThing == 1) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgt1_1, "");
					if ((iThing == 2) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt2_0, "");
					if ((iThing == 2) && (iModifier[0] == 5))
						ShowPosPoP2 (loc, dest, iLocation, imgt2_5, "");
					if ((iThing == 3) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt3_0, "");
					if ((iThing == 3) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgt3_1, "");
					if ((iThing == 3) && (iModifier[0] == 2))
						ShowPosPoP2 (loc, dest, iLocation, imgt18, ""); /*** inv. tile ***/
					if ((iThing == 4) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt4_0, "");
					if ((iThing == 4) && (iModifier[0] != 0) && (iModifier[0] != 200))
					{
						snprintf (sText, MAX_TEXT, "%i%%", ModAsPercent (iModifier[0], 4));
						ShowPosPoP2 (loc, dest, iLocation, imgt4_100, sText);
					}
					if ((iThing == 4) && (iModifier[0] == 200))
						ShowPosPoP2 (loc, dest, iLocation, imgt4_200, "");
					if ((iThing == 5) && (iModifier[1] == 0)) /*** raise button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgt5_E_0, sText);
					}
					if ((iThing == 5) && (iModifier[1] == 8)) /*** raise button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgt5_E_8, sText);
					}
					if ((iThing == 6) && (iModifier[1] == 0)) /*** drop button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgt6_E_0, sText);
					}
					if ((iThing == 6) && (iModifier[1] == 8)) /*** drop button ***/
					{
						snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
						ShowPosPoP2 (loc, dest, iLocation, imgt6_E_8, sText);
					}
					if (iThing == 8)
						ShowPosPoP2 (loc, dest, iLocation, imgt8, "");
					if (iThing == 9)
						ShowPosPoP2 (loc, dest, iLocation, imgt9, "");
					if ((iThing == 10) && (iModifier[0] >= 0) && (iModifier[0] <= 31))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_0, "");
					if ((iThing == 10) && (iModifier[0] >= 32) && (iModifier[0] <= 63))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_32, "");
					if ((iThing == 10) && (iModifier[0] >= 64) && (iModifier[0] <= 95))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_64, "");
					if ((iThing == 10) && (iModifier[0] >= 96) && (iModifier[0] <= 127))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_96, "");
					if ((iThing == 10) && (iModifier[0] >= 128) && (iModifier[0] <= 159))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_128, "");
					if ((iThing == 10) && (iModifier[0] >= 160) && (iModifier[0] <= 191))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_160, "");
					if ((iThing == 10) && (iModifier[0] >= 192) && (iModifier[0] <= 223))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_192, "");
					if ((iThing == 10) && (iModifier[0] >= 224) && (iModifier[0] <= 255))
						ShowPosPoP2 (loc, dest, iLocation, imgt10_224, "");
					if (iThing == 11)
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							snprintf (sText, MAX_TEXT, "J:%i", ModAsJumps (iModifier[0]));
						} else {
							snprintf (sText, MAX_TEXT, "J:%i|F:%i",
								ModAsJumps (iModifier[0]), ModAsFrame (iModifier[0]));
						}
						ShowPosPoP2 (loc, dest, iLocation, imgt11, sText);
					}
					if ((iThing == 12) && (iModifier[0] >= 0) && (iModifier[0] <= 31))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgt12_0, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgt12_0, sText);
						}
					}
					if ((iThing == 12) && (iModifier[0] >= 32) && (iModifier[0] <= 63))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgt12_32, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgt12_32, sText);
						}
					}
					if ((iThing == 12) && (iModifier[0] >= 128) && (iModifier[0] <= 159))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgt12_128, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgt12_128, sText);
						}
					}
					if ((iThing == 12) && (iModifier[0] >= 160) && (iModifier[0] <= 191))
					{
						if (ModAsFrame (iModifier[0]) == 0)
						{
							ShowPosPoP2 (loc, dest, iLocation, imgt12_160, "");
						} else {
							snprintf (sText, MAX_TEXT, "F:%i", ModAsFrame (iModifier[0]));
							ShowPosPoP2 (loc, dest, iLocation, imgt12_160, sText);
						}
					}
					if ((iThing == 13) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt13_0, "");
					if ((iThing == 13) && (iModifier[0] == 32))
						ShowPosPoP2 (loc, dest, iLocation, imgt13_32, "");
					if ((iThing == 14) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt14_0, "");
					if ((iThing == 14) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgt14_1, "");
					if (iThing == 16)
						ShowPosPoP2 (loc, dest, iLocation, imgt16, "");
					if ((iThing == 17) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt17_0, "");
					if ((iThing == 17) && (iModifier[0] != 0) && (iModifier[0] != 42))
					{
						snprintf (sText, MAX_TEXT, "%i%%",
							ModAsPercent (iModifier[0], 17));
						ShowPosPoP2 (loc, dest, iLocation, imgt17_21, sText);
					}
					if ((iThing == 17) && (iModifier[0] == 42))
						ShowPosPoP2 (loc, dest, iLocation, imgt17_42, "");
					if (iThing == 18)
						ShowPosPoP2 (loc, dest, iLocation, imgt18, "");
					if (iThing == 19)
					{
						if (iNoAnim == 0)
						{
							loc.x = (iFlameFrameT - 1) * 116;
							CustomRenderCopy (spriteflamet1, "spriteflamet1", &loc,
								screen, &dest);
							if (iSelected == iLocation)
							{
								loc.x = iFromImageX * iScale;
								CustomRenderCopy (imgt19[2], "imgt19[2]", &loc,
									screen, &dest);
							}
							iPosShown = 1;
						} else {
							ShowPosPoP2 (loc, dest, iLocation, imgt19, "");
						}
					}
					if ((iThing == 20) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt20_0, "");
					if ((iThing == 20) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgt20_1, "");
					if ((iThing == 20) && ((iModifier[0] == 2) || (iModifier[0] == 3)))
						ShowPosPoP2 (loc, dest, iLocation, imgt20_2, "");
					if ((iThing == 25) && (iModifier[0] == 0))
						ShowPosPoP2 (loc, dest, iLocation, imgt25_0, "");
					if ((iThing == 25) && (iModifier[0] == 1))
						ShowPosPoP2 (loc, dest, iLocation, imgt25_1, "");
					if ((iThing == 25) && ((iModifier[0] == 2) || (iModifier[0] == 3)))
						ShowPosPoP2 (loc, dest, iLocation, imgt25_2, "");
					if (iThing == 26)
						ShowPosPoP2 (loc, dest, iLocation, imgt26, "");
					if (iThing == 32)
					{
						if (iNoAnim == 0)
						{
							loc.x = (iFlameFrameT - 1) * 116;
							CustomRenderCopy (spriteflamet2, "spriteflamet2", &loc,
								screen, &dest);
							if (iSelected == iLocation)
							{
								loc.x = iFromImageX * iScale;
								CustomRenderCopy (imgt32[2], "imgt32[2]", &loc,
									screen, &dest);
							}
							iPosShown = 1;
						} else {
							ShowPosPoP2 (loc, dest, iLocation, imgt32, "");
						}
					}
					break;
			}
		}

		if (iEditPoP == 3)
		{
			switch (iThing)
			{
				case 255: /*** For nonexistent rooms, on the left. ***/
					snprintf (sBlock, 20, "%02x_%02x_%02x_%02x", arSpecial255[0],
						arSpecial255[1], arSpecial255[2], arSpecial255[3]);
					iType = arSpecial255[2];
					break;
				case 998: /*** event target ***/
					iTargetRoom = EventInfo (iChangeEvent, 1);
					iTargetTile = EventInfo (iChangeEvent, 2) - 1;
					snprintf (sBlock, 20, "%02x_%02x_%02x_%02x",
						iBlock1A[iTargetRoom][iTargetTile],
						iBlock2A[iTargetRoom][iTargetTile],
						iBlock3A[iTargetRoom][iTargetTile],
						iBlock4A[iTargetRoom][iTargetTile]);
					iType = iBlock3A[iTargetRoom][iTargetTile];
					break;
				case 999: /*** current custom ***/
					snprintf (sBlock, 20, "%02x_%02x_%02x_%02x", iChangeBlock[1],
						iChangeBlock[2], iChangeBlock[3], iChangeBlock[4]);
					iType = iChangeBlock[3];
					break;
				default:
					iType = Block (iRoom, iLocation, sBlock);
					break;
			}

			/*** Begin or end door. ***/
			if ((iType == 0x24) || (iType == 0x07))
			{
				dest.y-=32; /*** 162 - 130 (iTileH) = 32 ***/
				loc.h = 162; /*** Instead of 130 (iTileH). ***/
			}

			/*** Set the text. ***/
			snprintf (sText, MAX_TEXT, "%s", ""); /*** Default. ***/
			if (iType == 0x04) /*** raise ***/
			{
				snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
			}
			if (iType == 0x05) /*** drop ***/
			{
				snprintf (sText, MAX_TEXT, "E:%i", iModifier[0] + 1);
			}
			if (iType == 0x06) /*** gate ***/
			{
				snprintf (sText, MAX_TEXT, "%i%%", ModAsPercent (iModifier[0], 6));
			}
			if (iType == 0x23) /*** teleport ***/
			{
				snprintf (sText, MAX_TEXT, "T:%i", iModifier[0] + 1);
			}
			if (iType == 0x02) /*** loose ***/
			{
				/*** Never harmful. ***/
				if (iModifier[0] == 0x01)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck l"); }
			}
			if (iType == 0x0c) /*** chomper ***/
			{
				if (iModifier[0] == 0x02)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck f"); }
				if (iModifier[0] == 0x05)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck l"); }
			}
			if (iType == 0x0d) /*** guillotine ***/
			{
				if (iModifier[0] == 0x02)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck f"); }
				if (iModifier[0] == 0x01)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck l"); }
			}
			if (iType == 0x0e) /*** spike ***/
			{
				if (iModifier[0] == 0x04)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck f"); }
				if (iModifier[0] == 0x09)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck l"); }
			}
			if (iType == 0x10) /*** crusher ***/
			{
				if (iModifier[0] == 0x03)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck f"); }
				if (iModifier[0] == 0x01)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck l"); }
			}
			if (iType == 0x1e) /*** spinning log ***/
			{
				if (iModifier[0] == 0x03)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck f"); }
				if (iModifier[0] == 0x01)
					{ snprintf (sText, MAX_TEXT, "%s", "stuck l"); }
			}

			imgshow[0] = NULL; imgshow[1] = NULL;
			switch (cCurType)
			{
				case 'b': /*** locations; blue ***/
					for (iTileLoop = 0; iTileLoop < iTilesBlue; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksBlue[iTileLoop],
							imgtilesblue[iTileLoop], imgshow);
					}
					break;
				case 'f': /*** locations; fawn ***/
					for (iTileLoop = 0; iTileLoop < iTilesFawn; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksFawn[iTileLoop],
							imgtilesfawn[iTileLoop], imgshow);
					}
					break;
				case 's': /*** locations; silver ***/
					for (iTileLoop = 0; iTileLoop < iTilesSilver; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksSilver[iTileLoop],
							imgtilessilver[iTileLoop], imgshow);
					}
					break;
				case 'l': /*** locations; lava ***/
					for (iTileLoop = 0; iTileLoop < iTilesLava; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksLava[iTileLoop],
							imgtileslava[iTileLoop], imgshow);
					}
					break;
				case 'g': /*** locations; green ***/
					for (iTileLoop = 0; iTileLoop < iTilesGreen; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksGreen[iTileLoop],
							imgtilesgreen[iTileLoop], imgshow);
					}
					break;
				case 'u': /*** locations; umber ***/
					for (iTileLoop = 0; iTileLoop < iTilesUmber; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksUmber[iTileLoop],
							imgtilesumber[iTileLoop], imgshow);
					}
					break;
				case 'm': /*** locations; marble ***/
					for (iTileLoop = 0; iTileLoop < iTilesMarble; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksMarble[iTileLoop],
							imgtilesmarble[iTileLoop], imgshow);
					}
					break;
				case 'h': /*** locations; hallway ***/
					for (iTileLoop = 0; iTileLoop < iTilesHallway; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksHallway[iTileLoop],
							imgtileshallway[iTileLoop], imgshow);
					}
					break;
				case 'j': /*** locations; jaffar ***/
					for (iTileLoop = 0; iTileLoop < iTilesJaffar; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksJaffar[iTileLoop],
							imgtilesjaffar[iTileLoop], imgshow);
					}
					break;
				case 'i': /*** locations; intro ***/
					for (iTileLoop = 0; iTileLoop < iTilesIntro; iTileLoop++)
					{
						CmpPrep (sBlock, sTileBlocksIntro[iTileLoop],
							imgtilesintro[iTileLoop], imgshow);
					}
					break;
			}
			if ((imgshow[1] != NULL) && (imgshow[2] != NULL))
				{ ShowPosSNES (loc, dest, iLocation, imgshow, sText); }
		} else { iType = 0x00; } /*** To prevent warnings. ***/

		if (iPosShown == 0) /*** Custom tile. ***/
		{
			/*** Undo the temporary changes for level doors. ***/
			if (iEditPoP == 3)
			{
				if ((iType == 0x24) || (iType == 0x07)) { dest.y+=32; loc.h = 130; }
			}

			ShowPos (loc, dest, iLocation, imgunk, imgunk, "");
			iInfoC = 1;
		} else { iInfoC = 0; }

		/*** Show tile's foreground and modifier number. ***/
		if ((iInfo == 1) || (iInfoC == 1))
		{
			if (iEditPoP != 3)
			{
				CustomTile (iThing, (int[]){iModifier[0], iModifier[1],
					iModifier[2], iModifier[3]}, sCustomTile);
				snprintf (arText[0], MAX_TEXT, "%s", sCustomTile);
				DisplayText (dest.x, dest.y + 155 - 10 -
					FONT_SIZE_11, FONT_SIZE_11, arText, 1, font2);
			} else {
				snprintf (arText[0], MAX_TEXT, "%c%c %c%c",
					sBlock[3], sBlock[4], /*** back ***/
					sBlock[6], sBlock[7]); /*** object ***/
				snprintf (sSFW, 10, "%c%c", sBlock[9], sBlock[10]);
				if (strcmp (sSFW, "00") == 0) { snprintf (sSFW, 10, "%s", "S"); }
				else if (strcmp (sSFW, "01") == 0) { snprintf (sSFW, 10, "%s", "F"); }
				else if (strcmp (sSFW, "02") == 0) { snprintf (sSFW, 10, "%s", "W"); }
				else { printf ("[ WARN ] Strange SFW value: %s!\n", sSFW); }
				snprintf (arText[1], MAX_TEXT, "%c%c %s",
					sBlock[0], sBlock[1], /*** fore ***/
					sSFW); /*** attributes ***/
				DisplayText (dest.x, dest.y + 130 - 10 -
					(FONT_SIZE_11 + 4 + FONT_SIZE_11), FONT_SIZE_11, arText, 2, font2);
			}
		}
	}

	if (iThing == -8)
	{
		if (iModifier[0] == 1) /*** kid ***/
		{
			switch (iEditPoP)
			{
				case 1: dest.y = dest.y + 51; break;
				case 2: dest.y = dest.y + 52; break;
				case 3: dest.y = dest.y + 26; break;
			}
			switch (arKidDir[iModifier[1]])
			{
				case 0: /*** looks right ***/
					switch (iEditPoP)
					{
						case 1: dest.x = dest.x + 74; break;
						case 2: dest.x = dest.x + 22; break;
						case 3: dest.x = dest.x + 55; break;
					}
					if ((iEditPoP == 3) && (luLevelNr >= 10) && (luLevelNr <= 12))
					{
						CustomRenderCopy (imgkidrr[1], "imgkidrr[1]", &loc,
							screen, &dest);
						if (iSelected == iLocation)
						{ CustomRenderCopy (imgkidrr[2], "imgkidrr[2]", &loc,
							screen, &dest); }
					} else {
						CustomRenderCopy (imgkidr[1], "imgkidr[1]", &loc,
							screen, &dest);
						if (iSelected == iLocation)
						{ CustomRenderCopy (imgkidr[2], "imgkidr[2]", &loc,
							screen, &dest); }
					}
					break;
				case 255: /*** looks left ***/
					switch (iEditPoP)
					{
						case 1: dest.x = dest.x + 36; break;
						case 2: dest.x = dest.x + 12; break;
						case 3: dest.x = dest.x + 23; break;
					}
					if ((iEditPoP == 3) && (luLevelNr >= 10) && (luLevelNr <= 12))
					{
						CustomRenderCopy (imgkidlr[1], "imgkidlr[1]", &loc,
							screen, &dest);
						if (iSelected == iLocation)
						{ CustomRenderCopy (imgkidlr[2], "imgkidlr[2]", &loc,
							screen, &dest); }
					} else {
						CustomRenderCopy (imgkidl[1], "imgkidl[1]", &loc,
							screen, &dest);
						if (iSelected == iLocation)
						{ CustomRenderCopy (imgkidl[2], "imgkidl[2]", &loc,
							screen, &dest); }
					}
					break;
				default: printf ("[FAILED] Wrong dir.!\n"); exit (EXIT_ERROR); break;
			}
		}
		if (iModifier[0] == 2) /*** PoP1 guard ***/
		{
			iTemp = dest.x;
			iTemp2 = dest.y;
			if ((iCurGuard == 2) || (iCurGuard == 4))
			{
				dest.y = dest.y + 63; /*** skeleton + shadow ***/
			} else if (iCurGuard == 3) {
				dest.y = dest.y + 43; /*** jaffar ***/
			} else {
				dest.y = dest.y + 51; /*** normal guards + fat ***/
			}
			if (sGuardDirections[iCurRoom - 1] == 255) /*** looking to the left ***/
			{
				if ((iCurGuard == 2) || (iCurGuard == 4))
				{
					dest.x = dest.x + 34; /*** skeleton + shadow ***/
				} else {
					dest.x = dest.x + 54; /*** normal guards + fat + jaffar ***/
				}
				switch (iCurGuard)
				{
					case 0:
						switch (sGuardColors[iCurRoom - 1] - 1)
						{
							case 0: CustomRenderCopy (imgglp[1], "imgglp[1]", &loc,
								screen, &dest); break;
							case 1: CustomRenderCopy (imggrp[1], "imggrp[1]", &loc,
								screen, &dest); break;
							case 2: CustomRenderCopy (imggoy[1], "imggoy[1]", &loc,
								screen, &dest); break;
							case 3: CustomRenderCopy (imgggy[1], "imgggy[1]", &loc,
								screen, &dest); break;
							case 4: CustomRenderCopy (imggdb[1], "imggdb[1]", &loc,
								screen, &dest); break;
							case 5: CustomRenderCopy (imggpb[1], "imggpb[1]", &loc,
								screen, &dest); break;
							case 6: CustomRenderCopy (imggyo[1], "imggyo[1]", &loc,
								screen, &dest); break;
							default:
								CustomRenderCopy (imgguc[1], "imgguc[1]", &loc,
									screen, &dest);
								if (iDebug == 1)
								{
									printf ("[ INFO ] Strange guard color: %i (jaffar, shadow, "
										"fat, skeleton?)\n", sGuardColors[iCurRoom - 1] - 1);
								}
								break;
						}
						break;
					case 1:
						CustomRenderCopy (imgfat[1], "imgfat[1]", &loc,
							screen, &dest); break;
					case 2:
						CustomRenderCopy (imgskel[1], "imgskel[1]", &loc,
							screen, &dest); break;
					case 3:
						CustomRenderCopy (imgjaffar[1], "imgjaffar[1]", &loc,
							screen, &dest); break;
					case 4:
						CustomRenderCopy (imgshadow[1], "imgshadow[1]", &loc,
							screen, &dest); break;
				}
			} else {
				if ((iCurGuard == 2) || (iCurGuard == 4))
				{
					dest.x = dest.x + 8; /*** skeleton + shadow ***/
				} else if (iCurGuard == 3) {
					dest.x = dest.x + 20; /*** jaffar ***/
				} else {
					dest.x = dest.x + 6; /*** normal guards + fat ***/
				}
				switch (iCurGuard)
				{
					case 0:
						switch (sGuardColors[iCurRoom - 1] - 1)
						{
							case 0: CustomRenderCopy (imgglp[2], "imgglp[2]", &loc,
								screen, &dest); break;
							case 1: CustomRenderCopy (imggrp[2], "imggrp[2]", &loc,
								screen, &dest); break;
							case 2: CustomRenderCopy (imggoy[2], "imggoy[2]", &loc,
								screen, &dest); break;
							case 3: CustomRenderCopy (imgggy[2], "imgggy[2]", &loc,
								screen, &dest); break;
							case 4: CustomRenderCopy (imggdb[2], "imggdb[2]", &loc,
								screen, &dest); break;
							case 5: CustomRenderCopy (imggpb[2], "imggpb[2]", &loc,
								screen, &dest); break;
							case 6: CustomRenderCopy (imggyo[2], "imggyo[2]", &loc,
								screen, &dest); break;
							default:
								CustomRenderCopy (imgguc[2], "imgguc[2]", &loc,
									screen, &dest);
								if (iDebug == 1)
								{
									printf ("[ INFO ] Strange guard color: %i (jaffar, shadow, "
										"fat, skeleton?)\n", sGuardColors[iCurRoom - 1] - 1);
								}
								break;
						}
						break;
					case 1:
						CustomRenderCopy (imgfat[2], "imgfat[2]", &loc,
							screen, &dest); break;
					case 2:
						CustomRenderCopy (imgskel[2], "imgskel[2]", &loc,
							screen, &dest); break;
					case 3:
						CustomRenderCopy (imgjaffar[2], "imgjaffar[2]", &loc,
							screen, &dest); break;
					case 4:
						CustomRenderCopy (imgshadow[2], "imgshadow[2]", &loc,
							screen, &dest); break;
				}
			}
			switch (sGuardSkills[iCurRoom - 1])
			{
				case 10:
					snprintf (sText, MAX_TEXT, "%s", "LVL:a"); break;
				case 11:
					snprintf (sText, MAX_TEXT, "%s", "LVL:b"); break;
				default:
					snprintf (sText, MAX_TEXT, "LVL:%i", sGuardSkills[iCurRoom - 1]);
					break;
			}
			DisplayTextLine (iTemp + 7, iTemp2 + 145 - FONT_SIZE_11,
				sText, font2, color_bl, color_wh, 0);
			if (iSelected == iLocation)
			{
				/*** looking to the left ***/
				if (sGuardDirections[iCurRoom - 1] == 255)
				{
					switch (iCurGuard)
					{
						case 0:
							CustomRenderCopy (imggsel[1], "imggsel[1]", &loc,
								screen, &dest); break;
						case 1:
							CustomRenderCopy (imgfatsel[1], "imgfatsel[1]", &loc,
								screen, &dest); break;
						case 2:
							CustomRenderCopy (imgskelsel[1], "imgskelsel[1]", &loc,
								screen, &dest); break;
						case 3:
							CustomRenderCopy (imgjaffarsel[1], "imgjaffarsel[1]", &loc,
								screen, &dest); break;
						case 4:
							CustomRenderCopy (imgshadowsel[1], "imgshadowsel[1]", &loc,
								screen, &dest); break;
					}
				} else {
					switch (iCurGuard)
					{
						case 0:
							CustomRenderCopy (imggsel[2], "imggsel[2]", &loc,
								screen, &dest); break;
						case 1:
							CustomRenderCopy (imgfatsel[2], "imgfatsel[2]", &loc,
								screen, &dest); break;
						case 2:
							CustomRenderCopy (imgskelsel[2], "imgskelsel[2]", &loc,
								screen, &dest); break;
						case 3:
							CustomRenderCopy (imgjaffarsel[2], "imgjaffarsel[2]", &loc,
								screen, &dest); break;
						case 4:
							CustomRenderCopy (imgshadowsel[2], "imgshadowsel[2]", &loc,
								screen, &dest); break;
					}
				}
			}
		}
		if (iModifier[0] == 3) /*** incoming arrow ***/
		{
			iDAmount = iDynamicGuards_9_Amount[iCurRoom - 1][iModifier[1]];
			if ((iDAmount < 0) || (iDAmount > 9)) { iDAmount = 10; }
			if ((iDynamicGuards_4_Column[iCurRoom - 1][iModifier[1]] >= 0) &&
				(iDynamicGuards_4_Column[iCurRoom - 1][iModifier[1]] <= 5))
			{
				CustomRenderCopy (imgincomingl[iDAmount],
					"imgincomingl[]", &loc, screen, &dest);
			} else {
				CustomRenderCopy (imgincomingr[iDAmount],
					"imgincomingr[]", &loc, screen, &dest);
			}
		}
		if (iModifier[0] == 4) /*** PoP2 guard ***/
		{
			if (iStaticGuards_4_Directions[iCurRoom - 1][iModifier[1]] == 0)
			{
				iDirection = 2; /*** right ***/
			} else { /*** 255 ***/
				iDirection = 1; /*** left ***/
			}
			switch (WhichStaticGuard (iModifier[1]))
			{
				case 1:
					CustomRenderCopy (imgguardblack[iDirection],
						"imgguardblack[iDirection]",
						&loc, screen, &dest); break;
				case 2:
					CustomRenderCopy (imgguardblue[iDirection],
						"imgguardblue[iDirection]",
						&loc, screen, &dest); break;
				case 3:
					CustomRenderCopy (imgguardred[iDirection],
						"imgguardred[iDirection]",
						&loc, screen, &dest); break;
				case 4:
					CustomRenderCopy (imgskelawakes[iDirection],
						"imgskelawakes[iDirection]",
						&loc, screen, &dest); break;
				case 5:
					CustomRenderCopy (imgskelawake[iDirection],
						"imgskelawake[iDirection]",
						&loc, screen, &dest); break;
				case 6:
					CustomRenderCopy (imgskelsleeps[iDirection],
						"imgskelsleeps[iDirection]",
						&loc, screen, &dest); break;
				case 7:
					CustomRenderCopy (imgskelawakessws[iDirection],
						"imgskelawakessws[iDirection]",
						&loc, screen, &dest); break;
				case 8:
					CustomRenderCopy (imgheadlong[iDirection],
						"imgheadlong[iDirection]",
						&loc, screen, &dest); break;
				case 9:
					CustomRenderCopy (imgheadshort[iDirection],
						"imgheadshort[iDirection]",
						&loc, screen, &dest); break;
				case 10:
					CustomRenderCopy (imgsnake[iDirection],
						"imgsnake[iDirection]",
						&loc, screen, &dest); break;
				case 11:
					CustomRenderCopy (imgbirdman[iDirection],
						"imgbirdman[iDirection]",
						&loc, screen, &dest); break;
				case 12:
					CustomRenderCopy (imgsword[iDirection],
						"imgsword[iDirection]",
						&loc, screen, &dest); break;
				case 13:
					CustomRenderCopy (imgfakeprince[iDirection],
						"imgfakeprince[iDirection]",
						&loc, screen, &dest); break;
				default: /*** As a fallback. ***/
					CustomRenderCopy (imgguardblack[iDirection],
						"imgguardblack[iDirection]",
						&loc, screen, &dest); break;
			}
			snprintf (sText, MAX_TEXT, "S:%i",
				iStaticGuards_5_Skills[iCurRoom - 1][iModifier[1]]);
			DisplayTextLine (dest.x + 7, dest.y + iFromImageHeight - FONT_SIZE_11,
				sText, font2, color_bl, color_wh, 0);
		}
		if (iModifier[0] == 5) /*** PoP1 for SNES guard ***/
		{
			if (sGuardDirections[iCurRoom - 1] == 0)
			{
				iDirection = 2; /*** right ***/
			} else { /*** 1 ***/
				iDirection = 1; /*** left ***/
			}
			switch (sGuardTypes[iCurRoom - 1])
			{
				case 0x02: /*** dead pink ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg02[iDirection], "imgsg02[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg02sel
						[iDirection], "imgsg02sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x03: /*** silver s ***/
					if (iDirection == 1) { dest.x-=6; } else { dest.x+=20; }
					dest.y = dest.y + 40;
					CustomRenderCopy (imgsg03[iDirection], "imgsg03[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg03sel
						[iDirection], "imgsg03sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x04: /*** bronze s ***/
					if (iDirection == 1) { dest.x-=6; } else { dest.x+=20; }
					dest.y = dest.y + 40;
					CustomRenderCopy (imgsg04[iDirection], "imgsg04[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg04sel
						[iDirection], "imgsg04sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x05: /*** golden s ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x-=8; }
					dest.y = dest.y + 42;
					CustomRenderCopy (imgsg05[iDirection], "imgsg05[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg05sel
						[iDirection], "imgsg05sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x06: /*** female ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=4; }
					dest.y = dest.y + 20;
					CustomRenderCopy (imgsg06[iDirection], "imgsg06[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg06sel
						[iDirection], "imgsg06sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x07: /*** fat ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=2; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg07[iDirection], "imgsg07[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg07sel
						[iDirection], "imgsg07sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x08: /*** shadow ***/
					if (iDirection == 1) { dest.x+=48; } else { dest.x+=32; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg08[iDirection], "imgsg08[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg08sel
						[iDirection], "imgsg08sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x09: /*** green g ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg09[iDirection], "imgsg09[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg09sel
						[iDirection], "imgsg09sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x0a: /*** greenish ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg0a[iDirection], "imgsg0a[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg0asel
						[iDirection], "imgsg0asel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x0b: /*** blue g ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg0b[iDirection], "imgsg0b[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg0bsel
						[iDirection], "imgsg0bsel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x0c: /*** red g ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg0c[iDirection], "imgsg0c[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg0csel
						[iDirection], "imgsg0csel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x0d: /*** purple g ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg0d[iDirection], "imgsg0d[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg0dsel
						[iDirection], "imgsg0dsel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x0e: /*** blue faced ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg0e[iDirection], "imgsg0e[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg0esel
						[iDirection], "imgsg0esel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x0f: /*** red k ***/
					if (iDirection == 1) { dest.x+=20; } else { dest.x+=10; }
					dest.y = dest.y + 12;
					CustomRenderCopy (imgsg0f[iDirection], "imgsg0f[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg0fsel
						[iDirection], "imgsg0fsel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x10: /*** blue k ***/
					if (iDirection == 1) { dest.x+=20; } else { dest.x+=10; }
					dest.y = dest.y + 12;
					CustomRenderCopy (imgsg10[iDirection], "imgsg10[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg10sel
						[iDirection], "imgsg10sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x11: /*** sinbad k ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=2; }
					dest.y = dest.y + 8;
					CustomRenderCopy (imgsg11[iDirection], "imgsg11[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg11sel
						[iDirection], "imgsg11sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x12: /*** jaffar ***/
					if (iDirection == 1) { dest.x+=20; } else { dest.x+=10; }
					dest.y = dest.y + 16;
					CustomRenderCopy (imgsg12[iDirection], "imgsg12[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg12sel
						[iDirection], "imgsg12sel[iDirection]", &loc, screen, &dest); }
					break;
				case 0x13: /*** dead white ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg13[iDirection], "imgsg13[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg13sel
						[iDirection], "imgsg13sel[iDirection]", &loc, screen, &dest); }
					break;
				default: /*** As a fallback. ***/
					if (iDirection == 1) { dest.x+=18; } else { dest.x+=8; }
					dest.y = dest.y + 26;
					CustomRenderCopy (imgsg09[iDirection], "imgsg09[iDirection]",
						&loc, screen, &dest);
					if (iSelected == iLocation) { CustomRenderCopy (imgsg09sel
						[iDirection], "imgsg09sel[iDirection]", &loc, screen, &dest); }
					if (iDebug == 1)
					{
						printf ("[ INFO ] Strange guard type: %i\n",
							sGuardTypes[iCurRoom - 1]);
					}
					break;
			}
			snprintf (sText, MAX_TEXT, "S:%i",
				sGuardSkills[iCurRoom - 1]);
			DisplayTextLine (dest.x + 7, dest.y + iFromImageHeight - FONT_SIZE_11,
				sText, font2, color_bl, color_wh, 0);
		}
	}

	if (iThing == -9)
	{
		switch (iModifier[0])
		{
			case 1: /*** faded background ***/
				CustomRenderCopy (imgfadedl, "imgfadedl", &loc,
					screen, &dest); break;
			case 2: /*** popup ***/
				CustomRenderCopy (imgpopup, "imgpopup", &loc,
					screen, &dest); break;
			case 3: /*** OK off ***/
				CustomRenderCopy (imgok[1], "imgok[1]", &loc,
					screen, &dest); break;
			case 4: /*** OK on ***/
				CustomRenderCopy (imgok[2], "imgok[2]", &loc,
					screen, &dest); break;
			case 5: /*** popup_yn ***/
				CustomRenderCopy (imgpopup_yn, "imgpopup_yn", &loc,
					screen, &dest); break;
			case 6: /*** Yes off ***/
				CustomRenderCopy (imgyes[1], "imgyes[1]", &loc,
					screen, &dest); break;
			case 7: /*** Yes on ***/
				CustomRenderCopy (imgyes[2], "imgyes[2]", &loc,
					screen, &dest); break;
			case 8: /*** No off ***/
				CustomRenderCopy (imgno[1], "imgno[1]", &loc,
					screen, &dest); break;
			case 9: /*** No on ***/
				CustomRenderCopy (imgno[2], "imgno[2]", &loc,
					screen, &dest); break;
			case 10: /*** help ***/
				CustomRenderCopy (imghelp, "imghelp", &loc,
					screen, &dest); break;
			case 11: /*** exe ***/
				CustomRenderCopy (imgexe, "imgexe", &loc,
					screen, &dest); break;
			case 12: /*** Save off ***/
				CustomRenderCopy (imgsave[1], "imgsave[1]", &loc,
					screen, &dest); break;
			case 13: /*** Save on ***/
				CustomRenderCopy (imgsave[2], "imgsave[2]", &loc,
					screen, &dest); break;
			case 14: /*** packed ***/
				CustomRenderCopy (imgexepacked, "imgexepacked", &loc,
					screen, &dest); break;
			case 15: /*** music on (PoP1 for SNES) ***/
				CustomRenderCopy (imgexemusicyes, "imgexemusicyes", &loc,
					screen, &dest); break;
			case 16: /*** music off (PoP1 for SNES) ***/
				CustomRenderCopy (imgexemusicno, "imgexemusicno", &loc,
					screen, &dest); break;
			case 17: /*** haze on (PoP1 for SNES) ***/
				CustomRenderCopy (imgexehazeyes, "imgexehazeyes", &loc,
					screen, &dest); break;
			case 18: /*** haze off (PoP1 for SNES) ***/
				CustomRenderCopy (imgexehazeno, "imgexehazeno", &loc,
					screen, &dest); break;
			/*** case 19 ***/
			case 20: /*** no teleport marker ***/
				CustomRenderCopy (imgnomarker, "imgnomarker", &loc,
					screen, &dest); break;
			case 21: /*** kid colors ***/
				CustomRenderCopy (imgkcolors, "imgkcolors", &loc,
					screen, &dest); break;
			case 22: /*** kid colors (black, white) ***/
				if (iKidColorsBW == 0)
				{
					CustomRenderCopy (imgkcolorsb, "imgkcolorsb", &loc, screen, &dest);
				} else {
					CustomRenderCopy (imgkcolorsw, "imgkcolorsw", &loc, screen, &dest);
				}
				break;
			case 23: /*** unchangeable skeletons ***/
				CustomRenderCopy (imgexeskeldis, "imgexeskeldis", &loc,
					screen, &dest); break;
			case 24: /*** guard tab ***/
				CustomRenderCopy (imgexetab, "imgexetab", &loc, screen, &dest); break;
			case 25: /*** status bar sprite ***/
				loc.x = (iStatusBarFrame - 1) * 20;
				CustomRenderCopy (imgstatusbarsprite, "imgstatusbarsprite", &loc,
					screen, &dest); break;
			case 26: /*** guard sprites ***/
				snprintf (sText, MAX_TEXT, "imggs[%i]", iModifier[3]);
				CustomRenderCopy (imggs[iModifier[3]], sText, &loc,
					screen, &dest); break;
			case 27: /*** kid colors (r, l, f) ***/
				switch (iModifier[1])
				{
					case 1:
						CustomRenderCopy (imgkcolorsr, "imgkcolorsr", &loc, screen, &dest);
						break;
					case 2:
						CustomRenderCopy (imgkcolorsl, "imgkcolorsl", &loc, screen, &dest);
						break;
					case 3:
						CustomRenderCopy (imgkcolorsf, "imgkcolorsf", &loc, screen, &dest);
						break;
				}
				break;
		}
	}
}
/*****************************************************************************/
void ShowImageBasic (SDL_Texture *img, int iX, int iY, char *sImageInfo,
	SDL_Renderer *screen, float fMultiply, int iXYScale)
/*****************************************************************************/
{
	/* Usually, fMultiply is either iScale or ZoomGet().
	 *
	 * Also, usually, iXYScale is 1 with iScale and 0 with ZoomGet().
	 *
	 * If you use this function, make sure to verify the image is properly
	 * (re)scaled and (re)positioned when the main window is zoomed ("z")!
	 */

	SDL_Rect dest;
	SDL_Rect loc;
	int iWidth, iHeight;

	if (GetTextureDimensions (img, &iWidth, &iHeight) == 0) { return; }
	loc.x = 0; loc.y = 0; loc.w = iWidth; loc.h = iHeight;
	if (iXYScale == 0)
	{
		dest.x = iX;
		dest.y = iY;
	} else {
		dest.x = iX * fMultiply;
		dest.y = iY * fMultiply;
	}
	dest.w = iWidth * fMultiply;
	dest.h = iHeight * fMultiply;

	/*** This is for the animation. ***/
	if (strcmp (sImageInfo, "imgstatusbarsprite") == 0)
	{
		loc.x = (iStatusBarFrame - 1) * 20;
		loc.w = loc.w / 18;
		dest.w = dest.w / 18;
	}

	if (SDL_RenderCopy (screen, img, &loc, &dest) != 0)
	{
		printf ("[ WARN ] SDL_RenderCopy (%s): %s\n", sImageInfo, SDL_GetError());
	}
}
/*****************************************************************************/
void CmpPrep (char *sBlock, char *sCompare, SDL_Texture **imgcmp,
	SDL_Texture **imgshow)
/*****************************************************************************/
{
	if (strcmp (sBlock, sCompare) == 0)
	{
		imgshow[1] = imgcmp[1];
		imgshow[2] = imgcmp[2];
	}
}
/*****************************************************************************/
int InArea (int iUpperLeftX, int iUpperLeftY,
	int iLowerRightX, int iLowerRightY)
/*****************************************************************************/
{
	if ((iUpperLeftX * iScale <= iXPos) &&
		(iLowerRightX * iScale >= iXPos) &&
		(iUpperLeftY * iScale <= iYPos) &&
		(iLowerRightY * iScale >= iYPos))
	{
		return (1);
	} else {
		return (0);
	}
}
/*****************************************************************************/
int InAreaMap (int iUpperLeftX, int iUpperLeftY,
	int iLowerRightX, int iLowerRightY)
/*****************************************************************************/
{
	if ((iUpperLeftX <= iXPosMap) &&
		(iLowerRightX >= iXPosMap) &&
		(iUpperLeftY <= iYPosMap) &&
		(iLowerRightY >= iYPosMap))
	{
		return (1);
	} else {
		return (0);
	}
}
