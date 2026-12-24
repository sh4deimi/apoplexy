/* Executable editing and related screens. */
/*****************************************************************************/
void EXELoad_F2_1 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];
	int iTemp;
	int iTab;

	iFdEXE = open (POP1_EXECUTABLE, O_RDONLY|O_BINARY);
	if (iFdEXE == -1)
	{
		printf ("[FAILED] Error opening %s: %s!\n", POP1_EXECUTABLE,
			strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** Starting minutes left. Starting hit points. ***/
	LSeek (iFdEXE, arStartTimeHit[iEXEType]);
	CheckCodes ("C7 06 .. ..", iFdEXE);
	ReadFromFile (iFdEXE, "", 2, sData);
	iEXEMinutesLeft = BytesAsLU (sData, 2);
	CheckCodes ("C7 06 .. ..", iFdEXE);
	ReadFromFile (iFdEXE, "", 2, sData); /*** Not using this sData. ***/
	CheckCodes ("C7 06 .. ..", iFdEXE);
	ReadFromFile (iFdEXE, "", 2, sData);
	iEXEHitPoints = BytesAsLU (sData, 2);

	/*** Allow triggering of any tile. ***/
	LSeek (iFdEXE, arAllowTr[iEXEType]);
	CheckCodes ("83 7E 0C 10", iFdEXE);
	ReadFromFile (iFdEXE, "", 2, sData);
	if ((sData[0] == 0x75) && (sData[1] == 0x18))
	{
		iEXETriggering = 0;
	} else if ((sData[0] == 0x75) && (sData[1] == 0x13)) {
		iEXETriggering = 1;
	} else {
		printf ("[ WARN ] Strange triggering value!\n");
		iEXETriggering = 0; /*** As a fallback. ***/
	}

	/*** Prince has sword. ***/
	LSeek (iFdEXE, arSword[iEXEType]);
	CheckCodes ("83 7E 06 01", iFdEXE);
	ReadFromFile (iFdEXE, "", 2, sData);
	if ((sData[0] == 0x74) && (sData[1] == 0x05)) /*** D ***/
	{
		iEXESword = -1;
	} else if ((sData[0] == 0xEB) && (sData[1] == 0x05)) { /*** N ***/
		iEXESword = 0;
	} else if ((sData[0] == 0x90) && (sData[1] == 0x90)) { /*** Y ***/
		iEXESword = 1;
	} else {
		printf ("[ WARN ] Strange sword value!\n");
		iEXESword = -1; /*** As a fallback. ***/
	}

	/*** Win. ***/
	LSeek (iFdEXE, arWin[iEXEType]);
	CheckCodes ("83 3E .. ..", iFdEXE);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEWinLevel = BytesAsLU (sData, 1);
	CheckCodes ("75 0C 83 3E .. ..", iFdEXE);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEWinRoom = BytesAsLU (sData, 1);

	/*** Base speed. ***/
	LSeek (iFdEXE, arBaseSpeed[iEXEType]);
	ReadFromFile (iFdEXE, "", 2, sData);
	iEXEBaseSpeed = BytesAsLU (sData, 2);

	/*** Fight speed. ***/
	LSeek (iFdEXE, arFightSpeed[iEXEType]);
	ReadFromFile (iFdEXE, "", 2, sData);
	iEXEFightSpeed = BytesAsLU (sData, 2);

	/*** Chomper speed. ***/
	LSeek (iFdEXE, arChomperSpeed[iEXEType]);
	ReadFromFile (iFdEXE, "", 2, sData);
	iEXEChomperSpeed = BytesAsLU (sData, 2);

	/*** (environments and enemy resources) ***/
	LSeek (iFdEXE, arEnvironment[iEXEType]);
	CheckCodes ("74 00", iFdEXE);
	for (iTemp = 0; iTemp <= 15; iTemp++)
	{
		ReadFromFile (iFdEXE, "", 1, sData);
		iEXEEnv[iTemp] = BytesAsLU (sData, 1);
	}
	if (iEXEPacked == 0)
	{
		LSeek (iFdEXE, arGuardRes[iEXEType]);
		for (iTemp = 0; iTemp <= 15; iTemp++)
		{
			ReadFromFile (iFdEXE, "", 2, sData);
			iEXEGRes[iTemp] = BytesAsLU (sData, 2);
		}
	}

	/*** Guard hit points per game level. ***/
	LSeek (iFdEXE, arGuardHit[iEXEType]);
	for (iTemp = 0; iTemp <= 15; iTemp++)
	{
		ReadFromFile (iFdEXE, "", 1, sData);
		iEXEGuard[iTemp] = BytesAsLU (sData, 1);
	}

	/*** Edit guard details. ***/
	for (iTab = 1; iTab <= 7; iTab++)
	{
		if ((iEXEPacked != 1) || ((iTab != 6) && (iTab != 7)))
		{
			LSeek (iFdEXE, arGuardDetails[iTab - 1][iEXEType]);
			for (iTemp = 1; iTemp <= 12; iTemp++)
			{
				ReadFromFile (iFdEXE, "", 2, sData);
				iEXEGuardD[iTab][iTemp] = BytesAsLU (sData, 2);
			}
		}
	}

	close (iFdEXE);
}
/*****************************************************************************/
void EXELoad_F3_1 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];

	/*** Used for looping. ***/
	int iLoopMoves;

	iFdEXE = open (POP1_EXECUTABLE, O_RDONLY|O_BINARY);
	if (iFdEXE == -1)
	{
		printf ("[FAILED] Error opening %s: %s!\n", POP1_EXECUTABLE,
			strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** Loose floor delay. ***/
	LSeek (iFdEXE, arLooseDelayA[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXELooseDelayA = BytesAsLU (sData, 1);
	LSeek (iFdEXE, arLooseDelayB[iEXEType]);
	ReadFromFile (iFdEXE, "", 2, sData);
	iEXELooseDelayB = BytesAsLU (sData, 2);
	if (((iEXELooseDelayA == 11) && (iEXELooseDelayB != 3956)) ||
		((iEXELooseDelayA != 11) && (iEXELooseDelayB != 37008)))
		{ printf ("[ WARN ] Strange loose floor delay values!\n"); }

	/*** Allow loose floor climbing. ***/
	LSeek (iFdEXE, arLooseClimbing[iEXEType]);
	ReadFromFile (iFdEXE, "", 2, sData);
	if ((sData[0] == 0x75) && (sData[1] == 0xD3))
	{
		iEXELooseClimbing = 0;
	} else if ((sData[0] == 0x90) && (sData[1] == 0x90)) {
		iEXELooseClimbing = 1;
	} else {
		printf ("[ WARN ] Strange loose climbing value!\n");
		iEXELooseClimbing = 0; /*** As a fallback. ***/
	}

	/*** Shadow start. ***/
	LSeek (iFdEXE, arShadowStart[iEXEType]);
	ReadFromFile (iFdEXE, "", 24, sData);
	iEXEShadowStartF6 = sData[0]; /*** Yes, 6 before 5. ***/
	iEXEShadowStartX6 = sData[1];
	iEXEShadowStartY6 = sData[2];
	iEXEShadowStartD6 = sData[3];
	iEXEShadowStartC6 = sData[4];
	iEXEShadowStartR6 = sData[5];
	iEXEShadowStartA6 = sData[6];
	iEXEShadowStartN6 = sData[7];
	iEXEShadowStartF5 = sData[8];
	iEXEShadowStartX5 = sData[9];
	iEXEShadowStartY5 = sData[10];
	iEXEShadowStartD5 = sData[11];
	iEXEShadowStartC5 = sData[12];
	iEXEShadowStartR5 = sData[13];
	iEXEShadowStartA5 = sData[14];
	iEXEShadowStartN5 = sData[15];
	iEXEShadowStartF12 = sData[16];
	iEXEShadowStartX12 = sData[17];
	iEXEShadowStartY12 = sData[18];
	iEXEShadowStartD12 = sData[19];
	iEXEShadowStartC12 = sData[20];
	iEXEShadowStartR12 = sData[21];
	iEXEShadowStartA12 = sData[22];
	iEXEShadowStartN12 = sData[23];

	/*** Shadow moves. ***/
	LSeek (iFdEXE, arShadowMoves[iEXEType]);
	for (iLoopMoves = 1; iLoopMoves <= 7; iLoopMoves++)
	{
		ReadFromFile (iFdEXE, "", 2, sData);
		iEXEShadowMovesTime[iLoopMoves] = BytesAsLU (sData, 2);
		ReadFromFile (iFdEXE, "", 2, sData);
		iEXEShadowMovesAction[iLoopMoves] = BytesAsLU (sData, 2);
	}

	/*** Prince moves. ***/
	LSeek (iFdEXE, arPrinceMoves[iEXEType]);
	for (iLoopMoves = 1; iLoopMoves <= 24; iLoopMoves++)
	{
		ReadFromFile (iFdEXE, "", 2, sData);
		iEXEPrinceMovesTime[iLoopMoves] = BytesAsLU (sData, 2);
		ReadFromFile (iFdEXE, "", 2, sData);
		iEXEPrinceMovesAction[iLoopMoves] = BytesAsLU (sData, 2);
	}

	close (iFdEXE);
}
/*****************************************************************************/
void EXELoad_F4_1 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];
	unsigned char sData2[MAX_DATA + 2];

	iFdEXE = open (POP1_EXECUTABLE, O_RDONLY|O_BINARY);
	if (iFdEXE == -1)
	{
		printf ("[FAILED] Error opening %s: %s!\n", POP1_EXECUTABLE,
			strerror (errno));
		exit (EXIT_ERROR);
	}

	/*** (Demo level) Playable. ***/
	LSeek (iFdEXE, arDemoPlayableD1[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	LSeek (iFdEXE, arDemoPlayableD2[iEXEType]);
	ReadFromFile (iFdEXE, "", 3, sData2);
	if ((sData[0] == 0x75) &&
		((((iEXEType == 0) || (iEXEType == 1)) && (sData2[0] == 0xB8) &&
			(sData2[1] == 0x42) && (sData2[2] == 0x00)) ||
		(((iEXEType == 2) || (iEXEType == 3)) && (sData2[0] == 0xB2) &&
			(sData2[1] == 0x44) && (sData2[2] == 0x00)) ||
		(((iEXEType == 4) || (iEXEType == 5)) && (sData2[0] == 0x84) &&
			(sData2[1] == 0x42) && (sData2[2] == 0x00)))) /*** N ***/
	{
		iEXEDemoPlayableD = 0;
	} else if ((sData[0] == 0xEB) &&
		((((iEXEType == 0) || (iEXEType == 1)) && (sData2[0] == 0x9E) &&
			(sData2[1] == 0x0F) && (sData2[2] == 0xFF)) ||
		(((iEXEType == 2) || (iEXEType == 3)) && (sData2[0] == 0xB0) &&
			(sData2[1] == 0x10) && (sData2[2] == 0xFF)) ||
		(((iEXEType == 4) || (iEXEType == 5)) && (sData2[0] == 0xAA) &&
			(sData2[1] == 0x10) && (sData2[2] == 0xFF)))) { /*** Y ***/
		iEXEDemoPlayableD = 1;
	} else {
		printf ("[ WARN ] Strange playable value!\n");
		iEXEDemoPlayableD = 0; /*** As a fallback. ***/
	}

	/*** (Demo level) Prince HP. ***/
	LSeek (iFdEXE, arDemoPrinceHP[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEDemoPrinceHP = BytesAsLU (sData, 1);

	/*** (Demo level) Ending room. ***/
	LSeek (iFdEXE, arDemoEndingRoom[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEDemoEndingRoom = BytesAsLU (sData, 1);

	/*** (Demo level) Prince skill. ***/
	LSeek (iFdEXE, arDemoPrinceSkill[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEDemoPrinceSkill = BytesAsLU (sData, 1);

	/*** (Demo level) Guard skill. ***/
	LSeek (iFdEXE, arDemoGuardSkill[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEDemoGuardSkill = BytesAsLU (sData, 1);

	/*** Disable. ***/
	if (iEXEType == 1)
	{
		LSeek (iFdEXE, arDisable2[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		switch (sData[0])
		{
			case 0xDC: iEXEDisable2 = 0; break;
			case 0x8C: iEXEDisable2 = 1; break;
			default: iEXEDisable2 = 0; break; /*** Fallback. ***/
		}
		LSeek (iFdEXE, arDisable4[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		switch (sData[0])
		{
			case 0xD7: iEXEDisable4 = 0; break;
			case 0x8C: iEXEDisable4 = 1; break;
			default: iEXEDisable4 = 0; break; /*** Fallback. ***/
		}
		LSeek (iFdEXE, arDisable5[iEXEType]);
		ReadFromFile (iFdEXE, "", 5, sData);
		if ((sData[0] == 0xD8) && (sData[1] == 0x28) &&
			(sData[2] == 0x00) && (sData[3] == 0x75) &&
			(sData[4] == 0x07)) /*** Not disabled. ***/
		{
			iEXEDisable5 = 0;
		} else if ((sData[0] == 0x8C) && (sData[1] == 0x28) &&
			(sData[2] == 0x00) && (sData[3] == 0x75) &&
			(sData[4] == 0x07)) { /*** Disabled. ***/
			iEXEDisable5 = 1;
		} else if ((sData[0] == 0x64) && (sData[1] == 0x43) &&
			(sData[2] == 0x00) && (sData[3] == 0x74) &&
			(sData[4] == 0x0C)) { /*** Disabled, but allow sheathing. ***/
			iEXEDisable5 = 2;
		} else {
			printf ("[ WARN ] Strange disable value!\n");
			iEXEDisable5 = 0; /*** As a fallback. ***/
		}
		LSeek (iFdEXE, arDisable6[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		switch (sData[0])
		{
			case 0xD9: iEXEDisable6 = 0; break;
			case 0x8C: iEXEDisable6 = 1; break;
			default: iEXEDisable6 = 0; break; /*** Fallback. ***/
		}
		LSeek (iFdEXE, arDisable7A[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		LSeek (iFdEXE, arDisable7B[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData2);
		if ((sData[0] == 0xD3) && (sData2[0] == 0xD3))
		{
			iEXEDisable7 = 0;
		} else if ((sData[0] == 0x8C) && (sData2[0] == 0x8C)) {
			iEXEDisable7 = 1;
		} else {
			iEXEDisable7 = 0; /*** Fallback. ***/
		}
		LSeek (iFdEXE, arDisable8[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		switch (sData[0])
		{
			case 0xD4: iEXEDisable8 = 0; break;
			case 0x8C: iEXEDisable8 = 1; break;
			default: iEXEDisable8 = 0; break; /*** Fallback. ***/
		}
		LSeek (iFdEXE, arDisable9A[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		LSeek (iFdEXE, arDisable9B[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData2);
		if ((sData[0] == 0xD5) && (sData2[0] == 0xD5))
		{
			iEXEDisable9 = 0;
		} else if ((sData[0] == 0x8C) && (sData2[0] == 0x8C)) {
			iEXEDisable9 = 1;
		} else {
			iEXEDisable9 = 0; /*** Fallback. ***/
		}
		LSeek (iFdEXE, arDisableS[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		switch (sData[0])
		{
			case 0x03: iEXEDisableS = 0; break;
			case 0x00: iEXEDisableS = 1; break;
			default: iEXEDisableS = 0; break; /*** Fallback. ***/
		}
	}

	/*** Autorun. ***/
	if (iEXEType == 1)
	{
		LSeek (iFdEXE, arAutorun[iEXEType]);
		ReadFromFile (iFdEXE, "", 2, sData);
		if ((sData[0] == 0x75) && (sData[1] == 0x07))
		{
			iEXEAutorun = 0; /*** No autorun. ***/
		} else if ((sData[0] == 0xEB) && (sData[1] == 0x07)) {
			iEXEAutorun = 1; /*** Left. ***/
		} else if ((sData[0] == 0xEB) && (sData[1] == 0x1C)) {
			iEXEAutorun = 2; /*** Right. ***/
		} else {
			iEXEAutorun = 0; /*** Fallback. ***/
		}
	}

	/*** Quicker painful falls. ***/
	if (iEXEType == 1)
	{
		LSeek (iFdEXE, arQuicker[iEXEType]);
		ReadFromFile (iFdEXE, "", 1, sData);
		switch (sData[0])
		{
			case 0x14: iEXEQuicker = 0; break; /*** N ***/
			case 0x11: iEXEQuicker = 1; break; /*** Y ***/
			default: iEXEQuicker = 0; break; /*** Fallback. ***/
		}
	}

	close (iFdEXE);
}
/*****************************************************************************/
void EXELoad_F5_1 (void)
/*****************************************************************************/
{
	/*** Nothing for now. ***/
}
/*****************************************************************************/
void EXELoad_F2_2 (void)
/*****************************************************************************/
{
	/*** Nothing for now. ***/
}
/*****************************************************************************/
void EXELoad_F2_3 (void)
/*****************************************************************************/
{
	int iFdEXE;
	int iGuardType;
	unsigned char sData[MAX_DATA + 2];
	unsigned char sData2[MAX_DATA + 2];
	int iTab;
	int iLevel;

	iFdEXE = open (sSNESFile, O_RDONLY|O_BINARY);

	/***************************/
	/* Used on the EXE screen. */
	/***************************/

	/*** Guard settings. ***/
	for (iTab = 1; iTab <= 9; iTab++)
	{
		LSeek (iFdEXE, ulGuardSNES[iTab - 1]);
		for (iGuardType = 1; iGuardType <= 18; iGuardType++)
		{
			if (iTab != 9)
			{
				ReadFromFile (iFdEXE, "", 1, sData);
				iEXEGuardSNES[iTab][iGuardType] = BytesAsLU (sData, 1);
			} else { /*** sprite ***/
				ReadFromFile (iFdEXE, "", 2, sData);
				switch (BytesAsLU (sData, 2))
				{
					case 244: /*** guard ***/
						iEXEGuardSNES[iTab][iGuardType] = 1; break;
					case 308: /*** skeleton ***/
						iEXEGuardSNES[iTab][iGuardType] = 2; break;
					case 936: /*** female ***/
						iEXEGuardSNES[iTab][iGuardType] = 3; break;
					case 212: /*** fat ***/
						iEXEGuardSNES[iTab][iGuardType] = 4; break;
					case 276: /*** prince ***/
						iEXEGuardSNES[iTab][iGuardType] = 5; break;
					case 340: /*** knight ***/
						iEXEGuardSNES[iTab][iGuardType] = 6; break;
					case 988: /*** kali idol ***/
						iEXEGuardSNES[iTab][iGuardType] = 7; break;
					case 372: /*** jaffar ***/
						iEXEGuardSNES[iTab][iGuardType] = 8; break;
					default: /*** Fallback. ***/
						printf ("[ WARN ] Strange sprite value: %i.\n",
							(int)BytesAsLU (sData, 2));
						iEXEGuardSNES[iTab][iGuardType] = 1; break;
				}
			}
		}
	}

	/*** Music current level. ***/
	LSeek (iFdEXE, ulMusicSNES + (int)luLevelNr - 1);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEMusicSNESValue = BytesAsLU (sData, 1);
	switch (iEXEMusicSNESValue)
	{
		case 255:
			iEXEMusicSNESOnOff = 0;
			/*** To make it easier for the user. ***/
			if (iEXEType == 0) /*** JP ***/
			{
				iEXEMusicSNESValue = arDefaultMusicValuesJP[(int)luLevelNr - 1];
			} else if ((iEXEType == 1) || (iEXEType == 2)) { /*** US or EU ***/
				iEXEMusicSNESValue = arDefaultMusicValuesUSandEU[(int)luLevelNr - 1];
			} else { /*** As a fallback. ***/
				iEXEMusicSNESValue = 1;
			}
			break;
		default: iEXEMusicSNESOnOff = 1; break;
	}

	/*** Heat haze. ***/
	LSeek (iFdEXE, ulHazeSNES);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEHazeSNESValue = BytesAsLU (sData, 1);
	switch (iEXEHazeSNESValue)
	{
		case 204:
			iEXEHazeSNESOnOff = 0;
			/*** To make it easier for the user. ***/
			iEXEHazeSNESValue = ulDefaultHazeValue;
			break;
		default: iEXEHazeSNESOnOff = 1; break;
	}

	/*** Starting hit points. ***/
	LSeek (iFdEXE, ulHitSNES);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEHitPoints = BytesAsLU (sData, 1);

	/*** Prince has sword. ***/
	LSeek (iFdEXE, ulSwordSNES);
	ReadFromFile (iFdEXE, "", 5, sData);
	if ((sData[0] == 0x00) && (sData[1] == 0x80) && (sData[2] == 0x02) &&
		(sData[3] == 0xa9) && (sData[4] == 0x01)) /*** D ***/
	{
		iEXESword = -1;
	} else if ((sData[0] == 0x00) && (sData[1] == 0x80) && (sData[2] == 0x02) &&
		(sData[3] == 0xa9) && (sData[4] == 0x00)) { /*** N ***/
		iEXESword = 0;
	} else if ((sData[0] == 0x01) && (sData[1] == 0x80) && (sData[2] == 0x02) &&
		(sData[3] == 0xa9) && (sData[4] == 0x01)) { /*** Y ***/
		iEXESword = 1;
	} else {
		printf ("[ WARN ] Strange sword value!\n");
		iEXESword = -1; /*** As a fallback. ***/
	}

	/*** Intro (level 22) is playable. ***/
	LSeek (iFdEXE, arDemoPlayableS1[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData);
	LSeek (iFdEXE, arDemoPlayableS2[iEXEType]);
	ReadFromFile (iFdEXE, "", 1, sData2);
	if ((sData[0] == 0x15) && (sData2[0] == 0x15)) /*** N ***/
	{
		iEXEDemoPlayableS = 0;
	} else if ((sData[0] == 0xcc) && (sData2[0] == 0xcc)) { /*** Y ***/
		iEXEDemoPlayableS = 1;
	} else {
		printf ("[ WARN ] Strange demo value!\n");
		iEXEDemoPlayableS = 0; /*** As a fallback. ***/
	}

	/*** Warp potion. ***/
	LSeek (iFdEXE, ulWarpRoom);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEWarpRoom = BytesAsLU (sData, 1);
	LSeek (iFdEXE, ulWarpFace);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEWarpFace = BytesAsLU (sData, 1);
	LSeek (iFdEXE, ulWarpCol);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEWarpCol = BytesAsLU (sData, 1);
	LSeek (iFdEXE, ulWarpRow);
	ReadFromFile (iFdEXE, "", 1, sData);
	iEXEWarpRow = BytesAsLU (sData, 1);

	/*************************************/
	/* Used when switching environments. */
	/*************************************/

	/*** Level type. ***/
	LSeek (iFdEXE, ulEnvL);
	for (iLevel = 1; iLevel <= 27; iLevel++)
	{
		ReadFromFile (iFdEXE, "", 1, sData);
		iEXEEnvL[iLevel] = BytesAsLU (sData, 1);
	}

	/*** Loose, buttons, doors. ***/
	LSeek (iFdEXE, ulEnvO);
	for (iLevel = 1; iLevel <= 27; iLevel++)
	{
		ReadFromFile (iFdEXE, "", 1, sData);
		iEXEEnvO[iLevel] = BytesAsLU (sData, 1);
	}

	/*** Flame addresses. ***/
	LSeek (iFdEXE, ulEnvF);
	for (iLevel = 1; iLevel <= 27; iLevel++)
	{
		ReadFromFile (iFdEXE, "", 2, sData);
		iEXEEnvF[iLevel] = BytesAsLU (sData, 2);
	}

	close (iFdEXE);
}
/*****************************************************************************/
void EXELoad_F5_3 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];

	iFdEXE = open (sSNESFile, O_RDONLY|O_BINARY);

	/*** Skeleton continue for all. ***/
	LSeek (iFdEXE, ulSkelCont);
	ReadFromFile (iFdEXE, "", 11, sData);
	if ((sData[0] == 0xAD) && (sData[1] == 0x84) && (sData[2] == 0x04) &&
		(sData[3] == 0xC9) && (sData[4] == 0x01) && (sData[5] == 0xF0) &&
		(sData[6] == 0x20) && (sData[7] == 0xC9) && (sData[8] == 0x04) &&
		(sData[9] == 0x80) && (sData[10] == 0x2C))
	{
		iEXESkelCont = 1;
	} else {
		iEXESkelCont = 0;
	}

	close (iFdEXE);
}
/*****************************************************************************/
void EXESave_F2_1 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];
	unsigned char sBytes[2 + 2];
	char sToWrite[MAX_TOWRITE + 2];
	int iTemp;
	int iTab;
	int iType;
	int iOut1, iOut2;

	iFdEXE = open (POP1_EXECUTABLE, O_RDWR|O_BINARY);

	/*** Starting minutes left. Starting hit points. ***/
	LSeek (iFdEXE, arStartTimeHit[iEXEType]);
	CheckCodes ("C7 06 .. ..", iFdEXE);
	sBytes[0] = (iEXEMinutesLeft >> 0) & 0xFF;
	sBytes[1] = (iEXEMinutesLeft >> 8) & 0xFF;
	WriteCharByChar (iFdEXE, sBytes, 2);
	CheckCodes ("C7 06 .. ..", iFdEXE);
	ReadFromFile (iFdEXE, "", 2, sData); /*** Not using this sData. ***/
	CheckCodes ("C7 06 .. ..", iFdEXE);
	sBytes[0] = (iEXEHitPoints >> 0) & 0xFF;
	sBytes[1] = (iEXEHitPoints >> 8) & 0xFF;
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Allow triggering of any tile. ***/
	LSeek (iFdEXE, arAllowTr[iEXEType]);
	CheckCodes ("83 7E 0C 10", iFdEXE);
	if (iEXETriggering == 0)
		{ sBytes[0] = 0x75; sBytes[1] = 0x18; }
			else { sBytes[0] = 0x75; sBytes[1] = 0x13; }
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Prince has sword. ***/
	LSeek (iFdEXE, arSword[iEXEType]);
	CheckCodes ("83 7E 06 01", iFdEXE);
	switch (iEXESword)
	{
		case -1: sBytes[0] = 0x74; sBytes[1] = 0x05; break; /*** D ***/
		case 0: sBytes[0] = 0xEB; sBytes[1] = 0x05; break; /*** N ***/
		case 1: sBytes[0] = 0x90; sBytes[1] = 0x90; break; /*** Y ***/
	}
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Win. ***/
	LSeek (iFdEXE, arWin[iEXEType]);
	CheckCodes ("83 3E .. ..", iFdEXE);
	sBytes[0] = iEXEWinLevel;
	WriteCharByChar (iFdEXE, sBytes, 1);
	CheckCodes ("75 0C 83 3E .. ..", iFdEXE);
	sBytes[0] = iEXEWinRoom;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** Base speed. ***/
	LSeek (iFdEXE, arBaseSpeed[iEXEType]);
	sBytes[0] = (iEXEBaseSpeed >> 0) & 0xFF;
	sBytes[1] = (iEXEBaseSpeed >> 8) & 0xFF;
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Fight speed. ***/
	LSeek (iFdEXE, arFightSpeed[iEXEType]);
	sBytes[0] = (iEXEFightSpeed >> 0) & 0xFF;
	sBytes[1] = (iEXEFightSpeed >> 8) & 0xFF;
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Chomper speed. ***/
	LSeek (iFdEXE, arChomperSpeed[iEXEType]);
	sBytes[0] = (iEXEChomperSpeed >> 0) & 0xFF;
	sBytes[1] = (iEXEChomperSpeed >> 8) & 0xFF;
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** (environments and enemy resources) ***/
	LSeek (iFdEXE, arEnvironment[iEXEType]);
	CheckCodes ("74 00", iFdEXE);
	snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
		iEXEEnv[0], iEXEEnv[1], iEXEEnv[2], iEXEEnv[3],
		iEXEEnv[4], iEXEEnv[5], iEXEEnv[6], iEXEEnv[7],
		iEXEEnv[8], iEXEEnv[9], iEXEEnv[10], iEXEEnv[11],
		iEXEEnv[12], iEXEEnv[13], iEXEEnv[14], iEXEEnv[15]);
	WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 16);
	if (iEXEPacked == 0)
	{
		LSeek (iFdEXE, arGuardRes[iEXEType]);
		for (iTemp = 0; iTemp <= 15; iTemp++)
		{
			sBytes[0] = (iEXEGRes[iTemp] >> 0) & 0xFF;
			sBytes[1] = (iEXEGRes[iTemp] >> 8) & 0xFF;
			WriteCharByChar (iFdEXE, sBytes, 2);
		}
	}

	/*** Update cCurType if necessary. ***/
	if ((iEXEEnv[(int)luLevelNr] == 0) && (cCurType == 'p'))
		{ cCurType = 'd'; }
	if ((iEXEEnv[(int)luLevelNr] == 1) && (cCurType == 'd'))
		{ cCurType = 'p'; }

	/*** Update iCurGuard if necessary. ***/
	if (iCurGuard != iEXEGRes[(int)luLevelNr])
		{ iCurGuard = iEXEGRes[(int)luLevelNr]; }

	/*** Skeletons should be immortal. ***/
	if (iEXEPacked == 0)
	{
		LSeek (iFdEXE, arImmortal[iEXEType]);
		if ((iEXEGRes[3] != 2) || (iEXEGRes[0] == 2) ||
			(iEXEGRes[1] == 2) || (iEXEGRes[2] == 2) || (iEXEGRes[4] == 2) ||
			(iEXEGRes[5] == 2) || (iEXEGRes[6] == 2) || (iEXEGRes[7] == 2) ||
			(iEXEGRes[8] == 2) || (iEXEGRes[9] == 2) || (iEXEGRes[10] == 2) ||
			(iEXEGRes[11] == 2) || (iEXEGRes[12] == 2) || (iEXEGRes[13] == 2) ||
			(iEXEGRes[14] == 2) || (iEXEGRes[15] == 2))
		{
			/*** Make all skeletons immortal. ***/
			switch (iEXEType)
			{
				case 1: /*** u0 ***/
					snprintf (sToWrite, MAX_TOWRITE,
						"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
						0xEB, 0x0F, 0xC7, 0x06, 0x88, 0x58, 0x00, 0x00, 0xB0, 0x04,
						0x83, 0xBF, 0xD4, 0x03, 0x02, 0x74, 0x02, 0xB0, 0x02, 0xA2,
						0x2D, 0x3D, 0x90, 0x90, 0x90, 0x90, 0x90);
					WriteCharByChar (iFdEXE, (unsigned char *)sToWrite, 27);
					break;
				case 3: /*** u3 ***/
					break;
				case 5: /*** u4 ***/
					break;
			}
		} else {
			/*** Back to the default. ***/
			switch (iEXEType)
			{
				case 1: /*** u0 ***/
					snprintf (sToWrite, MAX_TOWRITE,
						"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
						0xEB, 0x06, 0xC7, 0x06, 0x88, 0x58, 0x00, 0x00, 0x83, 0x3E,
						0x9E, 0x0F, 0x03, 0x75, 0x07, 0xC6, 0x06, 0x2D, 0x3D, 0x04,
						0xEB, 0x05, 0xC6, 0x06, 0x2D, 0x3D, 0x02);
					WriteCharByChar (iFdEXE, (unsigned char *)sToWrite, 27);
					break;
				case 3: /*** u3 ***/
					break;
				case 5: /*** u4 ***/
					break;
			}
		}
	}

	/*** Guard hit points per game level. ***/
	LSeek (iFdEXE, arGuardHit[iEXEType]);
	snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
		iEXEGuard[0], iEXEGuard[1], iEXEGuard[2], iEXEGuard[3],
		iEXEGuard[4], iEXEGuard[5], iEXEGuard[6], iEXEGuard[7],
		iEXEGuard[8], iEXEGuard[9], iEXEGuard[10], iEXEGuard[11],
		iEXEGuard[12], iEXEGuard[13], iEXEGuard[14], iEXEGuard[15]);
	WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 16);

	/*** Edit guard details. ***/
	for (iTab = 1; iTab <= 7; iTab++)
	{
		if ((iEXEPacked != 1) || ((iTab != 6) && (iTab != 7)))
		{
			LSeek (iFdEXE, arGuardDetails[iTab - 1][iEXEType]);
			for (iType = 1; iType <= 12; iType++)
			{
				SSLittleEndianToHexToInts (iEXEGuardD[iTab][iType], &iOut1, &iOut2);
				snprintf (sToWrite, MAX_TOWRITE, "%c%c", iOut2, iOut1);
				WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 2);
			}
		}
	}

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXESave_F3_1 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sBytes[8 + 2];

	/*** Used for looping. ***/
	int iLoopMoves;

	iFdEXE = open (POP1_EXECUTABLE, O_RDWR|O_BINARY);

	/*** Loose floor delay. ***/
	LSeek (iFdEXE, arLooseDelayA[iEXEType]);
	sBytes[0] = iEXELooseDelayA;
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, arLooseDelayB[iEXEType]);
	sBytes[0] = (iEXELooseDelayB >> 0) & 0xFF;
	sBytes[1] = (iEXELooseDelayB >> 8) & 0xFF;
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Allow loose floor climbing. ***/
	LSeek (iFdEXE, arLooseClimbing[iEXEType]);
	if (iEXELooseClimbing == 0)
		{ sBytes[0] = 0x75; sBytes[1] = 0xD3; }
			else { sBytes[0] = 0x90; sBytes[1] = 0x90; }
	WriteCharByChar (iFdEXE, sBytes, 2);

	/*** Shadow start. ***/
	LSeek (iFdEXE, arShadowStart[iEXEType]);
	sBytes[0] = iEXEShadowStartF6; /*** Yes, 6 before 5. ***/
	sBytes[1] = iEXEShadowStartX6;
	sBytes[2] = iEXEShadowStartY6;
	sBytes[3] = iEXEShadowStartD6;
	sBytes[4] = iEXEShadowStartC6;
	sBytes[5] = iEXEShadowStartR6;
	sBytes[6] = iEXEShadowStartA6;
	sBytes[7] = iEXEShadowStartN6;
	WriteCharByChar (iFdEXE, sBytes, 8);
	sBytes[0] = iEXEShadowStartF5;
	sBytes[1] = iEXEShadowStartX5;
	sBytes[2] = iEXEShadowStartY5;
	sBytes[3] = iEXEShadowStartD5;
	sBytes[4] = iEXEShadowStartC5;
	sBytes[5] = iEXEShadowStartR5;
	sBytes[6] = iEXEShadowStartA5;
	sBytes[7] = iEXEShadowStartN5;
	WriteCharByChar (iFdEXE, sBytes, 8);
	sBytes[0] = iEXEShadowStartF12;
	sBytes[1] = iEXEShadowStartX12;
	sBytes[2] = iEXEShadowStartY12;
	sBytes[3] = iEXEShadowStartD12;
	sBytes[4] = iEXEShadowStartC12;
	sBytes[5] = iEXEShadowStartR12;
	sBytes[6] = iEXEShadowStartA12;
	sBytes[7] = iEXEShadowStartN12;
	WriteCharByChar (iFdEXE, sBytes, 8);

	/*** Shadow moves. ***/
	LSeek (iFdEXE, arShadowMoves[iEXEType]);
	for (iLoopMoves = 1; iLoopMoves <= 7; iLoopMoves++)
	{
		sBytes[0] = (iEXEShadowMovesTime[iLoopMoves] >> 0) & 0xFF;
		sBytes[1] = (iEXEShadowMovesTime[iLoopMoves] >> 8) & 0xFF;
		WriteCharByChar (iFdEXE, sBytes, 2);
		sBytes[0] = (iEXEShadowMovesAction[iLoopMoves] >> 0) & 0xFF;
		sBytes[1] = (iEXEShadowMovesAction[iLoopMoves] >> 8) & 0xFF;
		WriteCharByChar (iFdEXE, sBytes, 2);
	}

	/*** Prince moves. ***/
	LSeek (iFdEXE, arPrinceMoves[iEXEType]);
	for (iLoopMoves = 1; iLoopMoves <= 24; iLoopMoves++)
	{
		sBytes[0] = (iEXEPrinceMovesTime[iLoopMoves] >> 0) & 0xFF;
		sBytes[1] = (iEXEPrinceMovesTime[iLoopMoves] >> 8) & 0xFF;
		WriteCharByChar (iFdEXE, sBytes, 2);
		sBytes[0] = (iEXEPrinceMovesAction[iLoopMoves] >> 0) & 0xFF;
		sBytes[1] = (iEXEPrinceMovesAction[iLoopMoves] >> 8) & 0xFF;
		WriteCharByChar (iFdEXE, sBytes, 2);
	}

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXESave_F4_1 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sBytes[8 + 2];

	iFdEXE = open (POP1_EXECUTABLE, O_RDWR|O_BINARY);

	/*** (Demo level) Playable. ***/
	LSeek (iFdEXE, arDemoPlayableD1[iEXEType]);
	switch (iEXEDemoPlayableD)
	{
		case 0: sBytes[0] = 0x75; break; /*** N ***/
		case 1: sBytes[0] = 0xEB; break; /*** Y ***/
	}
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, arDemoPlayableD2[iEXEType]);
	switch (iEXEDemoPlayableD)
	{
		case 0: /*** N ***/
			switch (iEXEType)
			{
				case 0: case 1:
					sBytes[0] = 0xB8; sBytes[1] = 0x42; sBytes[2] = 0x00; break;
				case 2: case 3:
					sBytes[0] = 0xB2; sBytes[1] = 0x44; sBytes[2] = 0x00; break;
				case 4: case 5:
					sBytes[0] = 0x84; sBytes[1] = 0x42; sBytes[2] = 0x00; break;
			}
			break;
		case 1: /*** Y ***/
			switch (iEXEType)
			{
				case 0: case 1:
					sBytes[0] = 0x9E; sBytes[1] = 0x0F; sBytes[2] = 0xFF; break;
				case 2: case 3:
					sBytes[0] = 0xB0; sBytes[1] = 0x10; sBytes[2] = 0xFF; break;
				case 4: case 5:
					sBytes[0] = 0xAA; sBytes[1] = 0x10; sBytes[2] = 0xFF; break;
			}
			break;
	}
	WriteCharByChar (iFdEXE, sBytes, 3);

	/*** (Demo level) Prince HP. ***/
	LSeek (iFdEXE, arDemoPrinceHP[iEXEType]);
	sBytes[0] = iEXEDemoPrinceHP;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** (Demo level) Ending room. ***/
	LSeek (iFdEXE, arDemoEndingRoom[iEXEType]);
	sBytes[0] = iEXEDemoEndingRoom;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** (Demo level) Prince skill. ***/
	LSeek (iFdEXE, arDemoPrinceSkill[iEXEType]);
	sBytes[0] = iEXEDemoPrinceSkill;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** (Demo level) Guard skill. ***/
	LSeek (iFdEXE, arDemoGuardSkill[iEXEType]);
	sBytes[0] = iEXEDemoGuardSkill;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** Disable. ***/
	if (iEXEType == 1)
	{
		switch (iEXEDisable2)
		{
			case 0: sBytes[0] = 0xDC; break;
			case 1: sBytes[0] = 0x8C; break;
		}
		LSeek (iFdEXE, arDisable2[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		/***/
		switch (iEXEDisable4)
		{
			case 0: sBytes[0] = 0xD7; break;
			case 1: sBytes[0] = 0x8C; break;
		}
		LSeek (iFdEXE, arDisable4[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		/***/
		switch (iEXEDisable5)
		{
			case 0: /*** Not disabled. ***/
				sBytes[0] = 0xD8; sBytes[1] = 0x28; sBytes[2] = 0x00;
				sBytes[3] = 0x75; sBytes[4] = 0x07; break;
			case 1: /*** Disabled. ***/
				sBytes[0] = 0x8C; sBytes[1] = 0x28; sBytes[2] = 0x00;
				sBytes[3] = 0x75; sBytes[4] = 0x07; break;
			case 2: /*** Disabled, but allow sheathing. ***/
				sBytes[0] = 0x64; sBytes[1] = 0x43; sBytes[2] = 0x00;
				sBytes[3] = 0x74; sBytes[4] = 0x0C; break;
		}
		LSeek (iFdEXE, arDisable5[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 5);
		/***/
		switch (iEXEDisable6)
		{
			case 0: sBytes[0] = 0xD9; break;
			case 1: sBytes[0] = 0x8C; break;
		}
		LSeek (iFdEXE, arDisable6[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		/***/
		switch (iEXEDisable7)
		{
			case 0: sBytes[0] = 0xD3; break;
			case 1: sBytes[0] = 0x8C; break;
		}
		LSeek (iFdEXE, arDisable7A[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		LSeek (iFdEXE, arDisable7B[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		/***/
		switch (iEXEDisable8)
		{
			case 0: sBytes[0] = 0xD4; break;
			case 1: sBytes[0] = 0x8C; break;
		}
		LSeek (iFdEXE, arDisable8[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		/***/
		switch (iEXEDisable9)
		{
			case 0: sBytes[0] = 0xD5; break;
			case 1: sBytes[0] = 0x8C; break;
		}
		LSeek (iFdEXE, arDisable9A[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		LSeek (iFdEXE, arDisable9B[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
		/***/
		switch (iEXEDisableS)
		{
			case 0: sBytes[0] = 0x03; break;
			case 1: sBytes[0] = 0x00; break;
		}
		LSeek (iFdEXE, arDisableS[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
	}

	/*** Autorun. ***/
	if (iEXEType == 1)
	{
		switch (iEXEAutorun)
		{
			case 0: /*** No autorun. ***/
				sBytes[0] = 0x75; sBytes[1] = 0x07; break;
			case 1: /*** Left. ***/
				sBytes[0] = 0xEB; sBytes[1] = 0x07; break;
			case 2: /*** Right. ***/
				sBytes[0] = 0xEB; sBytes[1] = 0x1C; break;
		}
		LSeek (iFdEXE, arAutorun[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 2);
	}

	/*** Quicker painful falls. ***/
	if (iEXEType == 1)
	{
		switch (iEXEQuicker)
		{
			case 0: sBytes[0] = 0x14; break; /*** N ***/
			case 1: sBytes[0] = 0x11; break; /*** Y ***/
		}
		LSeek (iFdEXE, arQuicker[iEXEType]);
		WriteCharByChar (iFdEXE, sBytes, 1);
	}

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXESave_F5_1 (void)
/*****************************************************************************/
{
	/*** Nothing for now. ***/

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXESave_F2_2 (void)
/*****************************************************************************/
{
	/*** Nothing for now. ***/

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXESave_F2_3 (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sBytes[5 + 2];
	char sToWrite[MAX_TOWRITE + 2];
	int iTab;
	int iType;
	int iIn, iOut1, iOut2;
	int iLevel;

	iFdEXE = open (sSNESFile, O_RDWR|O_BINARY);

	/***************************/
	/* Used on the EXE screen. */
	/***************************/

	/*** Guard settings. ***/
	for (iTab = 1; iTab <= 9; iTab++)
	{
		LSeek (iFdEXE, ulGuardSNES[iTab - 1]);
		for (iType = 1; iType <= 18; iType++)
		{
			if (iTab != 9)
			{
				snprintf (sToWrite, MAX_TOWRITE, "%c", iEXEGuardSNES[iTab][iType]);
				WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 1);
			} else { /*** sprite ***/
				switch (iEXEGuardSNES[iTab][iType])
				{
					case 1: iIn = 244; break; /*** guard ***/
					case 2: iIn = 308; break; /*** skeleton ***/
					case 3: iIn = 936; break; /*** female ***/
					case 4: iIn = 212; break; /*** fat ***/
					case 5: iIn = 276; break; /*** prince ***/
					case 6: iIn = 340; break; /*** knight ***/
					case 7: iIn = 988; break; /*** kali idol ***/
					case 8: iIn = 372; break; /*** jaffar ***/
					default: iIn = 244; break; /*** To prevent warnings. ***/
				}
				SSLittleEndianToHexToInts (iIn, &iOut1, &iOut2);
				snprintf (sToWrite, MAX_TOWRITE, "%c%c", iOut2, iOut1);
				WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 2);
			}
		}
	}

	/*** Music current level. ***/
	LSeek (iFdEXE, ulMusicSNES + (int)luLevelNr - 1);
	switch (iEXEMusicSNESOnOff)
	{
		case 1: sBytes[0] = iEXEMusicSNESValue; break;
		case 0: sBytes[0] = 255; break;
		default:
			printf ("[ WARN ] Invalid iEXEMusicSNESOnOff value: %i!\n",
				iEXEMusicSNESOnOff); sBytes[0] = 1; break; /*** Fallback. ***/
	}
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** Heat haze. ***/
	LSeek (iFdEXE, ulHazeSNES);
	switch (iEXEHazeSNESOnOff)
	{
		case 1: sBytes[0] = iEXEHazeSNESValue; break;
		case 0: sBytes[0] = 204; break;
	}
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** Starting hit points. ***/
	LSeek (iFdEXE, ulHitSNES);
	sBytes[0] = iEXEHitPoints;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** Prince has sword. ***/
	LSeek (iFdEXE, ulSwordSNES);
	switch (iEXESword)
	{
		case -1: /*** D ***/
			sBytes[0] = 0x00; sBytes[1] = 0x80; sBytes[2] = 0x02;
			sBytes[3] = 0xa9; sBytes[4] = 0x01; break;
		case 0: /*** N ***/
			sBytes[0] = 0x00; sBytes[1] = 0x80; sBytes[2] = 0x02;
			sBytes[3] = 0xa9; sBytes[4] = 0x00; break;
		case 1: /*** Y ***/
			sBytes[0] = 0x01; sBytes[1] = 0x80; sBytes[2] = 0x02;
			sBytes[3] = 0xa9; sBytes[4] = 0x01; break;
	}
	WriteCharByChar (iFdEXE, sBytes, 5);

	/*** Intro (level 22) is playable. ***/
	LSeek (iFdEXE, arDemoPlayableS1[iEXEType]);
	switch (iEXEDemoPlayableS)
	{
		case 0: sBytes[0] = 0x15; break; /*** N ***/
		case 1: sBytes[0] = 0xcc; break; /*** Y ***/
	}
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, arDemoPlayableS2[iEXEType]);
	switch (iEXEDemoPlayableS)
	{
		case 0: sBytes[0] = 0x15; break; /*** N ***/
		case 1: sBytes[0] = 0xcc; break; /*** Y ***/
	}
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*** Warp potion. ***/
	LSeek (iFdEXE, ulWarpRoom);
	sBytes[0] = iEXEWarpRoom;
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, ulWarpFace);
	sBytes[0] = iEXEWarpFace;
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, ulWarpCol);
	sBytes[0] = iEXEWarpCol;
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, ulWarpRow);
	sBytes[0] = iEXEWarpRow;
	WriteCharByChar (iFdEXE, sBytes, 1);

	/*************************************/
	/* Used when switching environments. */
	/*************************************/

	/*** Level type. ***/
	LSeek (iFdEXE, ulEnvL);
	for (iLevel = 1; iLevel <= 27; iLevel++)
	{
		snprintf (sToWrite, MAX_TOWRITE, "%c", iEXEEnvL[iLevel]);
		WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 1);
	}

	/*** Loose, buttons, doors. ***/
	LSeek (iFdEXE, ulEnvO);
	for (iLevel = 1; iLevel <= 27; iLevel++)
	{
		snprintf (sToWrite, MAX_TOWRITE, "%c", iEXEEnvO[iLevel]);
		WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 1);
	}

	/*** Flame addresses. ***/
	LSeek (iFdEXE, ulEnvF);
	for (iLevel = 1; iLevel <= 27; iLevel++)
	{
		SSLittleEndianToHexToInts (iEXEEnvF[iLevel], &iOut1, &iOut2);
		snprintf (sToWrite, MAX_TOWRITE, "%c%c", iOut2, iOut1);
		WriteCharByChar (iFdEXE, (unsigned char*)sToWrite, 2);
	}

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXESave_F5_3 (void)
/*****************************************************************************/
{
	int iFdEXE;
	char sToWrite[MAX_TOWRITE + 2];

	iFdEXE = open (sSNESFile, O_RDWR|O_BINARY);

	/*** Skeleton continue for all. ***/
	LSeek (iFdEXE, ulSkelCont);
	switch (iEXESkelCont)
	{
		case 0:
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c",
				0xAD, 0x84, 0x04, 0xC9, 0x04, 0xF0, 0x30, 0xC9, 0x01, 0xF0, 0x1C);
			WriteCharByChar (iFdEXE, (unsigned char *)sToWrite, 11); break;
		case 1:
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c",
				0xAD, 0x84, 0x04, 0xC9, 0x01, 0xF0, 0x20, 0xC9, 0x04, 0x80, 0x2C);
			WriteCharByChar (iFdEXE, (unsigned char *)sToWrite, 11); break;
	}

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void EXECheckbox (int iX, int iY17, int *iChange, int iTo)
/*****************************************************************************/
{
	if ((InArea (iX, 241 + (iY17 * 17), iX + 14, 255 + (iY17 * 17)) == 1) &&
		(*iChange != iTo))
	{
		*iChange = iTo;
		PlaySound ("wav/check_box.wav");
	}
}
/*****************************************************************************/
void EXE (void)
/*****************************************************************************/
{
	int iEXE;
	SDL_Event event;
	int iTemp, iTemp2;
	int iRow, iCol, iUseL, iUseR;
	int iTabMin, iTabMax;
	int iEXEMusicSNESValueOld;

	iEXE = 1;
	iStatusBarFrame = 1;
	snprintf (sStatus, MAX_STATUS, "%s", "");

	switch (iEditPoP)
	{
		case 1: EXELoad_F2_1(); break;
		case 2: EXELoad_F2_2(); break;
		case 3: EXELoad_F2_3(); break;
	}

	PlaySound ("wav/popup.wav");
	ShowEXE();
	while (iEXE == 1)
	{
		if (iNoAnim == 0)
		{
			/*** We use the global REFRESH. No need for newticks/oldticks. ***/
			iStatusBarFrame++;
			if (iStatusBarFrame == 19) { iStatusBarFrame = 1; }
			ShowEXE();
		}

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
							switch (iEditPoP)
							{
								case 1: EXESave_F2_1(); break;
								case 2: EXESave_F2_2(); break;
								case 3: EXESave_F2_3(); break;
							}
							iEXE = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iEXE = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							switch (iEditPoP)
							{
								case 1: EXESave_F2_1(); break;
								case 2: EXESave_F2_2(); break;
								case 3: EXESave_F2_3(); break;
							}
							iEXE = 0; break;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (iEditPoP == 1)
					{
						if ((InArea (608, 35, 656, 51) == 1) || /*** CusPop ***/
							((InArea (445, 296, 445 + 115, 296 + 16) == 1) &&
							(iEXEDetails == 0)) || /*** Edit guard details. ***/
							((InArea (572, 293, 572 + 87, 293 + 16) == 1) &&
							(iEXEDetails == 1))) /*** Edit hit points. ***/
						{
							SDL_SetCursor (curHand);
						} else {
							SDL_SetCursor (curArrow);
						}

						UpdateStatusBar_F2_1();
					}
					if (iEditPoP == 3)
					{
						if (InArea (614, 35, 655, 51) == 1) /*** thread ***/
						{
							SDL_SetCursor (curHand);
						} else {
							SDL_SetCursor (curArrow);
						}

						UpdateStatusBar_F2_3();
					}
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** Save ***/
						{
							if (iEXESave != 1) { iEXESave = 1; }
							ShowEXE();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iEXESave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							switch (iEditPoP)
							{
								case 1: EXESave_F2_1(); break;
								case 2: EXESave_F2_2(); break;
								case 3: EXESave_F2_3(); break;
							}
							iEXE = 0;
						}

						if (iEditPoP == 1)
						{
							/*** CusPop ***/
							if (InArea (608, 35, 656, 51) == 1)
							{
								OpenURL (URL_CUSPOP);
							}

							/*** Starting minutes left. ***/
							PlusMinus (&iEXEMinutesLeft, 219, 76 + (0 * 24), 0, 999, -10, 0);
							PlusMinus (&iEXEMinutesLeft, 234, 76 + (0 * 24), 0, 999, -1, 0);
							PlusMinus (&iEXEMinutesLeft, 304, 76 + (0 * 24), 0, 999, +1, 0);
							PlusMinus (&iEXEMinutesLeft, 319, 76 + (0 * 24), 0, 999, +10, 0);

							/*** Starting hit points. ***/
							PlusMinus (&iEXEHitPoints, 219, 76 + (1 * 24), 0, 999, -10, 0);
							PlusMinus (&iEXEHitPoints, 234, 76 + (1 * 24), 0, 999, -1, 0);
							PlusMinus (&iEXEHitPoints, 304, 76 + (1 * 24), 0, 999, +1, 0);
							PlusMinus (&iEXEHitPoints, 319, 76 + (1 * 24), 0, 999, +10, 0);

							/*** Allow triggering of any tile. ***/
							if ((InArea (261, 129, 275, 143) == 1) && (iEXETriggering == 1))
								{ iEXETriggering = 0; PlaySound ("wav/check_box.wav"); }
							if ((InArea (276, 129, 290, 143) == 1) && (iEXETriggering == 0))
								{ iEXETriggering = 1; PlaySound ("wav/check_box.wav"); }

							/*** Prince has sword (PoP1 for DOS). ***/
							if ((InArea (253, 153, 267, 167) == 1) && (iEXESword != -1))
								{ iEXESword = -1; PlaySound ("wav/check_box.wav"); }
							if ((InArea (268, 153, 282, 167) == 1) && (iEXESword != 0))
								{ iEXESword = 0; PlaySound ("wav/check_box.wav"); }
							if ((InArea (283, 153, 297, 167) == 1) && (iEXESword != 1))
								{ iEXESword = 1; PlaySound ("wav/check_box.wav"); }

							/*** Win. ***/
							/*** level ***/
							PlusMinus (&iEXEWinLevel, 81, 176, 1, 14, -1, 0);
							PlusMinus (&iEXEWinLevel, 151, 176, 1, 14, +1, 0);
							/*** room ***/
							PlusMinus (&iEXEWinRoom, 219, 176, 1, 24, -10, 0);
							PlusMinus (&iEXEWinRoom, 234, 176, 1, 24, -1, 0);
							PlusMinus (&iEXEWinRoom, 304, 176, 1, 24, +1, 0);
							PlusMinus (&iEXEWinRoom, 319, 176, 1, 24, +10, 0);

							/*** Base speed. ***/
							PlusMinus (&iEXEBaseSpeed, 415, 331, 0, 10, -1, 0);
							PlusMinus (&iEXEBaseSpeed, 485, 331, 0, 10, +1, 0);

							/*** Fight speed. ***/
							PlusMinus (&iEXEFightSpeed, 415, 355, 0, 15, -1, 0);
							PlusMinus (&iEXEFightSpeed, 485, 355, 0, 15, +1, 0);

							/*** Chomper speed. ***/
							PlusMinus (&iEXEChomperSpeed, 576, 331, 6, 127, -1, 0);
							PlusMinus (&iEXEChomperSpeed, 646, 331, 6, 127, +1, 0);

							/*** (environments and enemy resources) ***/
							for (iTemp = 0; iTemp <= 7; iTemp++) /*** 1-8 ***/
							{
								iTemp2 = iTemp + 1;
								EXECheckbox (35, iTemp, &iEXEEnv[iTemp2], 0); /*** D ***/
								EXECheckbox (50, iTemp, &iEXEEnv[iTemp2], 1); /*** P ***/
								if (iEXEPacked == 0)
								{
									EXECheckbox (69, iTemp, &iEXEGRes[iTemp2], 0); /*** G ***/
									EXECheckbox (84, iTemp, &iEXEGRes[iTemp2], 1); /*** F ***/
									EXECheckbox (99, iTemp, &iEXEGRes[iTemp2], 2); /*** S ***/
									EXECheckbox (114, iTemp, &iEXEGRes[iTemp2], 3); /*** J ***/
									EXECheckbox (129, iTemp, &iEXEGRes[iTemp2], 4); /*** M ***/
									EXECheckbox (144, iTemp,
										&iEXEGRes[iTemp2], 65535); /*** N ***/
								}
							}
							for (iTemp = 0; iTemp <= 7; iTemp++) /*** 9-15 and 0 ***/
							{
								iTemp2 = iTemp + 9;
								if (iTemp2 == 16) { iTemp2 = 0; }
								EXECheckbox (208, iTemp, &iEXEEnv[iTemp2], 0); /*** D ***/
								EXECheckbox (223, iTemp, &iEXEEnv[iTemp2], 1); /*** P ***/
								if (iEXEPacked == 0)
								{
									EXECheckbox (242, iTemp, &iEXEGRes[iTemp2], 0); /*** G ***/
									EXECheckbox (257, iTemp, &iEXEGRes[iTemp2], 1); /*** F ***/
									EXECheckbox (272, iTemp, &iEXEGRes[iTemp2], 2); /*** S ***/
									EXECheckbox (287, iTemp, &iEXEGRes[iTemp2], 3); /*** J ***/
									EXECheckbox (302, iTemp, &iEXEGRes[iTemp2], 4); /*** M ***/
									EXECheckbox (317, iTemp,
										&iEXEGRes[iTemp2], 65535); /*** N ***/
								}
							}

							if (iEXEDetails == 0)
							{
								/*** Edit guard details. ***/
								if (InArea (445, 296, 445 + 115, 296 + 16) == 1)
								{
									iEXEDetails = 1;
								}

								/*** Guard hit points per game level. ***/
								/*** 1 ***/
								PlusMinus (&iEXEGuard[1], 361, 76 + (0 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[1], 376, 76 + (0 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[1], 446, 76 + (0 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[1], 461, 76 + (0 * 24), 0, 255, +10, 0);
								/*** 2 ***/
								PlusMinus (&iEXEGuard[2], 361, 76 + (1 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[2], 376, 76 + (1 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[2], 446, 76 + (1 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[2], 461, 76 + (1 * 24), 0, 255, +10, 0);
								/*** 3 ***/
								PlusMinus (&iEXEGuard[3], 361, 76 + (2 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[3], 376, 76 + (2 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[3], 446, 76 + (2 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[3], 461, 76 + (2 * 24), 0, 255, +10, 0);
								/*** 4 ***/
								PlusMinus (&iEXEGuard[4], 361, 76 + (3 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[4], 376, 76 + (3 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[4], 446, 76 + (3 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[4], 461, 76 + (3 * 24), 0, 255, +10, 0);
								/*** 5 ***/
								PlusMinus (&iEXEGuard[5], 361, 76 + (4 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[5], 376, 76 + (4 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[5], 446, 76 + (4 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[5], 461, 76 + (4 * 24), 0, 255, +10, 0);
								/*** 6 ***/
								PlusMinus (&iEXEGuard[6], 361, 76 + (5 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[6], 376, 76 + (5 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[6], 446, 76 + (5 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[6], 461, 76 + (5 * 24), 0, 255, +10, 0);
								/*** 7 ***/
								PlusMinus (&iEXEGuard[7], 361, 76 + (6 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[7], 376, 76 + (6 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[7], 446, 76 + (6 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[7], 461, 76 + (6 * 24), 0, 255, +10, 0);
								/*** 8 ***/
								PlusMinus (&iEXEGuard[8], 361, 76 + (7 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[8], 376, 76 + (7 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[8], 446, 76 + (7 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[8], 461, 76 + (7 * 24), 0, 255, +10, 0);
								/*** 9 ***/
								PlusMinus (&iEXEGuard[9], 546, 76 + (0 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[9], 561, 76 + (0 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[9], 631, 76 + (0 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[9], 646, 76 + (0 * 24), 0, 255, +10, 0);
								/*** 10 ***/
								PlusMinus (&iEXEGuard[10], 546, 76 + (1 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[10], 561, 76 + (1 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[10], 631, 76 + (1 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[10], 646, 76 + (1 * 24), 0, 255, +10, 0);
								/*** 11 ***/
								PlusMinus (&iEXEGuard[11], 546, 76 + (2 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[11], 561, 76 + (2 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[11], 631, 76 + (2 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[11], 646, 76 + (2 * 24), 0, 255, +10, 0);
								/*** 12a ***/
								PlusMinus (&iEXEGuard[12], 546, 76 + (3 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[12], 561, 76 + (3 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[12], 631, 76 + (3 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[12], 646, 76 + (3 * 24), 0, 255, +10, 0);
								/*** 12b ***/
								PlusMinus (&iEXEGuard[13], 546, 76 + (4 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[13], 561, 76 + (4 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[13], 631, 76 + (4 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[13], 646, 76 + (4 * 24), 0, 255, +10, 0);
								/*** prncss ***/
								PlusMinus (&iEXEGuard[14], 546, 76 + (5 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[14], 561, 76 + (5 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[14], 631, 76 + (5 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[14], 646, 76 + (5 * 24), 0, 255, +10, 0);
								/*** potions ***/
								PlusMinus (&iEXEGuard[15], 546, 76 + (6 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[15], 561, 76 + (6 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[15], 631, 76 + (6 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[15], 646, 76 + (6 * 24), 0, 255, +10, 0);
								/*** demo ***/
								PlusMinus (&iEXEGuard[0], 546, 76 + (7 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuard[0], 561, 76 + (7 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuard[0], 631, 76 + (7 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuard[0], 646, 76 + (7 * 24), 0, 255, +10, 0);
							} else {
								/*** Edit hit points. ***/
								if (InArea (572, 293, 572 + 87, 293 + 16) == 1)
								{
									iEXEDetails = 0;
								}

								/*** strike prob. ***/
								if ((InArea (361, 236, 454, 254) == 1) && (iEXETab != 1))
									{ iEXETab = 1; PlaySound ("wav/extras.wav"); }
								/*** re-strike prob. ***/
								if ((InArea (463, 236, 556, 254) == 1) && (iEXETab != 2))
									{ iEXETab = 2; PlaySound ("wav/extras.wav"); }
								/*** block prob. ***/
								if ((InArea (565, 236, 658, 254) == 1) && (iEXETab != 3))
									{ iEXETab = 3; PlaySound ("wav/extras.wav"); }
								/*** imp. block prob. ***/
								if ((InArea (361, 263, 454, 281) == 1) && (iEXETab != 4))
									{ iEXETab = 4; PlaySound ("wav/extras.wav"); }
								/*** advance prob. ***/
								if ((InArea (463, 263, 556, 281) == 1) && (iEXETab != 5))
									{ iEXETab = 5; PlaySound ("wav/extras.wav"); }
								/*** refractory timer ***/
								if ((InArea (565, 263, 658, 281) == 1) && (iEXETab != 6) &&
									(iEXEPacked == 0))
									{ iEXETab = 6; PlaySound ("wav/extras.wav"); }
								/*** extra hit points ***/
								if ((InArea (361, 290, 454, 308) == 1) && (iEXETab != 7) &&
									(iEXEPacked == 0))
									{ iEXETab = 7; PlaySound ("wav/extras.wav"); }

								/*** guard: 0 ***/
								PlusMinus (&iEXEGuardD[iEXETab][1],
									361, 76 + (0 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][1],
									376, 76 + (0 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][1],
									446, 76 + (0 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][1],
									461, 76 + (0 * 24), 0, 255, +10, 0);
								/*** guard: 1 ***/
								PlusMinus (&iEXEGuardD[iEXETab][2],
									361, 76 + (1 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][2],
									376, 76 + (1 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][2],
									446, 76 + (1 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][2],
									461, 76 + (1 * 24), 0, 255, +10, 0);
								/*** guard: 2 ***/
								PlusMinus (&iEXEGuardD[iEXETab][3],
									361, 76 + (2 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][3],
									376, 76 + (2 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][3],
									446, 76 + (2 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][3],
									461, 76 + (2 * 24), 0, 255, +10, 0);
								/*** guard: 3 ***/
								PlusMinus (&iEXEGuardD[iEXETab][4],
									361, 76 + (3 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][4],
									376, 76 + (3 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][4],
									446, 76 + (3 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][4],
									461, 76 + (3 * 24), 0, 255, +10, 0);
								/*** guard: 4 ***/
								PlusMinus (&iEXEGuardD[iEXETab][5],
									361, 76 + (4 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][5],
									376, 76 + (4 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][5],
									446, 76 + (4 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][5],
									461, 76 + (4 * 24), 0, 255, +10, 0);
								/*** guard: 5 ***/
								PlusMinus (&iEXEGuardD[iEXETab][6],
									361, 76 + (5 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][6],
									376, 76 + (5 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][6],
									446, 76 + (5 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][6],
									461, 76 + (5 * 24), 0, 255, +10, 0);
								/*** guard: 6 ***/
								PlusMinus (&iEXEGuardD[iEXETab][7],
									546, 76 + (0 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][7],
									561, 76 + (0 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][7],
									631, 76 + (0 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][7],
									646, 76 + (0 * 24), 0, 255, +10, 0);
								/*** guard: 7 ***/
								PlusMinus (&iEXEGuardD[iEXETab][8],
									546, 76 + (1 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][8],
									561, 76 + (1 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][8],
									631, 76 + (1 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][8],
									646, 76 + (1 * 24), 0, 255, +10, 0);
								/*** guard: 8 ***/
								PlusMinus (&iEXEGuardD[iEXETab][9],
									546, 76 + (2 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][9],
									561, 76 + (2 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][9],
									631, 76 + (2 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][9],
									646, 76 + (2 * 24), 0, 255, +10, 0);
								/*** guard: 9 ***/
								PlusMinus (&iEXEGuardD[iEXETab][10],
									546, 76 + (3 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][10],
									561, 76 + (3 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][10],
									631, 76 + (3 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][10],
									646, 76 + (3 * 24), 0, 255, +10, 0);
								/*** guard: a ***/
								PlusMinus (&iEXEGuardD[iEXETab][11],
									546, 76 + (4 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][11],
									561, 76 + (4 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][11],
									631, 76 + (4 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][11],
									646, 76 + (4 * 24), 0, 255, +10, 0);
								/*** guard: b ***/
								PlusMinus (&iEXEGuardD[iEXETab][12],
									546, 76 + (5 * 24), 0, 255, -10, 0);
								PlusMinus (&iEXEGuardD[iEXETab][12],
									561, 76 + (5 * 24), 0, 255, -1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][12],
									631, 76 + (5 * 24), 0, 255, +1, 0);
								PlusMinus (&iEXEGuardD[iEXETab][12],
									646, 76 + (5 * 24), 0, 255, +10, 0);
							}
						}

						if (iEditPoP == 2)
						{
							/*** Current level type. ***/
							if ((InArea (35, 99, 35 + 14, 99 + 14) == 1) &&
								(iEXEEnvPoP2 != 0x01)) /*** desert ***/
							{
								iEXEEnvPoP2 = 0x01; cCurType = 'o';
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (35, 120, 35 + 14, 120 + 14) == 1) &&
								(iEXEEnvPoP2 != 0x02)) /*** temple ***/
							{
								iEXEEnvPoP2 = 0x02; cCurType = 't';
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (35, 141, 35 + 14, 141 + 14) == 1) &&
								(iEXEEnvPoP2 != 0x03)) /*** caverns ***/
							{
								iEXEEnvPoP2 = 0x03; cCurType = 'c';
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (35, 162, 35 + 14, 162 + 14) == 1) &&
								(iEXEEnvPoP2 != 0x04)) /*** ruins ***/
							{
								iEXEEnvPoP2 = 0x04; cCurType = 'r';
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (35, 183, 35 + 14, 183 + 14) == 1) &&
								(iEXEEnvPoP2 != 0x05)) /*** rooftops ***/
							{
								iEXEEnvPoP2 = 0x05; cCurType = 'o';
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (35, 204, 35 + 14, 204 + 14) == 1) &&
								(iEXEEnvPoP2 != 0x06)) /*** final ***/
							{
								iEXEEnvPoP2 = 0x06; cCurType = 'o';
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}

							/*** Current level guards. ***/
							if ((InArea (164, 99, 164 + 14, 99 + 14) == 1) &&
								(iEXEGuardTypePoP2 != 0x00)) /*** guards, sword ***/
							{
								iEXEGuardTypePoP2 = 0x00;
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (164, 120, 164 + 14, 120 + 14) == 1) &&
								(iEXEGuardTypePoP2 != 0x02)) /*** skeletons, sword ***/
							{
								iEXEGuardTypePoP2 = 0x02;
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (164, 141, 164 + 14, 141 + 14) == 1) &&
								(iEXEGuardTypePoP2 != 0x05)) /*** heads, snake ***/
							{
								iEXEGuardTypePoP2 = 0x05;
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (164, 162, 164 + 14, 162 + 14) == 1) &&
								(iEXEGuardTypePoP2 != 0x07)) /*** birdman, sword ***/
							{
								iEXEGuardTypePoP2 = 0x07;
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
							if ((InArea (164, 183, 164 + 14, 183 + 14) == 1) &&
								(iEXEGuardTypePoP2 != 0xff)) /*** sword ***/
							{
								iEXEGuardTypePoP2 = 0xff;
								PlaySound ("wav/check_box.wav");
								iChanged++;
							}
						}

						if (iEditPoP == 3)
						{
							/*** thread ***/
							if (InArea (614, 35, 655, 51) == 1)
							{
								OpenURL (URL_THREAD);
							}

							/*** strike prob. ***/
							if ((InArea (361, 302, 455, 321) == 1) && (iEXETab != 1))
								{ iEXETab = 1; PlaySound ("wav/extras.wav"); }
							/*** re-strike prob. ***/
							if ((InArea (463, 302, 557, 321) == 1) && (iEXETab != 2))
								{ iEXETab = 2; PlaySound ("wav/extras.wav"); }
							/*** block prob. ***/
							if ((InArea (565, 302, 659, 321) == 1) && (iEXETab != 3))
								{ iEXETab = 3; PlaySound ("wav/extras.wav"); }
							/*** imp. block prob. ***/
							if ((InArea (361, 329, 455, 348) == 1) && (iEXETab != 4))
								{ iEXETab = 4; PlaySound ("wav/extras.wav"); }
							/*** advance prob. ***/
							if ((InArea (463, 329, 557, 348) == 1) && (iEXETab != 5))
								{ iEXETab = 5; PlaySound ("wav/extras.wav"); }
							/*** refractory timer ***/
							if ((InArea (565, 329, 659, 348) == 1) && (iEXETab != 6))
								{ iEXETab = 6; PlaySound ("wav/extras.wav"); }
							/*** hit points ***/
							if ((InArea (361, 356, 455, 375) == 1) && (iEXETab != 7))
								{ iEXETab = 7; PlaySound ("wav/extras.wav"); }
							/*** palette ***/
							if ((InArea (463, 356, 557, 375) == 1) && (iEXETab != 8))
								{ iEXETab = 8; PlaySound ("wav/extras.wav"); }
							/*** sprite ***/
							if ((InArea (565, 356, 659, 375) == 1) && (iEXETab != 9))
								{ iEXETab = 9; PlaySound ("wav/extras.wav"); }

							/*** Guard settings. ***/
							for (iRow = 1; iRow <= 9; iRow++)
							{
								if ((iEXETab != 7) || (iRow != 1))
								{
									iUseL = iRow * 2;
									iUseR = iUseL + 1;
									if (iUseR == 19) { iUseR = 1; }
									if (iEXETab != 9)
										{ iTabMin = 0; iTabMax = 255; }
											else { iTabMin = 1; iTabMax = 8; }

									PlusMinus (&iEXEGuardSNES[iEXETab][iUseL], 390,
										52 + (iRow * 24), iTabMin, iTabMax, -10, 0);
									PlusMinus (&iEXEGuardSNES[iEXETab][iUseL], 405,
										52 + (iRow * 24), iTabMin, iTabMax, -1, 0);
									PlusMinus (&iEXEGuardSNES[iEXETab][iUseL], 475,
										52 + (iRow * 24), iTabMin, iTabMax, +1, 0);
									PlusMinus (&iEXEGuardSNES[iEXETab][iUseL], 490,
										52 + (iRow * 24), iTabMin, iTabMax, +10, 0);

									PlusMinus (&iEXEGuardSNES[iEXETab][iUseR], 546,
										52 + (iRow * 24), iTabMin, iTabMax, -10, 0);
									PlusMinus (&iEXEGuardSNES[iEXETab][iUseR], 561,
										52 + (iRow * 24), iTabMin, iTabMax, -1, 0);
									PlusMinus (&iEXEGuardSNES[iEXETab][iUseR], 631,
										52 + (iRow * 24), iTabMin, iTabMax, +1, 0);
									PlusMinus (&iEXEGuardSNES[iEXETab][iUseR], 646,
										52 + (iRow * 24), iTabMin, iTabMax, +10, 0);
								}
							}

							/*** Music current level. ***/
							if (iEXEMusicSNESOnOff == 1)
							{
								iEXEMusicSNESValueOld = iEXEMusicSNESValue;
								PlusMinus (&iEXEMusicSNESValue, 219, 76, 0, 255, -10, 0);
								PlusMinus (&iEXEMusicSNESValue, 234, 76, 0, 255, -1, 0);
								PlusMinus (&iEXEMusicSNESValue, 304, 76, 0, 255, +1, 0);
								PlusMinus (&iEXEMusicSNESValue, 319, 76, 0, 255, +10, 0);
								if (iEXEMusicSNESValue != iEXEMusicSNESValueOld)
									{ UpdateStatusBar_F2_3(); }
							}
							if (InArea (196, 79, 210, 93) == 1) /*** on ***/
							{
								if (iEXEMusicSNESOnOff != 1)
								{
									iEXEMusicSNESOnOff = 1;
									UpdateStatusBar_F2_3();
									PlaySound ("wav/check_box.wav");
								}
							}
							if (InArea (196, 103, 210, 117) == 1) /*** off ***/
							{
								if (iEXEMusicSNESOnOff != 0)
								{
									iEXEMusicSNESOnOff = 0;
									UpdateStatusBar_F2_3();
									PlaySound ("wav/check_box.wav");
								}
							}

							/*** Heat haze. ***/
							if (iEXEHazeSNESOnOff == 1)
							{
								PlusMinus (&iEXEHazeSNESValue, 219, 147, 0, 26, -10, 0);
								PlusMinus (&iEXEHazeSNESValue, 234, 147, 0, 26, -1, 0);
								PlusMinus (&iEXEHazeSNESValue, 304, 147, 0, 26, +1, 0);
								PlusMinus (&iEXEHazeSNESValue, 319, 147, 0, 26, +10, 0);
							}
							if (InArea (196, 150, 210, 164) == 1) /*** on ***/
							{
								if (iEXEHazeSNESOnOff != 1)
								{
									iEXEHazeSNESOnOff = 1;
									PlaySound ("wav/check_box.wav");
								}
							}
							if (InArea (196, 174, 210, 188) == 1) /*** off ***/
							{
								if (iEXEHazeSNESOnOff != 0)
								{
									iEXEHazeSNESOnOff = 0;
									PlaySound ("wav/check_box.wav");
								}
							}

							/*** Starting hit points (PoP1 for SNES). ***/
							PlusMinus (&iEXEHitPoints, 219, 218, 0, 255, -10, 0);
							PlusMinus (&iEXEHitPoints, 234, 218, 0, 255, -1, 0);
							PlusMinus (&iEXEHitPoints, 304, 218, 0, 255, +1, 0);
							PlusMinus (&iEXEHitPoints, 319, 218, 0, 255, +10, 0);

							/*** Prince has sword (PoP1 for SNES). ***/
							if ((InArea (253, 247, 267, 261) == 1) && (iEXESword != -1))
								{ iEXESword = -1; PlaySound ("wav/check_box.wav"); }
							if ((InArea (268, 247, 282, 261) == 1) && (iEXESword != 0))
								{ iEXESword = 0; PlaySound ("wav/check_box.wav"); }
							if ((InArea (283, 247, 297, 261) == 1) && (iEXESword != 1))
								{ iEXESword = 1; PlaySound ("wav/check_box.wav"); }

							/*** Intro (level 22) is playable. ***/
							if ((InArea (261, 271, 275, 285) == 1) &&
								(iEXEDemoPlayableS != 0))
								{ iEXEDemoPlayableS = 0; PlaySound ("wav/check_box.wav"); }
							if ((InArea (276, 271, 290, 285) == 1) &&
								(iEXEDemoPlayableS != 1))
								{ iEXEDemoPlayableS = 1; PlaySound ("wav/check_box.wav"); }

							/*** Warp potion. ***/
							PlusMinus (&iEXEWarpRoom, 84, 355, 0, 23, -1, 0);
							PlusMinus (&iEXEWarpRoom, 154, 355, 0, 23, +1, 0);
							if ((InArea (111, 336, 125, 350) == 1) && (iEXEWarpFace != 0xff))
								{ iEXEWarpFace = 0xff; PlaySound ("wav/check_box.wav"); }
							if ((InArea (126, 336, 140, 350) == 1) && (iEXEWarpFace != 0x00))
								{ iEXEWarpFace = 0x00; PlaySound ("wav/check_box.wav"); }
							for (iRow = 0; iRow <= 2; iRow++)
							{
								for (iCol = 0; iCol <= 9; iCol++)
								{
									if (InArea (182 + (iCol * 15), 330 + (iRow * 15),
										182 + (iCol * 15) + 14, 330 + (iRow * 15) + 14) == 1)
									{
										if ((iEXEWarpCol != iCol) || (iEXEWarpRow != iRow))
										{
											iEXEWarpCol = iCol; iEXEWarpRow = iRow;
											PlaySound ("wav/check_box.wav");
										}
									}
								}
							}
						}
					}
					ShowEXE(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowEXE(); break;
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
	SDL_SetCursor (curArrow);
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowEXE (void)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];
	SDL_Color clr;
	SDL_Color clrs[18 + 2];
	int iTemp;
	int iLeft, iRight;
	int iColor[18 + 2];
	int iX, iY;
	int iC;

	/*** exe ***/
	ShowImage (-9, (int[]){11, 0, 0, 0}, ascreen, 31, 0, 0, 692, 455);

	/*** Edit guard details. ***/
	if ((iEditPoP == 1) && (iEXEDetails == 1))
	{
		ShowImageBasic (imgexedetails, 361, 76,
			"imgexedetails", ascreen, iScale, 1);

		/*** guard tab ***/
		switch (iEXETab)
		{
			case 1: iX = 361; iY = 236; break; /*** strike prob. ***/
			case 2: iX = 463; iY = 236; break; /*** re-strike prob. ***/
			case 3: iX = 565; iY = 236; break; /*** block prob. ***/
			case 4: iX = 361; iY = 263; break; /*** imp. block prob. ***/
			case 5: iX = 463; iY = 263; break; /*** advance prob. ***/
			case 6: iX = 565; iY = 263; break; /*** refractory timer ***/
			case 7: iX = 361; iY = 290; break; /*** extra hit points ***/
			default:
				iEXETab = 1; iX = 361; iY = 236; break; /*** Fallback. ***/
		}
		ShowImageBasic (imgexetab, iX, iY, "imgexetab", ascreen, iScale, 1);
	}

	/*** packed ***/
	if ((iEditPoP == 1) && (iEXEPacked != 0))
	{
		ShowImage (-9, (int[]){14, 0, 0, 0}, ascreen, 143, 0, 0, 264, 135);
		if (iEXEDetails == 1)
		{
			ShowImageBasic (imgexepacked2, 361, 263,
				"imgexepacked2", ascreen, iScale, 1);
		}
	}

	if (iEditPoP == 3)
	{
		/*** music ***/
		if (iEXEMusicSNESOnOff == 1)
		{ /*** on ***/
			ShowImage (-9, (int[]){15, 0, 0, 0}, ascreen, 187, 0, 0, 137, 42);
		} else { /*** off ***/
			ShowImage (-9, (int[]){16, 0, 0, 0}, ascreen, 187, 0, 0, 137, 42);
		}

		/*** haze ***/
		if (iEXEHazeSNESOnOff == 1)
		{ /*** on ***/
			ShowImage (-9, (int[]){17, 0, 0, 0}, ascreen, 193, 0, 0, 137, 42);
		} else { /*** off ***/
			ShowImage (-9, (int[]){18, 0, 0, 0}, ascreen, 193, 0, 0, 137, 42);
		}

		/*** unchangeable skeletons ***/
		if (iEXETab == 7)
		{
			ShowImage (-9, (int[]){23, 0, 0, 0}, ascreen, 205, 0, 0, 298, 20);
		}

		/*** guard tab ***/
		ShowImage (-9, (int[]){24, 0, 0, 0}, ascreen, 206, 0, 0, 94, 19);
	}

	/*** status bar ***/
	if (strcmp (sStatus, "") != 0)
	{
		/*** bulb ***/
		ShowImage (-9, (int[]){25, 0, 0, 0}, ascreen, 209, 0, 0, 20, 20);
		/*** text ***/
		DisplayTextLine (50, 415, sStatus, font2, color_bl, color_f4, 0);
	}

	/*** save ***/
	switch (iEXESave)
	{
		case 0:
			/*** Save off ***/
			ShowImage (-9, (int[]){12, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
		case 1:
			/*** Save on ***/
			ShowImage (-9, (int[]){13, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
	}

	/*** type text ***/
	snprintf (arText[0], MAX_TEXT, "Executable type is: %s (%i)",
		sEXEType, iEXEType);
	DisplayText (33, 32, FONT_SIZE_15, arText, 1, font1);

	if (iEditPoP == 1)
	{
		/*** Starting minutes left. ***/
		if (iEXEMinutesLeft == 60) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEMinutesLeft, 247, 76, clr, color_wh, 0);

		/*** Starting hit points. ***/
		if (iEXEHitPoints == 3) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEHitPoints, 247, 100, clr, color_wh, 0);

		/*** Allow triggering of any tile. ***/
		ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 139, 0, 0, 14, 14);
		if (iEXETriggering == 1)
			{ ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen, 139, 0, 0, 14, 14); }

		/*** Prince has sword (PoP1 for DOS). ***/
		ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 140, 0, 0, 14, 14);
		if (iEXESword != -1)
			{ ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen, 140, 0, 0, 14, 14); }

		/*** Win. ***/
		if (iEXEWinLevel == 14) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEWinLevel, 94, 176, clr, color_wh, 0);
		if (iEXEWinRoom == 5) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEWinRoom, 247, 176, clr, color_wh, 0);

		/*** Base speed. ***/
		if (iEXEBaseSpeed == 5) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEBaseSpeed, 428, 331, clr, color_wh, 0);

		/*** Fight speed. ***/
		if (iEXEFightSpeed == 6) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEFightSpeed, 428, 355, clr, color_wh, 0);

		/*** Chomper speed. ***/
		if (iEXEChomperSpeed == 15) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEChomperSpeed, 589, 331, clr, color_wh, 0);

		/*** (environments and enemy resources) ***/
		for (iTemp = 0; iTemp <= 15; iTemp++)
		{
			ShowImage (-12, (int[]){12, iEXEEnv[iTemp], iTemp, 0},
				ascreen, 141, 0, 0, 14, 14);
			if (iEXEEnv[iTemp] != arDefaultEnv[iTemp])
			{
				ShowImage (-7, (int[]){1, iEXEEnv[iTemp], iTemp, 0},
					ascreen, 141, 0, 0, 14, 14);
			}
		}
		if (iEXEPacked == 0)
		{
			for (iTemp = 0; iTemp <= 15; iTemp++)
			{
				ShowImage (-12, (int[]){12, iEXEGRes[iTemp], iTemp, 0},
					ascreen, 142, 0, 0, 14, 14);
				if (iEXEGRes[iTemp] != arDefaultGRes[iTemp])
				{
					ShowImage (-7, (int[]){1, iEXEGRes[iTemp], iTemp, 0},
						ascreen, 142, 0, 0, 14, 14);
				}
			}
		}

		if (iEXEDetails == 0)
		{
			/*** Guard hit points per game level. ***/
			if (iEXEGuard[1] == 3) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[1], 389, 76, clr, color_wh, 0);
			if (iEXEGuard[2] == 3) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[2], 389, 100, clr, color_wh, 0);
			if (iEXEGuard[3] == 3) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[3], 389, 124, clr, color_wh, 0);
			if (iEXEGuard[4] == 3) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[4], 389, 148, clr, color_wh, 0);
			if (iEXEGuard[5] == 4) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[5], 389, 172, clr, color_wh, 0);
			if (iEXEGuard[6] == 5) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[6], 389, 196, clr, color_wh, 0);
			if (iEXEGuard[7] == 4) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[7], 389, 220, clr, color_wh, 0);
			if (iEXEGuard[8] == 4) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[8], 389, 244, clr, color_wh, 0);
			if (iEXEGuard[9] == 5) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[9], 574, 76, clr, color_wh, 0);
			if (iEXEGuard[10] == 5) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[10], 574, 100, clr, color_wh, 0);
			if (iEXEGuard[11] == 5) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[11], 574, 124, clr, color_wh, 0);
			if (iEXEGuard[12] == 4) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[12], 574, 148, clr, color_wh, 0);
			if (iEXEGuard[13] == 6) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[13], 574, 172, clr, color_wh, 0);
			if (iEXEGuard[14] == 0) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[14], 574, 196, clr, color_wh, 0);
			if (iEXEGuard[15] == 0) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[15], 574, 220, clr, color_wh, 0);
			if (iEXEGuard[0] == 4) { clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuard[0], 574, 244, clr, color_wh, 0);
		} else {
			/*** Edit guard details. ***/
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][0]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][0]; }
			if (iEXEGuardD[iEXETab][1] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][1],
				389, 76, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][1]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][1]; }
			if (iEXEGuardD[iEXETab][2] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][2],
				389, 100, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][2]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][2]; }
			if (iEXEGuardD[iEXETab][3] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][3],
				389, 124, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][3]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][3]; }
			if (iEXEGuardD[iEXETab][4] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][4],
				389, 148, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][4]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][4]; }
			if (iEXEGuardD[iEXETab][5] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][5],
				389, 172, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][5]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][5]; }
			if (iEXEGuardD[iEXETab][6] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][6],
				389, 196, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][6]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][6]; }
			if (iEXEGuardD[iEXETab][7] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][7],
				574, 76, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][7]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][7]; }
			if (iEXEGuardD[iEXETab][8] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][8],
				574, 100, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][8]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][8]; }
			if (iEXEGuardD[iEXETab][9] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][9],
				574, 124, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][9]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][9]; }
			if (iEXEGuardD[iEXETab][10] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][10],
				574, 148, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][10]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][10]; }
			if (iEXEGuardD[iEXETab][11] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][11],
				574, 172, clr, color_wh, 0);
			if (iEXEType < 2) { iC = arDefaultGuardD0[iEXETab - 1][11]; }
				else { iC = arDefaultGuardD1[iEXETab - 1][11]; }
			if (iEXEGuardD[iEXETab][12] == iC)
				{ clr = color_bl; } else { clr = color_blue; }
			CenterNumber (ascreen, iEXEGuardD[iEXETab][12],
				574, 196, clr, color_wh, 0);
		}
	}

	if (iEditPoP == 2)
	{
		/*** Current level type. ***/
		switch (iEXEEnvPoP2)
		{
			case 0x01: iX = 35; iY = 99; break;
			case 0x02: iX = 35; iY = 120; break;
			case 0x03: iX = 35; iY = 141; break;
			case 0x04: iX = 35; iY = 162; break;
			case 0x05: iX = 35; iY = 183; break;
			case 0x06: iX = 35; iY = 204; break;
			default:
				printf ("[ WARN ] Unknown level type: %i\n", iEXEEnvPoP2);
				iX = 35; iY = 99; break; /*** Fallback. ***/
		}
		ShowImageBasic (imgchkb, iX, iY, "imgchkb", ascreen, iScale, 1);
		if (iEXEEnvPoP2 != arDefaultEnvPoP2[luLevelNr])
		{
			ShowImageBasic (imgsrs, iX, iY, "imgsrs", ascreen, iScale, 1);
		}

		/*** Current level guards. ***/
		switch (iEXEGuardTypePoP2)
		{
			case 0x00: iX = 164; iY = 99; break;
			case 0x02: iX = 164; iY = 120; break;
			case 0x05: iX = 164; iY = 141; break;
			case 0x07: iX = 164; iY = 162; break;
			case 0xff: iX = 164; iY = 183; break;
			default:
				printf ("[ WARN ] Unknown level guards: %i\n", iEXEGuardTypePoP2);
				iX = 164; iY = 99; break; /*** Fallback. ***/
		}
		ShowImageBasic (imgchkb, iX, iY, "imgchkb", ascreen, iScale, 1);
		if (iEXEGuardTypePoP2 != arDefaultGuardTypePoP2[luLevelNr])
		{
			ShowImageBasic (imgsrs, iX, iY, "imgsrs", ascreen, iScale, 1);
		}
	}

	if (iEditPoP == 3)
	{
		/*******************/
		/* Guard settings. */
		/*******************/

		/*** Use black. ***/
		for (iTemp = 1; iTemp <= 18; iTemp++)
			{ clrs[iTemp] = color_bl; iColor[iTemp] = 1; }

		/*** Override with blue if the setting does not match the default. ***/
		for (iTemp = 1; iTemp <= 18; iTemp++)
		{
			if (iEXEGuardSNES[iEXETab][iTemp] !=
				arDefaultGuard[iEXETab - 1][iTemp - 1])
				{ clrs[iTemp] = color_blue; iColor[iTemp] = 2; }
		}

		/*** Override with grey for certain skeletons. ***/
		if (iEXETab == 7)
		{
			iEXEGuardSNES[iEXETab][2] = 255;
			iEXEGuardSNES[iEXETab][3] = 1;
			clrs[2] = color_gb;
			clrs[3] = color_gb;
		}

		if (iEXETab != 9)
		{
			iLeft = 418; iRight = 574;
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][2],
				iLeft, 52 + (1 * 24), clrs[2], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][3],
				iRight, 52 + (1 * 24), clrs[3], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][4],
				iLeft, 52 + (2 * 24), clrs[4], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][5],
				iRight, 52 + (2 * 24), clrs[5], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][6],
				iLeft, 52 + (3 * 24), clrs[6], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][7],
				iRight, 52 + (3 * 24), clrs[7], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][8],
				iLeft, 52 + (4 * 24), clrs[8], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][9],
				iRight, 52 + (4 * 24), clrs[9], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][10],
				iLeft, 52 + (5 * 24), clrs[10], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][11],
				iRight, 52 + (5 * 24), clrs[11], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][12],
				iLeft, 52 + (6 * 24), clrs[12], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][13],
				iRight, 52 + (6 * 24), clrs[13], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][14],
				iLeft, 52 + (7 * 24), clrs[14], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][15],
				iRight, 52 + (7 * 24), clrs[15], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][16],
				iLeft, 52 + (8 * 24), clrs[16], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][17],
				iRight, 52 + (8 * 24), clrs[17], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][18],
				iLeft, 52 + (9 * 24), clrs[18], color_wh, 0);
			CenterNumber (ascreen, iEXEGuardSNES[iEXETab][1],
				iRight, 52 + (9 * 24), clrs[1], color_wh, 0);
		} else {
			iLeft = 435; iRight = 591;
			ShowImage (-9, (int[]){26, iLeft, 52 + (1 * 24), iColor[2]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][2] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (1 * 24), iColor[3]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][3] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (2 * 24), iColor[4]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][4] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (2 * 24), iColor[5]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][5] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (3 * 24), iColor[6]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][6] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (3 * 24), iColor[7]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][7] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (4 * 24), iColor[8]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][8] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (4 * 24), iColor[9]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][9] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (5 * 24), iColor[10]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][10] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (5 * 24), iColor[11]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][11] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (6 * 24), iColor[12]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][12] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (6 * 24), iColor[13]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][13] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (7 * 24), iColor[14]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][14] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (7 * 24), iColor[15]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][15] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (8 * 24), iColor[16]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][16] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (8 * 24), iColor[17]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][17] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iLeft, 52 + (9 * 24), iColor[18]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][18] - 1) * 23, 0, 23, 20);
			ShowImage (-9, (int[]){26, iRight, 52 + (9 * 24), iColor[1]}, ascreen,
				210, (iEXEGuardSNES[iEXETab][1] - 1) * 23, 0, 23, 20);
		}

		/*******************/
		/* Other settings. */
		/*******************/

		/*** Music current level. ***/
		if (iEXEMusicSNESOnOff == 1)
		{
			if (iEXEType == 0) /*** JP ***/
			{
				if (iEXEMusicSNESValue ==
					(int)arDefaultMusicValuesJP[(int)luLevelNr - 1])
					{ clr = color_bl; } else { clr = color_blue; }
			} else if ((iEXEType == 1) || (iEXEType == 2)) { /*** US or EU ***/
				if (iEXEMusicSNESValue ==
					(int)arDefaultMusicValuesUSandEU[(int)luLevelNr - 1])
					{ clr = color_bl; } else { clr = color_blue; }
			} else { /*** As a fallback. ***/
				clr = color_bl;
			}
		} else { clr = color_gb; }
		CenterNumber (ascreen, iEXEMusicSNESValue,
			247, 76, clr, color_wh, 0);

		/*** Heat haze. ***/
		if (iEXEHazeSNESOnOff == 1)
		{
			if (iEXEHazeSNESValue == (int)ulDefaultHazeValue)
				{ clr = color_bl; } else { clr = color_blue; }
		} else { clr = color_gb; }
		CenterNumber (ascreen, iEXEHazeSNESValue + 1,
			247, 147, clr, color_wh, 0);

		/*** Starting hit points (PoP1 for SNES). ***/
		if (iEXEHitPoints == 3) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEHitPoints, 247, 218, clr, color_wh, 0);

		/*** Prince has sword (PoP1 for SNES). ***/
		ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 140, 0, 0, 14, 14);
		if (iEXESword != -1)
			{ ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen, 140, 0, 0, 14, 14); }

		/*** Intro (level 22) is playable. ***/
		ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 196, 0, 0, 14, 14);
		if (iEXEDemoPlayableS != 0)
			{ ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen, 196, 0, 0, 14, 14); }

		/*** Warp potion. ***/
		if (iEXEWarpRoom == 0x11) { clr = color_bl; } else { clr = color_blue; }
		CenterNumber (ascreen, iEXEWarpRoom + 1, 97, 355, clr, color_wh, 0);
		ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 199, 0, 0, 14, 14);
		if (iEXEWarpFace != 0xff)
			{ ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen, 199, 0, 0, 14, 14); }
		ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 200, 0, 0, 14, 14);
		if ((iEXEWarpCol != 0x01) || (iEXEWarpRow != 0x01))
			{ ShowImage (-7, (int[]){1, 0, 0, 0}, ascreen, 200, 0, 0, 14, 14); }
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void EXE_F3 (void)
/*****************************************************************************/
{
	int iEXE;
	SDL_Event event;

	iEXE = 1;
	iStatusBarFrame = 1;
	snprintf (sStatus, MAX_STATUS, "%s", "");

	EXELoad_F3_1();

	PlaySound ("wav/popup.wav");
	ShowEXE_F3();
	while (iEXE == 1)
	{
		if (iNoAnim == 0)
		{
			/*** We use the global REFRESH. No need for newticks/oldticks. ***/
			iStatusBarFrame++;
			if (iStatusBarFrame == 19) { iStatusBarFrame = 1; }
			ShowEXE_F3();
		}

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
							EXESave_F3_1();
							iEXE = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iEXE = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							EXESave_F3_1();
							iEXE = 0; break;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
					{
						SDL_SetCursor (curHand);
					} else {
						SDL_SetCursor (curArrow);
					}
					UpdateStatusBar_F3_1();
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** Save ***/
						{
							if (iEXESave != 1) { iEXESave = 1; }
							ShowEXE_F3();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iEXESave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							EXESave_F3_1(); iEXE = 0;
						}

						/*** CusPop ***/
						if (InArea (608, 35, 656, 51) == 1)
						{
							OpenURL (URL_CUSPOP);
						}

						/*** Loose floor delay. ***/
						PlusMinus (&iEXELooseDelayA, 219, 76 + (0 * 24), 0, 127, -10, 0);
						PlusMinus (&iEXELooseDelayA, 234, 76 + (0 * 24), 0, 127, -1, 0);
						PlusMinus (&iEXELooseDelayA, 304, 76 + (0 * 24), 0, 127, +1, 0);
						PlusMinus (&iEXELooseDelayA, 319, 76 + (0 * 24), 0, 127, +10, 0);
						if (iEXELooseDelayA == 11) { iEXELooseDelayB = 3956; }
							else { iEXELooseDelayB = 37008; }

						/*** Allow loose floor climbing. ***/
						if ((InArea (261, 105, 261 + 14, 105 + 14) == 1) &&
							(iEXELooseClimbing == 1))
							{ iEXELooseClimbing = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (276, 105, 276 + 14, 105 + 14) == 1) &&
							(iEXELooseClimbing == 0))
							{ iEXELooseClimbing = 1; PlaySound ("wav/check_box.wav"); }

						/*** Shadow start level 5. ***/
						PlusMinus (&iEXEShadowStartX5, 34, 146, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartX5, 49, 146, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartX5, 119, 146, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartX5, 134, 146, 0, 255, +10, 0);
						/***/
						PlusMinus (&iEXEShadowStartY5, 149, 146, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartY5, 164, 146, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartY5, 234, 146, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartY5, 249, 146, 0, 255, +10, 0);
						/***/
						PlusMinus (&iEXEShadowStartC5, 264, 146, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartC5, 279, 146, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartC5, 349, 146, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartC5, 364, 146, 0, 255, +10, 0);
						/***/
						if ((InArea (73, 178, 73 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartR5 != 0))
							{ iEXEShadowStartR5 = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (88, 178, 88 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartR5 != 1))
							{ iEXEShadowStartR5 = 1; PlaySound ("wav/check_box.wav"); }
						if ((InArea (103, 178, 103 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartR5 != 2))
							{ iEXEShadowStartR5 = 2; PlaySound ("wav/check_box.wav"); }
						/***/
						if ((InArea (165, 178, 165 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartD5 != 255))
							{ iEXEShadowStartD5 = 255; PlaySound ("wav/check_box.wav"); }
						if ((InArea (180, 178, 180 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartD5 != 0))
							{ iEXEShadowStartD5 = 0; PlaySound ("wav/check_box.wav"); }
						/***/
						if ((InArea (242, 178, 242 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 0))
							{ iEXEShadowStartA5 = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (257, 178, 257 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 1))
							{ iEXEShadowStartA5 = 1; PlaySound ("wav/check_box.wav"); }
						if ((InArea (272, 178, 272 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 2))
							{ iEXEShadowStartA5 = 2; PlaySound ("wav/check_box.wav"); }
						if ((InArea (287, 178, 287 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 3))
							{ iEXEShadowStartA5 = 3; PlaySound ("wav/check_box.wav"); }
						if ((InArea (302, 178, 302 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 4))
							{ iEXEShadowStartA5 = 4; PlaySound ("wav/check_box.wav"); }
						if ((InArea (317, 178, 317 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 5))
							{ iEXEShadowStartA5 = 5; PlaySound ("wav/check_box.wav"); }
						if ((InArea (332, 178, 332 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 6))
							{ iEXEShadowStartA5 = 6; PlaySound ("wav/check_box.wav"); }
						if ((InArea (347, 178, 347 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 7))
							{ iEXEShadowStartA5 = 7; PlaySound ("wav/check_box.wav"); }
						if ((InArea (362, 178, 362 + 14, 178 + 14) == 1) &&
							(iEXEShadowStartA5 != 99))
							{ iEXEShadowStartA5 = 99; PlaySound ("wav/check_box.wav"); }

						/*** Shadow start level 6. ***/
						PlusMinus (&iEXEShadowStartX6, 34, 294, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartX6, 49, 294, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartX6, 119, 294, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartX6, 134, 294, 0, 255, +10, 0);
						/***/
						PlusMinus (&iEXEShadowStartY6, 149, 294, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartY6, 164, 294, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartY6, 234, 294, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartY6, 249, 294, 0, 255, +10, 0);
						/***/
						PlusMinus (&iEXEShadowStartC6, 264, 294, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartC6, 279, 294, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartC6, 349, 294, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartC6, 364, 294, 0, 255, +10, 0);
						/***/
						if ((InArea (73, 317, 73 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartR6 != 0))
							{ iEXEShadowStartR6 = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (88, 317, 88 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartR6 != 1))
							{ iEXEShadowStartR6 = 1; PlaySound ("wav/check_box.wav"); }
						if ((InArea (103, 317, 103 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartR6 != 2))
							{ iEXEShadowStartR6 = 2; PlaySound ("wav/check_box.wav"); }
						/***/
						if ((InArea (165, 317, 165 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartD6 != 255))
							{ iEXEShadowStartD6 = 255; PlaySound ("wav/check_box.wav"); }
						if ((InArea (180, 317, 180 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartD6 != 0))
							{ iEXEShadowStartD6 = 0; PlaySound ("wav/check_box.wav"); }
						/***/
						if ((InArea (242, 317, 242 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 0))
							{ iEXEShadowStartA6 = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (257, 317, 257 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 1))
							{ iEXEShadowStartA6 = 1; PlaySound ("wav/check_box.wav"); }
						if ((InArea (272, 317, 272 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 2))
							{ iEXEShadowStartA6 = 2; PlaySound ("wav/check_box.wav"); }
						if ((InArea (287, 317, 287 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 3))
							{ iEXEShadowStartA6 = 3; PlaySound ("wav/check_box.wav"); }
						if ((InArea (302, 317, 302 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 4))
							{ iEXEShadowStartA6 = 4; PlaySound ("wav/check_box.wav"); }
						if ((InArea (317, 317, 317 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 5))
							{ iEXEShadowStartA6 = 5; PlaySound ("wav/check_box.wav"); }
						if ((InArea (332, 317, 332 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 6))
							{ iEXEShadowStartA6 = 6; PlaySound ("wav/check_box.wav"); }
						if ((InArea (347, 317, 347 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 7))
							{ iEXEShadowStartA6 = 7; PlaySound ("wav/check_box.wav"); }
						if ((InArea (362, 317, 362 + 14, 317 + 14) == 1) &&
							(iEXEShadowStartA6 != 99))
							{ iEXEShadowStartA6 = 99; PlaySound ("wav/check_box.wav"); }

						/*** Shadow start level 12. ***/
						PlusMinus (&iEXEShadowStartX12, 34, 337, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartX12, 49, 337, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartX12, 119, 337, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartX12, 134, 337, 0, 255, +10, 0);
						/***/
						PlusMinus (&iEXEShadowStartY12, 149, 337, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartY12, 164, 337, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartY12, 234, 337, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartY12, 249, 337, 0, 255, +10, 0);
						/***/
						PlusMinus (&iEXEShadowStartC12, 264, 337, 0, 255, -10, 0);
						PlusMinus (&iEXEShadowStartC12, 279, 337, 0, 255, -1, 0);
						PlusMinus (&iEXEShadowStartC12, 349, 337, 0, 255, +1, 0);
						PlusMinus (&iEXEShadowStartC12, 364, 337, 0, 255, +10, 0);
						/***/
						if ((InArea (73, 360, 73 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartR12 != 0))
							{ iEXEShadowStartR12 = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (88, 360, 88 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartR12 != 1))
							{ iEXEShadowStartR12 = 1; PlaySound ("wav/check_box.wav"); }
						if ((InArea (103, 360, 103 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartR12 != 2))
							{ iEXEShadowStartR12 = 2; PlaySound ("wav/check_box.wav"); }
						/***/
						if ((InArea (165, 360, 165 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartD12 != 255))
							{ iEXEShadowStartD12 = 255; PlaySound ("wav/check_box.wav"); }
						if ((InArea (180, 360, 180 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartD12 != 0))
							{ iEXEShadowStartD12 = 0; PlaySound ("wav/check_box.wav"); }
						/***/
						if ((InArea (242, 360, 242 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 0))
							{ iEXEShadowStartA12 = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (257, 360, 257 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 1))
							{ iEXEShadowStartA12 = 1; PlaySound ("wav/check_box.wav"); }
						if ((InArea (272, 360, 272 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 2))
							{ iEXEShadowStartA12 = 2; PlaySound ("wav/check_box.wav"); }
						if ((InArea (287, 360, 287 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 3))
							{ iEXEShadowStartA12 = 3; PlaySound ("wav/check_box.wav"); }
						if ((InArea (302, 360, 302 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 4))
							{ iEXEShadowStartA12 = 4; PlaySound ("wav/check_box.wav"); }
						if ((InArea (317, 360, 317 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 5))
							{ iEXEShadowStartA12 = 5; PlaySound ("wav/check_box.wav"); }
						if ((InArea (332, 360, 332 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 6))
							{ iEXEShadowStartA12 = 6; PlaySound ("wav/check_box.wav"); }
						if ((InArea (347, 360, 347 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 7))
							{ iEXEShadowStartA12 = 7; PlaySound ("wav/check_box.wav"); }
						if ((InArea (362, 360, 362 + 14, 360 + 14) == 1) &&
							(iEXEShadowStartA12 != 99))
							{ iEXEShadowStartA12 = 99; PlaySound ("wav/check_box.wav"); }

						/*** Shadow moves. ***/
						Move (&iEXEShadowMovesTime[1], &iEXEShadowMovesAction[1],
							34, 197, END_SHADOW);
						Move (&iEXEShadowMovesTime[2], &iEXEShadowMovesAction[2],
							34, 221, END_SHADOW);
						Move (&iEXEShadowMovesTime[3], &iEXEShadowMovesAction[3],
							34, 245, END_SHADOW);
						Move (&iEXEShadowMovesTime[4], &iEXEShadowMovesAction[4],
							34, 269, END_SHADOW);
						Move (&iEXEShadowMovesTime[5], &iEXEShadowMovesAction[5],
							169, 197, END_SHADOW);
						Move (&iEXEShadowMovesTime[6], &iEXEShadowMovesAction[6],
							169, 221, END_SHADOW);
						Move (&iEXEShadowMovesTime[7], &iEXEShadowMovesAction[7],
							169, 245, END_SHADOW);

						/*** Prince moves. ***/
						Move (&iEXEPrinceMovesTime[1], &iEXEPrinceMovesAction[1],
							393, 76, END_PRINCE);
						Move (&iEXEPrinceMovesTime[2], &iEXEPrinceMovesAction[2],
							393, 100, END_PRINCE);
						Move (&iEXEPrinceMovesTime[3], &iEXEPrinceMovesAction[3],
							393, 124, END_PRINCE);
						Move (&iEXEPrinceMovesTime[4], &iEXEPrinceMovesAction[4],
							393, 148, END_PRINCE);
						Move (&iEXEPrinceMovesTime[5], &iEXEPrinceMovesAction[5],
							393, 172, END_PRINCE);
						Move (&iEXEPrinceMovesTime[6], &iEXEPrinceMovesAction[6],
							393, 196, END_PRINCE);
						Move (&iEXEPrinceMovesTime[7], &iEXEPrinceMovesAction[7],
							393, 220, END_PRINCE);
						Move (&iEXEPrinceMovesTime[8], &iEXEPrinceMovesAction[8],
							393, 244, END_PRINCE);
						Move (&iEXEPrinceMovesTime[9], &iEXEPrinceMovesAction[9],
							393, 268, END_PRINCE);
						Move (&iEXEPrinceMovesTime[10], &iEXEPrinceMovesAction[10],
							393, 292, END_PRINCE);
						Move (&iEXEPrinceMovesTime[11], &iEXEPrinceMovesAction[11],
							393, 316, END_PRINCE);
						Move (&iEXEPrinceMovesTime[12], &iEXEPrinceMovesAction[12],
							393, 340, END_PRINCE);
						Move (&iEXEPrinceMovesTime[13], &iEXEPrinceMovesAction[13],
							528, 76, END_PRINCE);
						Move (&iEXEPrinceMovesTime[14], &iEXEPrinceMovesAction[14],
							528, 100, END_PRINCE);
						Move (&iEXEPrinceMovesTime[15], &iEXEPrinceMovesAction[15],
							528, 124, END_PRINCE);
						Move (&iEXEPrinceMovesTime[16], &iEXEPrinceMovesAction[16],
							528, 148, END_PRINCE);
						Move (&iEXEPrinceMovesTime[17], &iEXEPrinceMovesAction[17],
							528, 172, END_PRINCE);
						Move (&iEXEPrinceMovesTime[18], &iEXEPrinceMovesAction[18],
							528, 196, END_PRINCE);
						Move (&iEXEPrinceMovesTime[19], &iEXEPrinceMovesAction[19],
							528, 220, END_PRINCE);
						Move (&iEXEPrinceMovesTime[20], &iEXEPrinceMovesAction[20],
							528, 244, END_PRINCE);
						Move (&iEXEPrinceMovesTime[21], &iEXEPrinceMovesAction[21],
							528, 268, END_PRINCE);
						Move (&iEXEPrinceMovesTime[22], &iEXEPrinceMovesAction[22],
							528, 292, END_PRINCE);
						Move (&iEXEPrinceMovesTime[23], &iEXEPrinceMovesAction[23],
							528, 316, END_PRINCE);
						Move (&iEXEPrinceMovesTime[24], &iEXEPrinceMovesAction[24],
							528, 340, END_PRINCE);
					}
					ShowEXE_F3(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowEXE_F3(); break;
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
	SDL_SetCursor (curArrow);
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowEXE_F3 (void)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];
	SDL_Color clr;

	ShowImageBasic (imgexef3, 0, 0, "imgexef3", ascreen, iScale, 1);

	/*** status bar ***/
	if (strcmp (sStatus, "") != 0)
	{
		/*** bulb ***/
		ShowImage (-9, (int[]){25, 0, 0, 0}, ascreen, 209, 0, 0, 20, 20);
		/*** text ***/
		DisplayTextLine (50, 415, sStatus, font2, color_bl, color_f4, 0);
	}

	/*** save ***/
	switch (iEXESave)
	{
		case 0:
			/*** Save off ***/
			ShowImage (-9, (int[]){12, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
		case 1:
			/*** Save on ***/
			ShowImage (-9, (int[]){13, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
	}

	/*** type text ***/
	snprintf (arText[0], MAX_TEXT, "Executable type is: %s (%i)",
		sEXEType, iEXEType);
	DisplayText (33, 32, FONT_SIZE_15, arText, 1, font1);

	/*** Loose floor delay. ***/
	if (iEXELooseDelayA == 11) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXELooseDelayA, 247, 76, clr, color_wh, 0);

	/*** Allow loose floor climbing. ***/
	if (iEXELooseClimbing == 0)
	{
		ShowImageBasic (imgchkb, 261, 105, "imgchkb", ascreen, iScale, 1);
	} else {
		ShowImageBasic (imgchkb, 276, 105, "imgchkb", ascreen, iScale, 1);
		ShowImageBasic (imgsrs, 276, 105, "imgsrs", ascreen, iScale, 1);
	}

	/*** Shadow start. ***/
	if (iEXEShadowStartX5 == 55) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartX5, 62, 146, clr, color_wh, 0);
	if (iEXEShadowStartY5 == 55) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartY5, 177, 146, clr, color_wh, 0);
	if (iEXEShadowStartC5 == 255) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartC5, 292, 146, clr, color_wh, 0);
	switch (iEXEShadowStartR5)
	{
		case 0: /*** top (default for 5) ***/
			ShowImageBasic (imgchkb, 73, 178, "imgchkb", ascreen, iScale, 1);
			break;
		case 1: /*** middle ***/
			ShowImageBasic (imgchkb, 88, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 88, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 2: /*** bottom ***/
			ShowImageBasic (imgchkb, 103, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 103, 178, "imgsrs", ascreen, iScale, 1);
			break;
	}
	switch (iEXEShadowStartD5)
	{
		case 255: /*** left ***/
			ShowImageBasic (imgchkb, 165, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 165, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 0: /*** right (default for 5) ***/
			ShowImageBasic (imgchkb, 180, 178, "imgchkb", ascreen, iScale, 1);
			break;
	}
	switch (iEXEShadowStartA5)
	{
		case 0: /*** stand (default for 5) ***/
			ShowImageBasic (imgchkb, 242, 178, "imgchkb", ascreen, iScale, 1);
			break;
		case 1: /*** run jump ***/
			ShowImageBasic (imgchkb, 257, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 257, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 2: /*** hang climb ***/
			ShowImageBasic (imgchkb, 272, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 272, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 3: /*** in midair ***/
			ShowImageBasic (imgchkb, 287, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 287, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 4: /*** in freefall ***/
			ShowImageBasic (imgchkb, 302, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 302, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 5: /*** bumped ***/
			ShowImageBasic (imgchkb, 317, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 317, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 6: /*** hang straight ***/
			ShowImageBasic (imgchkb, 332, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 332, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 7: /*** turn ***/
			ShowImageBasic (imgchkb, 347, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 347, 178, "imgsrs", ascreen, iScale, 1);
			break;
		case 99: /*** hurt ***/
			ShowImageBasic (imgchkb, 362, 178, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 362, 178, "imgsrs", ascreen, iScale, 1);
			break;
	}
	/***/
	if (iEXEShadowStartX6 == 81) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartX6, 62, 294, clr, color_wh, 0);
	if (iEXEShadowStartY6 == 118) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartY6, 177, 294, clr, color_wh, 0);
	if (iEXEShadowStartC6 == 0) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartC6, 292, 294, clr, color_wh, 0);
	switch (iEXEShadowStartR6)
	{
		case 0: /*** top ***/
			ShowImageBasic (imgchkb, 73, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 73, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 1: /*** middle (default for 6) ***/
			ShowImageBasic (imgchkb, 88, 317, "imgchkb", ascreen, iScale, 1);
			break;
		case 2: /*** bottom ***/
			ShowImageBasic (imgchkb, 103, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 103, 317, "imgsrs", ascreen, iScale, 1);
			break;
	}
	switch (iEXEShadowStartD6)
	{
		case 255: /*** left ***/
			ShowImageBasic (imgchkb, 165, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 165, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 0: /*** right (default for 6) ***/
			ShowImageBasic (imgchkb, 180, 317, "imgchkb", ascreen, iScale, 1);
			break;
	}
	switch (iEXEShadowStartA6)
	{
		case 0: /*** stand (default for 6) ***/
			ShowImageBasic (imgchkb, 242, 317, "imgchkb", ascreen, iScale, 1);
			break;
		case 1: /*** run jump ***/
			ShowImageBasic (imgchkb, 257, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 257, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 2: /*** hang climb ***/
			ShowImageBasic (imgchkb, 272, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 272, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 3: /*** in midair ***/
			ShowImageBasic (imgchkb, 287, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 287, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 4: /*** in freefall ***/
			ShowImageBasic (imgchkb, 302, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 302, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 5: /*** bumped ***/
			ShowImageBasic (imgchkb, 317, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 317, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 6: /*** hang straight ***/
			ShowImageBasic (imgchkb, 332, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 332, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 7: /*** turn ***/
			ShowImageBasic (imgchkb, 347, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 347, 317, "imgsrs", ascreen, iScale, 1);
			break;
		case 99: /*** hurt ***/
			ShowImageBasic (imgchkb, 362, 317, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 362, 317, "imgsrs", ascreen, iScale, 1);
			break;
	}
	/***/
	if (iEXEShadowStartX12 == 81) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartX12, 62, 337, clr, color_wh, 0);
	if (iEXEShadowStartY12 == 232) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartY12, 177, 337, clr, color_wh, 0);
	if (iEXEShadowStartC12 == 0) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowStartC12, 292, 337, clr, color_wh, 0);
	switch (iEXEShadowStartR12)
	{
		case 0: /*** top (default for 12) ***/
			ShowImageBasic (imgchkb, 73, 360, "imgchkb", ascreen, iScale, 1);
			break;
		case 1: /*** middle ***/
			ShowImageBasic (imgchkb, 88, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 88, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 2: /*** bottom ***/
			ShowImageBasic (imgchkb, 103, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 103, 360, "imgsrs", ascreen, iScale, 1);
			break;
	}
	switch (iEXEShadowStartD12)
	{
		case 255: /*** left ***/
			ShowImageBasic (imgchkb, 165, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 165, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 0: /*** right (default for 12) ***/
			ShowImageBasic (imgchkb, 180, 360, "imgchkb", ascreen, iScale, 1);
			break;
	}
	switch (iEXEShadowStartA12)
	{
		case 0: /*** stand (default for 12) ***/
			ShowImageBasic (imgchkb, 242, 360, "imgchkb", ascreen, iScale, 1);
			break;
		case 1: /*** run jump ***/
			ShowImageBasic (imgchkb, 257, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 257, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 2: /*** hang climb ***/
			ShowImageBasic (imgchkb, 272, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 272, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 3: /*** in midair ***/
			ShowImageBasic (imgchkb, 287, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 287, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 4: /*** in freefall ***/
			ShowImageBasic (imgchkb, 302, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 302, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 5: /*** bumped ***/
			ShowImageBasic (imgchkb, 317, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 317, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 6: /*** hang straight ***/
			ShowImageBasic (imgchkb, 332, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 332, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 7: /*** turn ***/
			ShowImageBasic (imgchkb, 347, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 347, 360, "imgsrs", ascreen, iScale, 1);
			break;
		case 99: /*** hurt ***/
			ShowImageBasic (imgchkb, 362, 360, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 362, 360, "imgsrs", ascreen, iScale, 1);
			break;
	}

	/*** Shadow moves. ***/
	if (iEXEShadowMovesTime[1] == 1)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[1], 62, 197, clr, color_wh, 0);
	if (iEXEShadowMovesTime[2] == 14)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[2], 62, 221, clr, color_wh, 0);
	if (iEXEShadowMovesTime[3] == 18)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[3], 62, 245, clr, color_wh, 0);
	if (iEXEShadowMovesTime[4] == 29)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[4], 62, 269, clr, color_wh, 0);
	if (iEXEShadowMovesTime[5] == 45)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[5], 197, 197, clr, color_wh, 0);
	if (iEXEShadowMovesTime[6] == 49)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[6], 197, 221, clr, color_wh, 0);
	if (iEXEShadowMovesTime[7] == 255)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEShadowMovesTime[7], 197, 245, clr, color_wh, 0);

	/*** Shadow action. ***/
	ShowAction (iEXEShadowMovesAction[1], 150, 200);
	if (iEXEShadowMovesAction[1] != 1)
		{ ShowImageBasic (imgsrs, 150, 200, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEShadowMovesAction[2], 150, 224);
	if (iEXEShadowMovesAction[2] != 0)
		{ ShowImageBasic (imgsrs, 150, 224, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEShadowMovesAction[3], 150, 248);
	if (iEXEShadowMovesAction[3] != 6)
		{ ShowImageBasic (imgsrs, 150, 248, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEShadowMovesAction[4], 150, 272);
	if (iEXEShadowMovesAction[4] != 7)
		{ ShowImageBasic (imgsrs, 150, 272, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEShadowMovesAction[5], 285, 200);
	if (iEXEShadowMovesAction[5] != 2)
		{ ShowImageBasic (imgsrs, 285, 200, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEShadowMovesAction[6], 285, 224);
	if (iEXEShadowMovesAction[6] != 1)
		{ ShowImageBasic (imgsrs, 285, 224, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEShadowMovesAction[7], 285, 248);
	if (iEXEShadowMovesAction[7] != END_SHADOW)
		{ ShowImageBasic (imgsrs, 285, 248, "imgsrs", ascreen, iScale, 1); }

	/*** Prince moves. ***/
	if (iEXEPrinceMovesTime[1] == 1)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[1], 421, 76, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[2] == 13)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[2], 421, 100, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[3] == 30)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[3], 421, 124, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[4] == 37)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[4], 421, 148, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[5] == 47)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[5], 421, 172, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[6] == 48)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[6], 421, 196, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[7] == 65)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[7], 421, 220, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[8] == 73)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[8], 421, 244, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[9] == 75)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[9], 421, 268, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[10] == 99)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[10], 421, 292, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[11] == 100)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[11], 421, 316, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[12] == 115)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[12], 421, 340, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[13] == 128)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[13], 556, 76, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[14] == 136)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[14], 556, 100, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[15] == 157)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[15], 556, 124, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[16] == 158)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[16], 556, 148, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[17] == 159)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[17], 556, 172, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[18] == 171)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[18], 556, 196, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[19] == 177)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[19], 556, 220, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[20] == 178)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[20], 556, 244, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[21] == 188)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[21], 556, 268, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[22] == 193)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[22], 556, 292, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[23] == 205)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[23], 556, 316, clr, color_wh, 0);
	if (iEXEPrinceMovesTime[24] == 233)
		{ clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEPrinceMovesTime[24], 556, 340, clr, color_wh, 0);

	/*** Prince action. ***/
	ShowAction (iEXEPrinceMovesAction[1], 509, 79);
	if (iEXEPrinceMovesAction[1] != 1)
		{ ShowImageBasic (imgsrs, 509, 79, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[2], 509, 103);
	if (iEXEPrinceMovesAction[2] != 0)
		{ ShowImageBasic (imgsrs, 509, 103, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[3], 509, 127);
	if (iEXEPrinceMovesAction[3] != 1)
		{ ShowImageBasic (imgsrs, 509, 127, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[4], 509, 151);
	if (iEXEPrinceMovesAction[4] != 5)
		{ ShowImageBasic (imgsrs, 509, 151, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[5], 509, 175);
	if (iEXEPrinceMovesAction[5] != 0)
		{ ShowImageBasic (imgsrs, 509, 175, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[6], 509, 199);
	if (iEXEPrinceMovesAction[6] != 1)
		{ ShowImageBasic (imgsrs, 509, 199, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[7], 509, 223);
	if (iEXEPrinceMovesAction[7] != 0)
		{ ShowImageBasic (imgsrs, 509, 223, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[8], 509, 247);
	if (iEXEPrinceMovesAction[8] != 2)
		{ ShowImageBasic (imgsrs, 509, 247, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[9], 509, 271);
	if (iEXEPrinceMovesAction[9] != 0)
		{ ShowImageBasic (imgsrs, 509, 271, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[10], 509, 295);
	if (iEXEPrinceMovesAction[10] != 2)
		{ ShowImageBasic (imgsrs, 509, 295, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[11], 509, 319);
	if (iEXEPrinceMovesAction[11] != 0)
		{ ShowImageBasic (imgsrs, 509, 319, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[12], 509, 343);
	if (iEXEPrinceMovesAction[12] != 5)
		{ ShowImageBasic (imgsrs, 509, 343, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[13], 644, 79);
	if (iEXEPrinceMovesAction[13] != 6)
		{ ShowImageBasic (imgsrs, 644, 79, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[14], 644, 103);
	if (iEXEPrinceMovesAction[14] != 3)
		{ ShowImageBasic (imgsrs, 644, 103, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[15], 644, 127);
	if (iEXEPrinceMovesAction[15] != 7)
		{ ShowImageBasic (imgsrs, 644, 127, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[16], 644, 151);
	if (iEXEPrinceMovesAction[16] != 0)
		{ ShowImageBasic (imgsrs, 644, 151, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[17], 644, 175);
	if (iEXEPrinceMovesAction[17] != 1)
		{ ShowImageBasic (imgsrs, 644, 175, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[18], 644, 199);
	if (iEXEPrinceMovesAction[18] != 4)
		{ ShowImageBasic (imgsrs, 644, 199, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[19], 644, 223);
	if (iEXEPrinceMovesAction[19] != 0)
		{ ShowImageBasic (imgsrs, 644, 223, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[20], 644, 247);
	if (iEXEPrinceMovesAction[20] != 1)
		{ ShowImageBasic (imgsrs, 644, 247, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[21], 644, 271);
	if (iEXEPrinceMovesAction[21] != 0)
		{ ShowImageBasic (imgsrs, 644, 271, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[22], 644, 295);
	if (iEXEPrinceMovesAction[22] != 1)
		{ ShowImageBasic (imgsrs, 644, 295, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[23], 644, 319);
	if (iEXEPrinceMovesAction[23] != 0)
		{ ShowImageBasic (imgsrs, 644, 319, "imgsrs", ascreen, iScale, 1); }
	ShowAction (iEXEPrinceMovesAction[24], 644, 343);
	if (iEXEPrinceMovesAction[24] != END_PRINCE)
		{ ShowImageBasic (imgsrs, 644, 343, "imgsrs", ascreen, iScale, 1); }

	/*** packed ***/
	if (iEXEPacked != 0)
	{
		ShowImageBasic (imgexepacked3, 34, 337,
			"imgexepacked3", ascreen, iScale, 1);
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void EXE_F4 (void)
/*****************************************************************************/
{
	int iEXE;
	SDL_Event event;

	iEXE = 1;
	iStatusBarFrame = 1;
	snprintf (sStatus, MAX_STATUS, "%s", "");

	EXELoad_F4_1();

	PlaySound ("wav/popup.wav");
	ShowEXE_F4();
	while (iEXE == 1)
	{
		if (iNoAnim == 0)
		{
			/*** We use the global REFRESH. No need for newticks/oldticks. ***/
			iStatusBarFrame++;
			if (iStatusBarFrame == 19) { iStatusBarFrame = 1; }
			ShowEXE_F4();
		}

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
							EXESave_F4_1();
							iEXE = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iEXE = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							EXESave_F4_1();
							iEXE = 0; break;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
					{
						SDL_SetCursor (curHand);
					} else {
						SDL_SetCursor (curArrow);
					}
					UpdateStatusBar_F4_1();
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** Save ***/
						{
							if (iEXESave != 1) { iEXESave = 1; }
							ShowEXE_F4();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iEXESave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							EXESave_F4_1(); iEXE = 0;
						}

						/*** CusPop ***/
						if (InArea (608, 35, 656, 51) == 1)
						{
							OpenURL (URL_CUSPOP);
						}

						/*** (Demo level) Playable. ***/
						if ((InArea (261, 105, 261 + 14, 105 + 14) == 1) &&
							(iEXEDemoPlayableD == 1))
							{ iEXEDemoPlayableD = 0; PlaySound ("wav/check_box.wav"); }
						if ((InArea (276, 105, 276 + 14, 105 + 14) == 1) &&
							(iEXEDemoPlayableD == 0))
							{ iEXEDemoPlayableD = 1; PlaySound ("wav/check_box.wav"); }

						/*** (Demo level) Prince HP. ***/
						PlusMinus (&iEXEDemoPrinceHP, 219, 124, 0, 255, -10, 0);
						PlusMinus (&iEXEDemoPrinceHP, 234, 124, 0, 255, -1, 0);
						PlusMinus (&iEXEDemoPrinceHP, 304, 124, 0, 255, +1, 0);
						PlusMinus (&iEXEDemoPrinceHP, 319, 124, 0, 255, +10, 0);

						/*** (Demo level) Ending room. ***/
						PlusMinus (&iEXEDemoEndingRoom, 219, 148, 1, 24, -10, 0);
						PlusMinus (&iEXEDemoEndingRoom, 234, 148, 1, 24, -1, 0);
						PlusMinus (&iEXEDemoEndingRoom, 304, 148, 1, 24, +1, 0);
						PlusMinus (&iEXEDemoEndingRoom, 319, 148, 1, 24, +10, 0);

						/*** (Demo level) Prince skill. ***/
						PlusMinus (&iEXEDemoPrinceSkill, 546, 124, 0, 11, -10, 0);
						PlusMinus (&iEXEDemoPrinceSkill, 561, 124, 0, 11, -1, 0);
						PlusMinus (&iEXEDemoPrinceSkill, 631, 124, 0, 11, +1, 0);
						PlusMinus (&iEXEDemoPrinceSkill, 646, 124, 0, 11, +10, 0);

						/*** (Demo level) Guard skill. ***/
						PlusMinus (&iEXEDemoGuardSkill, 546, 148, 0, 11, -10, 0);
						PlusMinus (&iEXEDemoGuardSkill, 561, 148, 0, 11, -1, 0);
						PlusMinus (&iEXEDemoGuardSkill, 631, 148, 0, 11, +1, 0);
						PlusMinus (&iEXEDemoGuardSkill, 646, 148, 0, 11, +10, 0);

						/*** Disable. ***/
						if (iEXEType == 1)
						{
							if (InArea (267, 238, 267 + 14, 238 + 14) == 1)
							{
								if (iEXEDisable2 == 0)
								{
									iEXEDisable2 = 1;
									if (iEXEDisable5 == 2) { iEXEDisable5 = 1; }
								} else {
									iEXEDisable2 = 0;
								}
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (232, 218, 232 + 14, 218 + 14) == 1)
							{
								if (iEXEDisable4 == 0)
									{ iEXEDisable4 = 1; } else { iEXEDisable4 = 0; }
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (267, 218, 267 + 14, 218 + 14) == 1)
							{
								switch (iEXEDisable5)
								{
									case 0: iEXEDisable5 = 1; break;
									case 1:
										iEXEDisable5 = 2;
										iEXEDisable2 = 0; /*** Also necessary. ***/
										break;
									case 2: iEXEDisable5 = 0; break;
								}
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (302, 218, 302 + 14, 218 + 14) == 1)
							{
								if (iEXEDisable6 == 0)
									{ iEXEDisable6 = 1; } else { iEXEDisable6 = 0; }
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (232, 198, 232 + 14, 198 + 14) == 1)
							{
								if (iEXEDisable7 == 0)
									{ iEXEDisable7 = 1; } else { iEXEDisable7 = 0; }
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (267, 198, 267 + 14, 198 + 14) == 1)
							{
								if (iEXEDisable8 == 0)
									{ iEXEDisable8 = 1; } else { iEXEDisable8 = 0; }
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (302, 198, 302 + 14, 198 + 14) == 1)
							{
								if (iEXEDisable9 == 0)
									{ iEXEDisable9 = 1; } else { iEXEDisable9 = 0; }
								PlaySound ("wav/check_box.wav");
							}
							if (InArea (232, 258, 232 + 14, 258 + 14) == 1)
							{
								if (iEXEDisableS == 0)
									{ iEXEDisableS = 1; } else { iEXEDisableS = 0; }
								PlaySound ("wav/check_box.wav");
							}
						}

						/*** Autorun. ***/
						if (iEXEType == 1)
						{
							if (InArea (268, 303, 268 + 14, 303 + 14) == 1)
							{ /*** No autorun. ***/
								if (iEXEAutorun != 0)
									{ iEXEAutorun = 0; PlaySound ("wav/check_box.wav"); }
							}
							if (InArea (253, 303, 253 + 14, 303 + 14) == 1)
							{ /*** Left. ***/
								if (iEXEAutorun != 1)
									{ iEXEAutorun = 1; PlaySound ("wav/check_box.wav"); }
							}
							if (InArea (283, 303, 283 + 14, 303 + 14) == 1)
							{ /*** Right. ***/
								if (iEXEAutorun != 2)
									{ iEXEAutorun = 2; PlaySound ("wav/check_box.wav"); }
							}
						}

						/*** Quicker painful falls. ***/
						if (iEXEType == 1)
						{
							if (InArea (261, 327, 261 + 14, 327 + 14) == 1)
							{ /*** N ***/
								if (iEXEQuicker != 0)
									{ iEXEQuicker = 0; PlaySound ("wav/check_box.wav"); }
							}
							if (InArea (276, 327, 276 + 14, 327 + 14) == 1)
							{ /*** Y ***/
								if (iEXEQuicker != 1)
									{ iEXEQuicker = 1; PlaySound ("wav/check_box.wav"); }
							}
						}
					}
					ShowEXE_F4(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowEXE_F4(); break;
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
	SDL_SetCursor (curArrow);
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowEXE_F4 (void)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];
	SDL_Color clr;

	ShowImageBasic (imgexef4, 0, 0, "imgexef4", ascreen, iScale, 1);

	/*** status bar ***/
	if (strcmp (sStatus, "") != 0)
	{
		/*** bulb ***/
		ShowImage (-9, (int[]){25, 0, 0, 0}, ascreen, 209, 0, 0, 20, 20);
		/*** text ***/
		DisplayTextLine (50, 415, sStatus, font2, color_bl, color_f4, 0);
	}

	/*** save ***/
	switch (iEXESave)
	{
		case 0:
			/*** Save off ***/
			ShowImage (-9, (int[]){12, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
		case 1:
			/*** Save on ***/
			ShowImage (-9, (int[]){13, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
	}

	/*** type text ***/
	snprintf (arText[0], MAX_TEXT, "Executable type is: %s (%i)",
		sEXEType, iEXEType);
	DisplayText (33, 32, FONT_SIZE_15, arText, 1, font1);

	/*** (Demo level) Playable. ***/
	if (iEXEDemoPlayableD == 0)
	{
		ShowImageBasic (imgchkb, 261, 105, "imgchkb", ascreen, iScale, 1);
	} else {
		ShowImageBasic (imgchkb, 276, 105, "imgchkb", ascreen, iScale, 1);
		ShowImageBasic (imgsrs, 276, 105, "imgsrs", ascreen, iScale, 1);
	}

	/*** (Demo level) Prince HP. ***/
	if (iEXEDemoPrinceHP == 4) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEDemoPrinceHP, 247, 124, clr, color_wh, 0);

	/*** (Demo level) Ending room. ***/
	if (iEXEDemoEndingRoom == 24) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEDemoEndingRoom, 247, 148, clr, color_wh, 0);

	/*** (Demo level) Prince skill. ***/
	if (iEXEDemoPrinceSkill == 10) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEDemoPrinceSkill, 574, 124, clr, color_wh, 0);

	/*** (Demo level) Guard skill. ***/
	if (iEXEDemoGuardSkill == 11) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iEXEDemoGuardSkill, 574, 148, clr, color_wh, 0);

	/*** Disable. ***/
	if (iEXEType == 1)
	{
		if (iEXEDisable2 == 1)
		{
			ShowImageBasic (imgchkb, 267, 238, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 267, 238, "imgsrs", ascreen, iScale, 1);
		}
		if (iEXEDisable4 == 1)
		{
			ShowImageBasic (imgchkb, 232, 218, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 232, 218, "imgsrs", ascreen, iScale, 1);
		}
		if ((iEXEDisable5 == 1) || (iEXEDisable5 == 2))
		{
			if (iEXEDisable5 == 1)
				{ ShowImageBasic (imgchkb, 267, 218, "imgchkb", ascreen, iScale, 1); }
			if (iEXEDisable5 == 2)
				{ ShowImageBasic (imgchkg, 267, 218, "imgchkg", ascreen, iScale, 1); }
			ShowImageBasic (imgsrs, 267, 218, "imgsrs", ascreen, iScale, 1);
		}
		if (iEXEDisable6 == 1)
		{
			ShowImageBasic (imgchkb, 302, 218, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 302, 218, "imgsrs", ascreen, iScale, 1);
		}
		if (iEXEDisable7 == 1)
		{
			ShowImageBasic (imgchkb, 232, 198, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 232, 198, "imgsrs", ascreen, iScale, 1);
		}
		if (iEXEDisable8 == 1)
		{
			ShowImageBasic (imgchkb, 267, 198, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 267, 198, "imgsrs", ascreen, iScale, 1);
		}
		if (iEXEDisable9 == 1)
		{
			ShowImageBasic (imgchkb, 302, 198, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 302, 198, "imgsrs", ascreen, iScale, 1);
		}
		if (iEXEDisableS == 1)
		{
			ShowImageBasic (imgchkb, 232, 258, "imgchkb", ascreen, iScale, 1);
			ShowImageBasic (imgsrs, 232, 258, "imgsrs", ascreen, iScale, 1);
		}
	}

	/*** Autorun. ***/
	if (iEXEType == 1)
	{
		switch (iEXEAutorun)
		{
			case 0: /*** No autorun. ***/
				ShowImageBasic (imgchkb, 268, 303, "imgchkb", ascreen, iScale, 1);
				break;
			case 1: /*** Left. ***/
				ShowImageBasic (imgchkb, 253, 303, "imgchkb", ascreen, iScale, 1);
				ShowImageBasic (imgsrs, 253, 303, "imgsrs", ascreen, iScale, 1);
				break;
			case 2: /*** Right. ***/
				ShowImageBasic (imgchkb, 283, 303, "imgchkb", ascreen, iScale, 1);
				ShowImageBasic (imgsrs, 283, 303, "imgsrs", ascreen, iScale, 1);
				break;
		}
	}

	/*** Quicker painful falls. ***/
	if (iEXEType == 1)
	{
		switch (iEXEQuicker)
		{
			case 0: /*** N ***/
				ShowImageBasic (imgchkb, 261, 327, "imgchkb", ascreen, iScale, 1);
				break;
			case 1: /*** Y ***/
				ShowImageBasic (imgchkb, 276, 327, "imgchkb", ascreen, iScale, 1);
				ShowImageBasic (imgsrs, 276, 327, "imgsrs", ascreen, iScale, 1);
				break;
		}
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void EXE_F5 (void)
/*****************************************************************************/
{
	int iEXE;
	SDL_Event event;

	iEXE = 1;
	iStatusBarFrame = 1;
	snprintf (sStatus, MAX_STATUS, "%s", "");

	switch (iEditPoP)
	{
		case 1: EXELoad_F5_1(); break;
		case 3: EXELoad_F5_3(); break;
	}

	PlaySound ("wav/popup.wav");
	ShowEXE_F5();
	while (iEXE == 1)
	{
		if (iNoAnim == 0)
		{
			/*** We use the global REFRESH. No need for newticks/oldticks. ***/
			iStatusBarFrame++;
			if (iStatusBarFrame == 19) { iStatusBarFrame = 1; }
			ShowEXE_F5();
		}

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
							switch (iEditPoP)
							{
								case 1: EXESave_F5_1(); break;
								case 3: EXESave_F5_3(); break;
							}
							iEXE = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iEXE = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							switch (iEditPoP)
							{
								case 1: EXESave_F5_1(); break;
								case 3: EXESave_F5_3(); break;
							}
							iEXE = 0; break;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (iEditPoP == 1)
					{
						if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
						{
							SDL_SetCursor (curHand);
						} else {
							SDL_SetCursor (curArrow);
						}

						UpdateStatusBar_F5_1();
					}
					if (iEditPoP == 3)
					{
						if (InArea (614, 35, 655, 51) == 1) /*** thread ***/
						{
							SDL_SetCursor (curHand);
						} else {
							SDL_SetCursor (curArrow);
						}

						UpdateStatusBar_F5_3();
					}
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** Save ***/
						{
							if (iEXESave != 1) { iEXESave = 1; }
							ShowEXE_F5();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iEXESave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							switch (iEditPoP)
							{
								case 1: EXESave_F5_1(); break;
								case 3: EXESave_F5_3(); break;
							}
							iEXE = 0;
						}

						if (iEditPoP == 1)
						{
							/*** CusPop ***/
							if (InArea (608, 35, 656, 51) == 1)
							{
								OpenURL (URL_CUSPOP);
							}
						}

						if (iEditPoP == 3)
						{
							/*** thread ***/
							if (InArea (614, 35, 655, 51) == 1)
							{
								OpenURL (URL_THREAD);
							}

							/*** Skeleton continue for all. ***/
							if ((InArea (261, 77, 261 + 14, 77 + 14) == 1) && /*** N ***/
								(iEXESkelCont != 0))
								{ iEXESkelCont = 0; PlaySound ("wav/check_box.wav"); }
							if ((InArea (276, 77, 276 + 14, 77 + 14) == 1) && /*** Y ***/
								(iEXESkelCont != 1))
								{ iEXESkelCont = 1; PlaySound ("wav/check_box.wav"); }
						}
					}
					ShowEXE_F5(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowEXE_F5(); break;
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
	SDL_SetCursor (curArrow);
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowEXE_F5 (void)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];

	/*** exe ***/
	ShowImageBasic (imgexef5, 0, 0, "imgexef5", ascreen, iScale, 1);

	/*** status bar ***/
	if (strcmp (sStatus, "") != 0)
	{
		/*** bulb ***/
		ShowImage (-9, (int[]){25, 0, 0, 0}, ascreen, 209, 0, 0, 20, 20);
		/*** text ***/
		DisplayTextLine (50, 415, sStatus, font2, color_bl, color_f4, 0);
	}

	/*** save ***/
	switch (iEXESave)
	{
		case 0:
			/*** Save off ***/
			ShowImage (-9, (int[]){12, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
		case 1:
			/*** Save on ***/
			ShowImage (-9, (int[]){13, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
	}

	/*** type text ***/
	snprintf (arText[0], MAX_TEXT, "Executable type is: %s (%i)",
		sEXEType, iEXEType);
	DisplayText (33, 32, FONT_SIZE_15, arText, 1, font1);

	if (iEditPoP == 3)
	{
		switch (iEXESkelCont)
		{
			case 0: /*** N ***/
				ShowImageBasic (imgchkb, 261, 77, "imgchkb", ascreen, iScale, 1);
				break;
			case 1: /*** Y ***/
				ShowImageBasic (imgchkb, 276, 77, "imgchkb", ascreen, iScale, 1);
				ShowImageBasic (imgsrs, 276, 77, "imgsrs", ascreen, iScale, 1);
				break;
		}
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void KidColorsLoad (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];

	iFdEXE = open (sSNESFile, O_RDONLY|O_BINARY);

	LSeek (iFdEXE, ulKidColorNormal);
	ReadFromFile (iFdEXE, "", 1, sData);
	iKidColorNormal = BytesAsLU (sData, 1);
	LSeek (iFdEXE, ulKidColorLava);
	ReadFromFile (iFdEXE, "", 1, sData);
	iKidColorLava = BytesAsLU (sData, 1);
	LSeek (iFdEXE, ulKidColorFloat);
	ReadFromFile (iFdEXE, "", 1, sData);
	iKidColorFloat = BytesAsLU (sData, 1);

	close (iFdEXE);
}
/*****************************************************************************/
void KidColorsSave (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sBytes[1 + 2];

	iFdEXE = open (sSNESFile, O_RDWR|O_BINARY);

	LSeek (iFdEXE, ulKidColorNormal);
	sBytes[0] = iKidColorNormal;
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, ulKidColorLava);
	sBytes[0] = iKidColorLava;
	WriteCharByChar (iFdEXE, sBytes, 1);
	LSeek (iFdEXE, ulKidColorFloat);
	sBytes[0] = iKidColorFloat;
	WriteCharByChar (iFdEXE, sBytes, 1);

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void KidColors (void)
/*****************************************************************************/
{
	int iKidColors;
	SDL_Event event;

	iKidColors = 1;

	KidColorsLoad();

	PlaySound ("wav/popup.wav");
	ShowKidColors();
	while (iKidColors == 1)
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
							KidColorsSave();
							iKidColors = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iKidColors = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							KidColorsSave();
							iKidColors = 0; break;
						case SDLK_p:
							if (iKidColorsBW == 0) { iKidColorsBW = 1; }
								else { iKidColorsBW = 0; }
							PlaySound ("wav/check_box.wav");
							ShowKidColors();
							break;
						case SDLK_LEFT:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
							(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iKidColorNormal > 0)
								{
									iKidColorNormal--;
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
							(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iKidColorNormal > 0)
								{
									iKidColorNormal-=10;
									if (iKidColorNormal < 0) { iKidColorNormal = 0; }
									PlaySound ("wav/plus_minus.wav");
								}
							}
							ShowKidColors();
							break;
						case SDLK_RIGHT:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
							(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iKidColorNormal < 255)
								{
									iKidColorNormal++;
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
							(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iKidColorNormal < 255)
								{
									iKidColorNormal+=10;
									if (iKidColorNormal > 255) { iKidColorNormal = 255; }
									PlaySound ("wav/plus_minus.wav");
								}
							}
							ShowKidColors();
							break;
						case SDLK_LEFTBRACKET:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
							(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iKidColorLava > 0)
								{
									iKidColorLava--;
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
							(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iKidColorLava > 0)
								{
									iKidColorLava-=10;
									if (iKidColorLava < 0) { iKidColorLava = 0; }
									PlaySound ("wav/plus_minus.wav");
								}
							}
							ShowKidColors();
							break;
						case SDLK_RIGHTBRACKET:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
							(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iKidColorLava < 255)
								{
									iKidColorLava++;
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
							(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iKidColorLava < 255)
								{
									iKidColorLava+=10;
									if (iKidColorLava > 255) { iKidColorLava = 255; }
									PlaySound ("wav/plus_minus.wav");
								}
							}
							ShowKidColors();
							break;
						case SDLK_COMMA:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
							(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iKidColorFloat > 0)
								{
									iKidColorFloat--;
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
							(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iKidColorFloat > 0)
								{
									iKidColorFloat-=10;
									if (iKidColorFloat < 0) { iKidColorFloat = 0; }
									PlaySound ("wav/plus_minus.wav");
								}
							}
							ShowKidColors();
							break;
						case SDLK_PERIOD: case SDLK_KP_PERIOD:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
							(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iKidColorFloat < 255)
								{
									iKidColorFloat++;
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
							(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iKidColorFloat < 255)
								{
									iKidColorFloat+=10;
									if (iKidColorFloat > 255) { iKidColorFloat = 255; }
									PlaySound ("wav/plus_minus.wav");
								}
							}
							ShowKidColors();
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
						if (InArea (590, 405, 674, 436) == 1) /*** Save ***/
						{
							if (iKidColorsSave != 1) { iKidColorsSave = 1; }
							ShowKidColors();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iKidColorsSave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							KidColorsSave();
							iKidColors = 0;
						}

						/*** regular ***/
						PlusMinus (&iKidColorNormal, 104, 76, 0, 255, -10, 0);
						PlusMinus (&iKidColorNormal, 119, 76, 0, 255, -1, 0);
						PlusMinus (&iKidColorNormal, 189, 76, 0, 255, +1, 0);
						PlusMinus (&iKidColorNormal, 204, 76, 0, 255, +10, 0);
						/*** lava ***/
						PlusMinus (&iKidColorLava, 104, 100, 0, 255, -10, 0);
						PlusMinus (&iKidColorLava, 119, 100, 0, 255, -1, 0);
						PlusMinus (&iKidColorLava, 189, 100, 0, 255, +1, 0);
						PlusMinus (&iKidColorLava, 204, 100, 0, 255, +10, 0);
						/*** floating ***/
						PlusMinus (&iKidColorFloat, 104, 124, 0, 255, -10, 0);
						PlusMinus (&iKidColorFloat, 119, 124, 0, 255, -1, 0);
						PlusMinus (&iKidColorFloat, 189, 124, 0, 255, +1, 0);
						PlusMinus (&iKidColorFloat, 204, 124, 0, 255, +10, 0);

						/*** Preview on black. ***/
						if (InArea (286, 129, 300, 143) == 1)
						{
							if (iKidColorsBW == 0) { iKidColorsBW = 1; }
								else { iKidColorsBW = 0; }
							PlaySound ("wav/check_box.wav");
						}

						iKidColorNormal = OnKid (iKidColorNormal);
					}
					if (event.button.button == 2) /*** middle mouse button ***/
					{
						iKidColorLava = OnKid (iKidColorLava);
					}
					if (event.button.button == 3) /*** right mouse button ***/
					{
						iKidColorFloat = OnKid (iKidColorFloat);
					}
					ShowKidColors(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowKidColors(); break;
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
}
/*****************************************************************************/
void ShowKidColors (void)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];
	SDL_Color clr;

	/*** kid colors ***/
	ShowImage (-9, (int[]){21, 0, 0, 0}, ascreen, 31, 0, 0, 692, 455);
	/*** kid colors (black, white) ***/
	ShowImage (-9, (int[]){22, 0, 0, 0}, ascreen, 202, 0, 0, 610, 220);
	/*** kid colors (r, l, f) ***/
	ShowImage (-9, (int[]){27, 1, iKidColorNormal, 0},
		ascreen, 211, 0, 0, 34, 72);
	ShowImage (-9, (int[]){27, 2, iKidColorLava, 0},
		ascreen, 211, 0, 0, 34, 72);
	ShowImage (-9, (int[]){27, 3, iKidColorFloat, 0},
		ascreen, 211, 0, 0, 34, 72);

	/*** Preview on black. ***/
	if (iKidColorsBW == 0)
		{ ShowImage (-12, (int[]){12, 0, 0, 0}, ascreen, 203, 0, 0, 14, 14); }

	/*** save ***/
	switch (iKidColorsSave)
	{
		case 0:
			/*** Save off ***/
			ShowImage (-9, (int[]){12, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
		case 1:
			/*** Save on ***/
			ShowImage (-9, (int[]){13, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
	}

	/*** type text ***/
	snprintf (arText[0], MAX_TEXT, "Executable type is: %s (%i)",
		sEXEType, iEXEType);
	DisplayText (33, 32, FONT_SIZE_15, arText, 1, font1);

	if (iKidColorNormal == 0) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iKidColorNormal, 132, 76, clr, color_wh, 0);
	if (iKidColorLava == 1) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iKidColorLava, 132, 100, clr, color_wh, 0);
	if (iKidColorFloat == 2) { clr = color_bl; } else { clr = color_blue; }
	CenterNumber (ascreen, iKidColorFloat, 132, 124, clr, color_wh, 0);

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void CheckCodes (char *sHex, int iFdEXE)
/*****************************************************************************/
{
	int iTemp;
	char sString[MAX_DATA + 2];
	unsigned char sOne[1 + 2];
	unsigned long ulCheck;
	unsigned long ulEXE;

	iTemp = 0;
	do {
		snprintf (sString, MAX_DATA, "0x%c%c", sHex[iTemp], sHex[iTemp + 1]);
		ulCheck = strtol (sString, NULL, 16);
		ReadFromFile (iFdEXE, "", 1, sOne);
		snprintf (sString, MAX_DATA, "%02x", sOne[0]);
		ulEXE = strtol (sString, NULL, 16);
		if ((sHex[iTemp] != '.') && (ulCheck != ulEXE))
		{
			printf ("[ WARN ] Check failed: %lu is not %lu!\n", ulCheck, ulEXE);
		}
		iTemp = iTemp + 3; /*** 0x?? plus a space ***/
	} while (iTemp < (int)strlen (sHex));
}
/*****************************************************************************/
void Zoom (int iToggleFull)
/*****************************************************************************/
{
	if (iToggleFull == 1)
	{
		if (iFullscreen == 0)
			{ iFullscreen = SDL_WINDOW_FULLSCREEN_DESKTOP; }
				else { iFullscreen = 0; }
	} else {
		if (iFullscreen == SDL_WINDOW_FULLSCREEN_DESKTOP)
		{
			iFullscreen = 0;
			iScale = 1;
		} else if (iScale == 1) {
			iScale = 2;
		} else if (iScale == 2) {
			iFullscreen = SDL_WINDOW_FULLSCREEN_DESKTOP;
		} else {
			printf ("[ WARN ] Unknown window state!\n");
		}
	}

	SDL_SetWindowFullscreen (window, iFullscreen);
	SDL_SetWindowSize (window, (WINDOW_WIDTH) * iScale,
		(WINDOW_HEIGHT) * iScale);
	SDL_RenderSetLogicalSize (ascreen, (WINDOW_WIDTH) * iScale,
		(WINDOW_HEIGHT) * iScale);
	SDL_SetWindowPosition (window, SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED);
	ClearTextTextureCache();
	TTF_CloseFont (font1);
	TTF_CloseFont (font2);
	TTF_CloseFont (font3);
	TTF_CloseFont (font4);
	TTF_CloseFont (font5);
	LoadFonts();
}
/*****************************************************************************/
void Sprinkle (void)
/*****************************************************************************/
{
	int iTemp;
	int iTemp2;
	int iRandom;
	int iU;

	for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
	{
		for (iTemp = 0; iTemp <= 29; iTemp++)
		{
			if (cCurType == 'd')
			{
				/*** empty? add wall pattern ***/
				if (((iThingA[iTemp2][iTemp] == 0) &&
					(iModifierA[iTemp2][iTemp][1] == 0)) ||
					((iThingA[iTemp2][iTemp] == 32) &&
					(iModifierA[iTemp2][iTemp][1] == 0)) ||
					((iThingA[iTemp2][iTemp] == 0) &&
					(iModifierA[iTemp2][iTemp][1] == 255)) ||
					((iThingA[iTemp2][iTemp] == 32) &&
					(iModifierA[iTemp2][iTemp][1] == 255)))
				{
					/*** 1-4 ***/
					iRandom = 1 + (int) (4.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 0;
							iModifierA[iTemp2][iTemp][1] = 1;
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 0;
							iModifierA[iTemp2][iTemp][1] = 2;
							break;
						default: break;
					}
				}
				/*** empty floor? add wall pattern, broken tile, flame, ***/
				/*** skeleton, flame + broken tile ***/
				if (((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 0)) ||
				((iThingA[iTemp2][iTemp] == 33) &&
				(iModifierA[iTemp2][iTemp][1] == 0)) ||
				((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 255)) ||
				((iThingA[iTemp2][iTemp] == 33) &&
				(iModifierA[iTemp2][iTemp][1] == 255)))
				{
					/*** 1-12 ***/
					iRandom = 1 + (int) (12.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 1;
							iModifierA[iTemp2][iTemp][1] = 1;
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 1;
							iModifierA[iTemp2][iTemp][1] = 2;
							break;
						case 3:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 4:
							iThingA[iTemp2][iTemp] = 19;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 5:
							iThingA[iTemp2][iTemp] = 21;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 6:
							iThingA[iTemp2][iTemp] = 30;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						default: break;
					}
				}
			}
			if (cCurType == 'p')
			{
				/*** simple wall pattern? add variant pattern ***/
				if (((iThingA[iTemp2][iTemp] == 0) &&
					(iModifierA[iTemp2][iTemp][1] == 1)) ||
					((iThingA[iTemp2][iTemp] == 32) &&
					(iModifierA[iTemp2][iTemp][1] == 1)))
				{
					/*** 1-2 ***/
					iRandom = 1 + (int) (2.0 * rand() / (RAND_MAX + 1.0));
					if (iRandom == 1)
					{
						iThingA[iTemp2][iTemp] = 0;
						iModifierA[iTemp2][iTemp][1] = 2;
					}
				}
				/*** empty floor? add variant pattern, broken tile, flame ***/
				/*** flame + broken tile ***/
				if (((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 0)) ||
				((iThingA[iTemp2][iTemp] == 33) &&
				(iModifierA[iTemp2][iTemp][1] == 0)) ||
				((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 255)) ||
				((iThingA[iTemp2][iTemp] == 33) &&
				(iModifierA[iTemp2][iTemp][1] == 255)))
				{
					/*** 1-8 ***/
					iRandom = 1 + (int) (8.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 1;
							iModifierA[iTemp2][iTemp][1] = 2;
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 3:
							iThingA[iTemp2][iTemp] = 19;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 4:
							iThingA[iTemp2][iTemp] = 30;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						default: break;
					}
				}
			}
			if (cCurType == 'o')
			{
				/*** empty floor? broken tiles, flame, ***/
				/*** skeleton, flame + broken tiles ***/
				if ((iThingA[iTemp2][iTemp] == 1) &&
					(iModifierA[iTemp2][iTemp][1] == 0))
				{
					/*** 1-8 ***/
					iRandom = 1 + (int) (8.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 19;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 3:
							iThingA[iTemp2][iTemp] = 21;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 4:
							iThingA[iTemp2][iTemp] = 32;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						default: break;
					}
				}
			}
			if (cCurType == 'c')
			{
				/*** empty floor? broken tiles, ***/
				/*** flame, flame + broken tiles ***/
				if (((iThingA[iTemp2][iTemp] == 1) &&
					(iModifierA[iTemp2][iTemp][1] == 0)) ||
					((iThingA[iTemp2][iTemp] == 1) &&
					(iModifierA[iTemp2][iTemp][1] == 1)) ||
					((iThingA[iTemp2][iTemp] == 1) &&
					(iModifierA[iTemp2][iTemp][1] == 2)))
				{
					/*** 1-10 ***/
					iRandom = 1 + (int) (10.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 0;
							iModifierA[iTemp2][iTemp][2] = 0; /*** no stalactite ***/
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 1;
							iModifierA[iTemp2][iTemp][2] = 0; /*** no stalactite ***/
							break;
						case 3:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 2;
							iModifierA[iTemp2][iTemp][2] = 0; /*** no stalactite ***/
							break;
						case 4:
							iThingA[iTemp2][iTemp] = 19;
							iModifierA[iTemp2][iTemp][1] = 0;
							iModifierA[iTemp2][iTemp][2] = 0; /*** no stalactite ***/
							break;
						case 5:
							iThingA[iTemp2][iTemp] = 32;
							iModifierA[iTemp2][iTemp][1] = 0;
							iModifierA[iTemp2][iTemp][2] = 0; /*** no stalactite ***/
							break;
						default: break;
					}
				}
			}
			if (cCurType == 'r')
			{
				/*** empty floor? broken tiles, skeleton ***/
				if (((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 0)) ||
				((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 1)) ||
				((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 2)) ||
				((iThingA[iTemp2][iTemp] == 1) &&
				(iModifierA[iTemp2][iTemp][1] == 3)))
				{
					/*** 1-8 ***/
					iRandom = 1 + (int) (8.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 16;
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 32;
							break;
						case 3:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 64;
							break;
						case 4:
							iThingA[iTemp2][iTemp] = 21;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						default: break;
					}
				}
			}
			if (cCurType == 't')
			{
				/*** empty floor? broken tiles, flame, flame + broken tiles ***/
				if ((iThingA[iTemp2][iTemp] == 1) &&
					(iModifierA[iTemp2][iTemp][1] == 0))
				{
					/*** 1-6 ***/
					iRandom = 1 + (int) (6.0 * rand() / (RAND_MAX + 1.0));
					switch (iRandom)
					{
						case 1:
							iThingA[iTemp2][iTemp] = 14;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 2:
							iThingA[iTemp2][iTemp] = 19;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						case 3:
							iThingA[iTemp2][iTemp] = 32;
							iModifierA[iTemp2][iTemp][1] = 0;
							break;
						default: break;
					}
				}
			}
			if (iEditPoP == 3)
			{
				CurTypeBlocks();

				/*** space? torch ***/
				if ((iBlock1A[iTemp2][iTemp] == 0x00) &&
					(iBlock2A[iTemp2][iTemp] == 0x00) &&
					(iBlock3A[iTemp2][iTemp] == 0x00) &&
					(iBlock4A[iTemp2][iTemp] == 0x00))
				{
					/*** 1-2 ***/
					iRandom = 1 + (int) (2.0 * rand() / (RAND_MAX + 1.0));
					if (iRandom == 1)
					{
						iBlock1A[iTemp2][iTemp] = iTorchOnSpaceOne;
						iBlock2A[iTemp2][iTemp] = iTorchOnSpaceTwo;
						iBlock3A[iTemp2][iTemp] = iTorchOnSpaceThree;
						iBlock4A[iTemp2][iTemp] = 0x00; /*** Unchanged. ***/
					}
				}

				/*** empty floor? debris, skeleton, torch ***/
				for (iU = 1; iU <= 4; iU++)
				{
					if ((iBlock1A[iTemp2][iTemp] == 0x00) &&
						(iBlock2A[iTemp2][iTemp] == iFloorTwo[iU]) &&
						(iBlock3A[iTemp2][iTemp] == 0x00) &&
						(iBlock4A[iTemp2][iTemp] == 0x01))
					{
						/*** 1-6 ***/
						iRandom = 1 + (int) (6.0 * rand() / (RAND_MAX + 1.0));
						switch (iRandom)
						{
							case 1: /*** debris ***/
								iBlock1A[iTemp2][iTemp] = 0x00; /*** Unchanged. ***/
								iBlock2A[iTemp2][iTemp] = iFloorTwo[iU]; /*** Unchanged. ***/
								iBlock3A[iTemp2][iTemp] = 0x17;
								iBlock4A[iTemp2][iTemp] = 0x01; /*** Unchanged. ***/
								break;
							case 2: /*** skeleton ***/
								iBlock1A[iTemp2][iTemp] = 0x00; /*** Unchanged. ***/
								iBlock2A[iTemp2][iTemp] = iFloorTwo[iU]; /*** Unchanged. ***/
								iBlock3A[iTemp2][iTemp] = 0x09;
								iBlock4A[iTemp2][iTemp] = 0x01; /*** Unchanged. ***/
								break;
							case 3: /*** torch ***/
								iBlock1A[iTemp2][iTemp] = 0x00; /*** Unchanged. ***/
								iBlock2A[iTemp2][iTemp] = iTorchOFTwo[iU];
								iBlock3A[iTemp2][iTemp] = iTorchOFThree;
								iBlock4A[iTemp2][iTemp] = 0x01; /*** Unchanged. ***/
								break;
							default: break;
						}
					}
				}
			}
		}
	}
}
