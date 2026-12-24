/* Level persistence and shared utilities. */
/*****************************************************************************/
int Modulo (long lOne, long lTwo, int iType)
/*****************************************************************************/
{
	/*** This (somewhat strange) function is no longer in use. ***/

	long lTemp;
	int iCount;

	iCount = 0;
	do {
		lTemp = lOne - lTwo;
		lOne = lTemp;
		iCount++;
	} while (lOne > 0);
	if (iType == 1)
	{
		if (lOne == 0)
		{
			return (lTwo); /*** The % modulo would return 0 here. ***/
		}
		else
		{
			return (lOne + lTwo);
		}
	} else {
		return (iCount);
	}
}
/*****************************************************************************/
void SetLocation (int iRoom, int iLocation, int iThing, int iModifier1,
	int iModifier2, int iModifier3, int iModifier4)
/*****************************************************************************/
{
	iThingA[iRoom][iLocation - 1] = iThing;
	iModifierA[iRoom][iLocation - 1][1] = iModifier1;
	if (iModifier2 != -1) /*** Don't mess up the oth backgrounds. ***/
		{ iModifierA[iRoom][iLocation - 1][2] = iModifier2; }
	if (iModifier3 != -1) /*** Don't mess up backgrounds. ***/
		{ iModifierA[iRoom][iLocation - 1][3] = iModifier3; }
	if (iModifier4 != -1) /*** Don't mess up backgrounds. ***/
		{ iModifierA[iRoom][iLocation - 1][4] = iModifier4; }

	iLastThing = iThing;
	iLastModifier[1] = iModifier1;
	iLastModifier[2] = iModifier2;
	iLastModifier[3] = iModifier3;
	iLastModifier[4] = iModifier4;
}
/*****************************************************************************/
void SetLocationSNES (int iRoom, int iLocation, int iBlock1, int iBlock2,
	int iBlock3, int iBlock4, int iModifier, int iTileUnderMe)
/*****************************************************************************/
{
	char sImage[MAX_IMG + 2];
	char sCurDir[MAX_CURDIR + 2];

	if ((iTileUnderMe == 0) || (iTileUnderMe == -1))
	{
		iBlock1A[iRoom][iLocation - 1] = iBlock1;
		iBlock2A[iRoom][iLocation - 1] = iBlock2;
		iBlock3A[iRoom][iLocation - 1] = iBlock3;
		iBlock4A[iRoom][iLocation - 1] = iBlock4;
		iModifierA[iRoom][iLocation - 1][1] = iModifier;
	}

	if (iTileUnderMe == 0)
	{
		iLastThingSNES[1] = iBlock1;
		iLastThingSNES[2] = iBlock2;
		iLastThingSNES[3] = iBlock3;
		iLastThingSNES[4] = iBlock4;
		iLastModifierSNES = iModifier;

		if (cCurType != 'j') { UpdateTileAboveMe (iRoom, iLocation); }
	}

	/*** Used only for -t/--test. ***/
	if ((iTileUnderMe >= 1) && (iTileUnderMe <= 4))
	{
		GetCurDir (cCurType, sCurDir);
		snprintf (sImage, MAX_IMG, "%s%c_%02x_%02x_%02x_%02x.png",
			sCurDir, cCurType, iBlock1, iBlock2, iBlock3, iBlock4);
		if (access (sImage, R_OK) == -1)
		{
			printf ("[FAILED] %s\n", sImage);
		} else {
			printf ("[  OK  ] %s\n", sImage);
		}
	}
}
/*****************************************************************************/
void CallSave (int iJustXML)
/*****************************************************************************/
{
	char sFileName[MAX_FILE + 2];

	if (iNoSave == 1) { return; }

	if (iJustXML != 1) { CreateBAK(); }

	if (iEditPoP == 1)
	{
		switch ((int)luLevelNr)
		{
			case 0: if (iJustXML != 1) { SavePLV (OUT_DIR "demo.plv"); }
				SaveXML (XML_DIR "demo.xml"); break;
			case 1: if (iJustXML != 1) { SavePLV (OUT_DIR "level1.plv"); }
				SaveXML (XML_DIR "level1.xml"); break;
			case 2: if (iJustXML != 1) { SavePLV (OUT_DIR "level2.plv"); }
				SaveXML (XML_DIR "level2.xml"); break;
			case 3: if (iJustXML != 1) { SavePLV (OUT_DIR "level3.plv"); }
				SaveXML (XML_DIR "level3.xml"); break;
			case 4: if (iJustXML != 1) { SavePLV (OUT_DIR "level4.plv"); }
				SaveXML (XML_DIR "level4.xml"); break;
			case 5: if (iJustXML != 1) { SavePLV (OUT_DIR "level5.plv"); }
				SaveXML (XML_DIR "level5.xml"); break;
			case 6: if (iJustXML != 1) { SavePLV (OUT_DIR "level6.plv"); }
				SaveXML (XML_DIR "level6.xml"); break;
			case 7: if (iJustXML != 1) { SavePLV (OUT_DIR "level7.plv"); }
				SaveXML (XML_DIR "level7.xml"); break;
			case 8: if (iJustXML != 1) { SavePLV (OUT_DIR "level8.plv"); }
				SaveXML (XML_DIR "level8.xml"); break;
			case 9: if (iJustXML != 1) { SavePLV (OUT_DIR "level9.plv"); }
				SaveXML (XML_DIR "level9.xml"); break;
			case 10: if (iJustXML != 1) { SavePLV (OUT_DIR "level10.plv"); }
				SaveXML (XML_DIR "level10.xml"); break;
			case 11: if (iJustXML != 1) { SavePLV (OUT_DIR "level11.plv"); }
				SaveXML (XML_DIR "level11.xml"); break;
			case 12: if (iJustXML != 1) { SavePLV (OUT_DIR "level12a.plv"); }
				SaveXML (XML_DIR "level12a.xml"); break;
			case 13: if (iJustXML != 1) { SavePLV (OUT_DIR "level12b.plv"); }
				SaveXML (XML_DIR "level12b.xml"); break;
			case 14: if (iJustXML != 1) { SavePLV (OUT_DIR "princess.plv"); }
				SaveXML (XML_DIR "princess.xml"); break;
			case 15: if (iJustXML != 1) { SavePLV (OUT_DIR "potions.plv"); }
				SaveXML (XML_DIR "potions.xml"); break;
		}
	}

	if (iEditPoP == 2)
	{
		if ((int)luLevelNr < 15)
		{
			snprintf (sFileName, MAX_FILE, "%s____0%i.plv",
				OUT_DIR_POP2, 1999 + (int)luLevelNr);
		} else {
			snprintf (sFileName, MAX_FILE, "%s____0%i.plv",
				OUT_DIR_POP2, 2005 + (int)luLevelNr);
		}
		if (iJustXML != 1) { SavePLV (sFileName); }
	}

	if (iEditPoP == 3)
	{
		SaveSMC ((int)luLevelNr);
	}
}
/*****************************************************************************/
static int WriteAll (int iFd, const void *pBuffer, size_t iLength)
/*****************************************************************************/
{
	const unsigned char *pCurrent;
	ssize_t iWritten;

	pCurrent = pBuffer;
	while (iLength > 0)
	{
		iWritten = write (iFd, pCurrent, iLength);
		if (iWritten < 0)
		{
			if (errno == EINTR) { continue; }
			return (-1);
		}
		if (iWritten == 0)
		{
			errno = EIO;
			return (-1);
		}
		pCurrent += iWritten;
		iLength -= (size_t)iWritten;
	}
	return (0);
}
/*****************************************************************************/
int ChecksumOrWrite (int iFd)
/*****************************************************************************/
{
	long lSum;
	int iSC;
	int iTemp;
	int iTemp2;
	int iAct1, iAct2;
	int iGuardMod;
	char sToWrite[MAX_TOWRITE + 2];
	int iMP;

	lSum = 0;

/*** PoP1 = 0; PoP2 = 0 ***/

	/*** Level Foreground ***/
	for (iTemp = 1; iTemp <= iRooms; iTemp++)
	{
		for (iTemp2 = 0; iTemp2 <= 29; iTemp2++)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c", iThingA[iTemp][iTemp2]);
			if (iFd == -1)
				{ lSum+=sToWrite[0]; }
					else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
		}
	}

