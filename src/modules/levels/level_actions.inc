/* Level operations and serialization. */
/*****************************************************************************/
void LoadLevel (int iLevel)
/*****************************************************************************/
{
	char sLevelName[MAX_LEVELNAME + 2];

	if (iEditPoP == 1)
	{
		/*** Set cCurType and iCurGuard. ***/
		if ((strcmp (sEXEType, "missing") != 0) &&
			(strcmp (sEXEType, "unknown") != 0))
		{
			EXELoad_F2_1();
			switch (iEXEEnv[iLevel])
			{
				case 0: cCurType = 'd'; break;
				case 1: cCurType = 'p'; break;
			}
			iCurGuard = iEXEGRes[iLevel];
		} else {
			switch (arDefaultEnv[iLevel])
			{
				case 0: cCurType = 'd'; break;
				case 1: cCurType = 'p'; break;
			}
			iCurGuard = arDefaultGRes[iLevel];
		}

		switch (iLevel)
		{
			case 1:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level1.plv"); }
					else { LoadXML (XML_DIR "level1.xml"); } break;
			case 2:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level2.plv"); }
					else { LoadXML (XML_DIR "level2.xml"); } break;
			case 3:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level3.plv"); }
					else { LoadXML (XML_DIR "level3.xml"); } break;
			case 4:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level4.plv"); }
					else { LoadXML (XML_DIR "level4.xml"); } break;
			case 5:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level5.plv"); }
					else { LoadXML (XML_DIR "level5.xml"); } break;
			case 6:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level6.plv"); }
					else { LoadXML (XML_DIR "level6.xml"); } break;
			case 7:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level7.plv"); }
					else { LoadXML (XML_DIR "level7.xml"); } break;
			case 8:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level8.plv"); }
					else { LoadXML (XML_DIR "level8.xml"); } break;
			case 9:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level9.plv"); }
					else { LoadXML (XML_DIR "level9.xml"); } break;
			case 10:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level10.plv"); }
					else { LoadXML (XML_DIR "level10.xml"); } break;
			case 11:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level11.plv"); }
					else { LoadXML (XML_DIR "level11.xml"); } break;
			case 12:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level12a.plv"); }
					else { LoadXML (XML_DIR "level12a.xml"); } break;
			case 13:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "level12b.plv"); }
					else { LoadXML (XML_DIR "level12b.xml"); } break;
			case 14:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "princess.plv"); }
					else { LoadXML (XML_DIR "princess.xml"); } break;
			case 15:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "potions.plv"); }
					else { LoadXML (XML_DIR "potions.xml"); } break;
			case 0:
				if (iLoadXML == 0) { LoadPLV (IN_DIR "demo.plv"); }
					else { LoadXML (XML_DIR "demo.xml"); } break;
		}
	} else if (iEditPoP == 2) {
		switch (iLevel)
		{
			case 1: LoadPLV (IN_DIR_POP2 "____02000.plv"); break;
			case 2: LoadPLV (IN_DIR_POP2 "____02001.plv"); break;
			case 3: LoadPLV (IN_DIR_POP2 "____02002.plv"); break;
			case 4: LoadPLV (IN_DIR_POP2 "____02003.plv"); break;
			case 5: LoadPLV (IN_DIR_POP2 "____02004.plv"); break;
			case 6: LoadPLV (IN_DIR_POP2 "____02005.plv"); break;
			case 7: LoadPLV (IN_DIR_POP2 "____02006.plv"); break;
			case 8: LoadPLV (IN_DIR_POP2 "____02007.plv"); break;
			case 9: LoadPLV (IN_DIR_POP2 "____02008.plv"); break;
			case 10: LoadPLV (IN_DIR_POP2 "____02009.plv"); break;
			case 11: LoadPLV (IN_DIR_POP2 "____02010.plv"); break;
			case 12: LoadPLV (IN_DIR_POP2 "____02011.plv"); break;
			case 13: LoadPLV (IN_DIR_POP2 "____02012.plv"); break;
			case 14: LoadPLV (IN_DIR_POP2 "____02013.plv"); break;
			case 15: LoadPLV (IN_DIR_POP2 "____02020.plv"); break;
			case 16: LoadPLV (IN_DIR_POP2 "____02021.plv"); break;
			case 17: LoadPLV (IN_DIR_POP2 "____02022.plv"); break;
			case 18: LoadPLV (IN_DIR_POP2 "____02023.plv"); break;
			case 19: LoadPLV (IN_DIR_POP2 "____02024.plv"); break;
			case 20: LoadPLV (IN_DIR_POP2 "____02025.plv"); break;
			case 21: LoadPLV (IN_DIR_POP2 "____02026.plv"); break;
			case 22: LoadPLV (IN_DIR_POP2 "____02027.plv"); break;
			case 23: LoadPLV (IN_DIR_POP2 "____02028.plv"); break;
			case 24: LoadPLV (IN_DIR_POP2 "____02029.plv"); break;
			case 25: LoadPLV (IN_DIR_POP2 "____02030.plv"); break;
			case 26: LoadPLV (IN_DIR_POP2 "____02031.plv"); break;
			case 27: LoadPLV (IN_DIR_POP2 "____02032.plv"); break;
			case 28: LoadPLV (IN_DIR_POP2 "____02033.plv"); break;
		}
		iEXEEnvPoP2 = sLevelTypeC[0];
		iEXEGuardTypePoP2 = sLevelGuardTypeC[0];
		switch (iEXEEnvPoP2)
		{
			case 0x01: cCurType = 'o'; break;
			case 0x02: cCurType = 't'; break;
			case 0x03: cCurType = 'c'; break;
			case 0x04: cCurType = 'r'; break;
			case 0x05: cCurType = 'o'; break;
			case 0x06: cCurType = 'o'; break;
		}
	} else {
		/*** Set cCurType. ***/
		EXELoad_F2_3();
		EnvNrAsName (iEXEEnvL[iLevel], sLevelName);
		cCurType = sLevelName[0];

		iCurGuard = -1; /*** Guard types are not based on level-wide settings. ***/
		LoadSMC (iLevel);
	}

	if ((iEditPoP == 2) && (cCurType == 'o'))
	{
		iOnTile = 17;
	} else {
		iOnTile = 1;
	}
	iOnTileNative = 1;

	/*** Back to a centered map. ***/
	iXPosMapMoveOffset = 0;
	iYPosMapMoveOffset = 0;
}
/*****************************************************************************/
void GetOptionValue (char *sArgv, char *sValue)
/*****************************************************************************/
{
	int iTemp;
	char sTemp[MAX_OPTION + 2];

	iTemp = strlen (sArgv) - 1;
	snprintf (sValue, MAX_OPTION, "%s", "");
	while (sArgv[iTemp] != '=')
	{
		snprintf (sTemp, MAX_OPTION, "%c%s", sArgv[iTemp], sValue);
		snprintf (sValue, MAX_OPTION, "%s", sTemp);
		iTemp--;
	}
}
/*****************************************************************************/
void FlipRoom (int iRoom, int iAxis)
/*****************************************************************************/
{
	int iThingTempA[30 + 2];
	int iBlockTempA[30 + 2][4 + 2];
	int iModifierTempA[30 + 2][4 + 2];
	int iBackTempA[30 + 2];
	int iTemp;
	int iTileUse;
	int iKidPC;
	int iGuardPC;
	int iDynamic, iStatic;
	int iTempCoor;
	unsigned char sMusicTemp[30 + 2];

	/*** Storing data for later usage. ***/
	for (iTemp = 0; iTemp <= 29; iTemp++)
	{
		if (iEditPoP != 3)
		{
			iThingTempA[iTemp] = iThingA[iRoom][iTemp];
			iModifierTempA[iTemp][1] = iModifierA[iRoom][iTemp][1];
			iModifierTempA[iTemp][2] = iModifierA[iRoom][iTemp][2];
			iModifierTempA[iTemp][3] = iModifierA[iRoom][iTemp][3];
			iModifierTempA[iTemp][4] = iModifierA[iRoom][iTemp][4];
		} else {
			iBlockTempA[iTemp][1] = iBlock1A[iRoom][iTemp];
			iBlockTempA[iTemp][2] = iBlock2A[iRoom][iTemp];
			iBlockTempA[iTemp][3] = iBlock3A[iRoom][iTemp];
			iBlockTempA[iTemp][4] = iBlock4A[iRoom][iTemp];
			iModifierTempA[iTemp][1] = iModifierA[iRoom][iTemp][1];
			/*** PoP1 for SNES does not use modifiers 2, 3 and 4. ***/
			iBackTempA[iTemp] = iBackA[iRoom][iTemp];
		}
		if (iEditPoP == 2)
		{
			sMusicTemp[iTemp] = sMusic[((iRoom - 1) * 30) + iTemp];
		}
	}

	if (iAxis == 1) /*** horizontal ***/
	{
		/*** tiles ***/
		for (iTemp = 0; iTemp <= 29; iTemp++)
		{
			iTileUse = 0; /*** To prevent warnings. ***/
			if ((iTemp >= 0) && (iTemp <= 9)) { iTileUse = 9 - iTemp; }
			if ((iTemp >= 10) && (iTemp <= 19)) { iTileUse = 29 - iTemp; }
			if ((iTemp >= 20) && (iTemp <= 29)) { iTileUse = 49 - iTemp; }
			if (iEditPoP != 3)
			{
				iThingA[iRoom][iTemp] = iThingTempA[iTileUse];
				iModifierA[iRoom][iTemp][1] = iModifierTempA[iTileUse][1];
				iModifierA[iRoom][iTemp][2] = iModifierTempA[iTileUse][2];
				iModifierA[iRoom][iTemp][3] = iModifierTempA[iTileUse][3];
				iModifierA[iRoom][iTemp][4] = iModifierTempA[iTileUse][4];
			} else {
				iBlock1A[iRoom][iTemp] = iBlockTempA[iTileUse][1];
				iBlock2A[iRoom][iTemp] = iBlockTempA[iTileUse][2];
				iBlock3A[iRoom][iTemp] = iBlockTempA[iTileUse][3];
				iBlock4A[iRoom][iTemp] = iBlockTempA[iTileUse][4];
				iModifierA[iRoom][iTemp][1] = iModifierTempA[iTileUse][1];
				/*** PoP1 for SNES does not use modifiers 2, 3 and 4. ***/
				iBackA[iRoom][iTemp] = iBackTempA[iTileUse];
			}
			if (iEditPoP == 2)
			{
				sMusic[((iRoom - 1) * 30) + iTemp] = sMusicTemp[iTileUse];
			}
		}

		/*** prince ***/
		if (arKidRoom[1] == iRoom)
		{
			/*** looking direction ***/
			if (arKidDir[1] == 0) { arKidDir[1] = 255; } else { arKidDir[1] = 0; }
			/*** horizontal position ***/
			iKidPC = arKidPos[1];
			if ((iKidPC >= 1) && (iKidPC <= 10)) { arKidPos[1] = 11 - iKidPC; }
			if ((iKidPC >= 11) && (iKidPC <= 20)) { arKidPos[1] = 31 - iKidPC; }
			if ((iKidPC >= 21) && (iKidPC <= 30)) { arKidPos[1] = 51 - iKidPC; }
		}

		if (iEditPoP != 2)
		{
			/*** guard ***/
			if (sGuardLocations[iRoom - 1] <= 29) /*** 30 DOS, 0xff SNES ***/
			{
				/*** looking direction ***/
				if (sGuardDirections[iRoom - 1] == 0)
					{ sGuardDirections[iRoom - 1] = 255; }
						else { sGuardDirections[iRoom - 1] = 0; }
				/*** horizontal position ***/
				iGuardPC = sGuardLocations[iRoom - 1];
				if ((iGuardPC >= 0) && (iGuardPC <= 9))
					{ sGuardLocations[iRoom - 1] = 9 - iGuardPC; }
				if ((iGuardPC >= 10) && (iGuardPC <= 19))
					{ sGuardLocations[iRoom - 1] = 29 - iGuardPC; }
				if ((iGuardPC >= 20) && (iGuardPC <= 29))
					{ sGuardLocations[iRoom - 1] = 49 - iGuardPC; }
			}
		} else {
			/*** static guards ***/
			for (iStatic = 0; iStatic < 5; iStatic++)
			{
				/*** looking direction ***/
				if (iStaticGuards_4_Directions[iRoom - 1][iStatic] == 0)
					{ iStaticGuards_4_Directions[iRoom - 1][iStatic] = 255; }
						else { iStaticGuards_4_Directions[iRoom - 1][iStatic] = 0; }
				/*** horizontal position ***/
				iTempCoor = IntsToHexToSSLittleEndian
					(iStaticGuards_3_Offsets2[iRoom - 1][iStatic],
					iStaticGuards_2_Offsets1[iRoom - 1][iStatic]);
				iTempCoor = 608 - iTempCoor;
				SSLittleEndianToHexToInts (iTempCoor,
					&iStaticGuards_3_Offsets2[iRoom - 1][iStatic],
					&iStaticGuards_2_Offsets1[iRoom - 1][iStatic]);
			}
			/*** dynamic guards ***/
			for (iDynamic = 0; iDynamic < 3; iDynamic++)
			{
				/*** horizontal position ***/
				iDynamicGuards_4_Column[iRoom - 1][iDynamic] =
					9 - iDynamicGuards_4_Column[iRoom - 1][iDynamic];
			}
		}
	} else { /*** vertical ***/
		/*** tiles ***/
		for (iTemp = 0; iTemp <= 29; iTemp++)
		{
			iTileUse = 0; /*** To prevent warnings. ***/
			if ((iTemp >= 0) && (iTemp <= 9)) { iTileUse = iTemp + 20; }
			if ((iTemp >= 10) && (iTemp <= 19)) { iTileUse = iTemp; }
			if ((iTemp >= 20) && (iTemp <= 29)) { iTileUse = iTemp - 20; }
			if (iEditPoP != 3)
			{
				iThingA[iRoom][iTemp] = iThingTempA[iTileUse];
				iModifierA[iRoom][iTemp][1] = iModifierTempA[iTileUse][1];
				iModifierA[iRoom][iTemp][2] = iModifierTempA[iTileUse][2];
				iModifierA[iRoom][iTemp][3] = iModifierTempA[iTileUse][3];
				iModifierA[iRoom][iTemp][4] = iModifierTempA[iTileUse][4];
			} else {
				iBlock1A[iRoom][iTemp] = iBlockTempA[iTileUse][1];
				iBlock2A[iRoom][iTemp] = iBlockTempA[iTileUse][2];
				iBlock3A[iRoom][iTemp] = iBlockTempA[iTileUse][3];
				iBlock4A[iRoom][iTemp] = iBlockTempA[iTileUse][4];
				iModifierA[iRoom][iTemp][1] = iModifierTempA[iTileUse][1];
				/*** PoP1 for SNES does not use modifiers 2, 3 and 4. ***/
				iBackA[iRoom][iTemp] = iBackTempA[iTileUse];
			}
			if (iEditPoP == 2)
			{
				sMusic[((iRoom - 1) * 30) + iTemp] = sMusicTemp[iTileUse];
			}
		}

		/*** prince ***/
		if (arKidRoom[1] == iRoom)
		{
			/*** vertical position ***/
			iKidPC = arKidPos[1];
			if ((iKidPC >= 1) && (iKidPC <= 10)) { arKidPos[1] = iKidPC + 20; }
			if ((iKidPC >= 21) && (iKidPC <= 30)) { arKidPos[1] = iKidPC - 20; }
		}

		if (iEditPoP != 2)
		{
			/*** guard ***/
			if (sGuardLocations[iRoom - 1] <= 29) /*** 30 DOS, 0xff SNES ***/
			{
				/*** vertical position ***/
				iGuardPC = sGuardLocations[iRoom - 1];
				if ((iGuardPC >= 0) && (iGuardPC <= 9))
					{ sGuardLocations[iRoom - 1] = iGuardPC + 20; }
				if ((iGuardPC >= 20) && (iGuardPC <= 29))
					{ sGuardLocations[iRoom - 1] = iGuardPC - 20; }
			}
		} else {
			/*** static guards ***/
			for (iStatic = 0; iStatic < 5; iStatic++)
			{
				/*** vertical position ***/
				iGuardPC = iStaticGuards_1_Locations[iRoom - 1][iStatic];
				if ((iGuardPC >= 0) && (iGuardPC <= 9))
					{ iStaticGuards_1_Locations[iRoom - 1][iStatic] = iGuardPC + 20; }
				if ((iGuardPC >= 20) && (iGuardPC <= 29))
					{ iStaticGuards_1_Locations[iRoom - 1][iStatic] = iGuardPC - 20; }
			}
			/*** dynamic guards ***/
			for (iDynamic = 0; iDynamic < 3; iDynamic++)
			{
				/*** vertical position ***/
				iDynamicGuards_3_Row[iRoom - 1][iDynamic] =
					2 - iDynamicGuards_3_Row[iRoom - 1][iDynamic];
			}
		}
	}
}
/*****************************************************************************/
void CopyPaste (int iRoom, int iAction)
/*****************************************************************************/
{
	int iTemp;
	int iStatic;
	int iDynamic;

	if (iAction == 1) /*** copy ***/
	{
		for (iTemp = 0; iTemp <= 29; iTemp++)
		{
			if (iEditPoP != 3)
			{
				iThingACopyPaste[iTemp] = iThingA[iRoom][iTemp];
				iModifierACopyPaste[iTemp][1] = iModifierA[iRoom][iTemp][1];
				iModifierACopyPaste[iTemp][2] = iModifierA[iRoom][iTemp][2];
				iModifierACopyPaste[iTemp][3] = iModifierA[iRoom][iTemp][3];
				iModifierACopyPaste[iTemp][4] = iModifierA[iRoom][iTemp][4];
			} else {
				iBlockACopyPaste[iTemp][1] = iBlock1A[iRoom][iTemp];
				iBlockACopyPaste[iTemp][2] = iBlock2A[iRoom][iTemp];
				iBlockACopyPaste[iTemp][3] = iBlock3A[iRoom][iTemp];
				iBlockACopyPaste[iTemp][4] = iBlock4A[iRoom][iTemp];
				iModifierACopyPaste[iTemp][1] = iModifierA[iRoom][iTemp][1];
				/*** PoP1 for SNES does not use modifiers 2, 3 and 4. ***/
				iBackACopyPaste[iTemp] = iBackA[iRoom][iTemp];
			}
			if (iEditPoP == 2)
			{
				sMusicACopyPaste[iTemp] = sMusic[((iRoom - 1) * 30) + iTemp];
			}
		}
		if (iEditPoP != 2)
		{
			iGuardACopyPaste[0] = sGuardLocations[iRoom - 1];
			iGuardACopyPaste[1] = sGuardDirections[iRoom - 1];
			iGuardACopyPaste[2] = sGuardSkills[iRoom - 1];
			if (iEditPoP == 1) { iGuardACopyPaste[3] = sGuardColors[iRoom - 1]; }
			if (iEditPoP == 3) { iGuardACopyPaste[3] = sGuardTypes[iRoom - 1]; }
		} else {
			/*** static guards ***/
			iStaticGuardsACopyPaste[0] = iStaticGuards_Amount[iRoom - 1];
			for (iStatic = 0; iStatic < 5; iStatic++)
			{
				iStaticGuardsACopyPaste[(iStatic * 23) + 1] =
					iStaticGuards_1_Locations[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 2] =
					iStaticGuards_2_Offsets1[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 3] =
					iStaticGuards_3_Offsets2[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 4] =
					iStaticGuards_4_Directions[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 5] =
					iStaticGuards_5_Skills[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 6] =
					iStaticGuards_6_Mod[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 7] =
					iStaticGuards_7_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 8] =
					iStaticGuards_8_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 9] =
					iStaticGuards_9_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 10] =
					iStaticGuards_10_Colors[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 11] =
					iStaticGuards_11_Number[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 12] =
					iStaticGuards_12_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 13] =
					iStaticGuards_13_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 14] =
					iStaticGuards_14_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 15] =
					iStaticGuards_15_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 16] =
					iStaticGuards_16_Type[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 17] =
					iStaticGuards_17_Hitpoints[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 18] =
					iStaticGuards_18_SkelAct1[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 19] =
					iStaticGuards_19_SkelAct2[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 20] =
					iStaticGuards_20_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 21] =
					iStaticGuards_21_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 22] =
					iStaticGuards_22_Unknown[iRoom - 1][iStatic];
				iStaticGuardsACopyPaste[(iStatic * 23) + 23] =
					iStaticGuards_23_Unknown[iRoom - 1][iStatic];
			}
			/*** dynamic guards ***/
			iDynamicGuardsACopyPaste[0] = iDynamicGuards_Sets[iRoom - 1];
			iDynamicGuardsACopyPaste[1] = iDynamicGuards_Skill[iRoom - 1];
			iDynamicGuardsACopyPaste[2] = iDynamicGuards_Unknown1[iRoom - 1];
			iDynamicGuardsACopyPaste[3] = iDynamicGuards_Unknown2[iRoom - 1];
			for (iDynamic = 0; iDynamic < 3; iDynamic++)
			{
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 4] =
					iDynamicGuards_1_SetNr[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 5] =
					iDynamicGuards_2_MaxTog[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 6] =
					iDynamicGuards_3_Row[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 7] =
					iDynamicGuards_4_Column[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 8] =
					iDynamicGuards_5_LatBefore[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 9] =
					iDynamicGuards_6_LatBetween[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 10] =
					iDynamicGuards_7_CanJump[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 11] =
					iDynamicGuards_8_PrinceRow[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 12] =
					iDynamicGuards_9_Amount[iRoom - 1][iDynamic];
				iDynamicGuardsACopyPaste[(iDynamic * 10) + 13] =
					iDynamicGuards_10_Hitpoints[iRoom - 1][iDynamic];
			}
		}
		iCopied = 1;
	} else { /*** paste ***/
		for (iTemp = 0; iTemp <= 29; iTemp++)
		{
			if (iCopied == 1)
			{
				if (iEditPoP != 3)
				{
					iThingA[iRoom][iTemp] = iThingACopyPaste[iTemp];
					iModifierA[iRoom][iTemp][1] = iModifierACopyPaste[iTemp][1];
					iModifierA[iRoom][iTemp][2] = iModifierACopyPaste[iTemp][2];
					iModifierA[iRoom][iTemp][3] = iModifierACopyPaste[iTemp][3];
					iModifierA[iRoom][iTemp][4] = iModifierACopyPaste[iTemp][4];
				} else {
					iBlock1A[iRoom][iTemp] = iBlockACopyPaste[iTemp][1];
					iBlock2A[iRoom][iTemp] = iBlockACopyPaste[iTemp][2];
					iBlock3A[iRoom][iTemp] = iBlockACopyPaste[iTemp][3];
					iBlock4A[iRoom][iTemp] = iBlockACopyPaste[iTemp][4];
					iModifierA[iRoom][iTemp][1] = iModifierACopyPaste[iTemp][1];
					/*** PoP1 for SNES does not use modifiers 2, 3 and 4. ***/
					iBackA[iRoom][iTemp] = iBackACopyPaste[iTemp];
				}
				if (iEditPoP == 2)
				{
					sMusic[((iRoom - 1) * 30) + iTemp] = sMusicACopyPaste[iTemp];
				}
			} else {
				if (iEditPoP != 3)
				{
					iThingA[iRoom][iTemp] = 0;
					iModifierA[iRoom][iTemp][1] = 0;
					iModifierA[iRoom][iTemp][2] = 0;
					iModifierA[iRoom][iTemp][3] = 0;
					iModifierA[iRoom][iTemp][4] = 0;
				} else {
					iBlock1A[iRoom][iTemp] = 0x00;
					iBlock2A[iRoom][iTemp] = 0x00;
					iBlock3A[iRoom][iTemp] = 0x00;
					iBlock4A[iRoom][iTemp] = 0x00;
					iModifierA[iRoom][iTemp][1] = 0x00;
					/*** PoP1 for SNES does not use modifiers 2, 3 and 4. ***/
					iBackA[iRoom][iTemp] = 0x00;
				}
				if (iEditPoP == 2)
				{
					sMusic[((iRoom - 1) * 30) + iTemp] = 0;
				}
			}
		}
		if (iCopied == 1)
		{
			if (iEditPoP != 2)
			{
				sGuardLocations[iRoom - 1] = iGuardACopyPaste[0];
				sGuardDirections[iRoom - 1] = iGuardACopyPaste[1];
				sGuardSkills[iRoom - 1] = iGuardACopyPaste[2];
				if (iEditPoP == 1) { sGuardColors[iRoom - 1] = iGuardACopyPaste[3]; }
				if (iEditPoP == 3) { sGuardTypes[iRoom - 1] = iGuardACopyPaste[3]; }
			} else {
				/*** static guards ***/
				iStaticGuards_Amount[iRoom - 1] = iStaticGuardsACopyPaste[0];
				for (iStatic = 0; iStatic < 5; iStatic++)
				{
					iStaticGuards_1_Locations[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 1];
					iStaticGuards_2_Offsets1[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 2];
					iStaticGuards_3_Offsets2[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 3];
					iStaticGuards_4_Directions[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 4];
					iStaticGuards_5_Skills[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 5];
					iStaticGuards_6_Mod[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 6];
					iStaticGuards_7_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 7];
					iStaticGuards_8_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 8];
					iStaticGuards_9_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 9];
					iStaticGuards_10_Colors[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 10];
					iStaticGuards_11_Number[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 11];
					iStaticGuards_12_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 12];
					iStaticGuards_13_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 13];
					iStaticGuards_14_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 14];
					iStaticGuards_15_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 15];
					iStaticGuards_16_Type[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 16];
					iStaticGuards_17_Hitpoints[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 17];
					iStaticGuards_18_SkelAct1[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 18];
					iStaticGuards_19_SkelAct2[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 19];
					iStaticGuards_20_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 20];
					iStaticGuards_21_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 21];
					iStaticGuards_22_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 22];
					iStaticGuards_23_Unknown[iRoom - 1][iStatic] =
						iStaticGuardsACopyPaste[(iStatic * 23) + 23];
				}
				/*** dynamic guards ***/
				iDynamicGuards_Sets[iRoom - 1] = iDynamicGuardsACopyPaste[0];
				iDynamicGuards_Skill[iRoom - 1] = iDynamicGuardsACopyPaste[1];
				iDynamicGuards_Unknown1[iRoom - 1] = iDynamicGuardsACopyPaste[2];
				iDynamicGuards_Unknown2[iRoom - 1] = iDynamicGuardsACopyPaste[3];
				for (iDynamic = 0; iDynamic < 3; iDynamic++)
				{
					iDynamicGuards_1_SetNr[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 4];
					iDynamicGuards_2_MaxTog[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 5];
					iDynamicGuards_3_Row[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 6];
					iDynamicGuards_4_Column[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 7];
					iDynamicGuards_5_LatBefore[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 8];
					iDynamicGuards_6_LatBetween[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 9];
					iDynamicGuards_7_CanJump[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 10];
					iDynamicGuards_8_PrinceRow[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 11];
					iDynamicGuards_9_Amount[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 12];
					iDynamicGuards_10_Hitpoints[iRoom - 1][iDynamic] =
						iDynamicGuardsACopyPaste[(iDynamic * 10) + 13];
				}
			}
		} else {
			switch (iEditPoP)
			{
				case 1:
					sGuardLocations[iRoom - 1] = 30;
					break;
				case 2:
					iStaticGuards_Amount[iRoom - 1] = 0;
					iDynamicGuards_Sets[iRoom - 1] = 0;
					break;
				case 3:
					sGuardLocations[iRoom - 1] = 0xff;
					break;
			}
		}
	}
}
/*****************************************************************************/
void DateTime (char *sDateTime)
/*****************************************************************************/
{
	time_t clock;
	struct tm *loctim;

	clock = time (0);
	loctim = localtime (&clock);
	snprintf (sDateTime, MAX_DATETIME, "%04i-%02i-%02i %02i:%02i:%02i",
		loctim->tm_year + 1900, loctim->tm_mon + 1, loctim->tm_mday,
		loctim->tm_hour, loctim->tm_min, loctim->tm_sec);
}
/*****************************************************************************/
void SaveXML (char *sFileName)
/*****************************************************************************/
{
	int iFd;
	int iKidDir;
	int iTemp;
	int iTile;
	int iGuardLocation;
	int iGuardDirection;
	int iGuardSkillS;
	int iGuardColors;
	char sToWrite[MAX_TOWRITE + 2];
	char sDateTime[MAX_DATETIME + 2];
	char sKey[100 + 2];
	char sValue[100 + 2];
	struct stat stStatus;

	/*** Create directory. ***/
	if (stat (XML_DIR, &stStatus) == -1)
	{
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
mkdir (XML_DIR);
#else
mkdir (XML_DIR, 0700);
#endif
	}

	/*** Open file. ***/
	iFd = open (sFileName, O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
	if (iFd == -1)
	{
		printf ("[FAILED] Could not create XML file: %s!\n", strerror (errno));
		exit (EXIT_ERROR);
	}

	snprintf (sToWrite, MAX_TOWRITE, "%s",
		"<?xml version=\"1.0\" encoding=\"UTF-8\" ?>\n");
	write (iFd, sToWrite, strlen (sToWrite));
	DateTime (sDateTime);
	snprintf (sToWrite, MAX_TOWRITE,
		"<!-- PoP1 level, exported %s with %s %s. -->\n",
		sDateTime, EDITOR_NAME, EDITOR_VERSION);
	write (iFd, sToWrite, strlen (sToWrite));
	snprintf (sToWrite, MAX_TOWRITE, "<level number=\"%lu\">\n",
		luLevelNr);
	write (iFd, sToWrite, strlen (sToWrite));

	/*** rooms ***/
	write (iFd, "\t<rooms>\n", 9);
	for (iTemp = 1; iTemp <= iRooms; iTemp++)
	{
		snprintf (sToWrite, MAX_TOWRITE,
			"\t\t<room number=\"%i\">\n",
			iTemp);
		write (iFd, sToWrite, strlen (sToWrite));

		/*** tiles ***/
		for (iTile = 0; iTile <= 29; iTile++)
		{
			snprintf (sToWrite, MAX_TOWRITE,
				"\t\t\t<tile element=\"%i\" modifier=\"%i\" />\n",
				iThingA[iTemp][iTile], iModifierA[iTemp][iTile][1]);
			write (iFd, sToWrite, strlen (sToWrite));
		}

		/*** guard ***/
		iGuardLocation = sGuardLocations[iTemp - 1] + 1;
		if ((iGuardLocation == 31) || (iGuardLocation == 256))
			{ iGuardLocation = 0; }
		switch (sGuardDirections[iTemp - 1])
		{
			case 0: iGuardDirection = 1; break;
			case 255: iGuardDirection = 2; break;
			default:
				printf ("[ WARN ] Impossible guard direction: %i!\n",
					sGuardDirections[iTemp - 1]);
				iGuardDirection = 1; break;
		}
		iGuardSkillS = sGuardSkills[iTemp - 1];
		iGuardColors = sGuardColors[iTemp - 1];
		snprintf (sToWrite, MAX_TOWRITE,
			"\t\t\t<guard location=\"%i\" direction=\"%i\""
			" skill=\"%i\" colors=\"%i\" />\n",
			iGuardLocation, iGuardDirection, iGuardSkillS, iGuardColors);
		write (iFd, sToWrite, strlen (sToWrite));

		/*** links ***/
		snprintf (sToWrite, MAX_TOWRITE,
			"\t\t\t<links left=\"%i\" right=\"%i\" up=\"%i\" down=\"%i\" />\n",
			iRoomConnections[iTemp][1], iRoomConnections[iTemp][2],
			iRoomConnections[iTemp][3], iRoomConnections[iTemp][4]);
		write (iFd, sToWrite, strlen (sToWrite));

		write (iFd, "\t\t</room>\n", 10);
	}
	write (iFd, "\t</rooms>\n", 10);

	/*** events ***/
	write (iFd, "\t<events>\n", 10);
	for (iTemp = 0; iTemp < 256; iTemp++)
	{
		snprintf (sToWrite, MAX_TOWRITE,
			"\t\t<event number=\"%i\" room=\"%i\" location=\"%i\" next=\"%i\" />\n",
			iTemp + 1, EventInfo (iTemp, 1),
			EventInfo (iTemp, 2), EventInfo (iTemp, 3));
		write (iFd, sToWrite, strlen (sToWrite));
	}
	write (iFd, "\t</events>\n", 11);

	/*** prince ***/
	switch (arKidDir[1])
	{
		case 0: iKidDir = 1; break;
		case 255: iKidDir = 2; break;
		default:
			printf ("[ WARN ] Impossible arKidDir[1] value: %i!\n", arKidDir[1]);
			iKidDir = 1; break;
	}
	/*** 4 of 4 (DOS) ***/
	if (((int)luLevelNr == 1) || ((int)luLevelNr == 13))
	{
		if (arKidDir[1] == 0) { iKidDir = 2; } else { iKidDir = 1; }
	}
	snprintf (sToWrite, MAX_TOWRITE,
		"\t<prince room=\"%i\" location=\"%i\" direction=\"%i\" />\n",
		arKidRoom[1], arKidPos[1], iKidDir);
	write (iFd, sToWrite, strlen (sToWrite));

	/*** userdata ***/
	snprintf (sToWrite, MAX_TOWRITE,
		"\t<userdata fields=\"%lu\">\n", luNumberOfFields);
	write (iFd, sToWrite, strlen (sToWrite));
	for (iTemp = 1; iTemp <= iInformationNr; iTemp++)
	{
		snprintf (sKey, 102, "%s", sInformation[iTemp][0]);
		if (strcmp (sInformation[iTemp][0], "Editor Name") == 0)
			{ snprintf (sValue, 102, "%s", EDITOR_NAME); }
		else if (strcmp (sInformation[iTemp][0], "Level Author") == 0)
			{ snprintf (sValue, 102, "%s", sAuthor); }
		else if (strcmp (sInformation[iTemp][0], "Editor Version") == 0)
			{ snprintf (sValue, 102, "%s", EDITOR_VERSION); }
		else if (strcmp (sInformation[iTemp][0], "Time Last Modified") == 0)
			{ snprintf (sValue, 102, "%s", sDateTime); }
		else
			{ snprintf (sValue, 102, "%s", sInformation[iTemp][1]); }
		snprintf (sToWrite, MAX_TOWRITE,
			"\t\t<field key=\"%s\" value=\"%s\" />\n",
			sKey, sValue);
		write (iFd, sToWrite, strlen (sToWrite));
	}
	write (iFd, "\t</userdata>\n", 13);

	write (iFd, "</level>\n", 9);

	close (iFd);
}
/*****************************************************************************/
void PoP1OrPoP2Action (char *sAction)
/*****************************************************************************/
{
	if (strcmp (sAction, "one") == 0)
	{
		if (iPoP1 == 1)
		{
			iEditPoP = 1;
			iPoP1OrPoP2 = 0;
		} else {
			/*** 1 Download ***/
			SDL_SetCursor (curWait);
			DownloadAndUnzipTo ("https://www.popot.org/get_the_games/"
				"software/", "PoP1.zip", POP1_DIR);
			SDL_SetCursor (curArrow);
			CheckRequiredFiles();
		}
	}

	if (strcmp (sAction, "two") == 0)
	{
		if (iPoP2 == 1)
		{
			iEditPoP = 2;
			iPoP1OrPoP2 = 0;
		} else {
			/*** 2 Download ***/
			SDL_SetCursor (curWait);
			DownloadAndUnzipTo ("https://www.popot.org/get_the_games/"
				"software/", "PoP2.zip", POP2_DIR);
			SDL_SetCursor (curArrow);
			CheckRequiredFiles();
		}
	}

	if (strcmp (sAction, "three") == 0)
	{
		if (iPoP1SNES == 1)
		{
			iEditPoP = 3;
			iPoP1OrPoP2 = 0;
		} else {
			/*** 3 Download ***/
			SDL_SetCursor (curWait);
			DownloadAndUnzipTo ("https://www.popot.org/get_the_games/"
				"software/", "PoP1_SNES.zip", SNES_DIR);
			SDL_SetCursor (curArrow);
			CheckRequiredFiles();
		}
	}
}
/*****************************************************************************/
void PoP1OrPoP2 (void)
/*****************************************************************************/
{
	SDL_Event event;
	int iXJoy1, iXJoy2;

	iPoP1OrPoP2 = 1;

	ShowPoP1OrPoP2 (ascreen);
	while (iPoP1OrPoP2 == 1)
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
						case SDL_CONTROLLER_BUTTON_START:
							/*** 1 ***/
							if ((iPoP1 == 1) && (iOnPoP1 == 1))
							{
								PoP1OrPoP2Action ("one");
							}
							/*** 2 ***/
							if ((iPoP2 == 1) && (iOnPoP2 == 1))
							{
								PoP1OrPoP2Action ("two");
							}
							/*** 1 SNES ***/
							if ((iPoP1SNES == 1) && (iOnPoP1SNES == 1))
							{
								PoP1OrPoP2Action ("three");
							}
							break;
						case SDL_CONTROLLER_BUTTON_B:
						case SDL_CONTROLLER_BUTTON_BACK:
							Quit(); break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							if (iOnPoP1SNES == 1)
							{
								if (iPoP2 == 1) /*** 2 <- 1 SNES ***/
								{
									iOnPoP1SNES = 0; iOnPoP2 = 1;
									ShowPoP1OrPoP2 (ascreen);
								} else if (iPoP1 == 1) { /*** 1 <- 1 SNES ***/
									iOnPoP1SNES = 0; iOnPoP1 = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							} else if (iOnPoP2 == 1) {
								if (iPoP1 == 1) /*** 1 <- 2 ***/
								{
									iOnPoP2 = 0; iOnPoP1 = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							}
							break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							if (iOnPoP1 == 1)
							{
								if (iPoP2 == 1) /*** 1 -> 2 ***/
								{
									iOnPoP1 = 0; iOnPoP2 = 1;
									ShowPoP1OrPoP2 (ascreen);
								} else if (iPoP1SNES == 1) { /*** 1 -> 1 SNES ***/
									iOnPoP1 = 0; iOnPoP1SNES = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							} else if (iOnPoP2 == 1) {
								if (iPoP1SNES == 1) /*** 2 -> 1 SNES ***/
								{
									iOnPoP2 = 0; iOnPoP1SNES = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							}
							break;
						case SDL_CONTROLLER_BUTTON_X:
							PoP1OrPoP2Action ("one");
							break;
						case SDL_CONTROLLER_BUTTON_Y:
							PoP1OrPoP2Action ("two");
							break;
						case SDL_CONTROLLER_BUTTON_GUIDE:
							PoP1OrPoP2Action ("three");
							break;
					}
					ShowPoP1OrPoP2 (ascreen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					if ((event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT) ||
						(iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if (iOnPoP1SNES == 1)
						{
							if (iPoP2 == 1) /*** 2 <- 1 SNES ***/
							{
								iOnPoP1SNES = 0; iOnPoP2 = 1;
								ShowPoP1OrPoP2 (ascreen);
							} else if (iPoP1 == 1) { /*** 1 <- 1 SNES ***/
								iOnPoP1SNES = 0; iOnPoP1 = 1;
								ShowPoP1OrPoP2 (ascreen);
							}
						} else if (iOnPoP2 == 1) {
							if (iPoP1 == 1) /*** 1 <- 2 ***/
							{
								iOnPoP2 = 0; iOnPoP1 = 1;
								ShowPoP1OrPoP2 (ascreen);
							}
						}
					}
					if ((event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT) ||
						(iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if (iOnPoP1 == 1)
						{
							if (iPoP2 == 1) /*** 1 -> 2 ***/
							{
								iOnPoP1 = 0; iOnPoP2 = 1;
								ShowPoP1OrPoP2 (ascreen);
							} else if (iPoP1SNES == 1) { /*** 1 -> 1 SNES ***/
								iOnPoP1 = 0; iOnPoP1SNES = 1;
								ShowPoP1OrPoP2 (ascreen);
							}
						} else if (iOnPoP2 == 1) {
							if (iPoP1SNES == 1) /*** 2 -> 1 SNES ***/
							{
								iOnPoP2 = 0; iOnPoP1SNES = 1;
								ShowPoP1OrPoP2 (ascreen);
							}
						}
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							Quit(); break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							/*** 1 ***/
							if ((iPoP1 == 1) && (iOnPoP1 == 1))
							{
								PoP1OrPoP2Action ("one");
							}
							/*** 2 ***/
							if ((iPoP2 == 1) && (iOnPoP2 == 1))
							{
								PoP1OrPoP2Action ("two");
							}
							/*** 1 SNES ***/
							if ((iPoP1SNES == 1) && (iOnPoP1SNES == 1))
							{
								PoP1OrPoP2Action ("three");
							}
							break;
						case SDLK_1: /*** 1 ***/
							PoP1OrPoP2Action ("one");
							break;
						case SDLK_2: /*** 2 ***/
							PoP1OrPoP2Action ("two");
							break;
						case SDLK_3: /*** 1 SNES ***/
							PoP1OrPoP2Action ("three");
							break;
						case SDLK_LEFT:
							if (iOnPoP1SNES == 1)
							{
								if (iPoP2 == 1) /*** 2 <- 1 SNES ***/
								{
									iOnPoP1SNES = 0; iOnPoP2 = 1;
									ShowPoP1OrPoP2 (ascreen);
								} else if (iPoP1 == 1) { /*** 1 <- 1 SNES ***/
									iOnPoP1SNES = 0; iOnPoP1 = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							} else if (iOnPoP2 == 1) {
								if (iPoP1 == 1) /*** 1 <- 2 ***/
								{
									iOnPoP2 = 0; iOnPoP1 = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							}
							break;
						case SDLK_RIGHT:
							if (iOnPoP1 == 1)
							{
								if (iPoP2 == 1) /*** 1 -> 2 ***/
								{
									iOnPoP1 = 0; iOnPoP2 = 1;
									ShowPoP1OrPoP2 (ascreen);
								} else if (iPoP1SNES == 1) { /*** 1 -> 1 SNES ***/
									iOnPoP1 = 0; iOnPoP1SNES = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							} else if (iOnPoP2 == 1) {
								if (iPoP1SNES == 1) /*** 2 -> 1 SNES ***/
								{
									iOnPoP2 = 0; iOnPoP1SNES = 1;
									ShowPoP1OrPoP2 (ascreen);
								}
							}
							break;
						default: break;
					}
					ShowPoP1OrPoP2 (ascreen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if (InArea (17, 17, 227, 437) == 1) /*** 1 ***/
					{
						if ((iPoP1 == 1) && (iOnPoP1 != 1))
						{
							iOnPoP1 = 1; iOnPoP2 = 0; iOnPoP1SNES = 0;
						}
					} else if (InArea (241, 17, 451, 437) == 1) { /*** 2 ***/
						if ((iPoP2 == 1) && (iOnPoP2 != 1))
						{
							iOnPoP1 = 0; iOnPoP2 = 1; iOnPoP1SNES = 0;
						}
					} else if (InArea (465, 17, 675, 437) == 1) { /*** 1 SNES ***/
						if ((iPoP1SNES == 1) && (iOnPoP1SNES != 1))
						{
							iOnPoP1 = 0; iOnPoP2 = 0; iOnPoP1SNES = 1;
						}
					} else {
						iOnPoP1 = 0; iOnPoP2 = 0; iOnPoP1SNES = 0;
					}
					ShowPoP1OrPoP2 (ascreen);
					break;
				case SDL_MOUSEBUTTONDOWN:
					if ((iPoP1 == 0) && (InArea (64, 211, 64 + 115, 211 + 32) == 1))
					{
						/*** 1 Download ***/
						iDownAt = 1;
					}
					if ((iPoP2 == 0) && (InArea (288, 211, 288 + 115, 211 + 32) == 1))
					{
						/*** 2 Download ***/
						iDownAt = 2;
					}
					if ((iPoP1SNES == 0) &&
						(InArea (512, 211, 512 + 115, 211 + 32) == 1))
					{
						/*** 3 Download ***/
						iDownAt = 3;
					}
					ShowPoP1OrPoP2 (ascreen);
					break;
				case SDL_MOUSEBUTTONUP:
					iOnPoP1 = 0;
					iOnPoP2 = 0;
					iOnPoP1SNES = 0;
					iDownAt = 0;
					if (event.button.button == 1)
					{
						if (((iPoP1 == 1) && (InArea (17, 17, 227, 437) == 1)) ||
							((iPoP1 == 0) && (InArea (64, 211, 64 + 115, 211 + 32) == 1)))
						{ /*** 1 ***/
							PoP1OrPoP2Action ("one");
						}
						if (((iPoP2 == 1) && (InArea (241, 17, 451, 437) == 1)) ||
							((iPoP2 == 0) && (InArea (288, 211, 288 + 115, 211 + 32) == 1)))
						{ /*** 2 ***/
							PoP1OrPoP2Action ("two");
						}
						if (((iPoP1SNES == 1) && (InArea (465, 17, 675, 437) == 1)) ||
							((iPoP1SNES == 0) &&
							(InArea (512, 211, 512 + 115, 211 + 32) == 1)))
						{ /*** 1 SNES ***/
							PoP1OrPoP2Action ("three");
						}
					}
					ShowPoP1OrPoP2 (ascreen); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowPoP1OrPoP2 (ascreen); break;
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
}
/*****************************************************************************/
void ShowPoP1OrPoP2 (SDL_Renderer *screen)
/*****************************************************************************/
{
	char arText[9 + 2][MAX_TEXT + 2];

	/*** background ***/
	ShowImage (-13, (int[]){1, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	if (iPR == 0)
	{
		ShowImage (-13, (int[]){8, 0, 0, 0}, screen, 94, 0, 0, 658, 420);
	} else {
		/*** PoP1 ***/
		if (iPoP1 == 0)
		{
			/*** disabled ***/
			ShowImage (-13, (int[]){2, 0, 0, 0}, screen, 94, 0, 0, 210, 420);
			if (iDownAt != 1)
			{
				ShowImageBasic (imgdownload1[1], 64, 211,
					"imgdownload1[1]", ascreen, iScale, 1);
			} else {
				ShowImageBasic (imgdownload1[2], 64, 211,
					"imgdownload1[2]", ascreen, iScale, 1);
			}
		} else if (iOnPoP1 == 0) {
			/*** off ***/
			ShowImage (-13, (int[]){3, 0, 0, 0}, screen, 94, 0, 0, 210, 420);
		} else {
			/*** on ***/
			ShowImage (-13, (int[]){4, 0, 0, 0}, screen, 94, 0, 0, 210, 420);
		}

		/*** PoP2 ***/
		if (iPoP2 == 0)
		{
			/*** disabled ***/
			ShowImage (-13, (int[]){5, 0, 0, 0}, screen, 95, 0, 0, 210, 420);
			if (iDownAt != 2)
			{
				ShowImageBasic (imgdownload2[1], 288, 211,
					"imgdownload2[1]", ascreen, iScale, 1);
			} else {
				ShowImageBasic (imgdownload2[2], 288, 211,
					"imgdownload2[2]", ascreen, iScale, 1);
			}
		} else if (iOnPoP2 == 0) {
			/*** off ***/
			ShowImage (-13, (int[]){6, 0, 0, 0}, screen, 95, 0, 0, 210, 420);
		} else {
			/*** on ***/
			ShowImage (-13, (int[]){7, 0, 0, 0}, screen, 95, 0, 0, 210, 420);
		}

		/*** PoP1 for SNES ***/
		if (iPoP1SNES == 0)
		{
			/*** disabled ***/
			ShowImage (-13, (int[]){11, 0, 0, 0}, screen, 144, 0, 0, 210, 420);
			if (iDownAt != 3)
			{
				ShowImageBasic (imgdownload3[1], 512, 211,
					"imgdownload3[1]", ascreen, iScale, 1);
			} else {
				ShowImageBasic (imgdownload3[2], 512, 211,
					"imgdownload3[2]", ascreen, iScale, 1);
			}
		} else if (iOnPoP1SNES == 0) {
			/*** off ***/
			ShowImage (-13, (int[]){12, 0, 0, 0}, screen, 144, 0, 0, 210, 420);
		} else {
			/*** on ***/
			ShowImage (-13, (int[]){13, 0, 0, 0}, screen, 144, 0, 0, 210, 420);
		}

		if (strcmp (sLatest, "") != 0)
		{
			ShowImageBasic (imgupgrade, 188, 394, "imgupgrade", screen, iScale, 1);
			snprintf (arText[0], MAX_TEXT, "Version %s of %s is",
				sLatest, EDITOR_NAME);
			snprintf (arText[1], MAX_TEXT, "%s", "now available at GitHub.");
			DisplayText (296, 405, FONT_SIZE_11, arText, 2, font2);
		} else {
			/*** controller ***/
			ShowImage (-13, (int[]){10, 0, 0, 0}, screen, 138, 0, 0, 316, 51);
		}
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void PreLoad (char *sPath, char *sPNG, SDL_Texture **imgImage)
/*****************************************************************************/
{
	char sImage[MAX_IMG + 2];
	int iBarHeight;

	snprintf (sImage, MAX_IMG, "%s%s", sPath, sPNG);
	*imgImage = IMG_LoadTexture (ascreen, sImage);
	if (!*imgImage)
	{
		printf ("[FAILED] IMG_LoadTexture: %s\n", IMG_GetError());
		exit (EXIT_ERROR);
	}

	iPreLoaded++;
	iBarHeight = (int)(((float)iPreLoaded/(float)iNrToPreLoad) * BAR_FULL);
	if (iBarHeight >= iCurrentBarHeight + 10)
		{ LoadingBar (ascreen, iBarHeight); }
}
/*****************************************************************************/
void PreLoadMap (char *sPath, char *sPNG, SDL_Texture **imgImage)
/*****************************************************************************/
{
	char sImage[MAX_IMG + 2];
	int iBarHeight;

	snprintf (sImage, MAX_IMG, "%s%s", sPath, sPNG);
	*imgImage = IMG_LoadTexture (mscreen, sImage);
	if (!*imgImage)
	{
		printf ("[FAILED] IMG_LoadTexture: %s\n", IMG_GetError());
		exit (EXIT_ERROR);
	}

	iPreLoaded++;
	iBarHeight = (int)(((float)iPreLoaded/(float)iNrToPreLoad) * BAR_FULL);
	if (iBarHeight >= iCurrentBarHeight + 10)
		{ LoadingBar (ascreen, iBarHeight); }
}
/*****************************************************************************/
void PreLoadSet (char *sPath, char cType, char *sTile, SDL_Texture **img)
/*****************************************************************************/
{
	char sImage[MAX_IMG + 2];
	int iBarHeight;

	/*** regular ***/
	snprintf (sImage, MAX_IMG, "%s%c_%s.png", sPath, cType, sTile);
	img[1] = IMG_LoadTexture (ascreen, sImage);
	if (!img[1])
	{
		printf ("[FAILED] IMG_LoadTexture: %s\n", IMG_GetError());
		exit (EXIT_ERROR);
	}

	/*** selected ***/
	snprintf (sImage, MAX_IMG, "%s%c_sel_%s.png", sPath, cType, sTile);
	img[2] = IMG_LoadTexture (ascreen, sImage);
	if (!img[2])
	{
		printf ("[FAILED] IMG_LoadTexture: %s\n", IMG_GetError());
		exit (EXIT_ERROR);
	}

	iPreLoaded+=2;
	iBarHeight = (int)(((float)iPreLoaded/(float)iNrToPreLoad) * BAR_FULL);
	if (iBarHeight >= iCurrentBarHeight + 10)
		{ LoadingBar (ascreen, iBarHeight); }
}
/*****************************************************************************/
void LoadingBar (SDL_Renderer *screen, int iBarHeight)
/*****************************************************************************/
{
	SDL_Rect bar;

	/*** Used for seconds. ***/
	int iCurrentMilli;
	int iSecondsPassed;
	SDL_Color clr;
	char sText[MAX_TEXT + 2];

	/*** bar ***/
	bar.x = 12 * iScale;
	bar.y = (443 - iBarHeight) * iScale;
	bar.w = 16 * iScale;
	bar.h = iBarHeight * iScale;
	SDL_SetRenderDrawColor (screen, 0x44, 0x44, 0x44, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect (screen, &bar);
	iCurrentBarHeight = iBarHeight;

	/*** hourglass sprite ***/
	iHourglassFrame = floor (((float)iBarHeight/BAR_FULL) * 7);
	ShowImage (-4, (int[]){3, 0, 0, 0}, screen, 135, 0, 0, 38, 56);

	/*** sand sprite ***/
	ShowImage (-4, (int[]){4, 0, 0, 0}, screen, 136, 0, 0, 2, 16);
	iSandFrame++;
	if (iSandFrame == 4) { iSandFrame = 1; }

	/*** seconds ***/
	if (iEditPoP == 3)
	{
		iCurrentMilli = SDL_GetTicks();
		iSecondsPassed = (iCurrentMilli - iStartMilli) / 1000;
		if (iSecondsPassed == 0) { clr = color_g3; } else { clr = color_gb; }
		snprintf (sText, MAX_TEXT, "%i", iSecondsPassed);
		DisplayTextLine (667, 434, sText, font2, clr, color_bl, 0);
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void CenterNumber (SDL_Renderer *screen, int iNumber, int iX, int iY,
	SDL_Color fore, SDL_Color back, int iHex)
/*****************************************************************************/
{
	char sText[MAX_TEXT + 2];
	int iCached;
	int iWidth, iHeight;

	if (iHex == 0)
	{
		snprintf (sText, MAX_TEXT, "%i", iNumber);
	} else {
		snprintf (sText, MAX_TEXT, "%02X", iNumber);
	}
	messaget = GetTextTexture (screen, font3, sText, fore, back,
		&iCached, &iWidth, &iHeight);
	if (messaget == NULL) { return; }
	if (iHex == 0)
	{
		if ((iNumber >= 0) && (iNumber <= 9))
		{
			offset.x = iX + 21;
		} else if ((iNumber >= 10) && (iNumber <= 99)) {
			offset.x = iX + 14;
		} else {
			offset.x = iX + 7;
		}
	} else {
		offset.x = iX + 14;
	}
	offset.y = iY - 1;
	offset.w = iWidth; offset.h = iHeight;
	CustomRenderCopy (messaget, "message", NULL, screen, &offset);
	if (iCached == 0) { DestroyTexture (messaget); }
}
