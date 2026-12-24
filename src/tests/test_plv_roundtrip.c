/* SPDX-License-Identifier: GPL-3.0-or-later */
int apoplexy_editor_main (int argc, char *argv[]);
#define main apoplexy_editor_main
#include "../apoplexy.c"
#undef main

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

int system (const char *sCommand)
{
	(void)sCommand;
	return (0);
}

static int CopyFixture (const char *sSource, const char *sDestination)
{
	unsigned char arBuffer[4096];
	ssize_t iRead;
	int iSourceFd;
	int iDestinationFd;

	iSourceFd = open (sSource, O_RDONLY);
	iDestinationFd = open (sDestination, O_WRONLY|O_TRUNC);
	if ((iSourceFd == -1) || (iDestinationFd == -1))
	{
		if (iSourceFd != -1) { close (iSourceFd); }
		if (iDestinationFd != -1) { close (iDestinationFd); }
		return (0);
	}
	while ((iRead = read (iSourceFd, arBuffer, sizeof (arBuffer))) > 0)
	{
		ssize_t iWritten;
		ssize_t iOffset;

		iOffset = 0;
		while (iOffset < iRead)
		{
			iWritten = write (iDestinationFd, &arBuffer[iOffset],
				(size_t)(iRead - iOffset));
			if (iWritten <= 0)
			{
				close (iSourceFd);
				close (iDestinationFd);
				return (0);
			}
			iOffset += iWritten;
		}
	}
	close (iSourceFd);
	close (iDestinationFd);
	return (iRead == 0);
}

static int ExpectLoadRejected (char *sPath, const char *sCase)
{
	pid_t iChild;
	int iStatus;

	iChild = fork();
	if (iChild == -1)
	{
		perror ("fork");
		return (0);
	}
	if (iChild == 0)
	{
		(void)freopen ("/dev/null", "w", stdout);
		iEditPoP = 1;
		iRooms = 24;
		LoadPLV (sPath);
		_exit (0);
	}
	if (waitpid (iChild, &iStatus, 0) != iChild)
	{
		perror ("waitpid");
		return (0);
	}
	if (!WIFEXITED (iStatus) || (WEXITSTATUS (iStatus) != EXIT_ERROR))
	{
		fprintf (stderr, "PLV loader did not reject %s\n", sCase);
		return (0);
	}
	return (1);
}

static int TestAtomicSaveFailure (char *sPath)
{
	pid_t iChild;
	struct rlimit stLimit;
	int iStatus;

	iChild = fork();
	if (iChild == -1)
	{
		perror ("fork");
		return (0);
	}
	if (iChild == 0)
	{
		(void)freopen ("/dev/null", "w", stdout);
		if (signal (SIGXFSZ, SIG_IGN) == SIG_ERR)
			{ _exit (2); }
		if (getrlimit (RLIMIT_FSIZE, &stLimit) != 0)
			{ _exit (2); }
		stLimit.rlim_cur = (stLimit.rlim_max == RLIM_INFINITY ||
			stLimit.rlim_max > 8) ? 8 : stLimit.rlim_max;
		if (setrlimit (RLIMIT_FSIZE, &stLimit) != 0)
			{ _exit (2); }
		SavePLV (sPath);
		_exit (0);
	}
	if (waitpid (iChild, &iStatus, 0) != iChild)
	{
		perror ("waitpid");
		return (0);
	}
	if (!WIFEXITED (iStatus) || (WEXITSTATUS (iStatus) != EXIT_ERROR))
	{
		fprintf (stderr, "PLV save did not report the injected write failure\n");
		return (0);
	}
	iEditPoP = 1;
	iRooms = 24;
	LoadPLV (sPath);
	if ((iThingA[1][0] != 1) || (iModifierA[1][0][1] != 5) ||
		(iThingA[24][29] != 3) || (iModifierA[24][29][1] != 2))
	{
		fprintf (stderr, "failed PLV save damaged the existing level\n");
		return (0);
	}
	return (1);
}

static int TestAtomicSaveThroughSymlink (char *sPath)
{
	char sLinkPath[] = "/tmp/apoplexy-plv-link-XXXXXX";
	struct stat stLink;
	int iFd;

	iFd = mkstemp (sLinkPath);
	if (iFd == -1)
	{
		perror ("mkstemp");
		return (0);
	}
	if ((close (iFd) != 0) || (unlink (sLinkPath) != 0) ||
		(symlink (sPath, sLinkPath) != 0))
	{
		perror ("create PLV symlink");
		unlink (sLinkPath);
		return (0);
	}
	SavePLV (sLinkPath);
	if ((lstat (sLinkPath, &stLink) != 0) || !S_ISLNK (stLink.st_mode))
	{
		fprintf (stderr, "atomic PLV save replaced the symlink itself\n");
		unlink (sLinkPath);
		return (0);
	}
	unlink (sLinkPath);
	iEditPoP = 1;
	iRooms = 24;
	LoadPLV (sPath);
	return (1);
}