/*** PoP1 = 720; PoP2 = 960 ***/

	/*** Level Modifier ***/
	for (iTemp = 1; iTemp <= iRooms; iTemp++)
	{
		for (iTemp2 = 0; iTemp2 <= 29; iTemp2++)
		{
			if (iEditPoP != 2)
			{
				snprintf (sToWrite, MAX_TOWRITE, "%c", iModifierA[iTemp][iTemp2][1]);
				if (iFd == -1)
					{ lSum+=sToWrite[0]; }
						else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
			} else {
				snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c",
					iModifierA[iTemp][iTemp2][1], iModifierA[iTemp][iTemp2][2],
					iModifierA[iTemp][iTemp2][3], iModifierA[iTemp][iTemp2][4]);
				if (iFd == -1)
					{ for (iSC = 0; iSC < 4; iSC++) { lSum+=sToWrite[iSC]; } }
						else if (WriteAll (iFd, sToWrite, 4) != 0) { return (-1); }
			}
		}
	}

/*** PoP1 = 1440; PoP2 = 4800 ***/

	if (iEditPoP != 2)
	{
		if (iFd == -1)
			{ for (iSC = 0; iSC < 256; iSC++) { lSum+=sFirstDoorEvents[iSC]; } }
				else if (WriteCharByChar (iFd, sFirstDoorEvents, 256) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 256; iSC++) { lSum+=sSecondDoorEvents[iSC]; } }
				else if (WriteCharByChar (iFd, sSecondDoorEvents, 256) != 0)
					{ return (-1); }
	} else {
		for (iTemp = 0; iTemp < 256; iTemp++)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c", iPoP2DoorRoom[iTemp],
				iPoP2DoorLocation[iTemp], iPoP2DoorType[iTemp],
				iPoP2DoorLeft[iTemp], iPoP2DoorRight[iTemp]);
			if (iFd == -1)
				{ for (iSC = 0; iSC < 5; iSC++) { lSum+=sToWrite[iSC]; } }
					else if (WriteAll (iFd, sToWrite, 5) != 0) { return (-1); }
		}
	}

/*** PoP1 = 1952; PoP2 = 6080 ***/

	for (iTemp = 1; iTemp <= iRoomLinks; iTemp++)
	{
		/*** Were: Modulo (iTemp, 4, 2) and Modulo (iTemp, 4, 1) ***/
		snprintf (sToWrite, MAX_TOWRITE, "%c",
			iRoomConnections[((int)((iTemp - 1) / 4)) + 1][((iTemp - 1) % 4) + 1]);
		if (iFd == -1)
			{ lSum+=sToWrite[0]; }
				else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
	}

/*** PoP1 = 2048; PoP2 = 6208 ***/

	if (iEditPoP != 2)
	{
		/*** multiplayer ***/
		if (iNrPlayers > 1) { iMP = 0x01; } else { iMP = 0x00; }
		snprintf (sToWrite, MAX_TOWRITE, "%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c",
			0x18, iMP, iNrPlayers,
			arKidU1[8], arKidU2[8], arKidU3[8], arKidU4[8],
				arKidClr[8], arKidRoom[8], arKidPos[8] - 1, FixDir (arKidDir[8]),
			arKidU1[7], arKidU2[7], arKidU3[7], arKidU4[7],
				arKidClr[7], arKidRoom[7], arKidPos[7] - 1, FixDir (arKidDir[7]),
			arKidU1[6], arKidU2[6], arKidU3[6], arKidU4[6],
				arKidClr[6], arKidRoom[6], arKidPos[6] - 1, FixDir (arKidDir[6]),
			arKidU1[5], arKidU2[5], arKidU3[5], arKidU4[5],
				arKidClr[5], arKidRoom[5], arKidPos[5] - 1, FixDir (arKidDir[5]),
			arKidU1[4], arKidU2[4], arKidU3[4], arKidU4[4],
				arKidClr[4], arKidRoom[4], arKidPos[4] - 1, FixDir (arKidDir[4]),
			arKidU1[3], arKidU2[3], arKidU3[3], arKidU4[3],
				arKidClr[3], arKidRoom[3], arKidPos[3] - 1, FixDir (arKidDir[3]),
			arKidU1[2], arKidU2[2], arKidU3[2], arKidU4[2],
				arKidClr[2], arKidRoom[2], arKidPos[2] - 1, FixDir (arKidDir[2]),
			arKidU1[1], arKidU2[1], arKidU3[1], arKidU4[1],
				arKidClr[1]);
		if (iFd == -1)
			{ for (iSC = 0; iSC < 64; iSC++) { lSum+=sToWrite[iSC]; } }
				else if (WriteAll (iFd, sToWrite, 64) != 0) { return (-1); }
	} else {
		/*** Instead of saving sLastRoom; always use 32. ***/
		snprintf (sToWrite, MAX_TOWRITE, "%c", 32);
		if (iFd == -1)
			{ lSum+=sToWrite[0]; }
				else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }

		if (iFd == -1)
			{ for (iSC = 0; iSC < 4; iSC++) { lSum+=sJEFF[iSC]; } }
				else if (WriteCharByChar (iFd, sJEFF, 4) != 0) { return (-1); }
		snprintf (sToWrite, MAX_TOWRITE, "%c", iEXEEnvPoP2);
		if (iFd == -1)
			{ lSum+=sToWrite[0]; }
				else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
		if (iFd == -1)
			{ lSum+=sUnknownI[0]; }
				else if (WriteAll (iFd, sUnknownI, 1) != 0) { return (-1); }

		/*** Instead of saving sLevelInit; fixes gameplay lv2 problem. ***/
		if (iFd == -1)
			{ lSum+=sLevelNumber[0]; }
				else if (WriteAll (iFd, sLevelNumber, 1) != 0) { return (-1); }

		/*** Instead of saving sExtraImgResources; enable more resources. ***/
		if (iEXEEnvPoP2 == 0x05)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c"
				"%c%c%c%c%c%c%c%c%c%c%c%c", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0);
		}
		if (iEXEEnvPoP2 == 0x01)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c"
				"%c%c%c%c%c%c%c%c%c%c%c%c", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
		}
		if (iEXEEnvPoP2 == 0x03)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c"
				"%c%c%c%c%c%c%c%c%c%c%c%c", 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0,
				0, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0);
		}
		if (iEXEEnvPoP2 == 0x04)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c"
				"%c%c%c%c%c%c%c%c%c%c%c%c", 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0);
		}
		if (iEXEEnvPoP2 == 0x02)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c"
				"%c%c%c%c%c%c%c%c%c%c%c%c", 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0,
				1, 0, 0, 0, 1, 0, 1, 0, 1, 0, 1, 0);
		}
		if (iEXEEnvPoP2 == 0x06)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c%c%c"
				"%c%c%c%c%c%c%c%c%c%c%c%c", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
				0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 1, 0);
		}
		if (iFd == -1)
			{ for (iSC = 0; iSC < 24; iSC++) { lSum+=sToWrite[iSC]; } }
				else if (WriteAll (iFd, sToWrite, 24) != 0) { return (-1); }
	}

