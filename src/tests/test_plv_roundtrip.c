/* SPDX-License-Identifier: GPL-3.0-or-later */
int apoplexy_editor_main (int argc, char *argv[]);
#define main apoplexy_editor_main
#include "../apoplexy.c"
#undef main

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int system (const char *sCommand)
{
	(void)sCommand;
	return (0);
}

int main (void)
{
	char sPath[] = "/tmp/apoplexy-plv-XXXXXX";
	int iFd;
	int iResult;

	iFd = mkstemp (sPath);
	if (iFd == -1)
	{
		perror ("mkstemp");
		return (1);
	}
	close (iFd);

	iEditPoP = 1;
	iRooms = 24;
	iRoomLinks = 96;
	iNoAudio = 1;
	iNrPlayers = 1;
	iInformationNr = 0;
	sMagicID[0] = 'P'; sMagicID[1] = 'O'; sMagicID[2] = 'P';
	sMagicID[3] = '_'; sMagicID[4] = 'L'; sMagicID[5] = 'V';
	sMagicID[6] = 'L';
	sPOPVersion[0] = 1;
	sPLVVersion[0] = 1;
	sLevelNumber[0] = 4;
	sLevelSize[0] = 0x00;
	sLevelSize[1] = 0x09;
	sLevelSize[2] = 0x00;
	sLevelSize[3] = 0x00;
	arKidRoom[1] = 1;
	arKidPos[1] = 1;
	arKidDir[1] = 1;
	iThingA[1][0] = 1;
	iModifierA[1][0][1] = 5;
	iThingA[24][29] = 3;
	iModifierA[24][29][1] = 2;

	SavePLV (sPath);
	iThingA[1][0] = 0;
	iModifierA[1][0][1] = 0;
	iThingA[24][29] = 0;
	iModifierA[24][29][1] = 0;
	LoadPLV (sPath);

	iResult = 0;
	if ((iThingA[1][0] != 1) || (iModifierA[1][0][1] != 5))
	{
		fprintf (stderr, "first room tile did not survive PLV round-trip\n");
		iResult = 1;
	}
	if ((iThingA[24][29] != 3) || (iModifierA[24][29][1] != 2))
	{
		fprintf (stderr, "last room tile did not survive PLV round-trip\n");
		iResult = 1;
	}
	if ((iEditPoP != 1) || (luLevelNr != 4))
	{
		fprintf (stderr, "PoP1 level metadata did not survive PLV round-trip\n");
		iResult = 1;
	}

	unlink (sPath);
	if (iResult == 0)
		{ printf ("PoP1 PLV save/load round-trip passed.\n"); }
	return (iResult);
}