static int TestMalformedFixture (const char *sValidPath, const char *sCase,
	int iMode)
{
	char sPath[] = "/tmp/apoplexy-plv-bad-XXXXXX";
	unsigned char arUserData[88];
	unsigned char cInvalid;
	unsigned char arUserDataCount[4];
	int iFd;
	int iResult;
	off_t iUserDataCountOffset;

	iFd = mkstemp (sPath);
	if (iFd == -1)
	{
		perror ("mkstemp");
		return (0);
	}
	if (close (iFd) != 0 || !CopyFixture (sValidPath, sPath))
	{
		fprintf (stderr, "could not copy valid PLV fixture for %s\n", sCase);
		unlink (sPath);
		return (0);
	}
	iFd = open (sPath, O_WRONLY);
	if (iFd == -1)
	{
		perror ("open");
		unlink (sPath);
		return (0);
	}
	switch (iMode)
	{
		case 1:
			iResult = (ftruncate (iFd, 6) == 0);
			break;
		case 2:
			iResult = (ftruncate (iFd, 100) == 0);
			break;
		case 3:
			cInvalid = 0x08;
			iResult = (pwrite (iFd, &cInvalid, 1, 15) == 1);
			break;
		case 4:
			cInvalid = 0xff;
			iResult = (pwrite (iFd, &cInvalid, 1, 19) == 1);
			break;
		case 5:
			iUserDataCountOffset = 19 + 2305;
			cInvalid = 0xff;
			iResult = (pwrite (iFd, &cInvalid, 1,
				iUserDataCountOffset) == 1);
			break;
		case 6:
			iUserDataCountOffset = 19 + 2305;
			arUserDataCount[0] = 88;
			arUserDataCount[1] = 0;
			arUserDataCount[2] = 0;
			arUserDataCount[3] = 0;
			memset (arUserData, 0, sizeof (arUserData));
			iResult = (pwrite (iFd, arUserDataCount, 4,
				iUserDataCountOffset) == 4);
			if (iResult != 0)
				{ iResult = (pwrite (iFd, arUserData, sizeof (arUserData),
					iUserDataCountOffset + 4) == (ssize_t)sizeof (arUserData)); }
			break;
		case 7:
			iUserDataCountOffset = 19 + 2305;
			arUserDataCount[0] = 1;
			arUserDataCount[1] = 0;
			arUserDataCount[2] = 0;
			arUserDataCount[3] = 0;
			cInvalid = 'x';
			iResult = (pwrite (iFd, arUserDataCount, 4,
				iUserDataCountOffset) == 4);
			if (iResult != 0)
				{ iResult = (pwrite (iFd, &cInvalid, 1,
					iUserDataCountOffset + 4) == 1); }
			break;
		default:
			iResult = 0;
			break;
	}
	close (iFd);
	if (iResult == 0)
	{
		fprintf (stderr, "could not corrupt PLV fixture for %s\n", sCase);
		unlink (sPath);
		return (0);
	}
	iResult = ExpectLoadRejected (sPath, sCase);
	unlink (sPath);
	return (iResult);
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
	sLevelSize[0] = 0x01;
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

	if (!TestAtomicSaveFailure (sPath)) { iResult = 1; }
	if (!TestAtomicSaveThroughSymlink (sPath)) { iResult = 1; }
	if (!TestMalformedFixture (sPath, "truncated PLV header", 1))
		{ iResult = 1; }
	if (!TestMalformedFixture (sPath, "truncated PLV payload", 2))
		{ iResult = 1; }
	if (!TestMalformedFixture (sPath, "invalid PLV level size", 3))
		{ iResult = 1; }
	if (!TestMalformedFixture (sPath, "PLV checksum mismatch", 4))
		{ iResult = 1; }
	if (!TestMalformedFixture (sPath, "oversized PLV user data", 5))
		{ iResult = 1; }
	if (!TestMalformedFixture (sPath, "excessive PLV user data fields", 6))
		{ iResult = 1; }
	if (!TestMalformedFixture (sPath, "incomplete PLV user data field", 7))
		{ iResult = 1; }

	unlink (sPath);
	if (iResult == 0)
		{ printf ("PoP1 PLV round-trip and malformed-file tests passed.\n"); }
	return (iResult);
}
