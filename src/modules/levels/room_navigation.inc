/* Room navigation, maps, and room display. */
/*****************************************************************************/
void EventDoor (int iX, int iY)
/*****************************************************************************/
{
	char sBinaryFDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sTempBinary[9 + 2]; /*** 8 chars, plus \0 ***/

	/* This part is kind of complicated. Only some bits have
	 * to be changed, so we first convert the event to bits,
	 * change some of them, and then convert them all back.
	 */
	GetAsEightBits (sFirstDoorEvents[iChangeEvent],
		sBinaryFDoors);
	GetAsEightBits ((((iY - 1) * 10) + iX - 1),
		sTempBinary);
	sBinaryFDoors[3] = sTempBinary[3];
	sBinaryFDoors[4] = sTempBinary[4];
	sBinaryFDoors[5] = sTempBinary[5];
	sBinaryFDoors[6] = sTempBinary[6];
	sBinaryFDoors[7] = sTempBinary[7];
	sFirstDoorEvents[iChangeEvent] =
		BitsToInt (sBinaryFDoors);
	PlaySound ("wav/check_box.wav");
	iChanged++;
}
/*****************************************************************************/
void EventNext (int iNoNext)
/*****************************************************************************/
{
	char sBinaryFDoors[9 + 2]; /*** 8 chars, plus \0 ***/

	/* This part is kind of complicated. Only one bit has
	 * to be changed, so we first convert the event to bits,
	 * change one of them, and then convert them all back.
	 */
	GetAsEightBits (sFirstDoorEvents[iChangeEvent],
		sBinaryFDoors);
	switch (iNoNext)
	{
		case 1: sBinaryFDoors[0] = '1'; break;
		case 0: sBinaryFDoors[0] = '0'; break;
	}
	sFirstDoorEvents[iChangeEvent] =
		BitsToInt (sBinaryFDoors);
	PlaySound ("wav/check_box.wav");
	iChanged++;
}
/*****************************************************************************/
void RunLevel (int iLevel)
/*****************************************************************************/
{
	int iFd;
	char sToWrite[MAX_TOWRITE + 2];
	SDL_Thread *princethread;

	if (((iLevel != 15) && (iLevel != 0) && (iEditPoP == 1)) ||
		(iEditPoP == 2))
	{
		/*** Create batch file. ***/
		if (iEditPoP == 1)
		{
			if (iUsesNative == 0)
			{
				iFd = open (BATCH_FILE, O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
			} else {
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
iFd = open (POP1_DIR BATCH_FILE_NATIVE,
	O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
#else
iFd = open (POP1_DIR BATCH_FILE_NATIVE,
	O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0700);
#endif
			}
		} else {
			iFd = open (BATCH_FILE_POP2, O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
		}
		if (iFd == -1)
		{
			printf ("[FAILED] Could not create batch file: %s!\n",
				strerror (errno));
			exit (EXIT_ERROR);
		}
		if (iEditPoP == 1)
		{
			if (iUsesNative == 0)
			{
				snprintf (sToWrite, MAX_TOWRITE, "PRINCE %s %i\n", sCheat1, iLevel);
			} else {
				if (strcmp (sNativeFile[1], "") == 0)
				{
					printf ("[ WARN ] Native EXE is available, but not for your OS?\n");
					snprintf (sNativeFile[1], MAX_FILE, "%s", "prince"); /*** Fallb. ***/
				}
				snprintf (sToWrite, MAX_TOWRITE, "%s%s %s %i\n",
					HERE, sNativeFile[1], sCheat1, iLevel);
			}
		} else {
			if (iLevel <= 14)
			{
				snprintf (sToWrite, MAX_TOWRITE, "PRINCE %s level%i\n",
					sCheat2, iLevel);
			} else {
				snprintf (sToWrite, MAX_TOWRITE, "PRINCE gameplay %s level%i\n",
					sCheat2, iLevel - 14);
			}
		}
		write (iFd, sToWrite, strlen (sToWrite));
		close (iFd);
		princethread = SDL_CreateThread (StartGame, "StartGame", NULL);
		if (princethread == NULL)
		{
			printf ("[FAILED] Could not create thread!\n");
			exit (EXIT_ERROR);
		}
	}

	if (iEditPoP == 3)
	{
		ModifyForZSNES (iLevel);

		princethread = SDL_CreateThread (StartGame, "StartGame", NULL);
		if (princethread == NULL)
		{
			printf ("[FAILED] Could not create thread!\n");
			exit (EXIT_ERROR);
		}
	}
}
/*****************************************************************************/
void RunLevelS (int iLevel)
/*****************************************************************************/
{
	int iFd;
	char sToWrite[MAX_TOWRITE + 2];
	SDL_Thread *princethread;
	char sMore1[MAX_DATA + 2];
	char sMore2[MAX_DATA + 2];
	char sMore[MAX_DATA + 2];

#if defined WIN32 || _WIN32 || WIN64 || _WIN64
iFd = open (POP1_DIR BATCH_FILE_NATIVE,
	O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
#else
iFd = open (POP1_DIR BATCH_FILE_NATIVE,
	O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0700);
#endif

	if (iFd == -1)
	{
		printf ("[FAILED] Could not create batch file: %s!\n",
			strerror (errno));
		exit (EXIT_ERROR);
	}

	if (strcmp (sNativeFile[2], "") == 0)
	{
		printf ("[ WARN ] SDLPoP is available, but not for your OS?\n");
		snprintf (sNativeFile[2], MAX_FILE, "%s", "prince"); /*** Fallback. ***/
	}

	/*** sMore ***/
	snprintf (sMore1, MAX_DATA, "%s", "");
	if (iDebug == 1)
		{ snprintf (sMore1, MAX_DATA, "%s", " debug"); }
	snprintf (sMore2, MAX_DATA, "%s", "");
	if (iNoAudio == 1)
		{ snprintf (sMore2, MAX_DATA, "%s", " mute"); }
	snprintf (sMore, MAX_DATA, "%s%s", sMore1, sMore2);

	snprintf (sToWrite, MAX_TOWRITE, "..%s%s%s%s %s %i\n",
		SLASH, SDLPOP_DIR, sNativeFile[2], sMore, sCheat1, iLevel);
	write (iFd, sToWrite, strlen (sToWrite));

	close (iFd);
	princethread = SDL_CreateThread (StartGameS, "StartGameS", NULL);
	if (princethread == NULL)
	{
		printf ("[FAILED] Could not create thread!\n");
		exit (EXIT_ERROR);
	}
}
/*****************************************************************************/
void RunLevelM (int iLevel)
/*****************************************************************************/
{
	int iFd;
	char sToWrite[MAX_TOWRITE + 2];
	SDL_Thread *princethread;
	char sMore1[MAX_DATA + 2];
	char sMore2[MAX_DATA + 2];
	char sMore[MAX_DATA + 2];

	if ((iLevel != 15) && (iLevel != 0))
	{
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
iFd = open (POP1_DIR BATCH_FILE_NATIVE,
	O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
#else
iFd = open (POP1_DIR BATCH_FILE_NATIVE,
	O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0700);
#endif

		if (iFd == -1)
		{
			printf ("[FAILED] Could not create batch file: %s!\n",
				strerror (errno));
			exit (EXIT_ERROR);
		}

		/*** Workaround. ***/
		snprintf (sToWrite, MAX_TOWRITE, "%s %s ..%s%s\n",
			COPY, "LEVELS.DAT", SLASH, MININIM_DIR);
		write (iFd, sToWrite, strlen (sToWrite));

		if (strcmp (sNativeFile[3], "") == 0)
		{
			printf ("[ WARN ] MININIM is available, but not for your OS?\n");
			snprintf (sNativeFile[3], MAX_FILE, "%s", "mininim"); /*** Fallback. ***/
		}

		/*** sMore ***/
		snprintf (sMore1, MAX_DATA, "%s", "");
		if (iDebug == 1)
			{ snprintf (sMore1, MAX_DATA, "%s", " --immortal-mode=true"); }
		snprintf (sMore2, MAX_DATA, "%s", "");
		if (iNoAudio == 1)
			{ snprintf (sMore2, MAX_DATA, "%s", " --sound=false"); }
		snprintf (sMore, MAX_DATA, "%s%s", sMore1, sMore2);

		snprintf (sToWrite, MAX_TOWRITE, "..%s%s%s%s %s %i\n",
			SLASH, MININIM_DIR, sNativeFile[3], sMore, sCheat1, iLevel);
		write (iFd, sToWrite, strlen (sToWrite));

		close (iFd);
		princethread = SDL_CreateThread (StartGameM, "StartGameM", NULL);
		if (princethread == NULL)
		{
			printf ("[FAILED] Could not create thread!\n");
			exit (EXIT_ERROR);
		}
	}
}
/*****************************************************************************/
void EventRoom (int iRoom)
/*****************************************************************************/
{
	char sBinarySDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sBinaryFDoors[9 + 2]; /*** 8 chars, plus \0 ***/
	char sTempBinary[9 + 2]; /*** 8 chars, plus \0 ***/

	if (iEditPoP == 3) { iRoom--; }

	/* This part is kind of complicated. Only some bits have
	 * to be changed, so we first convert the event to bits,
	 * change some of them, and then convert all of them back.
	 */
	GetAsEightBits (sFirstDoorEvents[iChangeEvent],
		sBinaryFDoors);
	GetAsEightBits (sSecondDoorEvents[iChangeEvent],
		sBinarySDoors);
	GetAsEightBits (iRoom, sTempBinary);
	sBinarySDoors[0] = sTempBinary[3];
	sBinarySDoors[1] = sTempBinary[4];
	sBinarySDoors[2] = sTempBinary[5];
	sBinarySDoors[3] = '0';
	sBinarySDoors[4] = '0';
	sBinarySDoors[5] = '0';
	sBinarySDoors[6] = '0';
	sBinarySDoors[7] = '0';
	sBinaryFDoors[1] = sTempBinary[6];
	sBinaryFDoors[2] = sTempBinary[7];
	sFirstDoorEvents[iChangeEvent] =
		BitsToInt (sBinaryFDoors);
	sSecondDoorEvents[iChangeEvent] =
		BitsToInt (sBinarySDoors);
	PlaySound ("wav/check_box.wav");
	iChanged++;
}
/*****************************************************************************/
void RemoveOldRoom (void)
/*****************************************************************************/
{
	iRoomArray[iMovingOldX][iMovingOldY] = 0;
	int iNoRoom;

	if (iEditPoP != 3) { iNoRoom = 0; } else { iNoRoom = 255; }

	/* Change the links of the rooms around
	 * the removed room.
	 */

	/*** left of removed ***/
	if ((iMovingOldX >= 2) && (iMovingOldX <= 24))
	{
		if (iRoomArray[iMovingOldX - 1][iMovingOldY] != 0)
		{
			iRoomConnections[iRoomArray[iMovingOldX - 1]
				[iMovingOldY]][2] = iNoRoom; /*** remove right ***/
		}
	}

	/*** right of removed ***/
	if ((iMovingOldX >= 1) && (iMovingOldX <= 23))
	{
		if (iRoomArray[iMovingOldX + 1][iMovingOldY] != 0)
		{
			iRoomConnections[iRoomArray[iMovingOldX + 1]
				[iMovingOldY]][1] = iNoRoom; /*** remove left ***/
		}
	}

	/*** above removed ***/
	if ((iMovingOldY >= 2) && (iMovingOldY <= 24))
	{
		if (iRoomArray[iMovingOldX][iMovingOldY - 1] != 0)
		{
			iRoomConnections[iRoomArray[iMovingOldX]
				[iMovingOldY - 1]][4] = iNoRoom; /*** remove below ***/
		}
	}

	/*** below removed ***/
	if ((iMovingOldY >= 1) && (iMovingOldY <= 23))
	{
		if (iRoomArray[iMovingOldX][iMovingOldY + 1] != 0)
		{
			iRoomConnections[iRoomArray[iMovingOldX]
				[iMovingOldY + 1]][3] = iNoRoom; /*** remove above ***/
		}
	}
}
/*****************************************************************************/
void AddNewRoom (int iX, int iY, int iRoom)
/*****************************************************************************/
{
	iRoomArray[iX][iY] = iRoom;
	int iNoRoom;

	if (iEditPoP != 3) { iNoRoom = 0; } else { iNoRoom = 255; }

	/* Change the links of the rooms around
	 * the new room and the room itself.
	 */

	iRoomConnections[iRoom][1] = iNoRoom;
	iRoomConnections[iRoom][2] = iNoRoom;
	iRoomConnections[iRoom][3] = iNoRoom;
	iRoomConnections[iRoom][4] = iNoRoom;
	if ((iX >= 2) && (iX <= 24)) /*** left of added ***/
	{
		if (iRoomArray[iX - 1][iY] != 0)
		{
			iRoomConnections[iRoomArray[iX - 1]
				[iY]][2] = iRoom; /*** add room right ***/
			iRoomConnections[iRoom][1] = iRoomArray[iX - 1][iY];
		}
	}
	if ((iX >= 1) && (iX <= 23)) /*** right of added ***/
	{
		if (iRoomArray[iX + 1][iY] != 0)
		{
			iRoomConnections[iRoomArray[iX + 1]
				[iY]][1] = iRoom; /*** add room left ***/
			iRoomConnections[iRoom][2] = iRoomArray[iX + 1][iY];
		}
	}
	if ((iY >= 2) && (iY <= 24)) /*** above added ***/
	{
		if (iRoomArray[iX][iY - 1] != 0)
		{
			iRoomConnections[iRoomArray[iX]
				[iY - 1]][4] = iRoom; /*** add room below ***/
			iRoomConnections[iRoom][3] = iRoomArray[iX][iY - 1];
		}
	}
	if ((iY >= 1) && (iY <= 23)) /*** below added ***/
	{
		if (iRoomArray[iX][iY + 1] != 0)
		{
			iRoomConnections[iRoomArray[iX]
				[iY + 1]][3] = iRoom; /*** add room above ***/
			iRoomConnections[iRoom][4] = iRoomArray[iX][iY + 1];
		}
	}
	PlaySound ("wav/move_room.wav");
}
/*****************************************************************************/
void InitRooms (void)
/*****************************************************************************/
{
	int iTemp;
	int iTemp2;

	for (iTemp = 0; iTemp <= iRooms + 1; iTemp++) /*** x ***/
	{
		for (iTemp2 = 0; iTemp2 <= iRooms; iTemp2++) /*** y ***/
		{
			iRoomArray[iTemp][iTemp2] = 0;
		}
	}
}
/*****************************************************************************/
int StartGame (void *unused)
/*****************************************************************************/
{
	char sSystem[200 + 2];
	char sMute[200 + 2];

	if (unused != NULL) { } /*** To prevent warnings. ***/

	PlaySound ("wav/playtest.wav");
	snprintf (sMute, 200, "%s", "");
	switch (iEditPoP)
	{
		case 1:
			if (iUsesNative == 0)
			{
				if (iNoAudio == 1)
					{ snprintf (sMute, 200, "%s", " -c \"mixer master 0\""); }
				snprintf (sSystem, 200, "dosbox%s %s -noconsole > %s", sMute,
					BATCH_FILE, DEVNULL);
				if (system (sSystem) == -1)
					{ printf ("[FAILED] Could not execute PoP1 batch file!\n"); }
			} else {
				if (system ("cd " POP1_DIR " && "
					HERE BATCH_FILE_NATIVE " > " DEVNULL) == -1)
					{ printf ("[FAILED] Could not execute native EXE!\n"); }
			}
			break;
		case 2:
			if (iNoAudio == 1)
				{ snprintf (sMute, 200, "%s", " -c \"mixer master 0\""); }
			snprintf (sSystem, 200, "dosbox%s %s -noconsole > %s", sMute,
				BATCH_FILE_POP2, DEVNULL);
			if (system (sSystem) == -1)
				{ printf ("[FAILED] Could not execute PoP2 batch file!\n"); }
			break;
		case 3:
			if (iNoAudio == 1)
				{ snprintf (sMute, 200, "%s", " -ds"); }
					else { snprintf (sMute, 200, "%s", " -s"); }
			snprintf (sSystem, 200, "zsnes%s \"%s\" > %s", sMute,
				sSNESFile, DEVNULL);
			if (system (sSystem) == -1)
				{ printf ("[FAILED] Could not execute ZSNES!\n"); }
			if (iModified == 1) { ModifyBack(); }
			break;
	}
	return (EXIT_NORMAL);
}
/*****************************************************************************/
int StartGameS (void *unused)
/*****************************************************************************/
{
	if (unused != NULL) { } /*** To prevent warnings. ***/

	PlaySound ("wav/playtest.wav");
	if (system ("cd " POP1_DIR " && "
		HERE BATCH_FILE_NATIVE " > " DEVNULL) == -1)
		{ printf ("[FAILED] Could not execute SDLPoP!\n"); }

	return (EXIT_NORMAL);
}
/*****************************************************************************/
int StartGameM (void *unused)
/*****************************************************************************/
{
	if (unused != NULL) { } /*** To prevent warnings. ***/

	PlaySound ("wav/playtest.wav");
	if (system ("cd " POP1_DIR " && "
		HERE BATCH_FILE_NATIVE " > " DEVNULL) == -1)
		{ printf ("[FAILED] Could not execute MININIM!\n"); }

	return (EXIT_NORMAL);
}
/*****************************************************************************/
int UPack (void *unused)
/*****************************************************************************/
{
	if (unused != NULL) { } /*** To prevent warnings. ***/

	if (system ("dosbox upack.bat -noconsole > " DEVNULL) == -1)
		{ printf ("[FAILED] Could not execute upack batch file!\n"); }
	return (EXIT_NORMAL);
}
/*****************************************************************************/
void Quit (void)
/*****************************************************************************/
{
	int iYesNo;

	if ((iChanged != 0) && (iNoSave == 0))
		{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
	if (iYesNo != 0)
	{
		if (iYesNo == 2) { CallSave (0); }
		if (iModified == 1) { ModifyBack(); }
		ClearTextTextureCache();
		TTF_CloseFont (font1);
		TTF_CloseFont (font2);
		TTF_CloseFont (font3);
		TTF_CloseFont (font4);
		TTF_CloseFont (font5);
		TTF_Quit();
		SDL_Quit();
		exit (EXIT_NORMAL);
	}
}
/*****************************************************************************/
void ShowScreen (int iScreenS, SDL_Renderer *screen)
/*****************************************************************************/
{
	char sText[MAX_TEXT + 2];
	char sTemp[MAX_TEXT + 2];
	char sGamePlay[MAX_TEXT + 2];
	char sTraining[MAX_TEXT + 2];
	char sLevelType[MAX_TEXT + 2];
	int iTemp;
	int iLoc;
	int iUnusedRooms;
	int iRoom;
	int iSide;
	int iTargetRoom;
	int iTargetTile;
	int iGuard;
	int iGWidth, iGHeight;
	int iEWidth, iEHeight;
	int iThingOrRoom;
	int iEventUnused;
	int iHor, iVer;

	/*** Used for looping. ***/
	int iLoopPlayer;

	/*** black background ***/
	ShowImage (-4, (int[]){1, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	if (iScreenS == 1)
	{
		/*** PoP2 backgrounds ***/
		if (iEditPoP == 2)
		{
			if (iEXEEnvPoP2 == 0x05) /*** rooftops ***/
			{
				if (iCurRoom == 1)
					ShowImage (-14, (int[]){1, 1, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 2)
					ShowImage (-14, (int[]){1, 2, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 3)
					ShowImage (-14, (int[]){1, 3, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 4)
					ShowImage (-14, (int[]){1, 4, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 5)
					ShowImage (-14, (int[]){1, 5, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 10)
					ShowImage (-14, (int[]){1, 10, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 11)
					ShowImage (-14, (int[]){1, 11, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 12)
					ShowImage (-14, (int[]){1, 12, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 15)
					ShowImage (-14, (int[]){1, 15, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 16)
					ShowImage (-14, (int[]){1, 16, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 19)
					ShowImage (-14, (int[]){1, 19, 0, 0}, screen, 42, 0, 0, 642, 380);
			}
			if (iEXEEnvPoP2 == 0x01) /*** desert ***/
			{
				if (iCurRoom == 1)
					ShowImage (-14, (int[]){2, 1, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 2)
					ShowImage (-14, (int[]){2, 2, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 3)
					ShowImage (-14, (int[]){2, 3, 0, 0}, screen, 42, 0, 0, 642, 380);
			}
			if (iEXEEnvPoP2 == 0x06) /*** final ***/
			{
				if (iCurRoom == 1)
					ShowImage (-14, (int[]){14, 1, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 2)
					ShowImage (-14, (int[]){14, 2, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 3)
					ShowImage (-14, (int[]){14, 3, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 4)
					ShowImage (-14, (int[]){14, 4, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 5)
					ShowImage (-14, (int[]){14, 5, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 6)
					ShowImage (-14, (int[]){14, 6, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 7)
					ShowImage (-14, (int[]){14, 7, 0, 0}, screen, 42, 0, 0, 642, 380);
				if (iCurRoom == 8)
					ShowImage (-14, (int[]){14, 8, 0, 0}, screen, 42, 0, 0, 642, 380);
			}
			if (((luLevelNr == 6) || (luLevelNr == 20)) && (iCurRoom == 27))
				ShowImage (-14, (int[]){6, 27, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 2))
				ShowImage (-14, (int[]){9, 2, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 11))
				ShowImage (-14, (int[]){9, 11, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 12))
				ShowImage (-14, (int[]){9, 12, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 13))
				ShowImage (-14, (int[]){9, 13, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 14))
				ShowImage (-14, (int[]){9, 14, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 15))
				ShowImage (-14, (int[]){9, 15, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 9) || (luLevelNr == 23)) && (iCurRoom == 16))
				ShowImage (-14, (int[]){9, 16, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 13) || (luLevelNr == 27)) && (iCurRoom == 4))
				ShowImage (-14, (int[]){13, 4, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (((luLevelNr == 8) || (luLevelNr == 22)) && (iCurRoom == 9))
				ShowImage (-14, (int[]){8, 9, 0, 0}, screen, 42, 0, 0, 642, 380);
		}

		if ((cCurType == 'r') || (cCurType == 't') || (iEditPoP == 3))
			{ Backgrounds(); }

		/*** under this room ***/
		if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
			(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
			(iRoomConnections[iCurRoom][4] != 255)) /*** SNES ***/
		{
			for (iTemp = 1; iTemp <= 10; iTemp++)
			{
				if (iEditPoP != 3)
					{ iThingOrRoom = iThingA[iRoomConnections[iCurRoom][4]][iTemp - 1]; }
						else { iThingOrRoom = iCurRoom; }
				ShowImage (iThingOrRoom, (int[]){
					iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][1],
					iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][2],
					iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][3],
					iModifierA[iRoomConnections[iCurRoom][4]][iTemp - 1][4]},
					screen, -4 - iTemp, 0, 0, iTileW, iTileH);
				/*** ShowImage (-11, (int[]){0, 0, 0, 0}, screen,
					-4 - iTemp, 0, 0, iTileW, iTileH); ***/
			}
		}

		for (iTemp = 1; iTemp <= 30; iTemp++)
		{
			/*** locations ***/
			iLoc = 0; /*** To prevent warnings. ***/
			if ((iTemp >= 1) && (iTemp <= 10)) { iLoc = 20 + iTemp; }
			if ((iTemp >= 11) && (iTemp <= 20)) { iLoc = iTemp; }
			if ((iTemp >= 21) && (iTemp <= 30)) { iLoc = -20 + iTemp; }
			if (iEditPoP != 3)
				{ iThingOrRoom = iThingA[iCurRoom][iLoc - 1]; }
					else { iThingOrRoom = iCurRoom; }
			ShowImage (iThingOrRoom, (int[]){
				iModifierA[iCurRoom][iLoc - 1][1],
				iModifierA[iCurRoom][iLoc - 1][2],
				iModifierA[iCurRoom][iLoc - 1][3],
				iModifierA[iCurRoom][iLoc - 1][4]},
				screen, iLoc, 0, 0, iTileW, iTileH);
			/*** kid ***/
			if (iEditPoP == 1)
			{
				for (iLoopPlayer = 1; iLoopPlayer <= iNrPlayers; iLoopPlayer++)
				{
					if ((iCurRoom == arKidRoom[iLoopPlayer]) &&
						(iLoc == arKidPos[iLoopPlayer]))
					{
						ShowImage (-8, (int[]){1, iLoopPlayer, 0, 0},
							screen, iLoc, 0, 0, 22, 84);

						/*** player number (Px) ***/
						if (iNrPlayers != 1)
						{
							snprintf (sText, MAX_TEXT, "P%i", iLoopPlayer);
							GetHorVer (iLoc, &iHor, &iVer);
							DisplayTextLine (iHor + 7, iVer + 145 - (FONT_SIZE_11 *
								iLoopPlayer), sText, font2, color_bl, color_wh, 0);
						}
					}
				}
			}
			if (iEditPoP == 2)
			{
				if ((iCurRoom == arKidRoom[1]) && (iLoc == arKidPos[1]))
				{
					ShowImage (-8, (int[]){1, 1, 0, 0}, screen, iLoc, 0, 0, 24, 84);
				}
			}
			if (iEditPoP == 3)
			{
				if ((iCurRoom == arKidRoom[1]) && (iLoc == arKidPos[1]))
				{
					ShowImage (-8, (int[]){1, 1, 0, 0}, screen, iLoc, 0, 0, 20, 86);
				}
			}
			if (iEditPoP == 1)
			{
				/*** PoP1 guard ***/
				if (sGuardLocations[iCurRoom - 1] + 1 == iLoc)
				{
					switch (iCurGuard)
					{
						case 0: iEWidth = 70; iEHeight = 86; break; /*** guard ***/
						case 1: iEWidth = 70; iEHeight = 86; break; /*** fat ***/
						case 2: iEWidth = 90; iEHeight = 74; break; /*** skeleton ***/
						case 3: iEWidth = 56; iEHeight = 94; break; /*** jaffar ***/
						case 4: iEWidth = 92; iEHeight = 76; break; /*** mirror ***/
						default: iEWidth = 70; iEHeight = 86; break; /*** Fallback. ***/
					}
					ShowImage (-8, (int[]){2, 0, 0, 0}, screen,
						iLoc, 0, 0, iEWidth, iEHeight);
				}
			}
			if (iEditPoP == 2)
			{
				/*** PoP2 guards ***/
				for (iGuard = 0; iGuard < iStaticGuards_Amount[iCurRoom - 1]; iGuard++)
				{
					switch (WhichStaticGuard (iGuard))
					{
						case 1: iGWidth = 68; iGHeight = 86; break;
						case 2: iGWidth = 68; iGHeight = 86; break;
						case 3: iGWidth = 68; iGHeight = 86; break;
						case 4: iGWidth = 76; iGHeight = 44; break;
						case 5: iGWidth = 84; iGHeight = 74; break;
						case 6: iGWidth = 76; iGHeight = 18; break;
						case 7: iGWidth = 78; iGHeight = 44; break;
						case 8: iGWidth = 30; iGHeight = 52; break;
						case 9: iGWidth = 30; iGHeight = 36; break;
						case 10: iGWidth = 98; iGHeight = 20; break;
						case 11: iGWidth = 76; iGHeight = 86; break;
						case 12: iGWidth = 46; iGHeight = 12; break;
						case 13: iGWidth = 22; iGHeight = 82; break;
						default: iGWidth = 68; iGHeight = 86; break; /*** Fallback. ***/
					}
					ShowImage (-8, (int[]){4, iGuard, 0, 0},
						screen, 117, 0, 0, iGWidth, iGHeight);
				}
			}
			if (iEditPoP == 3)
			{
				/*** PoP1 for SNES guard ***/
				if (sGuardLocations[iCurRoom - 1] + 1 == iLoc)
				{
					switch (sGuardTypes[iCurRoom - 1])
					{
						case 0x02: iGWidth = 74; iGHeight = 88; break; /*** dead pink ***/
						case 0x03: iGWidth = 86; iGHeight = 74; break; /*** silver s ***/
						case 0x04: iGWidth = 86; iGHeight = 74; break; /*** bronze s ***/
						case 0x05: iGWidth = 90; iGHeight = 72; break; /*** golden s ***/
						case 0x06: iGWidth = 78; iGHeight = 94; break; /*** female ***/
						case 0x07: iGWidth = 80; iGHeight = 88; break; /*** fat ***/
						case 0x08: iGWidth = 20; iGHeight = 86; break; /*** shadow ***/
						case 0x09: iGWidth = 74; iGHeight = 88; break; /*** green g ***/
						case 0x0a: iGWidth = 74; iGHeight = 88; break; /*** greenish ***/
						case 0x0b: iGWidth = 74; iGHeight = 88; break; /*** blue g ***/
						case 0x0c: iGWidth = 74; iGHeight = 88; break; /*** red g ***/
						case 0x0d: iGWidth = 74; iGHeight = 88; break; /*** purple g ***/
						case 0x0e: iGWidth = 74; iGHeight = 88; break; /*** blue faced ***/
						case 0x0f: iGWidth = 70; iGHeight = 102; break; /*** red k ***/
						case 0x10: iGWidth = 70; iGHeight = 102; break; /*** blue k ***/
						case 0x11: iGWidth = 80; iGHeight = 106; break; /*** sinbad k ***/
						case 0x12: iGWidth = 70; iGHeight = 98; break; /*** jaffar ***/
						case 0x13: iGWidth = 74; iGHeight = 88; break; /*** dead white ***/
						default: iGWidth = 74; iGHeight = 88; break; /*** Fallback. ***/
					}
					ShowImage (-8, (int[]){5, 0, 0, 0}, screen,
						iLoc, 0, 0, iGWidth, iGHeight);
				}
			}

			if (sMusic[((iCurRoom - 1) * 30) + iLoc - 1] == 1)
			{
				ShowImage (-17, (int[]){0, 0, 0, 0}, screen,
					iLoc, 0, 0, 38, 151);
			}
		}

		/*** foreground elements ***/
		if (iEditPoP == 2)
		{
			if (((luLevelNr == 10) || (luLevelNr == 24)) && (iCurRoom == 22))
			{ /*** horse ***/
				ShowImage (-16, (int[]){1, 0, 0, 0}, screen, 118, 0, 0, 154, 168);
			}
			if (((luLevelNr == 6) || (luLevelNr == 20)) && (iCurRoom == 27))
			{ /*** level 6 arrow ***/
				ShowImage (-16, (int[]){2, 0, 0, 0}, screen, 118, 0, 0, 52, 41);
			}
		}
		if (cCurType == 'o')
		{ /*** invisible ***/
			ShowImage (-16, (int[]){3, 0, 0, 0}, screen, 118, 0, 0, 245, 16);
		}
		if (iEditPoP == 3)
		{
			/*** curtains ***/
			ShowImage (-16, (int[]){4, 0, 0, 0}, screen, 145, 0, 0, 81, 380);
			ShowImage (-16, (int[]){5, 0, 0, 0}, screen, 146, 0, 0, 81, 380);
			/*** gates ***/
			if (luLevelNr == 15)
				{ ShowImage (-16, (int[]){6, 0, 0, 0}, screen, 118, 0, 0, 245, 16); }
			/*** exit ***/
			if ((luLevelNr == 9) && (iCurRoom == 12)) { ShowArrow ("exit", 'd'); }
			if ((luLevelNr == 15) && (iCurRoom == 19)) { ShowArrow ("exit", 'l'); }
			if ((luLevelNr == 16) && (iCurRoom == 22)) { ShowArrow ("exit", 'l'); }
			if ((luLevelNr == 17) && (iCurRoom == 4)) { ShowArrow ("exit", 'l'); }
			if ((luLevelNr == 20) && (iCurRoom == 5)) { ShowArrow ("exit", 'l'); }
			/*** checkp ***/
			if ((luLevelNr == 3) && (iCurRoom == 5)) { ShowArrow ("checkp", 'l'); }
			if ((luLevelNr == 6) && (iCurRoom == 16)) { ShowArrow ("checkp", 'r'); }
			if ((luLevelNr == 9) && (iCurRoom == 20)) { ShowArrow ("checkp", 'l'); }
			if ((luLevelNr == 16) && (iCurRoom == 18)) { ShowArrow ("checkp", 'l'); }
			if ((luLevelNr == 18) && (iCurRoom == 5)) { ShowArrow ("checkp", 'l'); }
			if ((luLevelNr == 19) && (iCurRoom == 11)) { ShowArrow ("checkp", 'l'); }
		}

		/*** incoming arrows ***/
		if (iDynamicGuards_Sets[iCurRoom - 1] > 0)
		{
			ShowImage (-8, (int[]){3, 0, 0, 0}, screen, 116, 0, 0, 13, 26);
		}
		if (iDynamicGuards_Sets[iCurRoom - 1] > 1)
		{
			ShowImage (-8, (int[]){3, 1, 0, 0}, screen, 116, 0, 0, 13, 26);
		}
	}
	if (iScreenS == 2) /*** R ***/
	{
		if (iBrokenRoomLinks == 0)
		{
			InitRooms();
			/*** room links ***/
			ShowImage (-6, (int[]){0, 0, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (iEditPoP == 2)
			{
				ShowImage (-6, (int[]){35, 0, 0, 0}, screen, 128, 0, 0, 112, 131);
			}
			/*** Map window ***/
			if ((iEditPoP == 1) || (iEditPoP == 3))
			{
				if (iMapOpen == 0)
				{
					if (iDownAt == 12)
					{
						ShowImageBasic (imgmapon_1, 599, 63, "imgmapon_1",
							screen, iScale, 1);
					} else {
						ShowImageBasic (imgmapon_0, 599, 63, "imgmapon_0",
							screen, iScale, 1);
					}
				} else {
					ShowImageBasic (imgmapoff, 599, 63, "imgmapoff", screen, iScale, 1);
				}
			} else {
				ShowImageBasic (imggrid, 597, 61, "imggrid", screen, iScale, 1);
			}
			/*** rooms broken on ***/
			ShowImage (-2, (int[]){8, 0, 0, 0}, screen, 87, 0, 0, 25, 25);
			WhereToStart();
			for (iTemp = 1; iTemp <= iRooms; iTemp++)
			{
				iDone[iTemp] = 0;
			}
			ShowRooms (arKidRoom[1], iStartRoomsX, iStartRoomsY, 1);
			iUnusedRooms = 0;
			for (iTemp = 1; iTemp <= iRooms; iTemp++)
			{
				if (iDone[iTemp] != 1)
				{
					iUnusedRooms++;
					ShowRooms (iTemp, 25, iUnusedRooms, 0);
				}
			}
			if (iMovingRoom != 0)
			{
				ShowImage (-6, (int[]){iMovingRoom, 0, 0, 0}, screen,
					83, 0, 0, 14, 14);
				if (iCurRoom == iMovingRoom)
				{
					ShowImage (-7, (int[]){0, 0, 0, 0}, screen, 83, 0, 0, 14, 14);
				}
				if (arKidRoom[1] == iMovingRoom)
				{
					ShowImage (-7, (int[]){1, 0, 0, 0}, screen, 83, 0, 0, 14, 14);
				}
				ShowImage (-7, (int[]){2, 0, 0, 0}, screen, 83, 0, 0, 14, 14);
				ShowRooms (-1, iMovingNewX, iMovingNewY, 0);
			}
		} else {
			/*** broken room links ***/
			ShowImage (-6, (int[]){33, 0, 0, 0}, screen, 42, 0, 0, 642, 380);
			if (iEditPoP == 2)
			{
				ShowImage (-6, (int[]){34, 0, 0, 0}, screen, 127, 0, 0, 378, 139);
			}
			if (iEditPoP == 3)
			{
				/*** outdoor (no ceiling) ***/
				ShowImage (-6, (int[]){36, 0, 0, 0}, screen, 186, 0, 0, 155, 16);
			}
			for (iRoom = 1; iRoom <= iRooms; iRoom++)
			{
				/*** green stripes ***/
				if (iCurRoom == iRoom)
				{
					ShowImage (-7, (int[]){0, 0, 0, 0}, screen,
						BrokenRoomChange (iRoom, 0), 0, 0, 14, 14);
				}

				/*** blue border ***/
				if (arKidRoom[1] == iRoom)
				{
					ShowImage (-7, (int[]){1, 0, 0, 0}, screen,
						BrokenRoomChange (iRoom, 0), 0, 0, 14, 14);
				}

				for (iSide = 1; iSide <= 4; iSide++)
				{
					if ((iRoomConnections[iRoom][iSide] != 0) && /*** DOS ***/
						(iRoomConnections[iRoom][iSide] != 254) && /*** SNES ***/
						(iRoomConnections[iRoom][iSide] != 255)) /*** SNES ***/
					{
						ShowImage (-6, (int[]){iRoomConnections[iRoom][iSide], 0, 0, 0},
							screen, BrokenRoomChange (iRoom, iSide), 0, 0, 14, 14);

						/*** blue square ***/
						if (iRoomConnectionsBroken[iRoom][iSide] == 1)
						{
							ShowImage (-7, (int[]){4, 0, 0, 0}, screen,
								BrokenRoomChange (iRoom, iSide), 0, 0, 14, 14);
						}
					}

					/*** yellow square ***/
					if (iRoomConnections[iRoom][iSide] == 254) /*** SNES ***/
					{
						ShowImage (-7, (int[]){5, 0, 0, 0}, screen,
							BrokenRoomChange (iRoom, iSide), 0, 0, 14, 14);
					}

					/*** red stripes ***/
					if ((iChangingBrokenRoom == iRoom) && (iChangingBrokenSide == iSide))
					{
						ShowImage (-7, (int[]){2, 0, 0, 0}, screen,
							BrokenRoomChange (iRoom, iSide), 0, 0, 14, 14);
					}
				}
			}
		}
	}
	if (iScreenS == 3) /*** E ***/
	{
		iEventUnused = 0;

		/*** events screen ***/
		ShowImage (-10, (int[]){0, 0, 0, 0}, screen, 42, 0, 0, 642, 380);

		/*** current event number ***/
		CenterNumber (screen, iChangeEvent + 1, 371, 60, color_wh, color_bl, 0);

		/*** sel event, room ***/
		if (((EventInfo (iChangeEvent, 1) >= 1) &&
			(EventInfo (iChangeEvent, 1) <= 24)) || (iEditPoP == 2))
		{
			ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 49, 0, 0, 14, 14);
		} else { iEventUnused = 1; }

		/*** sel event, location ***/
		if (((EventInfo (iChangeEvent, 2) >= 1) &&
			(EventInfo (iChangeEvent, 2) <= 30)) || (iEditPoP == 2))
		{
			ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 50, 0, 0, 14, 14);
		} else { iEventUnused = 1; }

		/*** sel event, next ***/
		if (iEditPoP != 2)
		{
			if ((EventInfo (iChangeEvent, 3) == 0) ||
				(EventInfo (iChangeEvent, 3) == 1))
			{
				ShowImage (-10, (int[]){1, 0, 0, 0}, screen, 51, 0, 0, 14, 14);
			}
		}

		/*** Show target. ***/
		if (iEditPoP != 2)
		{
			iTargetRoom = EventInfo (iChangeEvent, 1);
			iTargetTile = EventInfo (iChangeEvent, 2) - 1;
		} else {
			iTargetRoom = iPoP2DoorRoom[iChangeEvent];
			iTargetTile = iPoP2DoorLocation[iChangeEvent];
		}
		if (((cCurType == 'r') || (cCurType == 't')) && (iEventUnused == 0))
		{
			ShowBackground ((int[]){iModifierA[iTargetRoom][iTargetTile][1],
				iModifierA[iTargetRoom][iTargetTile][2],
				iModifierA[iTargetRoom][iTargetTile][3],
				iModifierA[iTargetRoom][iTargetTile][4]}, 101);
		}
		if ((iEditPoP == 3) && (iEventUnused == 0))
		{
			ShowBackground ((int[]){0, 0,
				iBackA[iTargetRoom][iTargetTile], 0}, 101);
		}
		if (iEditPoP != 3)
			{ iThingOrRoom = iThingA[iTargetRoom][iTargetTile]; }
				else { iThingOrRoom = 998; }
		if (iEventUnused == 0)
		{
			ShowImage (iThingOrRoom, (int[]){
				iModifierA[iTargetRoom][iTargetTile][1],
				iModifierA[iTargetRoom][iTargetTile][2],
				iModifierA[iTargetRoom][iTargetTile][3],
				iModifierA[iTargetRoom][iTargetTile][4]},
				screen, 92, 0, 0, iTileW, iTileH);
		} else {
			ShowImage (-10, (int[]){2, 0, 0, 0}, screen, 185, 0, 0, 136, 171);
		}
		if ((iEditPoP == 2) && (iEventUnused == 0))
		{
			if (sMusic[((iTargetRoom - 1) * 30) + iTargetTile] == 1)
			{
				ShowImage (-17, (int[]){0, 0, 0, 0}, screen,
					92, 0, 0, 38, 151);
			}
		}

		if (iEditPoP == 2)
		{
			/*** left ***/
			CenterNumber (screen, iPoP2DoorLeft[iChangeEvent] + 1, 347, 224,
				color_wh, color_bl, 0);

			/*** right ***/
			CenterNumber (screen, iPoP2DoorRight[iChangeEvent] + 1, 572, 224,
				color_wh, color_bl, 0);

			/*** edit left ***/
			if (iEditLeftOn == 1)
			{ /*** on ***/
				ShowImage (-12, (int[]){43, 1, 0, 0}, screen, 121, 0, 0, 85, 32);
			} else { /*** off ***/
				ShowImage (-12, (int[]){42, 1, 0, 0}, screen, 121, 0, 0, 85, 32);
			}

			/*** end left ***/
			if (iEndLeftOn == 1)
			{ /*** on ***/
				ShowImage (-12, (int[]){45, 2, 0, 0}, screen, 121, 0, 0, 85, 32);
			} else { /*** off ***/
				ShowImage (-12, (int[]){44, 2, 0, 0}, screen, 121, 0, 0, 85, 32);
			}

			/*** edit right ***/
			if (iEditRightOn == 1)
			{ /*** on ***/
				ShowImage (-12, (int[]){43, 3, 0, 0}, screen, 121, 0, 0, 85, 32);
			} else { /*** off ***/
				ShowImage (-12, (int[]){42, 3, 0, 0}, screen, 121, 0, 0, 85, 32);
			}

			/*** end right ***/
			if (iEndRightOn == 1)
			{ /*** on ***/
				ShowImage (-12, (int[]){45, 4, 0, 0}, screen, 121, 0, 0, 85, 32);
			} else { /*** off ***/
				ShowImage (-12, (int[]){44, 4, 0, 0}, screen, 121, 0, 0, 85, 32);
			}

			/*** checkpoints ***/
			CenterNumber (screen, iCheckPoints[0], 319, 301, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[1], 404, 301, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[2], 319, 325, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[3], 404, 325, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[4], 319, 349, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[5], 404, 349, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[6], 319, 373, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[7], 404, 373, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[8], 319, 397, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[9], 404, 397, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[10], 497, 325, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[11], 582, 325, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[12], 497, 349, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[13], 582, 349, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[14], 497, 373, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[15], 582, 373, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[16], 497, 397, color_wh, color_bl, 0);
			CenterNumber (screen, iCheckPoints[17], 582, 397, color_wh, color_bl, 0);
		}
	}

	if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
		(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
		(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
	{
		/*** left ***/
		ShowImage (-1, (int[]){1, 0, 0, 0}, screen, 32, 0, 0, 25, 380);
	} else {
		/*** no left ***/
		ShowImage (-1, (int[]){6, 0, 0, 0}, screen, 32, 0, 0, 25, 380);
	}
	if ((iRoomConnections[iCurRoom][2] != 0) && /*** DOS ***/
		(iRoomConnections[iCurRoom][2] != 254) && /*** SNES ***/
		(iRoomConnections[iCurRoom][2] != 255)) /*** SNES ***/
	{
		/*** right ***/
		ShowImage (-1, (int[]){2, 0, 0, 0}, screen, 33, 0, 0, 25, 380);
	} else {
		/*** no right ***/
		ShowImage (-1, (int[]){6, 0, 0, 0}, screen, 33, 0, 0, 25, 380);
	}
	if ((iRoomConnections[iCurRoom][3] != 0) && /*** DOS ***/
		(iRoomConnections[iCurRoom][3] != 254) && /*** SNES ***/
		(iRoomConnections[iCurRoom][3] != 255)) /*** SNES ***/
	{
		/*** up ***/
		ShowImage (-1, (int[]){3, 0, 0, 0}, screen, 34, 0, 0, 642, 25);
	} else {
		if (iScreenS != 1)
		{
			/*** no up ***/
			ShowImage (-1, (int[]){5, 0, 0, 0}, screen, 34, 0, 0, 642, 25);
		} else {
			/*** no up, with info ***/
			ShowImage (-1, (int[]){7, 0, 0, 0}, screen, 34, 0, 0, 642, 25);
		}
	}
	if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
		(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
		(iRoomConnections[iCurRoom][4] != 255)) /*** SNES ***/
	{
		/*** down ***/
		ShowImage (-1, (int[]){4, 0, 0, 0}, screen, 35, 0, 0, 642, 25);
	} else {
		/*** no down ***/
		ShowImage (-1, (int[]){5, 0, 0, 0}, screen, 35, 0, 0, 642, 25);
	}
	switch (iScreenS)
	{
		case 1:
			if (iBrokenRoomLinks == 1)
			{
				/*** rooms broken on ***/
				ShowImage (-2, (int[]){8, 0, 0, 0}, screen, 36, 0, 0, 25, 25);
			} else {
				/*** rooms on ***/
				ShowImage (-2, (int[]){1, 0, 0, 0}, screen, 36, 0, 0, 25, 25);
			}
			/*** events on ***/
			ShowImage (-2, (int[]){2, 0, 0, 0}, screen, 37, 0, 0, 25, 25);
			break;
		case 2:
			if (iBrokenRoomLinks == 1)
			{
				/*** rooms broken off ***/
				ShowImage (-2, (int[]){9, 0, 0, 0}, screen, 36, 0, 0, 25, 25);
			} else {
				/*** rooms off ***/
				ShowImage (-2, (int[]){6, 0, 0, 0}, screen, 36, 0, 0, 25, 25);
			}
			/*** events on ***/
			ShowImage (-2, (int[]){2, 0, 0, 0}, screen, 37, 0, 0, 25, 25);
			break;
		case 3:
			if (iBrokenRoomLinks == 1)
			{
				/*** rooms broken on ***/
				ShowImage (-2, (int[]){8, 0, 0, 0}, screen, 36, 0, 0, 25, 25);
			} else {
				/*** rooms on ***/
				ShowImage (-2, (int[]){1, 0, 0, 0}, screen, 36, 0, 0, 25, 25);
			}
			/*** events off ***/
			ShowImage (-2, (int[]){7, 0, 0, 0}, screen, 37, 0, 0, 25, 25);
			break;
	}
	if (iNoSave == 0)
	{
		if (iChanged != 0)
		{
			/*** save on ***/
			ShowImage (-2, (int[]){3, 0, 0, 0}, screen, 38, 0, 0, 25, 25);
		} else {
			/*** save off ***/
			ShowImage (-2, (int[]){5, 0, 0, 0}, screen, 38, 0, 0, 25, 25);
		}
	} else {
		/*** save off perm ***/
		ShowImage (-2, (int[]){10, 0, 0, 0}, screen, 38, 0, 0, 25, 25);
	}
	/*** quit ***/
	ShowImage (-2, (int[]){4, 0, 0, 0}, screen, 39, 0, 0, 25, 25);
	if ((int)luLevelNr != 1)
	{
		/*** previous on ***/
		ShowImage (-5, (int[]){1, 0, 0, 0}, screen, 31, 0, 0, 25, 25);
	} else {
		/*** previous off ***/
		ShowImage (-5, (int[]){4, 0, 0, 0}, screen, 31, 0, 0, 25, 25);
	}
	if (((iEditPoP == 1) && ((int)luLevelNr != 0)) ||
		((iEditPoP == 2) && ((int)luLevelNr != 28)) ||
		((iEditPoP == 3) && ((int)luLevelNr != 27)))
	{
		/*** next on ***/
		ShowImage (-5, (int[]){2, 0, 0, 0}, screen, 40, 0, 0, 25, 25);
	} else {
		/*** next off ***/
		ShowImage (-5, (int[]){5, 0, 0, 0}, screen, 40, 0, 0, 25, 25);
	}
	/*** level bar ***/
	switch (iLvlWarning)
	{
		case 21:
			ShowImage (-5, (int[]){22, 0, 0, 0}, screen, 41, 0, 0, 642, 25);
			break;
		case 10:
			ShowImage (-5, (int[]){21, 0, 0, 0}, screen, 41, 0, 0, 642, 25);
			break;
		case 0:
			ShowImage (-5, (int[]){3, 0, 0, 0}, screen, 41, 0, 0, 642, 25);
			break;
	}
	/*** ZSNES ***/
	if (iZSNES == 1)
		{ ShowImage (-18, (int[]){2, 0, 0, 0}, screen, 212, 0, 0, 642, 380); }

	if (iEditPoP == 1)
	{
		EnvNrAsName (iEXEEnv[luLevelNr], sLevelType);
		switch (luLevelNr)
		{
			case 1: snprintf (sTemp, MAX_TEXT,
				"level 1 (%s; prison),", sLevelType); break;
			case 2: snprintf (sTemp, MAX_TEXT,
				"level 2 (%s; guards),", sLevelType); break;
			case 3: snprintf (sTemp, MAX_TEXT,
				"level 3 (%s; skeleton),", sLevelType); break;
			case 4: snprintf (sTemp, MAX_TEXT,
				"level 4 (%s; mirror),", sLevelType); break;
			case 5: snprintf (sTemp, MAX_TEXT,
				"level 5 (%s; thief),", sLevelType); break;
			case 6: snprintf (sTemp, MAX_TEXT,
				"level 6 (%s; plunge),", sLevelType); break;
			case 7: snprintf (sTemp, MAX_TEXT,
				"level 7 (%s; weightless),", sLevelType); break;
			case 8: snprintf (sTemp, MAX_TEXT,
				"level 8 (%s; mouse),", sLevelType); break;
			case 9: snprintf (sTemp, MAX_TEXT,
				"level 9 (%s; twisty),", sLevelType); break;
			case 10: snprintf (sTemp, MAX_TEXT,
				"level 10 (%s; quad),", sLevelType); break;
			case 11: snprintf (sTemp, MAX_TEXT,
				"level 11 (%s; fragile),", sLevelType); break;
			case 12: snprintf (sTemp, MAX_TEXT,
				"level 12 (12a; %s; tower),", sLevelType); break;
			case 13: snprintf (sTemp, MAX_TEXT,
				"level 13 (12b; %s; jaffar),", sLevelType); break;
			case 14: snprintf (sTemp, MAX_TEXT,
				"level 14 (%s; rescue),", sLevelType); break;
			case 15: snprintf (sTemp, MAX_TEXT,
				"level 15 (%s; potions),", sLevelType); break;
			case 0: snprintf (sTemp, MAX_TEXT,
				"level 0 (%s; demo),", sLevelType); break;
		}
	} else if (iEditPoP == 2) {
		if (luLevelNr > 14)
			{ snprintf (sGamePlay, MAX_TEXT, "%s", "; gameplay"); }
				else { snprintf (sGamePlay, MAX_TEXT, "%s", ""); }
		switch (iEXEEnvPoP2)
		{
			case 0x01: snprintf (sLevelType, MAX_TEXT, "%s", "desert"); break;
			case 0x02: snprintf (sLevelType, MAX_TEXT, "%s", "temple"); break;
			case 0x03: snprintf (sLevelType, MAX_TEXT, "%s", "caverns"); break;
			case 0x04: snprintf (sLevelType, MAX_TEXT, "%s", "ruins"); break;
			case 0x05: snprintf (sLevelType, MAX_TEXT, "%s", "rooftops"); break;
			case 0x06: snprintf (sLevelType, MAX_TEXT, "%s", "final"); break;
		}
		snprintf (sTemp, MAX_TEXT, "level %lu (%s%s),",
			luLevelNr, sLevelType, sGamePlay);
	} else {
		switch (luLevelNr)
		{
			case 23: snprintf (sTraining, MAX_TEXT, "%s", "; training 1"); break;
			case 24: snprintf (sTraining, MAX_TEXT, "%s", "; training 2"); break;
			case 25: snprintf (sTraining, MAX_TEXT, "%s", "; training 3"); break;
			case 26: snprintf (sTraining, MAX_TEXT, "%s", "; training 4"); break;
			case 27: snprintf (sTraining, MAX_TEXT, "%s", "; training 5"); break;
			default: snprintf (sTraining, MAX_TEXT, "%s", ""); break;
		}
		EnvNrAsName (iEXEEnvL[luLevelNr], sLevelType);
		snprintf (sTemp, MAX_TEXT, "level %lu (%s%s),",
			luLevelNr, sLevelType, sTraining);
	}
	switch (iScreenS)
	{
		case 1:
			snprintf (sText, MAX_TEXT, "%s room %i", sTemp, iCurRoom);
			ShowImage (-5, (int[]){iExtras + 10, 0, 0, 0}, screen,
				93, 0, 0, 200, 70);
			break;
		case 2:
			snprintf (sText, MAX_TEXT, "%s room links", sTemp); break;
		case 3:
			snprintf (sText, MAX_TEXT, "%s events", sTemp); break;
	}

	if (iLvlWarning == 0)
	{
		DisplayTextLine (31, 5, sText, font1, color_bl, color_wh, 0);
	}

	if (iEditPoP != 2) { ShowMap(); }

	/*** refresh screen ***/
	if ((iPlaytest != 1) && (iJumpTo != 1))
		{ SDL_RenderPresent (screen); }
}
/*****************************************************************************/
void Prev (int iCurLevel)
/*****************************************************************************/
{
	int iToLoad;

	iToLoad = -1;
	switch (iEditPoP)
	{
		case 1:
			if (iCurLevel != 1)
			{
				iToLoad = iCurLevel - 1;
				if (iToLoad == -1) { iToLoad = 15; }
			}
			break;
		case 2:
		case 3:
			if (iCurLevel != 1) { iToLoad = iCurLevel - 1; }
			break;
	}
	if (iToLoad != -1)
	{
		LoadLevel (iToLoad);
		PlaySound ("wav/level_change.wav");
	}
}
/*****************************************************************************/
void Next (int iCurLevel)
/*****************************************************************************/
{
	int iToLoad;

	iToLoad = -1;
	switch (iEditPoP)
	{
		case 1:
			if (iCurLevel != 0)
			{
				iToLoad = iCurLevel + 1;
				if (iToLoad == 16) { iToLoad = 0; }
			}
			break;
		case 2:
			if (iCurLevel != 28) { iToLoad = iCurLevel + 1; }
			break;
		case 3:
			if (iCurLevel != 27) { iToLoad = iCurLevel + 1; }
			break;
	}
	if (iToLoad != -1)
	{
		LoadLevel (iToLoad);
		PlaySound ("wav/level_change.wav");
	}
}
/*****************************************************************************/
void WhereToStart (void)
/*****************************************************************************/
{
	int iTemp;
	iMinX = 0;
	iMaxX = 0;
	iMinY = 0;
	iMaxY = 0;

	for (iTemp = 1; iTemp <= iRooms; iTemp++)
	{
		iDone[iTemp] = 0;
	}
	CheckSides (arKidRoom[1], 0, 0);

	iStartRoomsX = round (12 - (((float)iMinX + (float)iMaxX) / 2));
	iStartRoomsY = round (12 - (((float)iMinY + (float)iMaxY) / 2));
}
/*****************************************************************************/
void CheckSides (int iRoom, int iX, int iY)
/*****************************************************************************/
{
	if (iX < iMinX) { iMinX = iX; }
	if (iY < iMinY) { iMinY = iY; }
	if (iX > iMaxX) { iMaxX = iX; }
	if (iY > iMaxY) { iMaxY = iY; }

	if ((iEditPoP == 3) && (iRoom > 24))
	{
		printf ("[ WARN ] Found an impossible room link in level %lu: %i\n",
			luLevelNr, iRoom); return;
	}

	iDone[iRoom] = 1;

	if ((iRoomConnections[iRoom][1] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][1] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][1] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][1]] != 1))
		{ CheckSides (iRoomConnections[iRoom][1], iX - 1, iY); }

	if ((iRoomConnections[iRoom][2] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][2] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][2] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][2]] != 1))
		{ CheckSides (iRoomConnections[iRoom][2], iX + 1, iY); }

	if ((iRoomConnections[iRoom][3] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][3] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][3] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][3]] != 1))
		{ CheckSides (iRoomConnections[iRoom][3], iX, iY - 1); }

	if ((iRoomConnections[iRoom][4] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][4] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][4] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][4]] != 1))
		{ CheckSides (iRoomConnections[iRoom][4], iX, iY + 1); }
}
/*****************************************************************************/
void ShowRooms (int iRoom, int iX, int iY, int iNext)
/*****************************************************************************/
{
	char sOnGrid[MAX_GRID + 2];
	char sTemp[MAX_GRID + 2];

	if (iX < 10)
	{
		snprintf (sTemp, MAX_GRID, "10%i", iX);
	} else {
		snprintf (sTemp, MAX_GRID, "1%i", iX);
	}
	if (iY < 10)
	{
		snprintf (sOnGrid, MAX_GRID, "%s0%i", sTemp, iY);
	} else {
		snprintf (sOnGrid, MAX_GRID, "%s%i", sTemp, iY);
	}
	if (iRoom != -1)
	{
		ShowImage (-6, (int[]){iRoom, 0, 0, 0}, ascreen,
			atoi (sOnGrid), 0, 0, 14, 14);
		if (iCurRoom == iRoom)
		{
			ShowImage (-7, (int[]){0, 0, 0, 0}, ascreen,
				atoi (sOnGrid), 0, 0, 14, 14);
		}
		if (arKidRoom[1] == iRoom)
		{
			ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen,
				atoi (sOnGrid), 0, 0, 14, 14);
		}
		if (iRoom == iMovingRoom)
		{
			ShowImage (-7, (int[]){2, 0, 0, 0}, ascreen,
				atoi (sOnGrid), 0, 0, 14, 14);
		}
	} else {
		ShowImage (-7, (int[]){3, 0, 0, 0}, ascreen, atoi (sOnGrid), 0, 0, 14, 14);
	}
	if (iRoom == iMovingRoom)
	{
		iMovingOldX = iX;
		iMovingOldY = iY;
		if (iMovingNewBusy == 0)
		{
			iMovingNewX = iMovingOldX;
			iMovingNewY = iMovingOldY;
			iMovingNewBusy = 1;
		}
	}

	if (iRoom != -1) { iDone[iRoom] = 1; }

	if (iNext == 1)
	{
		if ((iRoomConnections[iRoom][1] != 0) && /*** DOS ***/
			(iRoomConnections[iRoom][1] != 254) && /*** SNES ***/
			(iRoomConnections[iRoom][1] != 255) && /*** SNES ***/
			(iDone[iRoomConnections[iRoom][1]] != 1))
			{ ShowRooms (iRoomConnections[iRoom][1], iX - 1, iY, 1); }

		if ((iRoomConnections[iRoom][2] != 0) && /*** DOS ***/
			(iRoomConnections[iRoom][2] != 254) && /*** SNES ***/
			(iRoomConnections[iRoom][2] != 255) && /*** SNES ***/
			(iDone[iRoomConnections[iRoom][2]] != 1))
			{ ShowRooms (iRoomConnections[iRoom][2], iX + 1, iY, 1); }

		if ((iRoomConnections[iRoom][3] != 0) && /*** DOS ***/
			(iRoomConnections[iRoom][3] != 254) && /*** SNES ***/
			(iRoomConnections[iRoom][3] != 255) && /*** SNES ***/
			(iDone[iRoomConnections[iRoom][3]] != 1))
			{ ShowRooms (iRoomConnections[iRoom][3], iX, iY - 1, 1); }

		if ((iRoomConnections[iRoom][4] != 0) && /*** DOS ***/
			(iRoomConnections[iRoom][4] != 254) && /*** SNES ***/
			(iRoomConnections[iRoom][4] != 255) && /*** SNES ***/
			(iDone[iRoomConnections[iRoom][4]] != 1))
			{ ShowRooms (iRoomConnections[iRoom][4], iX, iY + 1, 1); }
	}
}
/*****************************************************************************/
void SetMapHover (int iRoom, int iX, int iY)
/*****************************************************************************/
{
	float fOffsetX, fOffsetY;
	float fRoomStartX, fRoomStartY;

	/*** Used for looping. ***/
	int iTileLoop;

	fRoomStartX = MapGridStartX() + ZoomGet() + ((iX - 1) * (51 * ZoomGet()));
	fRoomStartY = MapGridStartY() + ZoomGet() + ((iY - 1) * (31 * ZoomGet()));

	for (iTileLoop = 1; iTileLoop <= 30; iTileLoop++)
	{
		if ((iTileLoop >= 1) && (iTileLoop <= 10))
		{
			fOffsetX = (iTileLoop - 1) * 5;
			fOffsetY = 0;
		}
		else if ((iTileLoop >= 11) && (iTileLoop <= 20))
		{
			fOffsetX = (iTileLoop - 11) * 5;
			fOffsetY = 10;
		}
		else if ((iTileLoop >= 21) && (iTileLoop <= 30))
		{
			fOffsetX = (iTileLoop - 21) * 5;
			fOffsetY = 20;
		}
		fOffsetX = fOffsetX * ZoomGet();
		fOffsetY = fOffsetY * ZoomGet();

		/*** hover tile ***/
		if ((iXPosMap >= fRoomStartX + fOffsetX) &&
			(iXPosMap < fRoomStartX + fOffsetX + (5 * ZoomGet())) &&
			(iYPosMap >= fRoomStartY + fOffsetY) &&
			(iYPosMap < fRoomStartY + fOffsetY + (10 * ZoomGet())))
		{
			iMapHoverTile = iTileLoop;
		}
	}

	/*** hover room ***/
	if ((iXPosMap >= fRoomStartX) &&
		(iXPosMap <= fRoomStartX + (50 * ZoomGet())) &&
		(iYPosMap >= fRoomStartY) &&
		(iYPosMap <= fRoomStartY + (30 * ZoomGet())))
	{
		iMapHoverRoom = iRoom;
		iMapHoverYes = 1;
	}

	iDone[iRoom] = 1;

	if ((iRoomConnections[iRoom][1] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][1] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][1] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][1]] != 1))
		{ SetMapHover (iRoomConnections[iRoom][1], iX - 1, iY); }

	if ((iRoomConnections[iRoom][2] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][2] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][2] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][2]] != 1))
		{ SetMapHover (iRoomConnections[iRoom][2], iX + 1, iY); }

	if ((iRoomConnections[iRoom][3] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][3] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][3] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][3]] != 1))
		{ SetMapHover (iRoomConnections[iRoom][3], iX, iY - 1); }

	if ((iRoomConnections[iRoom][4] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][4] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][4] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][4]] != 1))
		{ SetMapHover (iRoomConnections[iRoom][4], iX, iY + 1); }
}
/*****************************************************************************/
void ShowRoomsMap (int iRoom, int iX, int iY)
/*****************************************************************************/
{
	char sInfo[MAX_INFO + 2];
	int iThing, iMod;
	float fOffsetX, fOffsetY;
	float fRoomStartX, fRoomStartY;
	char sText[MAX_TEXT + 2];
	int iB1, iB2, iB3, iB4;

	/*** Used for looping. ***/
	int iTileLoop;

	fRoomStartX = MapGridStartX() + ZoomGet() + ((iX - 1) * (51 * ZoomGet()));
	fRoomStartY = MapGridStartY() + ZoomGet() + ((iY - 1) * (31 * ZoomGet()));

	for (iTileLoop = 1; iTileLoop <= 30; iTileLoop++)
	{
		if ((iTileLoop >= 1) && (iTileLoop <= 10))
		{
			fOffsetX = (iTileLoop - 1) * 5;
			fOffsetY = 0;
		}
		else if ((iTileLoop >= 11) && (iTileLoop <= 20))
		{
			fOffsetX = (iTileLoop - 11) * 5;
			fOffsetY = 10;
		}
		else if ((iTileLoop >= 21) && (iTileLoop <= 30))
		{
			fOffsetX = (iTileLoop - 21) * 5;
			fOffsetY = 20;
		}
		fOffsetX = fOffsetX * ZoomGet();
		fOffsetY = fOffsetY * ZoomGet();

		if (iEditPoP == 1)
		{
			iThing = iThingA[iRoom][iTileLoop - 1];
			if ((iThing > 31) && (iThing != 43)) { iThing = iThing % 32; }
			iMod = iModifierA[iRoom][iTileLoop - 1][1];
			switch (iThing)
			{
				case 6: iMod = 0; break; /*** drop ***/
				case 15: iMod = 0; break; /*** raise ***/
				case 19: if ((iMod > 0) && (iMod < 64)) /*** 6-bit RGB ***/
					{ iMod = 1; } break;
				case 23: if (iMod > 0) { iMod = 1; } break; /*** teleport ***/
				case 30: if ((iMod > 0) && (iMod < 64)) /*** 6-bit RGB ***/
					{ iMod = 1; } break;
			}
			if (imgmini1[iThing][iMod] == NULL)
			{
				if (iDebug == 1)
				{
					printf ("[ WARN ] Strange tile (level %i, room %i,"
						" tile %i): %i %i!\n",
						(int)luLevelNr, iRoom, iTileLoop, iThing, iMod);
				}
				ShowImageBasic (imgminiunknown, fRoomStartX + fOffsetX,
					fRoomStartY + fOffsetY, "imgminiunknown", mscreen, ZoomGet(), 0);
			} else {
				snprintf (sInfo, MAX_INFO, "imgmini1[%i][%i]", iThing, iMod);
				ShowImageBasic (imgmini1[iThing][iMod],
					fRoomStartX + fOffsetX,
					fRoomStartY + fOffsetY,
					sInfo, mscreen, ZoomGet(), 0);
			}
		}
		if (iEditPoP == 3)
		{
			iB1 = iBlock1A[iRoom][iTileLoop - 1];
			iB2 = iBlock2A[iRoom][iTileLoop - 1];
			iB3 = iBlock3A[iRoom][iTileLoop - 1];
			iB4 = iBlock4A[iRoom][iTileLoop - 1];
			iMod = iModifierA[iRoom][iTileLoop - 1][1];
			CurTypeBlocks(); /*** Maybe not necessary. ***/
			iThing = GetTileNrSNES (iB1, iB2, iB3, iB4, iMod);
			if (iThing == 0)
				{ iThing = GetTileNrSNESApprox (iB3, iB4, iMod); }
			switch (iThing)
			{
				case 14: iMod = 0; break; /*** raise ***/
				case 15: iMod = 0; break; /*** drop ***/
				case 18: iMod = 0; break; /*** gate (open) ***/
				case 24: iMod = 0; break; /*** teleport ***/
			}
			if (imgmini3[iThing][iMod] == NULL)
			{
				if (iDebug == 1)
				{
					printf ("[ WARN ] Strange tile (level %i, room %i,"
						" tile %i): %i %i!\n",
						(int)luLevelNr, iRoom, iTileLoop, iThing, iMod);
				}
				ShowImageBasic (imgminiunknown, fRoomStartX + fOffsetX,
					fRoomStartY + fOffsetY, "imgminiunknown", mscreen, ZoomGet(), 0);
			} else {
				snprintf (sInfo, MAX_INFO, "imgmini3[%i][%i]", iThing, iMod);
				ShowImageBasic (imgmini3[iThing][iMod],
					fRoomStartX + fOffsetX,
					fRoomStartY + fOffsetY,
					sInfo, mscreen, ZoomGet(), 0);
			}
		}

		/*** guard ***/
		if (sGuardLocations[iRoom - 1] == iTileLoop - 1)
		{
			ShowImageBasic (imgminiguard, fRoomStartX + fOffsetX,
				fRoomStartY + fOffsetY, "imgminiguard", mscreen, ZoomGet(), 0);
		}

		/*** prince ***/
		if ((arKidRoom[1] == iRoom) && (arKidPos[1] == iTileLoop))
		{
			ShowImageBasic (imgminiprince, fRoomStartX + fOffsetX,
				fRoomStartY + fOffsetY, "imgminiprince", mscreen, ZoomGet(), 0);
		}

		/*** hover tile (green) ***/
		if ((iXPosMap >= fRoomStartX + fOffsetX) &&
			(iXPosMap < fRoomStartX + fOffsetX + (5 * ZoomGet())) &&
			(iYPosMap >= fRoomStartY + fOffsetY) &&
			(iYPosMap < fRoomStartY + fOffsetY + (10 * ZoomGet())))
		{
			ShowImageBasic (imgminihover, fRoomStartX + fOffsetX,
				fRoomStartY + fOffsetY, "imgminihover", mscreen, ZoomGet(), 0);
		}

		/*** related tile (yellow) ***/
		if (((iEditPoP == 1) && (RelatedToHover1 (iRoom, iTileLoop) == 1)) ||
			((iEditPoP == 3) && (RelatedToHover3 (iRoom, iTileLoop) == 1)))
		{
			ShowImageBasic (imgminirelated, fRoomStartX + fOffsetX,
				fRoomStartY + fOffsetY, "imgminirelated", mscreen, ZoomGet(), 0);
		}
	}

	/*** active room (green border) ***/
	if (iCurRoom == iRoom)
	{
		ShowImageBasic (imgbmrooma, fRoomStartX - ZoomGet(),
			fRoomStartY - ZoomGet(), "imgbmrooma", mscreen, ZoomGet(), 0);
	}

	/*** hover room (bright green border) ***/
	if ((iXPosMap >= fRoomStartX) &&
		(iXPosMap <= fRoomStartX + (50 * ZoomGet())) &&
		(iYPosMap >= fRoomStartY) &&
		(iYPosMap <= fRoomStartY + (30 * ZoomGet())))
	{
		ShowImageBasic (imgbmroomh, fRoomStartX - ZoomGet(),
			fRoomStartY - ZoomGet(), "imgbmroomh", mscreen, ZoomGet(), 0);
	}

	/*** room number ***/
	if (iMapShowNumbers == 1)
	{
		snprintf (sText, MAX_TEXT, "%i", iRoom);
		DisplayTextLine (fRoomStartX, fRoomStartY, sText,
			font4, color_bl, color_wh, 1);
	}

	iDone[iRoom] = 1;

	if ((iRoomConnections[iRoom][1] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][1] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][1] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][1]] != 1))
		{ ShowRoomsMap (iRoomConnections[iRoom][1], iX - 1, iY); }

	if ((iRoomConnections[iRoom][2] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][2] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][2] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][2]] != 1))
		{ ShowRoomsMap (iRoomConnections[iRoom][2], iX + 1, iY); }

	if ((iRoomConnections[iRoom][3] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][3] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][3] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][3]] != 1))
		{ ShowRoomsMap (iRoomConnections[iRoom][3], iX, iY - 1); }

	if ((iRoomConnections[iRoom][4] != 0) && /*** DOS ***/
		(iRoomConnections[iRoom][4] != 254) && /*** SNES ***/
		(iRoomConnections[iRoom][4] != 255) && /*** SNES ***/
		(iDone[iRoomConnections[iRoom][4]] != 1))
		{ ShowRoomsMap (iRoomConnections[iRoom][4], iX, iY + 1); }
}
