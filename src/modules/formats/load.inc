/* Level loading and format conversion. */
/*****************************************************************************/
static void ReadPLVField (int iFd, char *sField, int iSize,
	unsigned char *sBuffer)
/*****************************************************************************/
{
	int iLength;

	if (iSize < 0)
	{
		printf ("[FAILED] Invalid size while reading PLV field %s!\n", sField);
		close (iFd);
		exit (EXIT_ERROR);
	}
	if (iSize == 0)
	{
		sBuffer[0] = '\0';
		return;
	}

	iLength = ReadFromFile (iFd, sField, iSize, sBuffer);
	if (iLength != iSize)
	{
		printf ("[FAILED] Truncated PLV file while reading %s: "
			"expected %i bytes, got %i!\n", sField, iSize, iLength);
		close (iFd);
		exit (EXIT_ERROR);
	}
}
/*****************************************************************************/
void LoadPLV (char *sFileName)
/*****************************************************************************/
{
	int iFd;
	int iRoom;
	int iTile;
	int iTemp;
	int iTemp2;
	int iCalculatedChecksum;
	int iChecksumByte;
	int iUD;
	int iStatic;
	int iDynamic;
	unsigned long luChecksumOffset;
	unsigned long luChecksumRemaining;
	unsigned long luChecksumSum;
	unsigned char sChecksumData[1024];
	ssize_t iChecksumRead;
	char sBinaryFore[9 + 2]; /*** 8 chars, plus \0 ***/
	char sBinaryMod[9 + 2]; /*** 8 chars, plus \0 ***/
	char sBinaryModMore[9 + 2]; /*** 8 chars, plus \0 ***/
	char sString[MAX_DATA + 2];
	char sTemp[100 + 2];
	unsigned long luNumber;
	char sReferenceNr[7 + 2];
	int iFieldOrValue;
	int iForeSize, iModiSize;
	int iForePos, iBackPos;
	int iModDone;
	char sName[7 + 2];
	char sModifiers[100 + 2];
	char sModifiersTemp[100 + 2];
	char sForegrounds[100 + 2];
	char sForegroundsTemp[100 + 2];

	/*** For PoP2 luLevelNr. ***/
	char cFirst;
	char cSecond;
	char sFirstSecond[MAX_TEXT + 2];
	int iFirstSecond;

	/*** Everything on the foreground of the level. ***/
	unsigned char sLevelForeground[960 + 2]; /*** PoP1 only uses 720. ***/
	/*** The modifiers of the level. ***/
	unsigned char sLevelModifier[3840 + 2]; /*** PoP1 only uses 720. ***/

	/*** Used for looping. ***/
	int iLoopPlayer;

	iChanged = 0;

	/*** Open file. ***/
	iFd = open (sFileName, O_RDONLY|O_BINARY);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not open %s: %s!\n", sFileName, strerror (errno));
		printf ("[ INFO ] PR did not (or incorrectly) export this level\n\n");
		exit (EXIT_ERROR);
	}

	/*** Check the Magic ID. ***/
	ReadPLVField (iFd, "Magic ID", 7, sMagicID);
	snprintf (sString, MAX_DATA, "%s", sMagicID);
	if (strcmp (sString, "POP_LVL") != 0)
	{ printf ("[FAILED] This is not a POP level!\n"); exit (EXIT_ERROR); }

	/*** Check the POP Version. ***/
	ReadPLVField (iFd, "POP Version", 1, sPOPVersion);
	if ((iEditPoP == 1) && (sPOPVersion[0] != 0x01))
		{ printf ("[FAILED] This is not a PoP1 level!\n"); exit (EXIT_ERROR); }
	if ((iEditPoP == 2) && (sPOPVersion[0] != 0x02))
		{ printf ("[FAILED] This is not a PoP2 level!\n"); exit (EXIT_ERROR); }

	/*** Check the PLV Version. ***/
	ReadPLVField (iFd, "PLV Version", 1, sPLVVersion);
	if ((sPLVVersion[0] != 0x01) && (iDebug == 1))
	{ printf ("[ INFO ] Strange version detected: %02x\n", sPLVVersion[0]); }

	/*** Load the level number. ***/
	ReadPLVField (iFd, "Level Number", 1, sLevelNumber);
	if (iEditPoP == 1)
	{
		snprintf (sString, MAX_DATA, "%02x", sLevelNumber[0]);
		luLevelNr = strtoul (sString, NULL, 16);
	} else {
		cFirst = sFileName[strlen (sFileName) - 6];
		cSecond = sFileName[strlen (sFileName) - 5];
		snprintf (sFirstSecond, MAX_TEXT, "%c%c", cFirst, cSecond);
		iFirstSecond = atoi (sFirstSecond);
		if ((iFirstSecond >= 0) && (iFirstSecond <= 13))
			{ luLevelNr = iFirstSecond + 1; }
				else { luLevelNr = iFirstSecond - 5; }
	}
	if (iDebug == 1)
	{
		printf ("[ INFO ] The level number is: %lu\n", luLevelNr);
	}

	/*** Load the number of fields. ***/
	ReadPLVField (iFd, "Number Of Fields", 4, sNumberOfFields);
	snprintf (sString, MAX_DATA, "%02x%02x%02x%02x", sNumberOfFields[3],
		sNumberOfFields[2], sNumberOfFields[1], sNumberOfFields[0]);
	luNumber = strtoul (sString, NULL, 16);
	luNumberOfFields = luNumber;
	if (iDebug == 1)
	{
		printf ("[ INFO ] The number of user data fields is: %lu\n", luNumber);
	}

	/*** Load the level size. ***/
	ReadPLVField (iFd, "Level Size", 4, sLevelSize);
	snprintf (sString, MAX_DATA, "%02x%02x%02x%02x", sLevelSize[3],
		sLevelSize[2], sLevelSize[1], sLevelSize[0]);
	luLevelSize = strtoul (sString, NULL, 16);
	if (((iEditPoP == 1) && ((luLevelSize < 2304) || (luLevelSize > 2305))) ||
		((iEditPoP == 2) && (luLevelSize != 12025)))
	{
		printf ("[FAILED] Level has an incorrect size: %lu!\n", luLevelSize);
		exit (EXIT_ERROR);
	}
	if (iDebug == 1)
	{
		printf ("[ INFO ] The level size is: %lu\n", luLevelSize);
	}

	/*** Load the checksum. ***/
	ReadPLVField (iFd, "Checksum", 1, sChecksum);

	/*** Load the level foreground and modifier. ***/
	snprintf (sForegrounds, 100, "%s", "");
	snprintf (sModifiers, 100, "%s", "");
	if (iEditPoP == 1)
		{ iForeSize = 720; iModiSize = 720; }
			else { iForeSize = 960; iModiSize = 3840; }
	ReadPLVField (iFd, "Level Foreground", iForeSize, sLevelForeground);
	ReadPLVField (iFd, "Level Modifier", iModiSize, sLevelModifier);
	for (iRoom = 1; iRoom <= iRooms; iRoom++)
	{
		if (iDebug == 1) { printf ("\nRoom %i:\n\n", iRoom); }
		for (iTile = 0; iTile <= 29; iTile++)
		{
			iForePos = ((iRoom * 30) - 30) + iTile;
			if (iEditPoP == 1)
				{ iBackPos = iForePos; }
					else { iBackPos = ((iRoom * (30 * 4)) - (30 * 4)) + (iTile * 4); }

			/*** foreground ***/
			GetAsEightBits (sLevelForeground[iForePos], sBinaryFore);
			GetForegroundAsName (sBinaryFore, sName);
			iThingA[iRoom][iTile] = (int)sLevelForeground[iForePos];

			/*** Add to sForegrounds. ***/
			if (strcmp (sForegrounds, "") == 0)
			{
				snprintf (sForegrounds, 100, "%s", sName);
			} else {
				snprintf (sForegroundsTemp, 100, "%s", sForegrounds);
				snprintf (sForegrounds, 100, "%s|%s", sForegroundsTemp, sName);
			}

			/*** modifier ***/
			GetAsEightBits (sLevelModifier[iBackPos], sBinaryMod);
			if (iEditPoP == 2)
			{
				GetAsEightBits (sLevelModifier[iBackPos + 1], sBinaryModMore);
				iModifierA[iRoom][iTile][2] = BitsToInt (sBinaryModMore);
				GetAsEightBits (sLevelModifier[iBackPos + 2], sBinaryModMore);
				iModifierA[iRoom][iTile][3] = BitsToInt (sBinaryModMore);
				GetAsEightBits (sLevelModifier[iBackPos + 3], sBinaryModMore);
				iModifierA[iRoom][iTile][4] = BitsToInt (sBinaryModMore);
			}

			iModDone = 0;

			/*** gate or door ***/
			if ((iThingA[iRoom][iTile] == 4) ||
				(iThingA[iRoom][iTile] == 36))
			{
				if (iDebug == 1)
				{
					switch (BitsToInt (sBinaryMod))
					{
						case 1:
							snprintf (sName, 9, "%s", "Open   ");
							break;
						default:
							snprintf (sName, 9, "%s", "Closed ");
							break;
					}
				}
				iModifierA[iRoom][iTile][1] = BitsToInt (sBinaryMod);
				iModDone = 1;
			}

			/*** drop or raise ***/
			if ((iThingA[iRoom][iTile] == 6) ||
				(iThingA[iRoom][iTile] == 15) ||
				(iThingA[iRoom][iTile] == 38) ||
				(iThingA[iRoom][iTile] == 47))
			{
				snprintf (sString, 3 + 6, "%i      ",
					BitsToInt (sBinaryMod) + 1);
				strncpy (sReferenceNr, sString, 7);
				sReferenceNr[7] = '\0';
				snprintf (sName, 9, "%s", sReferenceNr);
				iModifierA[iRoom][iTile][1] = BitsToInt (sBinaryMod);
				iModDone = 1;
			}

			/*** the rest ***/
			if (iModDone == 0)
			{
				GetModifierAsName (BitsToInt (sBinaryFore),
					BitsToInt (sBinaryMod), sName);
				iModifierA[iRoom][iTile][1] = (int)sLevelModifier[iBackPos];
			}

			/*** Add to sModifiers. ***/
			if (strcmp (sModifiers, "") == 0)
			{
				snprintf (sModifiers, 100, "%s", sName);
			} else {
				snprintf (sModifiersTemp, 100, "%s", sModifiers);
				snprintf (sModifiers, 100, "%s|%s", sModifiersTemp, sName);
			}

			/*** Display the room. ***/
			if (iDebug == 1)
			{
				if ((iTile == 9) || (iTile == 19) || (iTile == 29))
				{
					printf ("%s\n", sForegrounds);
					printf ("%s\n", sModifiers);
					if ((iTile == 9) || (iTile == 19))
					{
						for (iTemp = 1; iTemp <= 79; iTemp++) { printf ("-"); }
						printf ("\n");
					}
					snprintf (sForegrounds, 100, "%s", "");
					snprintf (sModifiers, 100, "%s", "");
				}
			}
		}
		PrIfDe ("\n");
	}

	/*** Load first and second door events. ***/
	if (iEditPoP == 1)
	{
		ReadPLVField (iFd, "First Door Events", 256, sFirstDoorEvents);
		ReadPLVField (iFd, "Second Door Events", 256, sSecondDoorEvents);
	} else {
		ReadPLVField (iFd, "PoP2 Door Events", 1280, sPoP2DoorEvents);

		for (iTemp = 0; iTemp < 256; iTemp++)
		{
			iPoP2DoorRoom[iTemp] = sPoP2DoorEvents[(iTemp * 5) + 0];
			iPoP2DoorLocation[iTemp] = sPoP2DoorEvents[(iTemp * 5) + 1];
			iPoP2DoorType[iTemp] = sPoP2DoorEvents[(iTemp * 5) + 2];
			iPoP2DoorLeft[iTemp] = sPoP2DoorEvents[(iTemp * 5) + 3];
			iPoP2DoorRight[iTemp] = sPoP2DoorEvents[(iTemp * 5) + 4];

			/*** Some events in (the original) PoP2 point to non-exist. tiles. ***/
			if ((iPoP2DoorRoom[iTemp] < 1) || (iPoP2DoorRoom[iTemp] > iRooms))
				{ iPoP2DoorRoom[iTemp] = 1; }
			if ((iPoP2DoorLocation[iTemp] < 0) || (iPoP2DoorLocation[iTemp] > 29))
				{ iPoP2DoorLocation[iTemp] = 0; }
		}
	}
	if (iDebug == 1)
	{
		if (iEditPoP == 1)
		{
			for (iTemp = 0; iTemp < 256; iTemp++)
			{
				printf ("[ INFO ] Event %i changes the door in room: %i, location:"
					" %i.", iTemp + 1, EventInfo (iTemp, 1), EventInfo (iTemp, 2));
				switch (EventInfo (iTemp, 3))
				{
					case 1: printf (" (next: yes)\n"); break;
					case 0: printf (" (next: no)\n"); break;
				}
			}
		} else {
			for (iTemp = 0; iTemp < 256; iTemp++)
			{
				printf ("[ INFO ] Event %i changes room: %i, loc: %i."
					" (t: %i, l: %i, r: %i)\n", iTemp + 1, iPoP2DoorRoom[iTemp],
					iPoP2DoorLocation[iTemp], iPoP2DoorType[iTemp],
					iPoP2DoorLeft[iTemp], iPoP2DoorRight[iTemp]);
			}
		}
	}

	/*** Load the room links. ***/
	ReadPLVField (iFd, "Room Links", iRoomLinks, sRoomLinks);
	for (iTemp = 0; iTemp < iRoomLinks; iTemp+=4)
	{
		iRoomConnections[(iTemp / 4) + 1][1] =
			sRoomLinks[iTemp]; /*** left ***/
		iRoomConnections[(iTemp / 4) + 1][2] =
			sRoomLinks[iTemp + 1]; /*** right ***/
		iRoomConnections[(iTemp / 4) + 1][3] =
			sRoomLinks[iTemp + 2]; /*** up ***/
		iRoomConnections[(iTemp / 4) + 1][4] =
			sRoomLinks[iTemp + 3]; /*** down ***/
		if (iDebug == 1)
		{
			printf ("[ INFO ] Room %i is connected to room (0 = none): l%i, "
				"r%i, u%i, d%i\n", (iTemp / 4) + 1, sRoomLinks[iTemp],
				sRoomLinks[iTemp + 1], sRoomLinks[iTemp + 2], sRoomLinks[iTemp + 3]);
		}
	}

	if (iEditPoP == 1)
	{
		/*** Load Unknown I. ***/
		ReadPLVField (iFd, "Unknown I", 64, sUnknownI);
		/*** We want remapped modifiers in all 24 rooms. ***/
		sUnknownI[0] = 0x18;

		/*** number of players ***/
		if (sUnknownI[1] == 0x01)
		{
			iNrPlayers = sUnknownI[2];
			if ((iNrPlayers < 1) || (iNrPlayers > 8))
			{
				printf ("[ WARN ] Invalid # players: %i\n", iNrPlayers);
				if (iNrPlayers < 1) { iNrPlayers = 1; }
				if (iNrPlayers > 8) { iNrPlayers = 8; }
			}
		} else {
			iNrPlayers = 1;
		}
	} else {
		ReadPLVField (iFd, "Last Room", 1, sLastRoom);
		ReadPLVField (iFd, "JEFF", 4, sJEFF);
		ReadPLVField (iFd, "Level Type", 1, sLevelTypeC);
		ReadPLVField (iFd, "Unknown I", 1, sUnknownI);
		ReadPLVField (iFd, "Level Number Events", 1, sLevelInit);
		ReadPLVField (iFd, "Extra Resources", 24, sExtraImgResources);

		if (iDebug == 1)
		{
			printf ("[ INFO ] Extra resources: ");
			for (iTemp = 0; iTemp < 24; iTemp++)
			{
				printf ("%i", sExtraImgResources[iTemp]);
				if (iTemp != 23) { printf (","); }
			}
			printf ("\n");
		}
	}

	/*** Load Start Position (P1). ***/
	ReadPLVField (iFd, "Start Position", 3, sStartPosition);

	/*** player(s) ***/
	for (iLoopPlayer = 1; iLoopPlayer <= 8; iLoopPlayer++)
	{
		arKidU1[iLoopPlayer] = 0xFF; /*** disabled ***/
		arKidU2[iLoopPlayer] = 0xFF; /*** disabled ***/
		arKidU3[iLoopPlayer] = 0xFF; /*** disabled ***/
		arKidU4[iLoopPlayer] = 0xFF; /*** disabled ***/
		arKidClr[iLoopPlayer] = 0x3F; /*** approx. ***/
		arKidRoom[iLoopPlayer] = sStartPosition[0];
		arKidPos[iLoopPlayer] = sStartPosition[1] + 1;
		arKidDir[iLoopPlayer] = FixDir (sStartPosition[2]);
	}
	if (iNrPlayers == 8)
	{
		arKidU1[8] = sUnknownI[3];
		arKidU2[8] = sUnknownI[4];
		arKidU3[8] = sUnknownI[5];
		arKidU4[8] = sUnknownI[6];
		arKidClr[8] = sUnknownI[7];
		arKidRoom[8] = sUnknownI[8];
		arKidPos[8] = sUnknownI[9] + 1;
		arKidDir[8] = FixDir (sUnknownI[10]);
	}
	if (iNrPlayers >= 7)
	{
		arKidU1[7] = sUnknownI[11];
		arKidU2[7] = sUnknownI[12];
		arKidU3[7] = sUnknownI[13];
		arKidU4[7] = sUnknownI[14];
		arKidClr[7] = sUnknownI[15];
		arKidRoom[7] = sUnknownI[16];
		arKidPos[7] = sUnknownI[17] + 1;
		arKidDir[7] = FixDir (sUnknownI[18]);
	}
	if (iNrPlayers >= 6)
	{
		arKidU1[6] = sUnknownI[19];
		arKidU2[6] = sUnknownI[20];
		arKidU3[6] = sUnknownI[21];
		arKidU4[6] = sUnknownI[22];
		arKidClr[6] = sUnknownI[23];
		arKidRoom[6] = sUnknownI[24];
		arKidPos[6] = sUnknownI[25] + 1;
		arKidDir[6] = FixDir (sUnknownI[26]);
	}
	if (iNrPlayers >= 5)
	{
		arKidU1[5] = sUnknownI[27];
		arKidU2[5] = sUnknownI[28];
		arKidU3[5] = sUnknownI[29];
		arKidU4[5] = sUnknownI[30];
		arKidClr[5] = sUnknownI[31];
		arKidRoom[5] = sUnknownI[32];
		arKidPos[5] = sUnknownI[33] + 1;
		arKidDir[5] = FixDir (sUnknownI[34]);
	}
	if (iNrPlayers >= 4)
	{
		arKidU1[4] = sUnknownI[35];
		arKidU2[4] = sUnknownI[36];
		arKidU3[4] = sUnknownI[37];
		arKidU4[4] = sUnknownI[38];
		arKidClr[4] = sUnknownI[39];
		arKidRoom[4] = sUnknownI[40];
		arKidPos[4] = sUnknownI[41] + 1;
		arKidDir[4] = FixDir (sUnknownI[42]);
	}
	if (iNrPlayers >= 3)
	{
		arKidU1[3] = sUnknownI[43];
		arKidU2[3] = sUnknownI[44];
		arKidU3[3] = sUnknownI[45];
		arKidU4[3] = sUnknownI[46];
		arKidClr[3] = sUnknownI[47];
		arKidRoom[3] = sUnknownI[48];
		arKidPos[3] = sUnknownI[49] + 1;
		arKidDir[3] = FixDir (sUnknownI[50]);
	}
	if (iNrPlayers >= 2)
	{
		arKidU1[2] = sUnknownI[51];
		arKidU2[2] = sUnknownI[52];
		arKidU3[2] = sUnknownI[53];
		arKidU4[2] = sUnknownI[54];
		arKidClr[2] = sUnknownI[55];
		arKidRoom[2] = sUnknownI[56];
		arKidPos[2] = sUnknownI[57] + 1;
		arKidDir[2] = FixDir (sUnknownI[58]);
		/***/
		arKidU1[1] = sUnknownI[59];
		arKidU2[1] = sUnknownI[60];
		arKidU3[1] = sUnknownI[61];
		arKidU4[1] = sUnknownI[62];
		arKidClr[1] = sUnknownI[63];
	}
	arKidRoom[1] = sStartPosition[0];
	arKidPos[1] = sStartPosition[1] + 1;
	arKidDir[1] = FixDir (sStartPosition[2]); /*** 1 of 4 (DOS) ***/

	if (iEditPoP != 1)
	{
		if ((luLevelNr == 2) || (luLevelNr == 16) ||
			(((luLevelNr == 1) || (luLevelNr == 15)) && (arKidRoom[1] == 4)) ||
			(((luLevelNr == 6) || (luLevelNr == 20)) && (arKidRoom[1] == 27)) ||
			(((luLevelNr == 10) || (luLevelNr == 24)) && (arKidRoom[1] == 22)) ||
			(((luLevelNr == 14) || (luLevelNr == 28)) && (arKidRoom[1] == 1)))
		{
			if (arKidDir[1] == 0) { arKidDir[1] = 255; } else { arKidDir[1] = 0; }
		}
	}
	if (iDebug == 1)
	{
		printf ("[ INFO ] The kid starts in room: %i, position: %i, turned: "
			"%c\n", arKidRoom[1], arKidPos[1], cShowDirection (arKidDir[1]));
	}

	PrIfDe ("[  OK  ] Checking for broken room links.\n");
	iBrokenRoomLinks = BrokenRoomLinks (1);

	/*** Load Unknown II-IVd, guard data, checkpoints, music. ***/
	if (iEditPoP == 1)
	{
		switch ((int)luLevelNr)
		{
			case 15: /*** potions level ***/
				ReadPLVField (iFd, "Unknown II and III", 3, sUnknownIIandIII); break;
			default:
				ReadPLVField (iFd, "Unknown II and III", 4, sUnknownIIandIII); break;
		}
		ReadPLVField (iFd, "Guard Locations", iRooms, sGuardLocations);
		ReadPLVField (iFd, "Guard Directions", iRooms, sGuardDirections);
		ReadPLVField (iFd, "Unknown IVa and IVb", 48, sUnknownIVaandIVb);
		ReadPLVField (iFd, "Guard Skills", iRooms, sGuardSkills);
		ReadPLVField (iFd, "Unknown IVc", 24, sUnknownIVc);
		ReadPLVField (iFd, "Guard Colors", iRooms, sGuardColors);
		ReadPLVField (iFd, "Unknown IVd", 16, sUnknownIVd);
	} else {
		ReadPLVField (iFd, "Unknown II", 3, sUnknownII);
		ReadPLVField (iFd, "Level Guard Type", 1, sLevelGuardTypeC);
		ReadPLVField (iFd, "Static Guards", iRooms * 116, sStaticGuards);
		ReadPLVField (iFd, "Check Points", 18, sCheckPoints);
		ReadPLVField (iFd, "Dynamic Guards", iRooms * 34, sDynamicGuards);
		ReadPLVField (iFd, "Music", iRooms * 30, sMusic);

		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			iStaticGuards_Amount[iTemp] = sStaticGuards[(iTemp * 116) + 0];
			for (iStatic = 0; iStatic < STATIC; iStatic++)
			{
				iStaticGuards_1_Locations[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 1];
				iStaticGuards_2_Offsets1[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 2];
				iStaticGuards_3_Offsets2[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 3];
				iStaticGuards_4_Directions[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 4];
				iStaticGuards_5_Skills[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 5];
				iStaticGuards_6_Mod[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 6];
				iStaticGuards_7_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 7];
				iStaticGuards_8_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 8];
				iStaticGuards_9_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 9];
				iStaticGuards_10_Colors[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 10];
				iStaticGuards_11_Number[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 11];
				iStaticGuards_12_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 12];
				iStaticGuards_13_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 13];
				iStaticGuards_14_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 14];
				iStaticGuards_15_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 15];
				iStaticGuards_16_Type[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 16];
				iStaticGuards_17_Hitpoints[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 17];
				if (iStaticGuards_17_Hitpoints[iTemp][iStatic] > 128)
				{
					iStaticGuards_17_Hitpoints[iTemp][iStatic]-=128;
				}
				iStaticGuards_18_SkelAct1[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 18];
				iStaticGuards_19_SkelAct2[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 19];
				iStaticGuards_20_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 20];
				iStaticGuards_21_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 21];
				iStaticGuards_22_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 22];
				iStaticGuards_23_Unknown[iTemp][iStatic] =
					sStaticGuards[(iTemp * 116) + (iStatic * 23) + 23];
			}
		}

		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			iDynamicGuards_Sets[iTemp] = sDynamicGuards[(iTemp * 34) + 0];
			iDynamicGuards_Skill[iTemp] = sDynamicGuards[(iTemp * 34) + 1];
			iDynamicGuards_Unknown1[iTemp] = sDynamicGuards[(iTemp * 34) + 2];
			iDynamicGuards_Unknown2[iTemp] = sDynamicGuards[(iTemp * 34) + 3];
			for (iDynamic = 0; iDynamic < DYNAMIC; iDynamic++)
			{
				iDynamicGuards_1_SetNr[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 4];
				iDynamicGuards_2_MaxTog[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 5];
				iDynamicGuards_3_Row[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 6];
				iDynamicGuards_4_Column[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 7];
				iDynamicGuards_5_LatBefore[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 8];
				iDynamicGuards_6_LatBetween[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 9];
				iDynamicGuards_7_CanJump[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 10];
				iDynamicGuards_8_PrinceRow[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 11];
				iDynamicGuards_9_Amount[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 12];
				iDynamicGuards_10_Hitpoints[iTemp][iDynamic] =
					sDynamicGuards[(iTemp * 34) + (iDynamic * 10) + 13];
				if (iDynamicGuards_10_Hitpoints[iTemp][iDynamic] > 128)
				{
					iDynamicGuards_10_Hitpoints[iTemp][iDynamic]-=128;
				}
			}
		}

		for (iTemp = 0; iTemp < 18; iTemp++)
		{
			iCheckPoints[iTemp] = (int)sCheckPoints[iTemp];
		}
	}

	if (iEditPoP == 1)
	{
		/*** Load and display the end code. ***/
		ReadPLVField (iFd, "End Code", 2, sEndCode);
		snprintf (sString, MAX_DATA, "%02x%02x", sEndCode[0], sEndCode[1]);
		if (iDebug == 1)
		{
			printf ("[ INFO ] The end code is (usually 0f09): %s\n", sString);
		}
	}

	/*** Display guard information. ***/
	if (iDebug == 1)
	{
		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			if (iEditPoP == 1)
			{
				if (sGuardLocations[iTemp] <= 29)
				{
					printf ("[ INFO ] A guard in room: %i, location: %i, turned: %c, "
						"skill: %i, color: %i\n", iTemp + 1, sGuardLocations[iTemp] + 1,
						cShowDirection (sGuardDirections[iTemp]), sGuardSkills[iTemp],
						sGuardColors[iTemp]);
					if (((sUnknownIVaandIVb[iTemp] != 255) && (sUnknownIVaandIVb[iTemp]
						!= 0)) || ((sUnknownIVaandIVb[iTemp + 24] != 255) &&
						(sUnknownIVaandIVb[iTemp + 24] != 0)) ||
						((sUnknownIVc[iTemp] != 255) && (sUnknownIVc[iTemp] != 0)))
					{
						printf ("[ INFO ] Extra data for the above guard: "
							"%i|%i|%i\n", sUnknownIVaandIVb[iTemp],
							sUnknownIVaandIVb[iTemp + 24], sUnknownIVc[iTemp]);
					}
				}
			} else {
				printf ("[ INFO ] Static guards in room %i: %i\n",
					iTemp + 1, iStaticGuards_Amount[iTemp]);
				if (iStaticGuards_Amount[iTemp] > 0)
				{
					for (iStatic = 0; iStatic < iStaticGuards_Amount[iTemp]; iStatic++)
					{
						printf ("[ INFO ] Static guard %i: %i|%i|%i|%i|%i|%i|%i|%i|%i|%i"
							"|%i|%i|%i|%i|%i|%i|%i|%i|%i|%i|%i|%i|%i\n", iStatic + 1,
							iStaticGuards_1_Locations[iTemp][iStatic],
							iStaticGuards_2_Offsets1[iTemp][iStatic],
							iStaticGuards_3_Offsets2[iTemp][iStatic],
							iStaticGuards_4_Directions[iTemp][iStatic],
							iStaticGuards_5_Skills[iTemp][iStatic],
							iStaticGuards_6_Mod[iTemp][iStatic],
							iStaticGuards_7_Unknown[iTemp][iStatic],
							iStaticGuards_8_Unknown[iTemp][iStatic],
							iStaticGuards_9_Unknown[iTemp][iStatic],
							iStaticGuards_10_Colors[iTemp][iStatic],
							iStaticGuards_11_Number[iTemp][iStatic],
							iStaticGuards_12_Unknown[iTemp][iStatic],
							iStaticGuards_13_Unknown[iTemp][iStatic],
							iStaticGuards_14_Unknown[iTemp][iStatic],
							iStaticGuards_15_Unknown[iTemp][iStatic],
							iStaticGuards_16_Type[iTemp][iStatic],
							iStaticGuards_17_Hitpoints[iTemp][iStatic],
							iStaticGuards_18_SkelAct1[iTemp][iStatic],
							iStaticGuards_19_SkelAct2[iTemp][iStatic],
							iStaticGuards_20_Unknown[iTemp][iStatic],
							iStaticGuards_21_Unknown[iTemp][iStatic],
							iStaticGuards_22_Unknown[iTemp][iStatic],
							iStaticGuards_23_Unknown[iTemp][iStatic]);
					}
				}

				printf ("[ INFO ] Dynamic guard sets in room %i: %i\n",
					iTemp + 1, iDynamicGuards_Sets[iTemp]);
				if (iDynamicGuards_Sets[iTemp] > 0)
				{
					for (iDynamic = 0; iDynamic < iDynamicGuards_Sets[iTemp]; iDynamic++)
					{
						printf ("[ INFO ] Dynamic guard %i: "
							"%i|%i|%i|%i|%i|%i|%i|%i|%i|%i\n",
							iDynamic + 1,
							iDynamicGuards_1_SetNr[iTemp][iDynamic],
							iDynamicGuards_2_MaxTog[iTemp][iDynamic],
							iDynamicGuards_3_Row[iTemp][iDynamic],
							iDynamicGuards_4_Column[iTemp][iDynamic],
							iDynamicGuards_5_LatBefore[iTemp][iDynamic],
							iDynamicGuards_6_LatBetween[iTemp][iDynamic],
							iDynamicGuards_7_CanJump[iTemp][iDynamic],
							iDynamicGuards_8_PrinceRow[iTemp][iDynamic],
							iDynamicGuards_9_Amount[iTemp][iDynamic],
							iDynamicGuards_10_Hitpoints[iTemp][iDynamic]);
					}
				}
			}
		}
	}

	/*** Display checkpoint information. ***/
	if ((iDebug == 1) && (iEditPoP == 2))
	{
		for (iTemp = 0; iTemp < 9; iTemp++)
		{
			printf ("[ INFO ] Checkpoint %i: %i, %i\n", iTemp + 1,
				iCheckPoints[(iTemp * 2) + 0], iCheckPoints[(iTemp * 2) + 1]);
		}
	}

	/* Display a warning if the PoP2 guard number differs from the guard's
	 * number. Never for (the original) PoP2, and if another level editor
	 * broke this, apoplexy will fix it when saving levels.
	 */
	if (iEditPoP == 2)
	{
		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			if (iStaticGuards_Amount[iTemp] > 0)
			{
				for (iStatic = 0; iStatic < iStaticGuards_Amount[iTemp]; iStatic++)
				{
					if (iStatic != iStaticGuards_11_Number[iTemp][iStatic])
					{
						printf ("[ WARN ] Guard number differs from guard's number:"
							" %i and %i\n", iStatic,
							iStaticGuards_11_Number[iTemp][iStatic]);
					}
				}
			}
		}
	}

	luChecksumOffset = 0;
	luChecksumRemaining = luLevelSize - 1;
	luChecksumSum = 0;
	while (luChecksumRemaining > 0)
	{
		size_t iChecksumChunk;

		iChecksumChunk = (luChecksumRemaining < sizeof (sChecksumData)) ?
			(size_t)luChecksumRemaining : sizeof (sChecksumData);
		iChecksumRead = pread (iFd, sChecksumData, iChecksumChunk,
			(off_t)(19 + luChecksumOffset));
		if (iChecksumRead <= 0)
		{
			printf ("[FAILED] Could not read PLV data for checksum validation!\n");
			close (iFd);
			exit (EXIT_ERROR);
		}
		for (iChecksumByte = 0; iChecksumByte < iChecksumRead; iChecksumByte++)
			{ luChecksumSum += sChecksumData[iChecksumByte]; }
		luChecksumRemaining -= (unsigned long)iChecksumRead;
		luChecksumOffset += (unsigned long)iChecksumRead;
	}
	iCalculatedChecksum = 255 - (int)(luChecksumSum % 256);
	if ((unsigned char)iCalculatedChecksum != sChecksum[0])
	{
		printf ("[FAILED] PLV checksum mismatch: expected %02x, calculated %02x!\n",
			sChecksum[0], (unsigned char)iCalculatedChecksum);
		close (iFd);
		exit (EXIT_ERROR);
	}

	/*** Read the user data. ***/
	ReadPLVField (iFd, "User Data Count", 4, sUserDataCount);
	snprintf (sString, MAX_DATA, "%02x%02x%02x%02x", sUserDataCount[3],
		sUserDataCount[2], sUserDataCount[1], sUserDataCount[0]);
	luNumber = strtoul (sString, NULL, 16);
	if (luNumber > sizeof (sUserData) - 1)
	{
		printf ("[FAILED] PLV user data is too large: %lu bytes!\n", luNumber);
		close (iFd);
		exit (EXIT_ERROR);
	}
	if (iDebug == 1)
	{
		printf ("[ INFO ] The user data count is: %lu\n", luNumber);
	}
	ReadPLVField (iFd, "User Data", (int)luNumber, sUserData);
	snprintf (sString, 100, "%s", "");
	iInformationNr = 0;
	iFieldOrValue = 0;
	for (iTemp = 0; iTemp < (int)luNumber; iTemp++)
	{
		if (sUserData[iTemp] == '\0')
		{
			if (iInformationNr + 1 >=
				(int)(sizeof (sInformation) / sizeof (sInformation[0])))
			{
				printf ("[FAILED] PLV contains too many user data fields!\n");
				close (iFd);
				exit (EXIT_ERROR);
			}
			snprintf (sInformation[iInformationNr + 1][iFieldOrValue], 100, "%s",
				sString);
			snprintf (sString, 100, "%s", "");
			switch (iFieldOrValue)
			{
				case 0:
					iFieldOrValue = 1; break;
				case 1:
					iInformationNr++; iFieldOrValue = 0; break;
			}
		} else {
			snprintf (sTemp, 100, "%s", sString);
			snprintf (sString, 100, "%s%c", sTemp, sUserData[iTemp]);
		}
	}
	if ((iFieldOrValue != 0) || (sString[0] != '\0'))
	{
		printf ("[FAILED] PLV user data ends with an incomplete field!\n");
		close (iFd);
		exit (EXIT_ERROR);
	}
	iUD = 0;
	iTemp2 = 0;
	for (iTemp = 1; iTemp <= iInformationNr; iTemp++)
	{
		if (strcmp (sInformation[iTemp][0], "Editor Name") == 0)
		{
			iUD = iUD + 1;
			if (strcmp (sInformation[iTemp][1], "PR") == 0) { iTemp2++; }
		}
		if (strcmp (sInformation[iTemp][0], "Editor Version") == 0)
		{
			iUD = iUD + 2;
			if (strcmp (sInformation[iTemp][1], "v1.3.1") != 0) { iTemp2++; }
		}
		if (strcmp (sInformation[iTemp][0], "Level Author") == 0)
			{ iUD = iUD + 4; }
		if (strcmp (sInformation[iTemp][0], "Level Title") == 0)
			{ iUD = iUD + 8; }
		if (strcmp (sInformation[iTemp][0], "Level Description") == 0)
			{ iUD = iUD + 16; }
		if (strcmp (sInformation[iTemp][0], "Time Created") == 0)
			{ iUD = iUD + 32; }
		if (strcmp (sInformation[iTemp][0], "Time Last Modified") == 0)
			{ iUD = iUD + 64; }
		if (strcmp (sInformation[iTemp][0], "Original Filename") == 0)
			{ iUD = iUD + 128; }
		if (strcmp (sInformation[iTemp][0], "Original Level Number") == 0)
			{ iUD = iUD + 256; }
		if (iDebug == 1)
		{
			printf ("[ INFO ] %s: %s\n", sInformation[iTemp][0],
				sInformation[iTemp][1]);
		}
	}
	if ((iUD != 511) && (iDebug == 1))
	{
		printf ("[ WARN ] Could not find required User Data: %i\n", iUD);
	}
	if (iTemp2 == 2)
	{
		printf ("[ WARN ] Please use PR 1.3.1 with apoplexy.\n");
	}

	iCurRoom = arKidRoom[1];
	iMod3Hi = 0;
	iMod4Hi = 0;
	iLvlWarning = 0;
	close (iFd);
}
/*****************************************************************************/
void LoadXML (char *sFileName)
/*****************************************************************************/
{
	int iFd;
	int iEOF;
	int iLine;
	int iTemp;
	int iGuardLocation;
	char sLine[MAX_DATA + 2];
	char sDateTime[MAX_DATETIME + 2];
	char sProgram[MAX_DATA + 2];
	char sValue[MAX_DATA + 2];
	char sTag[MAX_DATA + 2];
	int iEndTag;
	int iRoomNumber;
	int iTileNumber;
	int iEventNumber;
	int iFieldNumber;
	char sBitsRoom[8 + 2];
	char sBitsLocation[8 + 2];
	char sBitsNext[8 + 2];
	char sBinaryFDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sBinarySDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sString[MAX_DATA + 2];

	iChanged = 0;

	/*** Open file. ***/
	iFd = open (sFileName, O_RDONLY);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not open %s: %s!\n", sFileName, strerror (errno));
		exit (EXIT_ERROR);
	}

	iLine = 0;
	do {
		iEOF = ReadLineFromFile (iFd, sLine, 1); iLine++;

		/*** XML? ***/
		if ((iLine == 1) && (strcmp (sLine,
			"<?xml version=\"1.0\" encoding=\"UTF-8\" ?>") != 0))
		{
			printf ("[FAILED] Not a proper XML file!\n"); exit (EXIT_ERROR);
		}

		/*** source ***/
		if ((iLine == 2) && (iDebug == 1))
		{
			substr (sLine, 26, 19, sDateTime);
			substr (sLine, 51, strlen (sLine) - 56, sProgram);
			printf ("[ INFO ] Created on %s by %s.\n", sDateTime, sProgram);
		}

		/*** level number ***/
		if (iLine == 3)
		{
			XMLValue (sLine, "number", sValue);
			sLevelNumber[0] = atoi (sValue);
			snprintf (sString, MAX_DATA, "%02x", sLevelNumber[0]);
			luLevelNr = strtoul (sString, NULL, 16);
		}

		/*** rooms ***/
		if (strcmp (sLine, "<rooms>") == 0)
		{
			iEndTag = 0;
			iRoomNumber = 0;
			iTileNumber = -1;
			do {
				iEOF = ReadLineFromFile (iFd, sLine, 1); iLine++;
				if (strcmp (sLine, "</rooms>") == 0) { iEndTag = 1; }
				if ((iEndTag == 0) && (iEOF == 1))
				{
					printf ("[FAILED] Could not find \"</rooms>\"!");
					exit (EXIT_ERROR);
				}
				XMLTag (sLine, sTag);
				if (strcmp (sTag, "room") == 0)
				{
					XMLValue (sLine, "number", sValue);
					iRoomNumber = atoi (sValue);
					iTileNumber = -1;
				}
				if (strcmp (sTag, "tile") == 0)
				{
					iTileNumber++;
					XMLValue (sLine, "element", sValue);
					iThingA[iRoomNumber][iTileNumber] = atoi (sValue);
					XMLValue (sLine, "modifier", sValue);
					iModifierA[iRoomNumber][iTileNumber][1] = atoi (sValue);
				}
				if (strcmp (sTag, "links") == 0)
				{
					XMLValue (sLine, "left", sValue);
					iRoomConnections[iRoomNumber][1] = atoi (sValue);
					XMLValue (sLine, "right", sValue);
					iRoomConnections[iRoomNumber][2] = atoi (sValue);
					XMLValue (sLine, "up", sValue);
					iRoomConnections[iRoomNumber][3] = atoi (sValue);
					XMLValue (sLine, "down", sValue);
					iRoomConnections[iRoomNumber][4] = atoi (sValue);
				}
				if (strcmp (sTag, "guard") == 0)
				{
					XMLValue (sLine, "location", sValue);
					iGuardLocation = atoi (sValue);
					if (iGuardLocation == 0) /*** no guard ***/
					{
						sGuardLocations[iRoomNumber - 1] = 30;
					} else if ((iGuardLocation >= 1) && (iGuardLocation <= 30)) {
						sGuardLocations[iRoomNumber - 1] = iGuardLocation - 1;
					} else {
						printf ("[ WARN ] Incorrect guard location \"%i\" in room %i!\n",
							iGuardLocation, iRoomNumber);
					}
					XMLValue (sLine, "direction", sValue);
					switch (atoi (sValue))
					{
						case 1: sGuardDirections[iRoomNumber - 1] = 0; break;
						case 2: sGuardDirections[iRoomNumber - 1] = 255; break;
						default: printf ("[ WARN ] Unknown guard direction!\n"); break;
					}
					XMLValue (sLine, "skill", sValue);
					sGuardSkills[iRoomNumber - 1] = atoi (sValue);
					XMLValue (sLine, "colors", sValue);
					sGuardColors[iRoomNumber - 1] = atoi (sValue);
				}
			} while (iEndTag == 0);
		}

		/*** events ***/
		if (strcmp (sLine, "<events>") == 0)
		{
			iEndTag = 0;
			iEventNumber = -1;
			do {
				iEOF = ReadLineFromFile (iFd, sLine, 1); iLine++;
				if (strcmp (sLine, "</events>") == 0) { iEndTag = 1; }
				if ((iEndTag == 0) && (iEOF == 1))
				{
					printf ("[FAILED] Could not find \"</events>\"!");
					exit (EXIT_ERROR);
				}
				XMLTag (sLine, sTag);
				if (strcmp (sTag, "event") == 0)
				{
					iEventNumber++;
					XMLValue (sLine, "number", sValue);
					if (atoi (sValue) != iEventNumber + 1)
					{
						printf ("[FAILED] Events not in the correct order!\n");
						exit (EXIT_ERROR);
					}
					XMLValue (sLine, "room", sValue);
					IntToBits (atoi (sValue), sBitsRoom, 5);
					XMLValue (sLine, "location", sValue);
					IntToBits (atoi (sValue) - 1, sBitsLocation, 5);
					XMLValue (sLine, "next", sValue);
					switch (atoi (sValue))
					{
						case 0: sBitsNext[0] = '1'; sBitsNext[1] = '\0'; break;
						case 1: sBitsNext[0] = '0'; sBitsNext[1] = '\0'; break;
						default: printf ("[FAILED] Unknown next value for event %i!\n",
							iEventNumber); exit (EXIT_ERROR);
					}

					sBinarySDoors[0] = sBitsRoom[0];
					sBinarySDoors[1] = sBitsRoom[1];
					sBinarySDoors[2] = sBitsRoom[2];
					sBinarySDoors[3] = '0';
					sBinarySDoors[4] = '0';
					sBinarySDoors[5] = '0';
					sBinarySDoors[6] = '0';
					sBinarySDoors[7] = '0';
					sBinarySDoors[8] = '\0';

					sBinaryFDoors[0] = sBitsNext[0];
					sBinaryFDoors[1] = sBitsRoom[3];
					sBinaryFDoors[2] = sBitsRoom[4];
					sBinaryFDoors[3] = sBitsLocation[0];
					sBinaryFDoors[4] = sBitsLocation[1];
					sBinaryFDoors[5] = sBitsLocation[2];
					sBinaryFDoors[6] = sBitsLocation[3];
					sBinaryFDoors[7] = sBitsLocation[4];
					sBinaryFDoors[8] = '\0';

					sFirstDoorEvents[iEventNumber] = BitsToInt (sBinaryFDoors);
					sSecondDoorEvents[iEventNumber] = BitsToInt (sBinarySDoors);
				}
			} while (iEndTag == 0);
		}

		/*** prince ***/
		XMLTag (sLine, sTag);
		if (strcmp (sTag, "prince") == 0)
		{
			XMLValue (sLine, "room", sValue);
			arKidRoom[1] = strtoul (sValue, NULL, 10);
			XMLValue (sLine, "location", sValue);
			arKidPos[1] = strtoul (sValue, NULL, 10);
			XMLValue (sLine, "direction", sValue);
			switch (atoi (sValue))
			{
				case 1: arKidDir[1] = 0; break;
				case 2: arKidDir[1] = 255; break;
			}
			/*** 2 of 4 (DOS) ***/
			if (((int)luLevelNr == 1) || ((int)luLevelNr == 13))
			{
				if (arKidDir[1] == 0) { arKidDir[1] = 255; } else { arKidDir[1] = 0; }
			}
		}

		/*** userdata ***/
		XMLTag (sLine, sTag);
		if (strcmp (sTag, "userdata") == 0)
		{
			XMLValue (sLine, "fields", sValue);
			luNumberOfFields = atoi (sValue);
			iInformationNr = atoi (sValue);

			/* It's unlikely anyone will ever use more than 255 fields, so
			 * I'm using this cheap solution.
			 */
			sNumberOfFields[0] = iInformationNr;
			sNumberOfFields[1] = 0x00;
			sNumberOfFields[2] = 0x00;
			sNumberOfFields[3] = 0x00;

			iEndTag = 0;
			iFieldNumber = 0;
			do {
				iEOF = ReadLineFromFile (iFd, sLine, 1); iLine++;
				if (strcmp (sLine, "</userdata>") == 0) { iEndTag = 1; }
				if ((iEndTag == 0) && (iEOF == 1))
				{
					printf ("[FAILED] Could not find \"</userdata>\"!");
					exit (EXIT_ERROR);
				}
				XMLTag (sLine, sTag);
				if (strcmp (sTag, "field") == 0)
				{
					iFieldNumber++;
					if (iFieldNumber > (int)luNumberOfFields)
					{
						printf ("[ WARN ] More fields than indicated!\n");
					}
					XMLValue (sLine, "key", sValue);
					snprintf (sInformation[iFieldNumber][0], 100, "%s", sValue);
					XMLValue (sLine, "value", sValue);
					snprintf (sInformation[iFieldNumber][1], 100, "%s", sValue);
				}
			} while (iEndTag == 0);
		}

	} while (iEOF == 0);

	/*** Not in XML files. ***/
	sMagicID[0] = 'P'; sMagicID[1] = 'O'; sMagicID[2] = 'P'; sMagicID[3] = '_';
	sMagicID[4] = 'L'; sMagicID[5] = 'V'; sMagicID[6] = 'L';
	sPOPVersion[0] = 0x01;
	sPLVVersion[0] = 0x01;
	sChecksum[0] = 0x00; /*** Unused. ***/
	if ((int)luLevelNr == 15) /*** potions level ***/
	{
		luLevelSize = 2304;
		sLevelSize[0] = 0x00;
		sLevelSize[1] = 0x09;
		sLevelSize[2] = 0x00;
		sLevelSize[3] = 0x00;
	} else {
		luLevelSize = 2305;
		sLevelSize[0] = 0x01;
		sLevelSize[1] = 0x09;
		sLevelSize[2] = 0x00;
		sLevelSize[3] = 0x00;
	}
	sEndCode[0] = 0x0f;
	sEndCode[1] = 0x09;
	for (iTemp = 0; iTemp < 64; iTemp++) { sUnknownI[iTemp] = 0x00; }
	for (iTemp = 0; iTemp < 4; iTemp++) { sUnknownIIandIII[iTemp] = 0x00; }
	for (iTemp = 0; iTemp < 48; iTemp++) { sUnknownIVaandIVb[iTemp] = 0x00; }
	for (iTemp = 0; iTemp < 24; iTemp++) { sUnknownIVc[iTemp] = 0x00; }
	for (iTemp = 0; iTemp < 16; iTemp++) { sUnknownIVd[iTemp] = 0x00; }

	/*** We want remapped modifiers in all 24 rooms. ***/
	sUnknownI[0] = 0x18;

	iBrokenRoomLinks = BrokenRoomLinks (1);
	iCurRoom = arKidRoom[1];
	iMod3Hi = 0;
	iMod4Hi = 0;
	iLvlWarning = 0;
	close (iFd);
}
/*****************************************************************************/
int GetResourceAddress (int iFd, int iResource)
/*****************************************************************************/
{
	unsigned char sOffset[2 + 2];
	unsigned char sSegment[1 + 2];
	int iOffset, iSegment, iResourceAddress;

	LSeek (iFd, 0x20000 + (3 * iResource));
	ReadFromFile (iFd, "Level Offset", 2, sOffset);
	iOffset = BytesAsLU (sOffset, 2);
	ReadFromFile (iFd, "Level Segment", 1, sSegment);
	iSegment = BytesAsLU (sSegment, 1);
	iResourceAddress = (iSegment * 0x8000) + (iOffset - 0x8000);

	return (iResourceAddress);
}
/*****************************************************************************/
void LoadSMC (int iLevel)
/*****************************************************************************/
{
	int iFd;
	int iRoom;
	int iTile;
	int iTemp;
	char sString[MAX_DATA + 2];
	int iPos;
	char sBitsGuard[100 + 2];
	char sGuardType[100 + 2];
	char sGuardDirection[100 + 2];
	int iLevelAddress;
	int iStoreLevel;
	int iLastResource;
	int iLastResourceLocation;
	char sGuardName[MAX_GUARDNAME + 2];

	/*** Animation. ***/
	int iAnim;
	char sBitsAnim[100 + 2];
	char sAnim[6 + 2];
	char sFloorWall[2 + 2];

	unsigned char sLevelBackgroundS[720 + 2];
	unsigned char sLevelForegroundS[720 + 2];
	unsigned char sLevelModifierS[720 + 2];
	unsigned char sVariousS[244 + 2];

	iChanged = 0;

	luLevelNr = iLevel;

	/*** Open file. ***/
	iFd = open (sSNESFile, O_RDONLY|O_BINARY);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not open %s: %s!\n\n",
			sSNESFile, strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** Store the sizes and compressed data of all levels. ***/
	for (iStoreLevel = 1; iStoreLevel <= 27; iStoreLevel++)
	{
		iStoredLevelsSizes[iStoreLevel] = CompressedLevelSize (iFd, iStoreLevel);
		iLevelAddress = GetResourceAddress (iFd, iStoreLevel + 40);
		LSeek (iFd, iLevelAddress);
		ReadFromFile (iFd, "", iStoredLevelsSizes[iStoreLevel],
			sStoredLevels[iStoreLevel]);
	}

	/* If there are non-level resources in the second save area, saving is
	 * being disabled entirely.
	 */
	if (iEXEType == 0)
		{ iLastResource = 90; } /*** JP ***/
			else { iLastResource = 91; } /*** US and EU ***/
	iLastResourceLocation = GetResourceAddress (iFd, iLastResource);
	if (iLastResourceLocation >= 0xE0A00) { iNoSave = 1; }

	/*** Move to the current level. ***/
	iLevelAddress = GetResourceAddress (iFd, iLevel + 40);
	LSeek (iFd, iLevelAddress);

	iReadFromFile = 0;

	/*** Load the level background, foreground and modifier. ***/
	Decompress (iFd, "Level Background", 720, sLevelBackgroundS);
	Decompress (iFd, "Level Foreground", 720, sLevelForegroundS);
	Decompress (iFd, "Level Modifier", 720, sLevelModifierS);
	for (iRoom = 1; iRoom <= iRooms; iRoom++)
	{
		for (iTile = 0; iTile <= 29; iTile++)
		{
			iPos = ((iRoom * 30) - 30) + iTile;
			iBackA[iRoom][iTile] = (int)sLevelBackgroundS[iPos];
			iThingA[iRoom][iTile] = (int)sLevelForegroundS[iPos];
			iModifierA[iRoom][iTile][1] = (int)sLevelModifierS[iPos];
			iModifierA[iRoom][iTile][2] = 0x00; /*** Unused. ***/
			iModifierA[iRoom][iTile][3] = 0x00; /*** Unused. ***/
			iModifierA[iRoom][iTile][4] = 0x00; /*** Unused. ***/
		}
	}

	/*** Load block information. ***/
	Decompress (iFd, "Block 1", 256, sBlock1);
	Decompress (iFd, "Block 2", 256, sBlock2);
	Decompress (iFd, "Block 3", 256, sBlock3);
	Decompress (iFd, "Block 4", 256, sBlock4);

	/* Extract, store and remove background animation information.
	 * Confusingly enough, the game has this information in sBlock4.
	 * We remove it from sBlock4 here and put it back when saving.
	 * This allows us to change tiles freely when editing levels.
	 */
	for (iAnim = 0; iAnim <= 255; iAnim++)
	{
		IntToBits (sBlock4[iAnim], sBitsAnim, 8);
		substr (sBitsAnim, 0, 6, sAnim);
		substr (sBitsAnim, 6, 2, sFloorWall);
		arAnim[iAnim] = BitsToInt (sAnim);
		sBlock4[iAnim] = BitsToInt (sFloorWall);
	}
	if (iDebug == 1)
	{
		for (iTemp = 0; iTemp < 256; iTemp++)
		{
			if (arAnim[iTemp] != 0x00)
			{
				printf ("[ INFO ] Background 0x%02x is part of animation group %i.\n",
					iTemp, arAnim[iTemp]);
			}
		}
	}

	/* We are not going to work with iThingA or sBlock1-sBlock4. Instead,
	 * we'll use iBlock1A-iBlock4A. When saving, we'll use these to
	 * (re)construct iThingA and sBlock1-sBlock4.
	 */
	for (iRoom = 1; iRoom <= iRooms; iRoom++)
	{
		for (iTile = 0; iTile <= 29; iTile++)
		{
			iBlock1A[iRoom][iTile] = sBlock1[iThingA[iRoom][iTile]];
			iBlock2A[iRoom][iTile] = sBlock2[iThingA[iRoom][iTile]];
			iBlock3A[iRoom][iTile] = sBlock3[iThingA[iRoom][iTile]];
			iBlock4A[iRoom][iTile] = sBlock4[iThingA[iRoom][iTile]];
		}
	}
	arSpecial254[0] = sBlock1[254]; arSpecial255[0] = sBlock1[255];
	arSpecial254[1] = sBlock2[254]; arSpecial255[1] = sBlock2[255];
	arSpecial254[2] = sBlock3[254]; arSpecial255[2] = sBlock3[255];
	arSpecial254[3] = sBlock4[254]; arSpecial255[3] = sBlock4[255];
	ForceSpecialsToMatchEnv();
	if (iDebug == 1)
	{
		printf ("[ INFO ] 254 = %02x %02x %02x %02x\n",
			arSpecial254[0], arSpecial254[1], arSpecial254[2], arSpecial254[3]);
		printf ("[ INFO ] 255 = %02x %02x %02x %02x\n",
			arSpecial255[0], arSpecial255[1], arSpecial255[2], arSpecial255[3]);
	}

	/*** Room links, starting position, Unknown I, guard data, Unknown II. ***/
	Decompress (iFd, "Various", 244, sVariousS);
	substru (sVariousS, 0, 96, sRoomLinks);
	substru (sVariousS, 96, 3, sStartPosition);
	substru (sVariousS, 96+3, 1, sUnknownI);
	substru (sVariousS, 96+3+1, iRooms, sGuardLocations);
	substru (sVariousS, 96+3+1+iRooms, iRooms, sGuardTypesDirections);
	substru (sVariousS, 96+3+1+iRooms+iRooms, iRooms, sGuardSkills);
	substru (sVariousS, 96+3+1+iRooms+iRooms+iRooms, 72, sUnknownII);

	/*** Load the room links. ***/
	for (iTemp = 0; iTemp < iRoomLinks; iTemp++)
	{
		if (sRoomLinks[iTemp] <= 23) { sRoomLinks[iTemp] = sRoomLinks[iTemp] + 1; }
	}
	for (iTemp = 0; iTemp < iRoomLinks; iTemp+=4)
	{
		iRoomConnections[(iTemp / 4) + 1][1] =
			sRoomLinks[iTemp]; /*** left ***/
		iRoomConnections[(iTemp / 4) + 1][2] =
			sRoomLinks[iTemp + 1]; /*** right ***/
		iRoomConnections[(iTemp / 4) + 1][3] =
			sRoomLinks[iTemp + 2]; /*** up ***/
		iRoomConnections[(iTemp / 4) + 1][4] =
			sRoomLinks[iTemp + 3]; /*** down ***/
		if (iDebug == 1)
		{
			printf ("[ INFO ] Room %i is connected to room (254/255 = none): l%i, "
				"r%i, u%i, d%i\n", (iTemp / 4) + 1, sRoomLinks[iTemp],
				sRoomLinks[iTemp + 1], sRoomLinks[iTemp + 2],
				sRoomLinks[iTemp + 3]);
		}
	}

	/*** Load Start Position. ***/
	snprintf (sString, MAX_DATA, "%02x", sStartPosition[0]);
	arKidRoom[1] = strtoul (sString, NULL, 16) + 1;
	snprintf (sString, MAX_DATA, "%02x", sStartPosition[1]);
	arKidPos[1] = strtoul (sString, NULL, 16) + 1;
	snprintf (sString, MAX_DATA, "%02x", sStartPosition[2]);
	arKidDir[1] = strtoul (sString, NULL, 16);
	/*** 1 of 2 (SNES) ***/
	if (((int)luLevelNr == 10) || ((int)luLevelNr == 17))
	{
		if (arKidDir[1] == 0) { arKidDir[1] = 255; } else { arKidDir[1] = 0; }
	}
	/*** jaffar ***/
	if ((arKidRoom[1] == 256) && (arKidPos[1] == 256) && (arKidDir[1] == 255))
	{
		arKidRoom[1] = 1; arKidPos[1] = 28;
	}
	if (iDebug == 1)
	{
		printf ("[ INFO ] The kid starts in room: %i, position: %i, turned: "
			"%c\n", arKidRoom[1], arKidPos[1], cShowDirection (arKidDir[1]));
	}

	/*** Load first and second door events. ***/
	Decompress (iFd, "First Door Events", 256, sFirstDoorEvents);
	Decompress (iFd, "Second Door Events", 256, sSecondDoorEvents);

	if (iDebug == 1)
	{
		for (iTemp = 0; iTemp < 256; iTemp++)
		{
			printf ("[ INFO ] Event %i changes the door in room: %i, location:"
				" %i.", iTemp + 1, EventInfo (iTemp, 1), EventInfo (iTemp, 2));
			switch (EventInfo (iTemp, 3))
			{
				case 1: printf (" (next: yes)\n"); break;
				case 0: printf (" (next: no)\n"); break;
			}
		}
	}

	PrIfDe ("[  OK  ] Checking for broken room links.\n");
	iBrokenRoomLinks = BrokenRoomLinks (1);

	/*** Extract guard types and directions. ***/
	for (iTemp = 0; iTemp < iRooms; iTemp++)
	{
		IntToBits (sGuardTypesDirections[iTemp], sBitsGuard, 8);
		substr (sBitsGuard, 1, 7, sGuardType);
		sGuardTypes[iTemp] = BitsToInt (sGuardType);
		substr (sBitsGuard, 0, 1, sGuardDirection);
		sGuardDirections[iTemp] = BitsToInt (sGuardDirection);
		sGuardColors[iTemp] = -1; /*** Not applicable. ***/
	}

	/*** Display guard information. ***/
	if (iDebug == 1)
	{
		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			if (sGuardLocations[iTemp] <= 29)
			{
				if ((sGuardTypes[iTemp] >= 0x02) && (sGuardTypes[iTemp] <= 0x13))
				{
					snprintf (sGuardName, MAX_GUARDNAME, "%s",
						sGuardNamesSNES[sGuardTypes[iTemp] - 2]);
				} else {
					snprintf (sGuardName, MAX_GUARDNAME, "%s", "?");
				}
				printf ("[ INFO ] Guard; room: %i, loc: %i, type: %s,"
					" S:%i, turned: %c\n", iTemp + 1, sGuardLocations[iTemp] + 1,
					sGuardName, sGuardSkills[iTemp],
					cShowDirection (sGuardDirections[iTemp]));
			}
		}
	}

	/*** No user data. ***/
	iInformationNr = 0;

	if (iDebug == 1)
	{
		printf ("[ INFO ] The compressed level is %i bytes"
			" (%i-%i; 0x%06x-0x%06x).\n", iReadFromFile,
			iLevelAddress, iLevelAddress + iReadFromFile - 1,
			iLevelAddress, iLevelAddress + iReadFromFile - 1);
	}

	iCurRoom = arKidRoom[1];
	iModHi = 1;
	iTempHi = 1;
	iLvlWarning = 0;
	iZSNES = 0;
	close (iFd);