/*** PoP1 = 2112; PoP2 = 6240 ***/

	snprintf (sToWrite, MAX_TOWRITE, "%c", arKidRoom[1]);
	if (iFd == -1)
		{ lSum+=sToWrite[0]; }
			else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
	snprintf (sToWrite, MAX_TOWRITE, "%c", arKidPos[1] - 1);
	if (iFd == -1)
		{ lSum+=sToWrite[0]; }
			else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
	snprintf (sToWrite, MAX_TOWRITE, "%c", FixDir (arKidDir[1]));
	/*** 3 of 4 (DOS) ***/
	if (iEditPoP != 1)
	{
		if ((luLevelNr == 2) || (luLevelNr == 16) ||
			(((luLevelNr == 1) || (luLevelNr == 15)) && (arKidRoom[1] == 4)) ||
			(((luLevelNr == 6) || (luLevelNr == 20)) && (arKidRoom[1] == 27)) ||
			(((luLevelNr == 10) || (luLevelNr == 24)) && (arKidRoom[1] == 22)) ||
			(((luLevelNr == 14) || (luLevelNr == 28)) && (arKidRoom[1] == 1)))
		{
			if (arKidDir[1] == 0) { snprintf (sToWrite, MAX_TOWRITE, "%c", 255); }
				else { snprintf (sToWrite, MAX_TOWRITE, "%c", 0); }
		}
	}
	if (iFd == -1)
		{ lSum+=sToWrite[0]; }
			else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }

/*** PoP1 = 2115; PoP2 = 6243 ***/

	if (iEditPoP != 2)
	{
		switch ((int)luLevelNr)
		{
			case 15: /*** potions level ***/
				if (iFd == -1)
					{ for (iSC = 0; iSC < 3; iSC++) { lSum+=sUnknownIIandIII[iSC]; } }
						else if (WriteCharByChar (iFd, sUnknownIIandIII, 3) != 0)
							{ return (-1); }
				break;
			default:
				if (iFd == -1)
					{ for (iSC = 0; iSC < 4; iSC++) { lSum+=sUnknownIIandIII[iSC]; } }
						else if (WriteCharByChar (iFd, sUnknownIIandIII, 4) != 0)
							{ return (-1); }
				break;
		}
		if (iFd == -1)
			{ for (iSC = 0; iSC < 24; iSC++) { lSum+=sGuardLocations[iSC]; } }
				else if (WriteCharByChar (iFd, sGuardLocations, 24) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 24; iSC++) { lSum+=sGuardDirections[iSC]; } }
				else if (WriteCharByChar (iFd, sGuardDirections, 24) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 48; iSC++) { lSum+=sUnknownIVaandIVb[iSC]; } }
				else if (WriteCharByChar (iFd, sUnknownIVaandIVb, 48) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 24; iSC++) { lSum+=sGuardSkills[iSC]; } }
				else if (WriteCharByChar (iFd, sGuardSkills, 24) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 24; iSC++) { lSum+=sUnknownIVc[iSC]; } }
				else if (WriteCharByChar (iFd, sUnknownIVc, 24) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 24; iSC++) { lSum+=sGuardColors[iSC]; } }
				else if (WriteCharByChar (iFd, sGuardColors, 24) != 0)
					{ return (-1); }
		if (iFd == -1)
			{ for (iSC = 0; iSC < 16; iSC++) { lSum+=sUnknownIVd[iSC]; } }
				else if (WriteCharByChar (iFd, sUnknownIVd, 16) != 0)
					{ return (-1); }
	} else {
		if (iFd == -1)
			{ for (iSC = 0; iSC < 3; iSC++) { lSum+=sUnknownII[iSC]; } }
				else if (WriteCharByChar (iFd, sUnknownII, 3) != 0)
					{ return (-1); }
		snprintf (sToWrite, MAX_TOWRITE, "%c", iEXEGuardTypePoP2);
		if (iFd == -1)
			{ lSum+=sToWrite[0]; }
				else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c", iStaticGuards_Amount[iTemp]);
			if (iFd == -1)
				{ lSum+=sToWrite[0]; }
					else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
			for (iTemp2 = 0; iTemp2 < 5; iTemp2++)
			{
				if (iStaticGuards_16_Type[iTemp][iTemp2] != 2)
				{ /*** not a skeleton ***/
					iAct1 = 0;
					iAct2 = 0;
				} else { /*** a skeleton ***/
					iAct1 = iStaticGuards_18_SkelAct1[iTemp][iTemp2];
					iAct2 = iStaticGuards_19_SkelAct2[iTemp][iTemp2];
				}
				switch (iStaticGuards_16_Type[iTemp][iTemp2])
				{
					case 0: iGuardMod = 77; break; /*** guard ***/
					case 1: iGuardMod = 105; break; /*** sword ***/
					case 2: /*** skeleton ***/
						if (((iAct1 == 0) && (iAct2 == 0)) ||
							((iAct1 == 1) && (iAct2 == 0)) ||
							((iAct1 == 255) && (iAct2 == 0)))
							{ iGuardMod = 112; }
								else { iGuardMod = 119; }
						break;
					case 3: iGuardMod = 2; break; /*** fake prince ***/
					case 5: iGuardMod = 130; break; /*** head, long hair ***/
					case 6: iGuardMod = 130; break; /*** head, short hair ***/
					case 7: iGuardMod = 77; break; /*** birdman ***/
					case 8: iGuardMod = 170; break; /*** snake ***/
					default: iGuardMod = 77; break; /*** As a fallback. ***/
				}
				snprintf (sToWrite, MAX_TOWRITE,
					"%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c%c",
					iStaticGuards_1_Locations[iTemp][iTemp2],
					iStaticGuards_2_Offsets1[iTemp][iTemp2],
					iStaticGuards_3_Offsets2[iTemp][iTemp2],
					iStaticGuards_4_Directions[iTemp][iTemp2],
					iStaticGuards_5_Skills[iTemp][iTemp2],
					iGuardMod,
					iStaticGuards_7_Unknown[iTemp][iTemp2],
					iStaticGuards_8_Unknown[iTemp][iTemp2],
					iStaticGuards_9_Unknown[iTemp][iTemp2],
					iStaticGuards_10_Colors[iTemp][iTemp2],
					iTemp2,
					iStaticGuards_12_Unknown[iTemp][iTemp2],
					iStaticGuards_13_Unknown[iTemp][iTemp2],
					iStaticGuards_14_Unknown[iTemp][iTemp2],
					iStaticGuards_15_Unknown[iTemp][iTemp2],
					iStaticGuards_16_Type[iTemp][iTemp2],
					iStaticGuards_17_Hitpoints[iTemp][iTemp2],
					iAct1,
					iAct2,
					iStaticGuards_20_Unknown[iTemp][iTemp2],
					iStaticGuards_21_Unknown[iTemp][iTemp2],
					iStaticGuards_22_Unknown[iTemp][iTemp2],
					iStaticGuards_23_Unknown[iTemp][iTemp2]);
				if (iFd == -1)
					{ for (iSC = 0; iSC < 23; iSC++) { lSum+=sToWrite[iSC]; } }
						else if (WriteAll (iFd, sToWrite, 23) != 0) { return (-1); }
			}
		}
		snprintf (sToWrite, MAX_TOWRITE, "%c%c%c%c%c%c%c%c%c%c"
			"%c%c%c%c%c%c%c%c", iCheckPoints[0], iCheckPoints[1], iCheckPoints[2],
			iCheckPoints[3], iCheckPoints[4], iCheckPoints[5],
			iCheckPoints[6], iCheckPoints[7], iCheckPoints[8],
			iCheckPoints[9], iCheckPoints[10], iCheckPoints[11],
			iCheckPoints[12], iCheckPoints[13], iCheckPoints[14],
			iCheckPoints[15], iCheckPoints[16], iCheckPoints[17]);
		if (iFd == -1)
			{ for (iSC = 0; iSC < 18; iSC++) { lSum+=sToWrite[iSC]; } }
				else if (WriteAll (iFd, sToWrite, 18) != 0) { return (-1); }
		for (iTemp = 0; iTemp < iRooms; iTemp++)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c", iDynamicGuards_Sets[iTemp]);
			if (iFd == -1)
				{ lSum+=sToWrite[0]; }
					else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
			snprintf (sToWrite, MAX_TOWRITE, "%c", iDynamicGuards_Skill[iTemp]);
			if (iFd == -1)
				{ lSum+=sToWrite[0]; }
					else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
			snprintf (sToWrite, MAX_TOWRITE, "%c", iDynamicGuards_Unknown1[iTemp]);
			if (iFd == -1)
				{ lSum+=sToWrite[0]; }
					else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
			snprintf (sToWrite, MAX_TOWRITE, "%c", iDynamicGuards_Unknown2[iTemp]);
			if (iFd == -1)
				{ lSum+=sToWrite[0]; }
					else if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
			for (iTemp2 = 0; iTemp2 < 3; iTemp2++)
			{
				snprintf (sToWrite, MAX_TOWRITE,
					"%c%c%c%c%c%c%c%c%c%c",
					iTemp2,
					iDynamicGuards_2_MaxTog[iTemp][iTemp2],
					iDynamicGuards_3_Row[iTemp][iTemp2],
					iDynamicGuards_4_Column[iTemp][iTemp2],
					iDynamicGuards_5_LatBefore[iTemp][iTemp2],
					iDynamicGuards_6_LatBetween[iTemp][iTemp2],
					iDynamicGuards_7_CanJump[iTemp][iTemp2],
					iDynamicGuards_8_PrinceRow[iTemp][iTemp2],
					iDynamicGuards_9_Amount[iTemp][iTemp2],
					iDynamicGuards_10_Hitpoints[iTemp][iTemp2]);
				if (iFd == -1)
					{ for (iSC = 0; iSC < 10; iSC++) { lSum+=sToWrite[iSC]; } }
						else if (WriteAll (iFd, sToWrite, 10) != 0) { return (-1); }
			}
		}
		if (iFd == -1)
			{ for (iSC = 0; iSC < 960; iSC++) { lSum+=sMusic[iSC]; } }
				else if (WriteCharByChar (iFd, sMusic, 960) != 0)
					{ return (-1); }
	}

