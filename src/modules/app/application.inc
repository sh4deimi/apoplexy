/* Application startup and platform checks. */
/*****************************************************************************/
int main (int argc, char *argv[])
/*****************************************************************************/
{
	time_t tm;
	int iTemp;
	int iLevel;
	SDL_version verc, verl;
	int iTest;

	iDebug = 0;
	iNoAudio = 0;
	iNoChomp = 1;
	iNoAnim = 0;
	iNoController = 0;
	iNoSave = 0;
	snprintf (sAuthor, MAX_OPTION, "%s user", EDITOR_NAME);
	snprintf (sCheat1, MAX_OPTION, "%s", "megahit");
	snprintf (sCheat2, MAX_OPTION, "%s", "yippeeyahoo");
	iScale = 1;
	iZoom = DEFAULT_ZOOM;
	iFullscreen = 0;
	iStartLevel = 1;
	iExtras = 0;
	iLastThing = 0;
	iLastModifier[1] = 0;
	iLastModifier[2] = 0;
	iLastModifier[3] = 0;
	iLastModifier[4] = 0;
	iLastThingSNES[1] = 0x00;
	iLastThingSNES[2] = 0x00;
	iLastThingSNES[3] = 0x00;
	iLastThingSNES[4] = 0x00;
	iLastModifierSNES = 0x00;
	iCopied = 0;
	iEditPoP = 0;
	iEditNote = 0;
	iEditGuardNr = 0;
	iEditGuardDir = 255;
	iEditGuardType = 1;
	iLoadXML = 0;
	snprintf (sEXEType, MAX_EXETYPE, "%s", "");
	iEXEType = -1;
	iInfo = 0;
	iModified = 0;
	iKidColorsBW = 1; /*** white ***/
	snprintf (sNativeFile[1], MAX_FILE, "%s", "");
	iMapOpen = 0;
	iMapHoverRoom = 0;
	iMapShowNumbers = 0;
	iMapEditPanel = 0;
	iMapSelTile = 1;
	iAutoUse = 0;
	iNativeColor = 0x01;
	iNativeMod = 1;
	iAutomaticSel = 1;
	iJumpSel = 1;
	iEventHover = 0;
	iHexOffset = 0;
	iHitOffset = 0;
	iHitNrChars = 0;
	iHexCursor = 0;
	iUserCode = 0;
	iIgnoreTab = 0;

	CheckSSE();
	CheckLatest();

	if (argc > 1)
	{
		for (iTemp = 1; iTemp <= argc - 1; iTemp++)
		{
			if ((strcmp (argv[iTemp], "-h") == 0) ||
				(strcmp (argv[iTemp], "-?") == 0) ||
				(strcmp (argv[iTemp], "--help") == 0))
			{
				ShowUsage();
			}
			else if ((strcmp (argv[iTemp], "-v") == 0) ||
				(strcmp (argv[iTemp], "--version") == 0))
			{
				printf ("%s %s\n", EDITOR_NAME, EDITOR_VERSION);
				exit (EXIT_NORMAL);
			}
			else if ((strcmp (argv[iTemp], "-x") == 0) ||
				(strcmp (argv[iTemp], "--xml") == 0))
			{
				iEditPoP = 1;
				PoP1Basics();
				for (iLevel = 0; iLevel <= 15; iLevel++)
					{ LoadLevel (iLevel); CallSave (1); }
				printf ("Exported all PoP1 levels to the"
					" \"" XML_DIR "\" directory.\n");
				exit (EXIT_NORMAL);
			}
			else if ((strcmp (argv[iTemp], "-y") == 0) ||
				(strcmp (argv[iTemp], "--import") == 0))
			{
				iLoadXML = 1;
			}
			else if ((strcmp (argv[iTemp], "-d") == 0) ||
				(strcmp (argv[iTemp], "--debug") == 0))
			{
				iDebug = 1;
			}
			else if ((strcmp (argv[iTemp], "-n") == 0) ||
				(strcmp (argv[iTemp], "--noaudio") == 0))
			{
				iNoAudio = 1;
			}
			else if ((strcmp (argv[iTemp], "-q") == 0) ||
				(strcmp (argv[iTemp], "--quiteloud") == 0))
			{
				iNoChomp = 0;
			}
			else if ((strcmp (argv[iTemp], "-i") == 0) ||
				(strcmp (argv[iTemp], "--improved") == 0))
			{
				snprintf (sCheat1, MAX_OPTION, "%s", "improved");
				iUserCode = 1;
			}
			else if ((strcmp (argv[iTemp], "-m") == 0) ||
				(strcmp (argv[iTemp], "--makinit") == 0))
			{
				snprintf (sCheat2, MAX_OPTION, "%s", "makinit");
			}
			else if ((strncmp (argv[iTemp], "-a=", 3) == 0) ||
				(strncmp (argv[iTemp], "--author=", 9) == 0))
			{
				GetOptionValue (argv[iTemp], sAuthor);
				if (iDebug == 1)
					printf ("[ INFO ] Using author name: %s\n", sAuthor);
			}
			else if ((strcmp (argv[iTemp], "-z") == 0) ||
				(strcmp (argv[iTemp], "--zoom") == 0))
			{
				iScale = 2;
			}
			else if ((strcmp (argv[iTemp], "-f") == 0) ||
				(strcmp (argv[iTemp], "--fullscreen") == 0))
			{
				iFullscreen = SDL_WINDOW_FULLSCREEN_DESKTOP;
			}
			else if ((strncmp (argv[iTemp], "-l=", 3) == 0) ||
				(strncmp (argv[iTemp], "--level=", 8) == 0))
			{
				GetOptionValue (argv[iTemp], sStartLevel);
				iStartLevel = atoi (sStartLevel);
			}
			else if ((strncmp (argv[iTemp], "-c=", 3) == 0) ||
				(strncmp (argv[iTemp], "--cheat=", 8) == 0))
			{
				GetOptionValue (argv[iTemp], sCheat1);
				GetOptionValue (argv[iTemp], sCheat2);
				iUserCode = 1;
				if (iDebug == 1)
					printf ("[ INFO ] Using cheat code: %s\n", sCheat1);
			}
			else if ((strcmp (argv[iTemp], "-1") == 0) ||
				(strcmp (argv[iTemp], "--pop1") == 0))
			{
				iEditPoP = 1;
			}
			else if ((strcmp (argv[iTemp], "-2") == 0) ||
				(strcmp (argv[iTemp], "--pop2") == 0))
			{
				iEditPoP = 2;
			}
			else if ((strcmp (argv[iTemp], "-3") == 0) ||
				(strcmp (argv[iTemp], "--snes1") == 0))
			{
				iEditPoP = 3;
			}
			else if ((strcmp (argv[iTemp], "-s") == 0) ||
				(strcmp (argv[iTemp], "--static") == 0))
			{
				iNoAnim = 1;
			}
			else if ((strcmp (argv[iTemp], "-k") == 0) ||
				(strcmp (argv[iTemp], "--keyboard") == 0))
			{
				iNoController = 1;
			}
			else if ((strncmp (argv[iTemp], "-e=", 3) == 0) ||
				(strncmp (argv[iTemp], "--exe=", 6) == 0))
			{
				GetOptionValue (argv[iTemp], sEXEType);
				/*** PoP1 for DOS ***/
				if (strcmp (sEXEType, "p0") == 0) { iEXEType = 0; iEXEPacked = 1; }
				if (strcmp (sEXEType, "u0") == 0) { iEXEType = 1; iEXEPacked = 0; }
				if (strcmp (sEXEType, "p3") == 0) { iEXEType = 2; iEXEPacked = 1; }
				if (strcmp (sEXEType, "u3") == 0) { iEXEType = 3; iEXEPacked = 0; }
				if (strcmp (sEXEType, "p4") == 0) { iEXEType = 4; iEXEPacked = 1; }
				if (strcmp (sEXEType, "u4") == 0) { iEXEType = 5; iEXEPacked = 0; }
				/*** PoP2 for DOS ***/
				if (strcmp (sEXEType, "F0") == 0) { iEXEType = 0; iEXEPacked = 0; }
				if (strcmp (sEXEType, "F1") == 0) { iEXEType = 1; iEXEPacked = 0; }
				if (strcmp (sEXEType, "IR") == 0) { iEXEType = 2; iEXEPacked = 0; }
				if (strcmp (sEXEType, "D0") == 0) { iEXEType = 3; iEXEPacked = 0; }
				if (strcmp (sEXEType, "D1") == 0) { iEXEType = 4; iEXEPacked = 0; }
				/*** PoP1 for SNES ***/
				if (strcmp (sEXEType, "JP") == 0) { iEXEType = 0; iEXEPacked = 0; }
				if (strcmp (sEXEType, "US") == 0) { iEXEType = 1; iEXEPacked = 0; }
				if (strcmp (sEXEType, "EU") == 0) { iEXEType = 2; iEXEPacked = 0; }
				if (iEXEType == -1)
				{
					printf ("[FAILED] Unknown executable type \"%s\"!\n", sEXEType);
					exit (EXIT_ERROR);
				}
			}
			else if ((strncmp (argv[iTemp], "-t=", 3) == 0) ||
				(strncmp (argv[iTemp], "--test=", 7) == 0))
			{
				cCurType = argv[iTemp][strlen (argv[iTemp]) - 1];
				if ((cCurType != 'b') && (cCurType != 'f') &&
					(cCurType != 'g') && (cCurType != 'h') &&
					(cCurType != 'i') && (cCurType != 'j') &&
					(cCurType != 'l') && (cCurType != 'm') &&
					(cCurType != 's') && (cCurType != 'u'))
				{
					printf ("[FAILED] Unknown env type \"%c\"!\n", cCurType);
					exit (EXIT_ERROR);
				}
				iEditPoP = 3;
				for (iTest = 1; iTest <= 48; iTest++)
				{
					printf ("[ INFO ] Tile %i:\n", iTest);
					UseTile (iTest, 12, 1, 1); /*** above space ***/
					UseTile (iTest, 12, 1, 2); /*** above pillar ***/
					UseTile (iTest, 12, 1, 3); /*** above wall ***/
					UseTile (iTest, 12, 1, 4); /*** above gate ***/
				}
				exit (EXIT_NORMAL);
			}
			else
			{
				ShowUsage();
			}
		}
	}
	srand ((unsigned)time(&tm));

	/*** Show the SDL version used for compiling and linking. ***/
	if (iDebug == 1)
	{
		SDL_VERSION (&verc);
		SDL_GetVersion (&verl);
		printf ("[ INFO ] Compiled with SDL %u.%u.%u, linked with SDL %u.%u.%u.\n",
			verc.major, verc.minor, verc.patch, verl.major, verl.minor, verl.patch);
	}

	CheckRequiredFiles();
	InitScreen();
	Quit();

	return 0;
}
/*****************************************************************************/
void CheckSSE (void)
/*****************************************************************************/
{
	if (SDL_HasSSE() == SDL_FALSE)
	{
		printf ("[ WARN ] Your CPU has no Streaming SIMD"
			" Extensions (SSE) features!\n");
	}
}
/*****************************************************************************/
void CheckLatest (void)
/*****************************************************************************/
{
	/* After using this function, sLatest is either empty or - if a newer
	 * version is available - contains the latest version number.
	 */

	CURL *curl;
	CURLcode res;
	FILE *fFile;
	int iFd;
	int iLine;
	int iEOF;
	char sLine[MAX_DATA + 2];
	char sValue[MAX_DATA + 2];
	int iMajor, iMinor, iPatch;

	/*** Default. ***/
	snprintf (sLatest, MAX_TEXT, "%s", "");

	curl = curl_easy_init();
	if (curl != NULL)
	{
		fFile = fopen ("latest_release.xml", "wb");
		curl_easy_setopt (curl, CURLOPT_URL, URL_LATEST);
		curl_easy_setopt (curl, CURLOPT_WRITEFUNCTION, WriteData);
		curl_easy_setopt (curl, CURLOPT_WRITEDATA, fFile);
		curl_easy_setopt (curl, CURLOPT_FAILONERROR, 1L);
		/* Without this, the Windows port will say "Peer certificate cannot be
		 * authenticated with given CA certificates!". This may be related to
		 * the (old?) cURL version.
		 */
		curl_easy_setopt (curl, CURLOPT_SSL_VERIFYPEER, 0L);
		/*** Without this, the connect timeout will be 300 seconds. ***/
		curl_easy_setopt (curl, CURLOPT_CONNECTTIMEOUT, 3L);
		res = curl_easy_perform (curl);
		curl_easy_cleanup (curl);
		fclose (fFile);
		if (res == CURLE_OK)
		{
			iFd = open ("latest_release.xml", O_RDONLY);
			if (iFd != -1)
			{
				iLine = 0;
				iMajor = 0; iMinor = 0; iPatch = 0; /*** Fallback. ***/
				do {
					iEOF = ReadLineFromFile (iFd, sLine, 1); iLine++;

					switch (iLine)
					{
						case 5: /*** major ***/
							substr (sLine, 7, strpos (sLine, "</major>", 0) - 7, sValue);
							iMajor = atoi (sValue); break;
						case 6: /*** minor ***/
							substr (sLine, 7, strpos (sLine, "</minor>", 0) - 7, sValue);
							iMinor = atoi (sValue); break;
						case 7: /*** patch ***/
							substr (sLine, 7, strpos (sLine, "</patch>", 0) - 7, sValue);
							iPatch = atoi (sValue); break;
					}
				} while (iEOF == 0);
				if ((iMajor > EDITOR_VERSION_MAJOR) ||
					((iMajor == EDITOR_VERSION_MAJOR) &&
					(iMinor > EDITOR_VERSION_MINOR)) ||
					((iMajor == EDITOR_VERSION_MAJOR) &&
					(iMinor == EDITOR_VERSION_MINOR) &&
					(iPatch > EDITOR_VERSION_PATCH)))
				{
					/*** A newer version is available. ***/
					if (iPatch == 0)
					{
						snprintf (sLatest, MAX_TEXT, "%i.%i", iMajor, iMinor);
					} else {
						snprintf (sLatest, MAX_TEXT, "%i.%i.%i", iMajor, iMinor, iPatch);
					}
				}
			}
		}
		unlink ("latest_release.xml");
	}
}
/*****************************************************************************/
void CheckRequiredFiles (void)
/*****************************************************************************/
{
	DIR *dDir;
	struct dirent *stDirent;
	char sExtension[100 + 2];
	int iFound;

	/*** PoP1 ***/
	if (access (LEVELS_DAT, R_OK|W_OK) == -1)
	{
		if (iEditPoP != 1)
		{
			printf ("[ WARN ] %s: %s!\n", LEVELS_DAT, strerror (errno));
			iPoP1 = 0;
		} else {
			/*** Started with "-1". ***/
			printf ("[FAILED] %s: %s!\n", LEVELS_DAT, strerror (errno));
			exit (EXIT_ERROR);
		}
	} else {
		iPoP1 = 1;
		CheckPlaytestFiles();
	}

	/*** PoP2 ***/
	if (access (PRINCE_DAT, R_OK|W_OK) == -1)
	{
		printf ("[ WARN ] %s: %s!\n", PRINCE_DAT, strerror (errno));
		iPoP2 = 0;
	} else { iPoP2 = 1; }

	/*** PoP1 for SNES ***/
	iFound = 0;
	dDir = opendir (SNES_DIR);
	if (dDir == NULL)
	{
		printf ("[ WARN ] %s: %s!\n", SNES_DIR, strerror (errno));
		iPoP1SNES = 0;
	} else {
		while ((stDirent = readdir (dDir)) != NULL)
		{
			if (iFound == 0)
			{
				if ((strcmp (stDirent->d_name, ".") != 0) &&
					(strcmp (stDirent->d_name, "..") != 0))
				{
					snprintf (sExtension, 100, "%s", strrchr (stDirent->d_name, '.'));
					if ((toupper (sExtension[1]) == 'S') &&
						(toupper (sExtension[2]) == 'M') &&
						(toupper (sExtension[3]) == 'C'))
						{ iFound = 1; } /*** Super Magicom ***/
					if ((toupper (sExtension[1]) == 'S') &&
						(toupper (sExtension[2]) == 'F') &&
						(toupper (sExtension[3]) == 'C'))
						{ iFound = 1; } /*** Super Famicom ***/
					if (iFound == 1)
					{
						snprintf (sSNESFile, MAX_FILE, "%s%s", SNES_DIR, stDirent->d_name);
						if (iDebug == 1)
						{
							printf ("[ INFO ] Found SMC file \"%s\".\n", stDirent->d_name);
						}
					}
				}
			}
		}
		if (iFound == 0)
		{
			printf ("[ WARN ] %s: Could not find a (.smc or .sfc) ROM file!\n",
				SNES_DIR);
			iPoP1SNES = 0;
		} else {
			if (access (sSNESFile, R_OK|W_OK) == -1)
			{
				printf ("[ WARN ] %s: %s!\n", sSNESFile, strerror (errno));
				iPoP1SNES = 0;
			} else { iPoP1SNES = 1; }
		}
	}
	closedir (dDir);

	/*** PR ***/
	if (((access (PR_EXECUTABLE, R_OK) == -1) &&
		((iPoP1 == 1) || (iPoP2 == 1))) ||
		((access (PR_RESOURCES, R_OK) == -1) && (iPoP1 == 1)) ||
		((access (PR_POP2, R_OK) == -1) && (iPoP2 == 1)))
	{
		printf ("[FAILED] %s or %s or %s: %s!\n", PR_EXECUTABLE, PR_RESOURCES,
			PR_POP2, strerror (errno));
		iPR = 0;
	} else { iPR = 1; }
}