/***
	This is the decompressed level.

	printf ("Level %i:\n", iLevel);
	for (iTemp = 0; iTemp < 720; iTemp++)
		{ printf ("%02x ", sLevelBackgroundS[iTemp]); }
	for (iTemp = 0; iTemp < 720; iTemp++)
		{ printf ("%02x ", sLevelForegroundS[iTemp]); }
	for (iTemp = 0; iTemp < 720; iTemp++)
		{ printf ("%02x ", sLevelModifierS[iTemp]); }
	for (iTemp = 0; iTemp < 256; iTemp++)
		{ printf ("%02x ", sBlock1[iTemp]); }
	for (iTemp = 0; iTemp < 256; iTemp++)
		{ printf ("%02x ", sBlock2[iTemp]); }
	for (iTemp = 0; iTemp < 256; iTemp++)
		{ printf ("%02x ", sBlock3[iTemp]); }
	for (iTemp = 0; iTemp < 256; iTemp++)
		{ printf ("%02x ", sBlock4[iTemp]); }
	for (iTemp = 0; iTemp < 244; iTemp++)
		{ printf ("%02x ", sVariousS[iTemp]); }
	for (iTemp = 0; iTemp < 256; iTemp++)
		{ printf ("%02x ", sFirstDoorEvents[iTemp]); }
	for (iTemp = 0; iTemp < 256; iTemp++)
		{ printf ("%02x ", sSecondDoorEvents[iTemp]); }
	printf ("\n");
***/
}
/*****************************************************************************/
void SaveSMC (int iLevel)
/*****************************************************************************/
{
	int iFd;
	int iRoom;
	int iTile;
	int iPos;
	int iFree;
	int iGotIt;
	int iCheck;
	int iClear;
	unsigned char arCompData[10 + 2][720 + 2];
	int iCompSize[10 + 2];
	int iLevelSize, iComp;
	int iSave;
	int iLevelLoop;
	int iAddress, iSegment, iOffset;
	unsigned char sBytes[2 + 2];
	int iTemp;

	/*** Animation. ***/
	int iAnim;
	char sBitsAnim[100 + 2];
	char sAnim[6 + 2];
	char sFloorWall[2 + 2];

	/*** Save areas. ***/
	int iSaveArea1Start;
	int iSaveArea1Stop;
	int iSaveArea2Start;
	int iSaveArea2Stop;

	unsigned char sLevelBackgroundS[720 + 2];
	unsigned char sLevelForegroundS[720 + 2];
	unsigned char sLevelModifierS[720 + 2];
	unsigned char sVariousS[244 + 2];

	/* Here we (re)construct iThingA and sBlock1-sBlock4, using
	 * iBlock1A-iBlock4A.
	 */
	iFree = 255;
	ForceSpecialsToMatchEnv();
	sBlock1[254] = arSpecial254[0]; sBlock1[255] = arSpecial255[0];
	sBlock2[254] = arSpecial254[1]; sBlock2[255] = arSpecial255[1];
	sBlock3[254] = arSpecial254[2]; sBlock3[255] = arSpecial255[2];
	sBlock4[254] = arSpecial254[3]; sBlock4[255] = arSpecial255[3];
	iFree = 253;
	for (iRoom = 1; iRoom <= iRooms; iRoom++)
	{
		for (iTile = 0; iTile <= 29; iTile++)
		{
			/*** Check if the block-combination is already in sBlock1-4. ***/
			iGotIt = 0;
			for (iCheck = 255; iCheck > iFree; iCheck--)
			{
				if ((iBlock1A[iRoom][iTile] == sBlock1[iCheck]) &&
					(iBlock2A[iRoom][iTile] == sBlock2[iCheck]) &&
					(iBlock3A[iRoom][iTile] == sBlock3[iCheck]) &&
					(iBlock4A[iRoom][iTile] == sBlock4[iCheck]))
				{
					iGotIt = iCheck;
				}
			}

			/*** If it's not yet available, add the block-combination. ***/
			if (iGotIt == 0)
			{
				if (iFree >= 0)
				{
					/*** Add a new block-combination. ***/
					sBlock1[iFree] = iBlock1A[iRoom][iTile];
					sBlock2[iFree] = iBlock2A[iRoom][iTile];
					sBlock3[iFree] = iBlock3A[iRoom][iTile];
					sBlock4[iFree] = iBlock4A[iRoom][iTile];
					iGotIt = iFree;
					iFree--;
				} else {
					/*** Adding is not possible. ***/
					iGotIt = 255; /*** As a fallback. ***/
					printf ("[ WARN ] Cannot save more than 256 different blocks!\n");
				}
			}

			iThingA[iRoom][iTile] = iGotIt;
		}
	}

	/*** Clear unused blocks. Then re-enable background animations. ***/
	if (iFree >= 0)
	{
		for (iClear = iFree; iClear >= 0; iClear--)
		{
			sBlock1[iClear] = 0x00;
			sBlock2[iClear] = 0x00;
			sBlock3[iClear] = 0x00;
			sBlock4[iClear] = 0x00;
		}
	}
	/* Yes, we went through the trouble of storing (remembering)
	 * background animations. However, what we really want is to have
	 * ALL animations enabled for the current environment type.
	 */
	GiveAnimationGroups();
	for (iAnim = 0; iAnim <= 255; iAnim++)
	{
		IntToBits (sBlock4[iAnim], sFloorWall, 2);
		IntToBits (arAnim[iAnim], sAnim, 6);
		snprintf (sBitsAnim, 100, "%s%s", sAnim, sFloorWall);
		sBlock4[iAnim] = BitsToInt (sBitsAnim);
	}

	/*** The level background, foreground and modifier. ***/
	for (iRoom = 1; iRoom <= iRooms; iRoom++)
	{
		for (iTile = 0; iTile <= 29; iTile++)
		{
			iPos = ((iRoom * 30) - 30) + iTile;
			sLevelBackgroundS[iPos] = iBackA[iRoom][iTile];
			sLevelForegroundS[iPos] = iThingA[iRoom][iTile];
			sLevelModifierS[iPos] = iModifierA[iRoom][iTile][1];
		}
	}

	CreateVariousSNES (sVariousS);

	/*** Open file. ***/
	iFd = open (sSNESFile, O_RDWR|O_BINARY, 0600);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not open SMC file: %s!\n", strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** Set the boundaries for the two save areas. ***/
	iSaveArea1Start = GetResourceAddress (iFd, 41);
	iSaveArea1Stop = GetResourceAddress (iFd, 68) - 1;
	iSaveArea2Start = 0xE0A00;
	iSaveArea2Stop = 0xE8000 - 1;

	iAddress = iSaveArea1Start;
	for (iLevelLoop = 1; iLevelLoop <= 27; iLevelLoop++)
	{
		/*** Get the compressed level size. ***/
		if (iLevelLoop == iLevel) /*** Current level. ***/
		{
			for (iComp = 1; iComp <= 10; iComp++)
			{
				for (iTemp = 0; iTemp <= 720; iTemp++)
					{ arCompData[iComp][iTemp] = '\0'; }
			}
			iCompSize[1] = Compress ("Level Background", 720,
				sLevelBackgroundS, arCompData[1]);
			iCompSize[2] = Compress ("Level Foreground", 720,
				sLevelForegroundS, arCompData[2]);
			iCompSize[3] = Compress ("Level Modifier", 720,
				sLevelModifierS, arCompData[3]);
			iCompSize[4] = Compress ("Block 1", 256, sBlock1, arCompData[4]);
			iCompSize[5] = Compress ("Block 2", 256, sBlock2, arCompData[5]);
			iCompSize[6] = Compress ("Block 3", 256, sBlock3, arCompData[6]);
			iCompSize[7] = Compress ("Block 4", 256, sBlock4, arCompData[7]);
			iCompSize[8] = Compress ("Various", 244, sVariousS, arCompData[8]);
			iCompSize[9] = Compress ("First Door Events", 256,
				sFirstDoorEvents, arCompData[9]);
			iCompSize[10] = Compress ("Second Door Events", 256,
				sSecondDoorEvents, arCompData[10]);
			iLevelSize = 0;
			for (iComp = 1; iComp <= 10; iComp++) { iLevelSize+=iCompSize[iComp]; }
		} else { /*** Other levels. ***/
			iLevelSize = iStoredLevelsSizes[iLevelLoop];
		}

		/*** Change the offset. ***/
		iSave = 0;
		if (iAddress < iSaveArea1Stop + 1) /*** In the first save area. ***/
		{
			if (iAddress + iLevelSize <= iSaveArea1Stop)
			{
				iSave = 1;
			} else {
				iAddress = iSaveArea2Start;
				iSave = 1;
			}
		}
		if (iAddress < iSaveArea2Stop + 1) /*** In the second save area. ***/
		{
			if (iAddress + iLevelSize <= iSaveArea2Stop)
			{
				iSave = 1;
			} else {
				printf ("[ WARN ] Not enough room to save all levels!\n");
				iSave = 0;
			}
		}

		if (iSave == 1)
		{
			/*** Save the address. ***/
			LSeek (iFd, 0x20000 + (3 * (40 + iLevelLoop)));
			iSegment = iAddress / 0x8000;
			iOffset = (iAddress % 0x8000) + 0x8000;
			/*** Or, also correct: iAddress - (iSegment * 0x8000) + 0x8000; ***/
			sBytes[0] = (iOffset >> 0) & 0xFF;
			sBytes[1] = (iOffset >> 8) & 0xFF;
			WriteCharByChar (iFd, sBytes, 2);
			sBytes[0] = iSegment;
			WriteCharByChar (iFd, sBytes, 1);

			/*** Save the compressed level. ***/
			LSeek (iFd, iAddress);
			if (iLevelLoop == iLevel) /*** Current level. ***/
			{
				for (iComp = 1; iComp <= 10; iComp++)
				{
					WriteCharByChar (iFd, arCompData[iComp], iCompSize[iComp]);
				}
			} else { /*** Other levels. ***/
				WriteCharByChar (iFd, sStoredLevels[iLevelLoop], iLevelSize);
			}
			iAddress+=iLevelSize;
		}
	}

	close (iFd);

	AlwaysJumpThroughMirror();

	PlaySound ("wav/save.wav");

	iChanged = 0;
}
/*****************************************************************************/
void CreateVariousSNES (unsigned char *sVariousS)
/*****************************************************************************/
{
	unsigned long luKidRoomSave;
	unsigned long luKidPosSave;
	unsigned long luKidDirSave;
	int iTemp;
	char sBitsGuard[100 + 2];
	char sGuardType[7 + 2];
	char sGuardDirection[1 + 2];

	/*** jaffar ***/
	if ((int)luLevelNr == 21)
	{
		luKidRoomSave = 256;
		luKidPosSave = 256;
		luKidDirSave = 255;
	} else {
		luKidRoomSave = arKidRoom[1] - 1;
		luKidPosSave = arKidPos[1] - 1;
		luKidDirSave = arKidDir[1];
		/*** 2 of 2 (SNES) ***/
		if (((int)luLevelNr == 10) || ((int)luLevelNr == 17))
		{
			if (luKidDirSave == 0) { luKidDirSave = 255; } else { luKidDirSave = 0; }
		}
	}

	for (iTemp = 0; iTemp < iRoomLinks; iTemp+=4)
	{
		sRoomLinks[iTemp] =
			iRoomConnections[(iTemp / 4) + 1][1]; /*** left ***/
		sRoomLinks[iTemp + 1] =
			iRoomConnections[(iTemp / 4) + 1][2]; /*** right ***/
		sRoomLinks[iTemp + 2] =
			iRoomConnections[(iTemp / 4) + 1][3]; /*** up ***/
		sRoomLinks[iTemp + 3] =
			iRoomConnections[(iTemp / 4) + 1][4]; /*** down ***/
	}
	for (iTemp = 0; iTemp < iRoomLinks; iTemp++)
	{
		if (sRoomLinks[iTemp] <= 24) { sRoomLinks[iTemp] = sRoomLinks[iTemp] - 1; }
	}

	/*** Compact guard types and directions. ***/
	for (iTemp = 0; iTemp < iRooms; iTemp++)
	{
		IntToBits (sGuardDirections[iTemp], sGuardDirection, 1);
		IntToBits (sGuardTypes[iTemp], sGuardType, 7);
		snprintf (sBitsGuard, 100, "%s%s", sGuardDirection, sGuardType);
		sGuardTypesDirections[iTemp] = BitsToInt (sBitsGuard);
	}

	/*** Room links, starting position, Unknown I, guard data, Unknown II. ***/
	for (iTemp = 0; iTemp < 244; iTemp++)
	{
		if ((iTemp >= 0) && (iTemp < 96))
		{
			sVariousS[iTemp] = sRoomLinks[iTemp];
		}
		if (iTemp == 96)
		{
			sVariousS[iTemp] = luKidRoomSave;
		}
		if (iTemp == 97)
		{
			sVariousS[iTemp] = luKidPosSave;
		}
		if (iTemp == 98)
		{
			sVariousS[iTemp] = luKidDirSave;
		}
		if (iTemp == 99)
		{
			sVariousS[iTemp] = sUnknownI[0];
		}
		if ((iTemp >= 100) && (iTemp < 124))
		{
			sVariousS[iTemp] = sGuardLocations[iTemp - 100];
		}
		if ((iTemp >= 124) && (iTemp < 148))
		{
			sVariousS[iTemp] = sGuardTypesDirections[iTemp - 124];
		}
		if ((iTemp >= 148) && (iTemp < 172))
		{
			sVariousS[iTemp] = sGuardSkills[iTemp - 148];
		}
		if ((iTemp >= 172) && (iTemp < 244))
		{
			sVariousS[iTemp] = sUnknownII[iTemp - 172];
		}
	}
}
/*****************************************************************************/
void Decompress (int iFd, char *sWhat, int iNeed,
	unsigned char *sDecompressed)