/*** PoP1 = 2302/2303; PoP2 = 12025 ***/

	if (iEditPoP != 2)
	{
		if (iFd == -1)
			{ lSum = lSum + sEndCode[0] + sEndCode[1]; }
				else if (WriteCharByChar (iFd, sEndCode, 2) != 0)
					{ return (-1); }
	}

/*** PoP1 = 2304/2305; PoP2 = 12025 ***/

	/*** Was: 255 - Modulo (lSum, 256, 1) ***/
	/*** Now returns 255 instead of -1. ***/
	return (255 - (lSum % 256));
}
/*****************************************************************************/
void SavePLV (char *sFileName)
/*****************************************************************************/
{
	int iFd;
	int iDirectoryFd;
	int iTemp;
	unsigned int iHex;
	size_t iFileNameLength;
	size_t iSlash;
	mode_t iFileMode;
	struct stat stFile;
	int iError;
	int iStatResult;
	int iTempCreated;
	char *sResolvedFile;
	const char *sTargetFile;
	char sTempFile[PATH_MAX + 32];
	char sDirectory[PATH_MAX + 1];
	char sToWrite[MAX_TOWRITE + 2];
	char sToTemp[MAX_TOWRITE + 2];

	iFd = -1;
	iError = 0;
	iDirectoryFd = -1;
	iTempCreated = 0;
	sResolvedFile = NULL;
	sTargetFile = sFileName;
	sTempFile[0] = '\0';
	iStatResult = lstat (sFileName, &stFile);
	if (iStatResult == 0)
	{
		if (S_ISLNK (stFile.st_mode))
		{
			sResolvedFile = realpath (sFileName, NULL);
			if (sResolvedFile == NULL) { goto save_failed; }
			sTargetFile = sResolvedFile;
		}
	} else if (errno != ENOENT) { goto save_failed; }

	iFileNameLength = strlen (sTargetFile);
	if (iFileNameLength + sizeof (".tmp.XXXXXX") > sizeof (sTempFile))
	{
		errno = ENAMETOOLONG;
		goto save_failed;
	}
	snprintf (sTempFile, sizeof (sTempFile), "%s.tmp.XXXXXX", sTargetFile);
	iFileMode = 0600;
	if (stat (sTargetFile, &stFile) == 0)
	{
		if (S_ISREG (stFile.st_mode))
		{
			if (access (sTargetFile, W_OK) != 0) { goto save_failed; }
			iFileMode = stFile.st_mode & 0777;
		}
	} else if (errno != ENOENT) { goto save_failed; }

	iFd = mkstemp (sTempFile);
	if (iFd == -1) { goto save_failed; }
	iTempCreated = 1;
	if ((fchmod (iFd, iFileMode) != 0) ||
		(WriteCharByChar (iFd, sMagicID, 7) != 0) ||
		(WriteCharByChar (iFd, sPOPVersion, 1) != 0) ||
		(WriteCharByChar (iFd, sPLVVersion, 1) != 0) ||
		(WriteCharByChar (iFd, sLevelNumber, 1) != 0) ||
		(WriteCharByChar (iFd, sNumberOfFields, 4) != 0) ||
		(WriteCharByChar (iFd, sLevelSize, 4) != 0))
		{ goto save_failed; }
	snprintf (sToWrite, MAX_TOWRITE, "%c", ChecksumOrWrite (-1));
	if (WriteAll (iFd, sToWrite, 1) != 0) { goto save_failed; }

	if (ChecksumOrWrite (iFd) == -1) { goto save_failed; }

	iHex = 0;
	snprintf (sToTemp, MAX_TOWRITE, "%08x", WriteUserData (-1, 2));
	for (iTemp = 0; iTemp <= 3; iTemp++)
	{
		snprintf (sToWrite, MAX_TOWRITE, "%c%c", sToTemp[6 - (2 * iTemp)],
			sToTemp[7 - (2 * iTemp)]);
		sscanf (sToWrite, "%x", &iHex);
		snprintf (sToWrite, MAX_TOWRITE, "%c", iHex);
		if (WriteAll (iFd, sToWrite, 1) != 0) { goto save_failed; }
	}

	if (WriteUserData (iFd, 1) == -1) { goto save_failed; }
	if (fsync (iFd) != 0) { goto save_failed; }
	if (close (iFd) != 0)
	{
		iFd = -1;
		goto save_failed;
	}
	iFd = -1;
	if (rename (sTempFile, sTargetFile) != 0) { goto save_failed; }
	iTempCreated = 0;
#if !defined(WIN32) && !defined(_WIN32)
	iSlash = iFileNameLength;
	while (iSlash > 0 && sTargetFile[iSlash - 1] != '/') { iSlash--; }
	if (iSlash == 0)
	{
		strcpy (sDirectory, ".");
	} else if (iSlash == 1)
	{
		strcpy (sDirectory, "/");
	} else
	{
		if (iSlash - 1 >= sizeof (sDirectory)) { goto save_failed; }
		memcpy (sDirectory, sTargetFile, iSlash - 1);
		sDirectory[iSlash - 1] = '\0';
	}
	iDirectoryFd = open (sDirectory, O_RDONLY);
	if (iDirectoryFd == -1) { goto save_failed; }
	if (fsync (iDirectoryFd) != 0)
	{
		iError = errno;
		close (iDirectoryFd);
		iDirectoryFd = -1;
		goto save_failed;
	}
	if (close (iDirectoryFd) != 0)
	{
		iDirectoryFd = -1;
		goto save_failed;
	}
	iDirectoryFd = -1;
#endif
	if (sResolvedFile != NULL)
	{
		free (sResolvedFile);
		sResolvedFile = NULL;
	}

	goto save_succeeded;

save_failed:
	if (iError == 0) { iError = errno; }
	if (iFd != -1) { close (iFd); }
	if (iDirectoryFd != -1) { close (iDirectoryFd); }
	if (iTempCreated != 0) { unlink (sTempFile); }
	if (sResolvedFile != NULL) { free (sResolvedFile); }
	printf ("[FAILED] Could not save level file: %s!\n", strerror (iError));
	exit (EXIT_ERROR);

save_succeeded:

	if (iEditPoP != 2)
	{
		if (system (PR_EXECUTABLE " -i -f --resource=" PR_RESOURCES
			" " LEVELS_DAT " > " DEVNULL) == -1)
		{
			printf ("[FAILED] Could not import the PoP1 levels: %s!\n",
				strerror (errno)); exit (EXIT_ERROR);
		}
	} else {
		if (system (PR_EXECUTABLE " -ilevels2 -f --resource=" PR_POP2
			" " PRINCE_DAT " > " DEVNULL) == -1)
		{
			printf ("[FAILED] Could not import the PoP2 levels: %s!\n",
				strerror (errno)); exit (EXIT_ERROR);
		}
	}

	PlaySound ("wav/save.wav");

	iChanged = 0;
}
/*****************************************************************************/
int WriteUserData (int iFd, int iType)
/*****************************************************************************/
{
	int iTemp;
	char sToWrite[MAX_TOWRITE + 2];
	char sDateTime[MAX_DATETIME + 2];
	int iChars;

	iChars = 0;
	for (iTemp = 1; iTemp <= iInformationNr; iTemp++)
	{
		snprintf (sToWrite, MAX_TOWRITE, "%s", sInformation[iTemp][0]);
		if (iType == 1)
		{
			if (WriteAll (iFd, sToWrite, strlen (sToWrite)) != 0)
				{ return (-1); }
		} else { iChars += strlen (sToWrite); }
		snprintf (sToWrite, MAX_TOWRITE, "%c", 0x00);
		if (iType == 1)
		{
			if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
		} else { iChars += 1; }
		if (strcmp (sInformation[iTemp][0], "Editor Name") == 0)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%s", EDITOR_NAME);
		}
		else if (strcmp (sInformation[iTemp][0], "Level Author") == 0)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%s", sAuthor);
		}
		else if (strcmp (sInformation[iTemp][0], "Editor Version") == 0)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%s", EDITOR_VERSION);
		}
		else if (strcmp (sInformation[iTemp][0], "Time Last Modified") == 0)
		{
			DateTime (sDateTime);
			snprintf (sToWrite, MAX_TOWRITE, "%s", sDateTime);
		}
		else
		{
			snprintf (sToWrite, MAX_TOWRITE, "%s", sInformation[iTemp][1]);
		}
		if (iType == 1)
		{
			if (WriteAll (iFd, sToWrite, strlen (sToWrite)) != 0)
				{ return (-1); }
		} else { iChars += strlen (sToWrite); }
		snprintf (sToWrite, MAX_TOWRITE, "%c", 0x00);
		if (iType == 1)
		{
			if (WriteAll (iFd, sToWrite, 1) != 0) { return (-1); }
		} else { iChars += 1; }
	}

	return (iChars);
}
/*****************************************************************************/
int WriteCharByChar (int iFd, unsigned char *sString, int iLength)
/*****************************************************************************/
{
	if (iLength < 0) { return (-1); }
	return (WriteAll (iFd, sString, (size_t)iLength));
}
/*****************************************************************************/
int AddCharByChar (unsigned char *sTo, int iToSize,
	unsigned char *sString, int iLength)