/*****************************************************************************/
{
	unsigned char sByte[1 + 2];
	unsigned char sTwoByte[2 + 2];
	int iX, iY, iD, iA;
	int iTemp;
	int iHave;

	if ((iDebug == 1) && (strcmp (sWhat, "") != 0))
		{ printf ("[  OK  ] Loading: %s\n", sWhat); }

	/*** You cannot use snprintf for this (\0 values). ***/
	for (iTemp = 0; iTemp < iNeed; iTemp++) { sDecompressed[iTemp] = '\0'; }
	/* Previously used:
	 * for (iTemp = 0; iTemp < (int)strlen ((char *)sDecompressed); iTemp++)
	 */

	iHave = 0;
	while (iHave < iNeed)
	{
		ReadFromFile (iFd, "", 1, sByte);
		iX = sByte[0];
		if (iX >= 128)
		{
			for (iTemp = 1; iTemp <= iX - 128; iTemp++)
			{
				ReadFromFile (iFd, "", 1, sByte);
				sDecompressed[iHave] = sByte[0];
				iHave++;
			}
		} else {
			ReadFromFile (iFd, "", 1, sByte);
			iY = sByte[0];
			if (iY == 0) { iY = 256; }
			switch (iX)
			{
				case 1:
					ReadFromFile (iFd, "", 1, sByte);
					iD = sByte[0];
					for (iTemp = 1; iTemp <= iY; iTemp++)
					{
						sDecompressed[iHave] = iD;
						iHave++;
					}
					break;
				case 2:
					ReadFromFile (iFd, "", 1, sByte);
					iD = sByte[0];
					for (iTemp = 1; iTemp <= iY; iTemp++)
					{
						sDecompressed[iHave] = iD;
						iHave++;
						iD++;
					}
					break;
				case 3:
					ReadFromFile (iFd, "", 1, sByte);
					iD = sByte[0];
					for (iTemp = 1; iTemp <= iY; iTemp++)
					{
						sDecompressed[iHave] = iD;
						iHave++;
						iD--;
					}
					break;
				case 4:
					ReadFromFile (iFd, "", 1, sByte);
					iA = sByte[0];
					for (iTemp = 1; iTemp <= iY; iTemp++)
					{
						sDecompressed[iHave] = sDecompressed[iA + iTemp - 1];
						iHave++;
					}
					break;
				case 5:
					ReadFromFile (iFd, "", 2, sTwoByte);
					iA = BytesAsLU (sTwoByte, 2);
					for (iTemp = 1; iTemp <= iY; iTemp++)
					{
						sDecompressed[iHave] = sDecompressed[iA + iTemp - 1];
						iHave++;
					}
					break;
				default:
					printf ("[FAILED] Strange value for iX (%s): %i!\n", sWhat, iX);
					exit (EXIT_ERROR);
					break;
			}
		}
	}
}
/*****************************************************************************/
int Compress (char *sWhat, int iNeed, unsigned char *sToCompress,
	unsigned char *sCompressed)