/*****************************************************************************/
{
	int iLoop;

	for (iLoop = 0; iLoop < iLength; iLoop++)
	{
		sTo[iToSize + iLoop] = sString[iLoop];
	}
	sTo[iToSize + iLoop + 1] = '\0';

	return (iLength);
}
/*****************************************************************************/
void ShowUsage (void)
/*****************************************************************************/
{
	printf ("%s %s\n%s\n\n", EDITOR_NAME, EDITOR_VERSION, COPYRIGHT);
	printf ("Usage:\n");
	printf ("  %s [OPTIONS]\n\nOptions:\n", EDITOR_NAME);
	printf ("  -h, -?,    --help           display this help and exit\n");
	printf ("  -v,        --version        output version information and"
		" exit\n");
	printf ("  -x,        --xml            export PoP1 for DOS levels as XML and"
		" exit\n");
	printf ("  -y,        --import         import PoP1 for DOS levels as XML\n");
	printf ("  -d,        --debug          also show levels on the console\n");
	printf ("  -n,        --noaudio        mute editor and game audio\n");
	printf ("  -q,        --quiteloud      chompers in-editor make noise\n");
	printf ("  -i,        --improved       use \"improved\" as the cheat"
		" code\n");
	printf ("                              (default: \"megahit\"/autodetect)\n");
	printf ("  -m,        --makinit        \"makinit\" instead of"
		" \"yippeeyahoo\"\n");
	printf ("  -c='CODE', --cheat='CODE'   use CODE as the cheat code\n");
	printf ("  -a='NAME', --author='NAME'  use NAME as the author when"
		" saving\n");
	printf ("  -z,        --zoom           double the interface size\n");
	printf ("  -f,        --fullscreen     start in fullscreen mode\n");
	printf ("  -l=NR,     --level=NR       start in level NR\n");
	printf ("  -1,        --pop1           edit PoP1 for DOS levels\n");
	printf ("  -2,        --pop2           edit PoP2 for DOS levels\n");
	printf ("  -3,        --snes1          edit PoP1 for SNES levels\n");
	printf ("  -s,        --static         do not display animations\n");
	printf ("  -k,        --keyboard       do not use a game controller\n");
	printf ("  -e=TYPE    --exe=TYPE       specify executable type\n");
	printf ("                              (default: autodetect)\n");
	printf ("  -t=ENV     --test=ENV       test PoP1 for SNES tile images"
		" availability\n\n");
	printf ("Types:\n");
	printf ("  p0, u0, p3, u3, p4, u4      (PoP1 for DOS)\n");
	printf ("  F0, F1, IR, D0, D1          (PoP2 for DOS)\n");
	printf ("  JP, US, EU                  (PoP1 for SNES)\n\n");
	printf ("Envs:\n");
	printf ("  b, f, g, h, i, j, l, m, s, u\n\n");
	exit (EXIT_NORMAL);
}
/*****************************************************************************/
void PrIfDe (char *sString)
/*****************************************************************************/
{
	if (iDebug == 1) { printf ("%s", sString); }
}
/*****************************************************************************/
void MixAudio (void *unused, Uint8 *stream, int iLen)
/*****************************************************************************/
{
	int iTemp;
	int iAmount;

	if (unused != NULL) { } /*** To prevent warnings. ***/

	SDL_memset (stream, 0, iLen); /*** SDL2 ***/
	for (iTemp = 0; iTemp < NUM_SOUNDS; iTemp++)
	{
		iAmount = (sounds[iTemp].dlen-sounds[iTemp].dpos);
		if (iAmount > iLen)
		{
			iAmount = iLen;
		}
		SDL_MixAudio (stream, &sounds[iTemp].data[sounds[iTemp].dpos], iAmount,
			SDL_MIX_MAXVOLUME);
		sounds[iTemp].dpos += iAmount;
	}
}
/*****************************************************************************/
void PlaySound (char *sFile)
/*****************************************************************************/
{
	int iIndex;
	SDL_AudioSpec wave;
	Uint8 *data;
	Uint32 dlen;
	SDL_AudioCVT cvt;

	if (iNoAudio == 1) { return; }
	for (iIndex = 0; iIndex < NUM_SOUNDS; iIndex++)
	{
		if (sounds[iIndex].dpos == sounds[iIndex].dlen)
		{
			break;
		}
	}
	if (iIndex == NUM_SOUNDS) { return; }

	if (SDL_LoadWAV (sFile, &wave, &data, &dlen) == NULL)
	{
		printf ("[FAILED] Could not load %s: %s!\n", sFile, SDL_GetError());
		exit (EXIT_ERROR);
	}
	SDL_BuildAudioCVT (&cvt, wave.format, wave.channels, wave.freq, AUDIO_S16, 2,
		44100);
	/*** The "+ 1" is a workaround for SDL bug #2274. ***/
	cvt.buf = (Uint8 *)malloc (dlen * (cvt.len_mult + 1));
	memcpy (cvt.buf, data, dlen);
	cvt.len = dlen;
	SDL_ConvertAudio (&cvt);
	SDL_FreeWAV (data);

	if (sounds[iIndex].data)
	{
		free (sounds[iIndex].data);
	}
	SDL_LockAudio();
	sounds[iIndex].data = cvt.buf;
	sounds[iIndex].dlen = cvt.len_cvt;
	sounds[iIndex].dpos = 0;
	SDL_UnlockAudio();
}
/*****************************************************************************/
int BrokenRoomLinks (int iPrint)
/*****************************************************************************/
{
	int iBroken;
	int iTemp;

	for (iTemp = 1; iTemp <= iRooms; iTemp++)
	{
		iDone[iTemp] = 0;
		iRoomConnectionsBroken[iTemp][1] = 0;
		iRoomConnectionsBroken[iTemp][2] = 0;
		iRoomConnectionsBroken[iTemp][3] = 0;
		iRoomConnectionsBroken[iTemp][4] = 0;
	}
	CheckSides (arKidRoom[1], 0, 0);
	iBroken = 0;

	for (iTemp = 1; iTemp <= iRooms; iTemp++)
	{
		/*** If the room is in use... ***/
		if (iDone[iTemp] == 1)
		{
			/*** check left ***/
			if ((iRoomConnections[iTemp][1] != 0) && /*** DOS ***/
				(iRoomConnections[iTemp][1] != 254) && /*** SNES ***/
				(iRoomConnections[iTemp][1] != 255)) /*** SNES ***/
			{
				if ((iRoomConnections[iTemp][1] == iTemp) ||
					(iRoomConnections[iRoomConnections[iTemp][1]][2] != iTemp))
				{
					iRoomConnectionsBroken[iTemp][1] = 1;
					iBroken = 1;
					if ((iDebug == 1) && (iPrint == 1))
					{
						printf ("[ INFO ] The left of room %i has a broken link.\n",
							iTemp);
					}
				}
			}
			/*** check right ***/
			if ((iRoomConnections[iTemp][2] != 0) && /*** DOS ***/
				(iRoomConnections[iTemp][2] != 254) && /*** SNES ***/
				(iRoomConnections[iTemp][2] != 255)) /*** SNES ***/
			{
				if ((iRoomConnections[iTemp][2] == iTemp) ||
					(iRoomConnections[iRoomConnections[iTemp][2]][1] != iTemp))
				{
					iRoomConnectionsBroken[iTemp][2] = 1;
					iBroken = 1;
					if ((iDebug == 1) && (iPrint == 1))
					{
						printf ("[ INFO ] The right of room %i has a broken link.\n",
							iTemp);
					}
				}
			}
			/*** check up ***/
			if ((iRoomConnections[iTemp][3] != 0) && /*** DOS ***/
				(iRoomConnections[iTemp][3] != 254) && /*** SNES ***/
				(iRoomConnections[iTemp][3] != 255)) /*** SNES ***/
			{
				if ((iRoomConnections[iTemp][3] == iTemp) ||
					(iRoomConnections[iRoomConnections[iTemp][3]][4] != iTemp))
				{
					iRoomConnectionsBroken[iTemp][3] = 1;
					iBroken = 1;
					if ((iDebug == 1) && (iPrint == 1))
					{
						printf ("[ INFO ] The top of room %i has a broken link.\n",
							iTemp);
					}
				}
			}
			/*** check down ***/
			if ((iRoomConnections[iTemp][4] != 0) && /*** DOS ***/
				(iRoomConnections[iTemp][4] != 254) && /*** SNES ***/
				(iRoomConnections[iTemp][4] != 255)) /*** SNES ***/
			{
				if ((iRoomConnections[iTemp][4] == iTemp) ||
					(iRoomConnections[iRoomConnections[iTemp][4]][3] != iTemp))
				{
					iRoomConnectionsBroken[iTemp][4] = 1;
					iBroken = 1;
					if ((iDebug == 1) && (iPrint == 1))
					{
						printf ("[ INFO ] The bottom of room %i has a broken link.\n",
							iTemp);
					}
				}
			}
		}
	}

	if (iBroken == 1) { MapHide(); }

	return (iBroken);
}
/*****************************************************************************/
int BrokenRoomChange (int iRoom, int iSide)
/*****************************************************************************/
{
	char sOnAdj[MAX_ADJ + 2];

	if (iRoom < 10)
		{ snprintf (sOnAdj, MAX_ADJ, "20%i%i", iRoom, iSide); }
			else { snprintf (sOnAdj, MAX_ADJ, "2%i%i", iRoom, iSide); }

	return (atoi (sOnAdj));
}
/*****************************************************************************/
int MouseSelectAdj (void)
/*****************************************************************************/
{
	int iOnAdj;
	int iRoom;
	int iAdjBaseX;
	int iAdjBaseY;

	iOnAdj = 0;
	for (iRoom = 1; iRoom <= iRooms; iRoom++)
	{
		switch (iRoom)
		{
			case 1: iAdjBaseX = ADJ_BASE_X + (63 * 0);
				iAdjBaseY = ADJ_BASE_Y + (63 * 0); break;
			case 2: iAdjBaseX = ADJ_BASE_X + (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 0); break;
			case 3: iAdjBaseX = ADJ_BASE_X + (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 0); break;
			case 4: iAdjBaseX = ADJ_BASE_X + (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 0); break;
			case 5: iAdjBaseX = ADJ_BASE_X + (63 * 0);
				iAdjBaseY = ADJ_BASE_Y + (63 * 1); break;
			case 6: iAdjBaseX = ADJ_BASE_X + (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 1); break;
			case 7: iAdjBaseX = ADJ_BASE_X + (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 1); break;
			case 8: iAdjBaseX = ADJ_BASE_X + (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 1); break;
			case 9: iAdjBaseX = ADJ_BASE_X + (63 * 0);
				iAdjBaseY = ADJ_BASE_Y + (63 * 2); break;
			case 10: iAdjBaseX = ADJ_BASE_X + (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 2); break;
			case 11: iAdjBaseX = ADJ_BASE_X + (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 2); break;
			case 12: iAdjBaseX = ADJ_BASE_X + (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 2); break;
			case 13: iAdjBaseX = ADJ_BASE_X + (63 * 0);
				iAdjBaseY = ADJ_BASE_Y + (63 * 3); break;
			case 14: iAdjBaseX = ADJ_BASE_X + (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 3); break;
			case 15: iAdjBaseX = ADJ_BASE_X + (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 3); break;
			case 16: iAdjBaseX = ADJ_BASE_X + (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 3); break;
			case 17: iAdjBaseX = ADJ_BASE_X + (63 * 0);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 18: iAdjBaseX = ADJ_BASE_X + (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 19: iAdjBaseX = ADJ_BASE_X + (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 20: iAdjBaseX = ADJ_BASE_X + (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 21: iAdjBaseX = ADJ_BASE_X + (63 * 0);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 22: iAdjBaseX = ADJ_BASE_X + (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 23: iAdjBaseX = ADJ_BASE_X + (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 24: iAdjBaseX = ADJ_BASE_X + (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 25: iAdjBaseX = ADJ_BASE_X - (63 * 4);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 26: iAdjBaseX = ADJ_BASE_X - (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 27: iAdjBaseX = ADJ_BASE_X - (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 28: iAdjBaseX = ADJ_BASE_X - (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 4); break;
			case 29: iAdjBaseX = ADJ_BASE_X - (63 * 4);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 30: iAdjBaseX = ADJ_BASE_X - (63 * 3);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 31: iAdjBaseX = ADJ_BASE_X - (63 * 2);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			case 32: iAdjBaseX = ADJ_BASE_X - (63 * 1);
				iAdjBaseY = ADJ_BASE_Y + (63 * 5); break;
			default:
				printf ("[FAILED] iRoom is not in the 1-32 range!\n");
				exit (EXIT_ERROR);
		}
		if (InArea (iAdjBaseX + 1, iAdjBaseY + 16,
			iAdjBaseX + 15, iAdjBaseY + 30) == 1)
		{
			iChangingBrokenRoom = iRoom;
			iChangingBrokenSide = 1; /*** left ***/
			iOnAdj = 1;
		}
		if (InArea (iAdjBaseX + 31, iAdjBaseY + 16,
			iAdjBaseX + 45, iAdjBaseY + 30) == 1)
		{
			iChangingBrokenRoom = iRoom;
			iChangingBrokenSide = 2; /*** right ***/
			iOnAdj = 1;
		}
		if (InArea (iAdjBaseX + 16, iAdjBaseY + 1,
			iAdjBaseX + 30, iAdjBaseY + 14) == 1)
		{
			iChangingBrokenRoom = iRoom;
			iChangingBrokenSide = 3; /*** up ***/
			iOnAdj = 1;
		}
		if (InArea (iAdjBaseX + 16, iAdjBaseY + 31,
			iAdjBaseX + 30, iAdjBaseY + 45) == 1)
		{
			iChangingBrokenRoom = iRoom;
			iChangingBrokenSide = 4; /*** down ***/
			iOnAdj = 1;
		}
	}

	return (iOnAdj);
}
/*****************************************************************************/
void CustomRenderCopy (SDL_Texture* src, char *srcn, SDL_Rect* srcrect,
	SDL_Renderer* dst, SDL_Rect *dstrect)
/*****************************************************************************/
{
	SDL_Rect stuff;
	int iW, iH;

	if (GetTextureDimensions (src, &iW, &iH) == 0) { return; }
	if (strcmp (srcn, "spriteflamed1") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamed2") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamed3") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamed4") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamep1") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamep2") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamep3") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spriteflamep4") == 0) { iW = iW / 9; }
	if (strcmp (srcn, "spritechomperd") == 0) { iW = iW / 5; }
	if (strcmp (srcn, "spritechomperdsel") == 0) { iW = iW / 5; }
	if (strcmp (srcn, "spritechomperp") == 0) { iW = iW / 5; }
	if (strcmp (srcn, "spritechomperpsel") == 0) { iW = iW / 5; }
	if (strcmp (srcn, "spriteswordd") == 0) { iW = iW / 2; }
	if (strcmp (srcn, "spritesworddsel") == 0) { iW = iW / 2; }
	if (strcmp (srcn, "spriteswordp") == 0) { iW = iW / 2; }
	if (strcmp (srcn, "spriteswordpsel") == 0) { iW = iW / 2; }
	if (strcmp (srcn, "spriteflamec1") == 0) { iW = iW / 8; }
	if (strcmp (srcn, "spriteflamec2") == 0) { iW = iW / 8; }
	if (strcmp (srcn, "spriteflamet1") == 0) { iW = iW / 4; }
	if (strcmp (srcn, "spriteflamet2") == 0) { iW = iW / 4; }
	if (strcmp (srcn, "imghourglasssprite") == 0) { iW = iW / 7; }
	if (strcmp (srcn, "imgsandsprite") == 0) { iW = iW / 3; }
	if (strcmp (srcn, "imgstatusbarsprite") == 0) { iW = iW / 18; }
	if ((strcmp (srcn, "imggs[1]") == 0) ||
		(strcmp (srcn, "imggs[2]") == 0)) { iW = iW / 8; }
	if (strcmp (srcn, "imgtooltip") == 0) { iH = iTooltipHeight; }

	/*** backgrounds ***/
	if (strncmp (srcn, "ruinsb", 6) == 0) { iW = 64; iH = 126; }
	if (strncmp (srcn, "templeb", 7) == 0) { iW = 64; iH = 126; }

	if (strcmp (srcn, "map message") == 0)
	{
		stuff.x = dstrect->x;
		stuff.y = dstrect->y;
	} else {
		stuff.x = dstrect->x * iScale;
		stuff.y = dstrect->y * iScale;
	}
	dstrect->w = iW;
	dstrect->h = iH;
	if (srcrect != NULL) /*** image ***/
	{
		stuff.w = dstrect->w * iScale;
		stuff.h = dstrect->h * iScale;
	} else { /*** font ***/
		stuff.w = dstrect->w;
		stuff.h = dstrect->h;
	}
	if (SDL_RenderCopy (dst, src, srcrect, &stuff) != 0)
	{
		printf ("[ WARN ] SDL_RenderCopy (%s): %s\n", srcn, SDL_GetError());
	}
}
/*****************************************************************************/
void LoadFonts (void)
/*****************************************************************************/
{
	font1 = TTF_OpenFont ("ttf/Bitstream-Vera-Sans-Bold.ttf",
		FONT_SIZE_15 * iScale);
	font2 = TTF_OpenFont ("ttf/Bitstream-Vera-Sans-Bold.ttf",
		FONT_SIZE_11 * iScale);
	font3 = TTF_OpenFont ("ttf/Bitstream-Vera-Sans-Bold.ttf",
		FONT_SIZE_20 * iScale);
	font4 = TTF_OpenFont ("ttf/Bitstream-Vera-Sans-Bold.ttf",
		FONT_SIZE_11); /*** No iScale. ***/
	font5 = TTF_OpenFont ("ttf/Terminus-Bold.ttf", 14 * iScale);
	if ((font1 == NULL) || (font2 == NULL) || (font3 == NULL) ||
		(font4 == NULL) || (font5 == NULL))
	{
		printf ("[FAILED] TTF_OpenFont() failed!\n");
		exit (EXIT_ERROR);
	}
}
/*****************************************************************************/
void CustomTile (int iThing, int iModifier[], char *sRetString)
/*****************************************************************************/
{
	/*** This function is not used for SNES. ***/

	int iTemp;
	char cRandom;
	char cMod;

	iTemp = iThing;
	cRandom = '0';
	if (iTemp >= 192) { iTemp-=192; cRandom = '3'; }
	if (iTemp >= 128) { iTemp-=128; cRandom = '2'; }
	if (iTemp >= 64) { iTemp-=64; cRandom = '1'; }
	if (iTemp >= 32) { iTemp-=32; cMod = 'Y'; }
		else { cMod = 'N'; }
	snprintf (sRetString, MAX_CUSTOM, "%c%c%i/%i",
		cRandom, cMod, iTemp, iModifier[0]);

	if (iEditPoP == 2)
	{
		if ((iThing == 27) && (iModifier[0] == 0) && (cCurType == 'c'))
			{ snprintf (sRetString, MAX_CUSTOM, "%s", "(grate)"); }
		if ((iThing == 43) && (iModifier[0] == 0) && (cCurType == 't'))
			{ snprintf (sRetString, MAX_CUSTOM, "%s", "(flame l)"); }
		if ((iThing == 5) && (iModifier[0] == 183) && (cCurType == 't'))
			{ snprintf (sRetString, MAX_CUSTOM, "%s", "(flame r)"); }
	}
}
/*****************************************************************************/
void ShowCurrentCustom (SDL_Renderer *screen)
/*****************************************************************************/
{
	int iTemp;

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

	if ((cCurType == 'r') || (cCurType == 't'))
	{
		ShowBackground ((int[]){iChangeMod[1], iChangeMod[2],
			iChangeMod[3], iChangeMod[4]}, 100);
	}
	if (iEditPoP == 3)
	{
		ShowBackground ((int[]){0, 0, iBackA[iCurRoom][iSelected - 1], 0}, 100);
	}

	/*** iLocation 91 is the current custom. ***/
	if (iEditPoP != 3)
	{
		ShowImage (iTemp, (int[]){iChangeMod[1], iChangeMod[2],
			iChangeMod[3], iChangeMod[4]}, screen, 91, 0, 0, iTileW, iTileH);
	} else {
		ShowImage (999, (int[]){iChangeMod[1], iChangeMod[2],
			iChangeMod[3], iChangeMod[4]}, screen, 91, 0, 0, iTileW, iTileH);
	}
}
/*****************************************************************************/
void CreateBAK (void)
/*****************************************************************************/
{
	FILE *fDAT;
	FILE *fBAK;
	int iData;

	switch (iEditPoP)
	{
		case 1: fDAT = fopen (LEVELS_DAT, "rb"); break;
		case 2: fDAT = fopen (PRINCE_DAT, "rb"); break;
		case 3: fDAT = fopen (sSNESFile, "rb"); break;
		default:
			printf ("[FAILED] Impossible iEditPoP value: %i!\n", iEditPoP);
			exit (EXIT_ERROR); break;
	}
	if (fDAT == NULL)
		{ printf ("[FAILED] Could not open %s: %s!\n",
			LEVELS_DAT, strerror (errno)); }

	switch (iEditPoP)
	{
		case 1: fBAK = fopen (LEVELS_BAK, "wb"); break;
		case 2: fBAK = fopen (PRINCE_BAK, "wb"); break;
		case 3: fBAK = fopen (SNES_BAK, "wb"); break;
		default:
			printf ("[FAILED] Impossible iEditPoP value: %i!\n", iEditPoP);
			exit (EXIT_ERROR); break;
	}
	if (fBAK == NULL)
		{ printf ("[FAILED] Could not open %s: %s!\n",
			LEVELS_BAK, strerror (errno)); }

	while (1)
	{
		iData = fgetc (fDAT);
		if (iData == EOF) { break; }
			else { putc (iData, fBAK); }
	}

	fclose (fDAT);
	fclose (fBAK);
}
/*****************************************************************************/
void Help (void)
/*****************************************************************************/
{
	SDL_Event event;
	int iHelp;

	iHelp = 1;

	PlaySound ("wav/popup.wav");
	ShowHelp();
	while (iHelp == 1)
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
							iHelp = 0; break;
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
							iHelp = 0;
						default: break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if ((InArea (66, 38, 66 + 560, 38 + 23) == 1) ||
						(InArea (31, 108, 661, 131) == 1) ||
						(InArea (45, 178, 647, 201) == 1) ||
						(InArea (38, 248, 654, 271) == 1) ||
						(InArea (31, 318, 661, 341) == 1))
					{
						SDL_SetCursor (curHand);
					} else {
						SDL_SetCursor (curArrow);
					}
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** OK ***/
						{
							if (iHelpOK != 1) { iHelpOK = 1; }
							ShowHelp();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iHelpOK = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						if (InArea (590, 405, 674, 436) == 1)
							{ iHelp = 0; }
						if (InArea (66, 38, 66 + 560, 38 + 23) == 1)
							{ OpenURL ("https://apoplexy.github.io/apoplexysite/"); }
						if (InArea (31, 108, 661, 131) == 1)
							{ OpenURL ("https://forum.princed.org/viewforum.php?f=112"); }
						if (InArea (45, 178, 647, 201) == 1)
							{ OpenURL ("https://www.youtube.com/watch?v=dtZiAb180ds"); }
						if (InArea (38, 248, 654, 271) == 1)
							{ OpenURL ("https://forum.princed.org/viewforum.php?f=73"); }
						if (InArea (31, 318, 661, 341) == 1)
							{ OpenURL ("https://forum.princed.org/viewforum.php?f=116"); }
					}
					ShowHelp(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowHelp(); break;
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
void ShowHelp (void)
/*****************************************************************************/
{
	/*** help ***/
	ShowImage (-9, (int[]){10, 0, 0, 0}, ascreen, 31, 0, 0, 692, 455);
	switch (iHelpOK)
	{
		case 0:
			/*** OK off ***/
			ShowImage (-9, (int[]){3, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
		case 1:
			/*** OK on ***/
			ShowImage (-9, (int[]){4, 0, 0, 0}, ascreen, 43, 0, 0, 85, 32); break;
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
unsigned long BytesAsLU (unsigned char *sData, int iBytes)
/*****************************************************************************/
{
	unsigned long luReturn;
	char sString[MAX_DATA + 2];
	char sTemp[MAX_DATA + 2];
	int iTemp;

	snprintf (sString, MAX_DATA, "%s", "");
	for (iTemp = iBytes - 1; iTemp >= 0; iTemp--)
	{
		snprintf (sTemp, MAX_DATA, "%s%02x", sString, sData[iTemp]);
		snprintf (sString, MAX_DATA, "%s", sTemp);
	}
	luReturn = strtoul (sString, NULL, 16);

	return (luReturn);
}