/*****************************************************************************/
{
	/* Pr1SnesLevEd and apoplexy differ from the original game. For example,
	 * 01 01 01 00 00 00 is compressed to 01 03 01 01 03 00 in the original
	 * game, but Pr1SnesLevEd and apoplexy use 86 01 01 01 00 00 00.
	 */

	int iHave;
	int iDataLength;
	int arLengthX[4 + 2];
	int iTemp;
	int iLength;
	int iSame;
	int iX;
	unsigned char sData[500 + 2];
	int iCopy;
	unsigned char sToAdd[MAX_TOWRITE + 2];
	int iOut1, iOut2;
	int iSize;

	iHave = 0;
	iDataLength = 0;
	iSize = 0;

	if ((iDebug == 1) && (strcmp (sWhat, "") != 0))
	{
		printf ("[ INFO ] Compressing: %s\n", sWhat);
	}
	iSame = 0; /*** To prevent warnings. ***/
	while (iHave < iNeed)
	{
		/*** Reset all X lengths to 0. ***/
		for (iTemp = 0; iTemp <= 4; iTemp++)
		{
			arLengthX[iTemp] = 0;
		}

		/* Store the length for method X = 1.
		 * This is for a string of the same characters.
		 */
		for (iLength = 0; iLength < 256; iLength++)
		{
			/*** If adding more would exceed what we need, then break. ***/
			if (iHave + iLength + 1 >= iNeed)
				{ break; }

			/*** If not the same, then break. ***/
			if (sToCompress[iHave + iLength] != sToCompress[iHave + iLength + 1])
				{ break; }
		}
		if (iLength > 3) { arLengthX[1] = iLength; }

		/* Store the length for method X = 2.
		 * This is for a string of decreasing characters.
		 */
		for (iLength = 0; iLength < 256; iLength++)
		{
			/*** If adding more would exceed what we need, then break. ***/
			if (iHave + iLength + 1 >= iNeed)
				{ break; }

			/*** If not decreasing, then break. ***/
			if (sToCompress[iHave + iLength] + 1 != sToCompress[iHave + iLength + 1])
				{ break; }
		}
		if (iLength > 3) { arLengthX[2] = iLength; }

		/* Store the length for method X = 3.
		 * This is for a string of increasing characters.
		 */
		for (iLength = 0; iLength < 256; iLength++)
		{
			/*** If adding more would exceed what we need, then break. ***/
			if (iHave + iLength + 1 >= iNeed)
				{ break; }

			/*** If not increasing, then break. ***/
			if (sToCompress[iHave + iLength] - 1 != sToCompress[iHave + iLength + 1])
				{ break; }
		}
		if (iLength > 3) { arLengthX[3] = iLength; }

		/* Store the length for method X = 4 (and 5).
		 * This is for a copied string of characters.
		 */
		for (iCopy = 0; iCopy < iHave; iCopy++)
		{
			for (iLength = 0; iLength < 256; iLength++)
			{
				if (iHave + iLength >= iNeed)
					{ break; }

				if (sToCompress[iHave + iLength] != sToCompress[iCopy + iLength])
					{ break; }
			}
			if ((iLength > arLengthX[4]) && ((iLength > 4) || ((iCopy < 255) &&
				(iLength > 3))))
			{
				iSame = iCopy;
				arLengthX[4] = iLength;
			}
		}

		/*** Store the X method with the greatest length. ***/
		iLength = 0;
		iX = 0;
		for (iTemp = 1; iTemp <= 4; iTemp++)
		{
			if (arLengthX[iTemp] > iLength)
			{
				iX = iTemp;
				iLength = arLengthX[iTemp];
			}
		}

		if (iLength < 2)
		{ /*** Simple copy. ***/
			sData[iDataLength] = sToCompress[iHave];
			iDataLength++;
			iHave++;
			if (iDataLength == 127)
			{
				sToAdd[0] = (unsigned char)(iDataLength + 128);
				iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
				iSize+=AddCharByChar (sCompressed, iSize, sData, iDataLength);
				iDataLength = 0;
			}
		} else { /*** Compress. ***/
			if (iDataLength > 0)
			{
				sToAdd[0] = (unsigned char)(iDataLength + 128);
				iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
				iSize+=AddCharByChar (sCompressed, iSize, sData, iDataLength);
				iDataLength = 0;
			}

			if (iX == 4)
			{
				if (iSame >= 256) /*** X = 5 ***/
				{
					iX = 5;
					SSLittleEndianToHexToInts (iSame, &iOut1, &iOut2);
					sToAdd[0] = (unsigned char)iX;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
					sToAdd[0] = (unsigned char)iLength;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
					sToAdd[0] = (unsigned char)iOut2;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
					sToAdd[0] = (unsigned char)iOut1;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
					/* Or, also correct:
					 * iSize+=AddCharByChar (sCompressed, iSize, &iSame, 2);
					 */
				} else { /*** X = 4 ***/
					sToAdd[0] = (unsigned char)iX;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
					sToAdd[0] = (unsigned char)iLength;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
					sToAdd[0] = (unsigned char)iSame;
					iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
				}
			} else {
				sToAdd[0] = (unsigned char)iX;
				iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
				sToAdd[0] = (unsigned char)iLength;
				iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
				sToAdd[0] = (unsigned char)sToCompress[iHave];
				iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
			}
			iHave+=iLength;
		}
	}

	/*** If there is still data to add, add it without compression. ***/
	if (iDataLength > 0)
	{
		sToAdd[0] = (unsigned char)(iDataLength + 128);
		iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
		iSize+=AddCharByChar (sCompressed, iSize, sData, iDataLength);
	}

	/*** Fill the rest with 0x00. ***/
	while (iHave < iNeed)
	{
		sToAdd[0] = (unsigned char)0x00;
		iSize+=AddCharByChar (sCompressed, iSize, sToAdd, 1);
	}

	return (iSize);
}
/*****************************************************************************/
int EventInfo (int iNr, int iType)
/*****************************************************************************/
{
	char sBinaryFDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sBinarySDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sTemp[MAX_DATA + 2];

	GetAsEightBits (sFirstDoorEvents[iNr], sBinaryFDoors);
	GetAsEightBits (sSecondDoorEvents[iNr], sBinarySDoors);

	switch (iType)
	{
		case 1: /*** room ***/
			snprintf (sTemp, MAX_DATA, "%c%c%c%c%c", sBinarySDoors[0],
				sBinarySDoors[1], sBinarySDoors[2], sBinaryFDoors[1],
				sBinaryFDoors[2]);
			if (iEditPoP == 3)
			{
				return (BitsToInt (sTemp) + 1);
			} else {
				return (BitsToInt (sTemp));
			}
			break;
		case 2: /*** location ***/
			snprintf (sTemp, MAX_DATA, "%c%c%c%c%c", sBinaryFDoors[3],
				sBinaryFDoors[4], sBinaryFDoors[5], sBinaryFDoors[6],
				sBinaryFDoors[7]);
			return (BitsToInt (sTemp) + 1); break;
		case 3: /*** next ***/
			switch (sBinaryFDoors[0])
			{
				case '0': return (1); break;
				case '1': return (0); break;
			}
			break;
		default:
			printf ("[ WARN ] Strange event info type: %i!\n", iType);
			break;
	}

	return (-1);
}
/*****************************************************************************/
int ReadFromFile (int iFd, char *sWhat, int iSize, unsigned char *sRetString)
/*****************************************************************************/
{
	int iLength;
	int iRead;
	char sRead[1 + 2];
	int iEOF;

	if ((iDebug == 1) && (strcmp (sWhat, "") != 0))
	{
		printf ("[  OK  ] Loading: %s\n", sWhat);
	}
	iLength = 0;
	iEOF = 0;
	do {
		iRead = read (iFd, sRead, 1);
		switch (iRead)
		{
			case -1:
				printf ("[FAILED] Could not read (1): %s!\n", strerror (errno));
				exit (EXIT_ERROR);
				break;
			case 0: PrIfDe ("[ INFO ] End of level file\n"); iEOF = 1; break;
			default:
				sRetString[iLength] = sRead[0];
				iLength++;
				break;
		}
	} while ((iLength < iSize) && (iEOF == 0));
	sRetString[iLength] = '\0';

	iReadFromFile+=iLength;

	return (iLength);
}
/*****************************************************************************/
int ReadLineFromFile (int iFd, char *sRetString, int iLtrim)
/*****************************************************************************/
{
	int iLength;
	int iRead;
	char sRead[1 + 2];
	int iEOF;
	int iEOL;
	char sRetNew[MAX_DATA + 2];
	char sRetTemp[MAX_DATA + 2];
	int iTemp;
	int iCount;

	iLength = 0;
	iEOF = 0;
	iEOL = 0;

	do {
		iRead = read (iFd, sRead, 1);
		switch (iRead)
		{
			case -1:
				printf ("[FAILED] Could not read (2): %s!\n", strerror (errno));
				exit (EXIT_ERROR);
				break;
			case 0: iEOF = 1; break;
			default:
				if (sRead[0] == '\n')
				{
					iEOL = 1;
				} else {
					sRetString[iLength] = sRead[0];
					iLength++;
				}
				break;
		}
	} while ((iEOL == 0) && (iEOF == 0) && (iLength < MAX_DATA));
	sRetString[iLength] = '\0';

	/*** Left trim tabs and spaces. ***/
	if (iLtrim == 1)
	{
		snprintf (sRetNew, MAX_DATA, "%s", "");
		iCount = 0;
		for (iTemp = 0; iTemp < (int)strlen (sRetString); iTemp++)
		{
			if ((iCount != 0) || ((sRetString[iTemp] != '\t') &&
				(sRetString[iTemp] != ' ')))
			{
				snprintf (sRetTemp, MAX_DATA, "%s", sRetNew);
				snprintf (sRetNew, MAX_DATA, "%s%c", sRetTemp, sRetString[iTemp]);
				iCount++;
			}
		}
		snprintf (sRetString, MAX_DATA, "%s", sRetNew);
	}

	switch (iEOF)
	{
		case 1: return (1); break;
		default: return (0); break;
	}
}
/*****************************************************************************/
void GetAsEightBits (unsigned char cChar, char *sBinary)
/*****************************************************************************/
{
	int i = CHAR_BIT;
	int iTemp;

	iTemp = 0;
	while (i > 0)
	{
		i--;
		if (cChar&(1 << i))
		{
			sBinary[iTemp] = '1';
		} else {
			sBinary[iTemp] = '0';
		}
		iTemp++;
	}
	sBinary[iTemp] = '\0';
}
/*****************************************************************************/
int BitsToInt (char *sString)
/*****************************************************************************/
{
	/*** Converts binary to decimal. ***/
	/*** Example: 11111111 to 255 ***/

	int iTemp = 0;

	for (; *sString; iTemp = (iTemp << 1) | (*sString++ - '0'));
	return (iTemp);
}
/*****************************************************************************/
void IntToBits (int iInt, char *sOutput, int iBits)
/*****************************************************************************/
{
	/*** Converts decimal to exactly iBits bits. ***/
	/*** Example: 255 to 11111111 ***/

	unsigned long luScale;
	unsigned long luFinal;
	int iTemp;
	int iDigit;
	char sOutputTemp[MAX_DATA + 2];

	iTemp = iInt;
	luScale = 1;
	luFinal = 0;

	while (iTemp > 0)
	{
		iDigit = iTemp % 2;
		luFinal+=iDigit * luScale;
		iTemp = iTemp / 2;
		luScale = luScale * 10;
	}

	snprintf (sOutput, MAX_DATA, "%lu", luFinal);
	if ((int)strlen (sOutput) != iBits)
	{
		do {
			snprintf (sOutputTemp, MAX_DATA, "%s", sOutput);
			snprintf (sOutput, MAX_DATA, "0%s", sOutputTemp);
		} while ((int)strlen (sOutput) != iBits);
	}
}
/*****************************************************************************/
void GetForegroundAsName (char *sBinaryFore, char *sName)
/*****************************************************************************/
{
	char sPart[6 + 2];

	strncpy (sPart, sBinaryFore + 3, 5);
	sPart[5]='\0';
	if (strcmp (sPart, "00000") == 0) { snprintf (sName, 9, "%s", "Empty  "); }
	if (strcmp (sPart, "00001") == 0) { snprintf (sName, 9, "%s", "Floor  "); }
	if (strcmp (sPart, "00010") == 0) { snprintf (sName, 9, "%s", "Spikes "); }
	if (strcmp (sPart, "00011") == 0) { snprintf (sName, 9, "%s", "Pillar "); }
	if (strcmp (sPart, "00100") == 0) { snprintf (sName, 9, "%s", "Gate   "); }
	if (strcmp (sPart, "00101") == 0) { snprintf (sName, 9, "%s", "StckBtn"); }
	if (strcmp (sPart, "00110") == 0) { snprintf (sName, 9, "%s", "DropBtn"); }
	if (strcmp (sPart, "00111") == 0) { snprintf (sName, 9, "%s", "Tpstry "); }
	if (strcmp (sPart, "01000") == 0) { snprintf (sName, 9, "%s", "BBgpilr"); }
	if (strcmp (sPart, "01001") == 0) { snprintf (sName, 9, "%s", "TBgpilr"); }
	if (strcmp (sPart, "01010") == 0) { snprintf (sName, 9, "%s", "Potion "); }
	if (strcmp (sPart, "01011") == 0)
	{
		if (sBinaryFore[2] == '1')
			{ snprintf (sName, 9, "%s", "LoosStk"); }
				else { snprintf (sName, 9, "%s", "LoosBrd"); }
	}
	if (strcmp (sPart, "01100") == 0) { snprintf (sName, 9, "%s", "TpstryT"); }
	if (strcmp (sPart, "01101") == 0) { snprintf (sName, 9, "%s", "Mirror "); }
	if (strcmp (sPart, "01110") == 0) { snprintf (sName, 9, "%s", "Debris "); }
	if (strcmp (sPart, "01111") == 0) { snprintf (sName, 9, "%s", "RaisBtn"); }
	if (strcmp (sPart, "10000") == 0) { snprintf (sName, 9, "%s", "ExitLft"); }
	if (strcmp (sPart, "10001") == 0) { snprintf (sName, 9, "%s", "ExitRgt"); }
	if (strcmp (sPart, "10010") == 0) { snprintf (sName, 9, "%s", "Chomper"); }
	if (strcmp (sPart, "10011") == 0) { snprintf (sName, 9, "%s", "Torch  "); }
	if (strcmp (sPart, "10100") == 0) { snprintf (sName, 9, "%s", "Wall   "); }
	if (strcmp (sPart, "10101") == 0) { snprintf (sName, 9, "%s", "Skeletn"); }
	if (strcmp (sPart, "10110") == 0) { snprintf (sName, 9, "%s", "Sword  "); }
	if (strcmp (sPart, "10111") == 0) { snprintf (sName, 9, "%s", "BcnyLft"); }
	if (strcmp (sPart, "11000") == 0) { snprintf (sName, 9, "%s", "BcnyRgt"); }
	if (strcmp (sPart, "11001") == 0) { snprintf (sName, 9, "%s", "LcePilr"); }
	if (strcmp (sPart, "11010") == 0) { snprintf (sName, 9, "%s", "LceSprt"); }
	if (strcmp (sPart, "11011") == 0) { snprintf (sName, 9, "%s", "SmalLce"); }
	if (strcmp (sPart, "11100") == 0) { snprintf (sName, 9, "%s", "LceLft "); }
	if (strcmp (sPart, "11101") == 0) { snprintf (sName, 9, "%s", "LceRgt "); }
	if (strcmp (sPart, "11110") == 0) { snprintf (sName, 9, "%s", "TorchDb"); }
	if (strcmp (sPart, "11111") == 0) { snprintf (sName, 9, "%s", "Null   "); }
}
/*****************************************************************************/
void GetModifierAsName (int iFore, int iMod, char *sName)
/*****************************************************************************/
{
	int iForeR;

	iForeR = iFore;
	if (iForeR >= 192) { iForeR-=192; }
	if (iForeR >= 128) { iForeR-=128; }
	if (iForeR >= 64) { iForeR-=64; }
	if (iForeR >= 32) { iForeR-=32; }

	snprintf (sName, 9, "%s", "???????");
	switch (iForeR)
	{
		case 0:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "+Not-Bl"); break;
				case 1: snprintf (sName, 9, "%s", "+Spt1-N"); break;
				case 2: snprintf (sName, 9, "%s", "+Spt2-D"); break;
				case 3: snprintf (sName, 9, "%s", "Window "); break;
				case 6: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 78: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 144: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 255: snprintf (sName, 9, "%s", "+Spt3-B"); break;
			}
			break;
		case 1:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "+Not-Bl"); break;
				case 1: snprintf (sName, 9, "%s", "+Spt1-N"); break;
				case 2: snprintf (sName, 9, "%s", "+Spt2-D"); break;
				case 3: snprintf (sName, 9, "%s", "Window "); break;
				case 6: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 78: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 144: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 255: snprintf (sName, 9, "%s", "+Spt3-B"); break;
			}
			break;
		case 2:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "Normal "); break;
				case 1: snprintf (sName, 9, "%s", "BarelyO"); break;
				case 2: snprintf (sName, 9, "%s", "HalfOut"); break;
				case 3: snprintf (sName, 9, "%s", "FulyOut"); break;
				case 4: snprintf (sName, 9, "%s", "FulyOut"); break;
				case 5: snprintf (sName, 9, "%s", "Out    "); break;
				case 6: snprintf (sName, 9, "%s", "Out    "); break;
				case 7: snprintf (sName, 9, "%s", "HalfOut"); break;
				case 8: snprintf (sName, 9, "%s", "BarelyO"); break;
				case 9: snprintf (sName, 9, "%s", "Disabld"); break;
			}
			break;
		case 3: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 4:
			switch (iMod)
			{
				/*** says the documentation ***/
				case 0: snprintf (sName, 9, "%s", "Closed "); break;
				case 1: snprintf (sName, 9, "%s", "Open   "); break;
				/*** says the game ***/
				case 2: snprintf (sName, 9, "%s", "Closed "); break;
			}
			break;
		case 5: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 6: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 7:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "-WithLt"); break;
				case 1: snprintf (sName, 9, "%s", "-AlterD"); break;
				case 2: snprintf (sName, 9, "%s", "-Normal"); break;
				case 3: snprintf (sName, 9, "%s", "-Black "); break;
				case 4: snprintf (sName, 9, "%s", "-Black "); break;
				case 5: snprintf (sName, 9, "%s", "-AltDes"); break;
				case 6: snprintf (sName, 9, "%s", "-WthBtm"); break;
				case 7: snprintf (sName, 9, "%s", "-WthWin"); break;
			}
			break;
		case 8: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 9: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 10:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "Empty  "); break;
				case 1: snprintf (sName, 9, "%s", "HealthP"); break;
				case 2: snprintf (sName, 9, "%s", "Life   "); break;
				case 3: snprintf (sName, 9, "%s", "FeatFal"); break;
				case 4: snprintf (sName, 9, "%s", "Invert "); break;
				case 5: snprintf (sName, 9, "%s", "Poison "); break;
				case 6: snprintf (sName, 9, "%s", "Open   "); break;
				case 32: snprintf (sName, 9, "%s", "PRINCES"); break;
				case 64: snprintf (sName, 9, "%s", "PRINCES"); break;
				case 160: snprintf (sName, 9, "%s", "PRINCES"); break;
			}
			break;
		case 11: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 12:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "-WithLt"); break;
				case 1: snprintf (sName, 9, "%s", "-AlterD"); break;
				case 2: snprintf (sName, 9, "%s", "-Normal"); break;
				case 3: snprintf (sName, 9, "%s", "-Black "); break;
			}
			break;
		case 13: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 14: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 15: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 16: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 17:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "Always "); break;
				case 255: snprintf (sName, 9, "%s", "POTIONS"); break;
			}
			break;
		case 18:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "Normal "); break;
				case 1: snprintf (sName, 9, "%s", "HalfOpn"); break;
				case 2: snprintf (sName, 9, "%s", "Closed "); break;
				case 3: snprintf (sName, 9, "%s", "PartOpn"); break;
				case 4: snprintf (sName, 9, "%s", "ExtrOpn"); break;
				case 5: snprintf (sName, 9, "%s", "StckOpn"); break;
			}
			break;
		case 19: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 20:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "+Norm-B"); break;
				case 1: snprintf (sName, 9, "%s", "+Norm-N"); break;
			}
			break;
		case 21: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 22: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 23: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 24: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 25: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 26: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 27: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 28: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 29: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 30: if (iMod == 0) { snprintf (sName, 9, "%s", "Always "); } break;
		case 31:
			switch (iMod)
			{
				case 0: snprintf (sName, 9, "%s", "Always "); break;
				case 253: snprintf (sName, 9, "%s", "POTIONS"); break;
				case 255: snprintf (sName, 9, "%s", "POTIONS"); break;
			}
			break;
	}
}
