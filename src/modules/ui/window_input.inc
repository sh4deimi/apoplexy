/* Window initialization and input handling. */
/*****************************************************************************/
void PreventCPUEating (void)
/*****************************************************************************/
{
	gamespeed = REFRESH;
	while ((SDL_GetTicks() - looptime) < gamespeed)
	{
		SDL_Delay (10);
	}
	looptime = SDL_GetTicks();
}
/*****************************************************************************/
void InitScreenAction (char *sAction)
/*****************************************************************************/
{
	int iEventDoor;
	int iEventRoom;

	if (strcmp (sAction, "left") == 0)
	{
		switch (iScreen)
		{
			case 1:
				iSelected--;
				switch (iSelected)
				{
					case 0: iSelected = 10; break;
					case 10: iSelected = 20; break;
					case 20: iSelected = 30; break;
				}
				break;
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					if (iMovingRoom != 0)
					{
						if (iMovingNewX != 1) { iMovingNewX--; }
							else { iMovingNewX = 25; }
						PlaySound ("wav/cross.wav");
					}
				} else {
					if (iChangingBrokenSide != 1)
					{
						iChangingBrokenSide = 1;
					} else {
						if (iEditPoP != 2)
						{
							switch (iChangingBrokenRoom)
							{
								case 1: iChangingBrokenRoom = 4; break;
								case 5: iChangingBrokenRoom = 8; break;
								case 9: iChangingBrokenRoom = 12; break;
								case 13: iChangingBrokenRoom = 16; break;
								case 17: iChangingBrokenRoom = 20; break;
								case 21: iChangingBrokenRoom = 24; break;
								default: iChangingBrokenRoom--; break;
							}
						} else {
							switch (iChangingBrokenRoom)
							{
								case 1: iChangingBrokenRoom = 4; break;
								case 5: iChangingBrokenRoom = 8; break;
								case 9: iChangingBrokenRoom = 12; break;
								case 13: iChangingBrokenRoom = 16; break;
								case 17: iChangingBrokenRoom = 28; break;
								case 21: iChangingBrokenRoom = 32; break;
								case 25: iChangingBrokenRoom = 20; break;
								case 29: iChangingBrokenRoom = 24; break;
								default: iChangingBrokenRoom--; break;
							}
						}
					}
				}
				break;
			case 3:
				if (iEditPoP != 2)
				{
					iEventDoor = EventInfo (iChangeEvent, 2);
					switch (iEventDoor)
					{
						case 1: iEventDoor = 10; break;
						case 11: iEventDoor = 20; break;
						case 21: iEventDoor = 30; break;
						default: iEventDoor--; break;
					}
					if (iEventDoor > 20) { EventDoor (iEventDoor - 20, 3); }
						else if (iEventDoor > 10)
							{ EventDoor (iEventDoor - 10, 2); }
						else { EventDoor (iEventDoor, 1); }
				} else {
					iEventDoor = iPoP2DoorLocation[iChangeEvent];
					switch (iEventDoor)
					{
						case 0: iEventDoor = 9; break;
						case 10: iEventDoor = 19; break;
						case 20: iEventDoor = 29; break;
						default: iEventDoor--; break;
					}
					iPoP2DoorLocation[iChangeEvent] = iEventDoor;
					PlaySound ("wav/check_box.wav");
					iChanged++;
				}
				break;
		}
	}

	if (strcmp (sAction, "right") == 0)
	{
		switch (iScreen)
		{
			case 1:
				iSelected++;
				switch (iSelected)
				{
					case 11: iSelected = 1; break;
					case 21: iSelected = 11; break;
					case 31: iSelected = 21; break;
				}
				break;
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					if (iMovingRoom != 0)
					{
						if (iMovingNewX != 25) { iMovingNewX++; }
							else { iMovingNewX = 1; }
						PlaySound ("wav/cross.wav");
					}
				} else {
					if (iChangingBrokenSide != 2)
					{
						iChangingBrokenSide = 2;
					} else {
						if (iEditPoP != 2)
						{
							switch (iChangingBrokenRoom)
							{
								case 4: iChangingBrokenRoom = 1; break;
								case 8: iChangingBrokenRoom = 5; break;
								case 12: iChangingBrokenRoom = 9; break;
								case 16: iChangingBrokenRoom = 13; break;
								case 20: iChangingBrokenRoom = 17; break;
								case 24: iChangingBrokenRoom = 21; break;
								default: iChangingBrokenRoom++; break;
							}
						} else {
							switch (iChangingBrokenRoom)
							{
								case 4: iChangingBrokenRoom = 1; break;
								case 8: iChangingBrokenRoom = 5; break;
								case 12: iChangingBrokenRoom = 9; break;
								case 16: iChangingBrokenRoom = 13; break;
								case 20: iChangingBrokenRoom = 25; break;
								case 24: iChangingBrokenRoom = 29; break;
								case 28: iChangingBrokenRoom = 17; break;
								case 32: iChangingBrokenRoom = 21; break;
								default: iChangingBrokenRoom++; break;
							}
						}
					}
				}
				break;
			case 3:
				if (iEditPoP != 2)
				{
					iEventDoor = EventInfo (iChangeEvent, 2);
					switch (iEventDoor)
					{
						case 10: iEventDoor = 1; break;
						case 20: iEventDoor = 11; break;
						case 30: iEventDoor = 21; break;
						default: iEventDoor++; break;
					}
					if (iEventDoor > 20) { EventDoor (iEventDoor - 20, 3); }
						else if (iEventDoor > 10)
							{ EventDoor (iEventDoor - 10, 2); }
						else { EventDoor (iEventDoor, 1); }
				} else {
					iEventDoor = iPoP2DoorLocation[iChangeEvent];
					switch (iEventDoor)
					{
						case 9: iEventDoor = 0; break;
						case 19: iEventDoor = 10; break;
						case 29: iEventDoor = 20; break;
						default: iEventDoor++; break;
					}
					iPoP2DoorLocation[iChangeEvent] = iEventDoor;
					PlaySound ("wav/check_box.wav");
					iChanged++;
				}
				break;
		}
	}

	if (strcmp (sAction, "up") == 0)
	{
		switch (iScreen)
		{
			case 1:
				if (iSelected > 10) { iSelected-=10; }
					else { iSelected+=20; }
				break;
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					if (iMovingRoom != 0)
					{
						if (iMovingNewY != 1) { iMovingNewY--; }
							else { iMovingNewY = 24; }
						PlaySound ("wav/cross.wav");
					}
				} else {
					if (iChangingBrokenSide != 3)
					{
						iChangingBrokenSide = 3;
					} else {
						switch (iChangingBrokenRoom)
						{
							case 1: iChangingBrokenRoom = 21; break;
							case 2: iChangingBrokenRoom = 22; break;
							case 3: iChangingBrokenRoom = 23; break;
							case 4: iChangingBrokenRoom = 24; break;
							case 25: iChangingBrokenRoom = 29; break;
							case 26: iChangingBrokenRoom = 30; break;
							case 27: iChangingBrokenRoom = 31; break;
							case 28: iChangingBrokenRoom = 32; break;
							default: iChangingBrokenRoom -= 4; break;
						}
					}
				}
				break;
			case 3:
				if (iEditPoP != 2)
				{
					iEventDoor = EventInfo (iChangeEvent, 2);
					if (iEventDoor > 10) { iEventDoor-=10; }
						else { iEventDoor+=20; }
					if (iEventDoor > 20) { EventDoor (iEventDoor - 20, 3); }
						else if (iEventDoor > 10)
							{ EventDoor (iEventDoor - 10, 2); }
						else { EventDoor (iEventDoor, 1); }
				} else {
					if (iPoP2DoorLocation[iChangeEvent] > 9)
						{ iPoP2DoorLocation[iChangeEvent]-=10; }
							else { iPoP2DoorLocation[iChangeEvent]+=20; }
					PlaySound ("wav/check_box.wav");
					iChanged++;
				}
				break;
		}
	}

	if (strcmp (sAction, "down") == 0)
	{
		switch (iScreen)
		{
			case 1:
				if (iSelected <= 20) { iSelected+=10; }
					else { iSelected-=20; }
				break;
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					if (iMovingRoom != 0)
					{
						if (iMovingNewY != 24) { iMovingNewY++; }
							else { iMovingNewY = 1; }
						PlaySound ("wav/cross.wav");
					}
				} else {
					if (iChangingBrokenSide != 4)
					{
						iChangingBrokenSide = 4;
					} else {
						switch (iChangingBrokenRoom)
						{
							case 21: iChangingBrokenRoom = 1; break;
							case 22: iChangingBrokenRoom = 2; break;
							case 23: iChangingBrokenRoom = 3; break;
							case 24: iChangingBrokenRoom = 4; break;
							case 29: iChangingBrokenRoom = 25; break;
							case 30: iChangingBrokenRoom = 26; break;
							case 31: iChangingBrokenRoom = 27; break;
							case 32: iChangingBrokenRoom = 28; break;
							default: iChangingBrokenRoom += 4; break;
						}
					}
				}
				break;
			case 3:
				if (iEditPoP != 2)
				{
					iEventDoor = EventInfo (iChangeEvent, 2);
					if (iEventDoor <= 20) { iEventDoor+=10; }
						else { iEventDoor-=20; }
					if (iEventDoor > 20) { EventDoor (iEventDoor - 20, 3); }
						else if (iEventDoor > 10)
							{ EventDoor (iEventDoor - 10, 2); }
						else { EventDoor (iEventDoor, 1); }
				} else {
					if (iPoP2DoorLocation[iChangeEvent] <= 19)
						{ iPoP2DoorLocation[iChangeEvent]+=10; }
							else { iPoP2DoorLocation[iChangeEvent]-=20; }
					PlaySound ("wav/check_box.wav");
					iChanged++;
				}
				break;
		}
	}

	if (strcmp (sAction, "left bracket") == 0)
	{
		switch (iScreen)
		{
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					iMovingNewBusy = 0;
					switch (iMovingRoom)
					{
						case 0: iMovingRoom = iRooms; break;
						case 1: iMovingRoom = iRooms; break;
						default: iMovingRoom--; break;
					}
				}
				break;
			case 3:
				if (iEditPoP != 2)
				{
					iEventRoom = EventInfo (iChangeEvent, 1);
					if ((iEventRoom >= 2) && (iEventRoom <= 24))
					{
						EventRoom (iEventRoom - 1);
					} else {
						EventRoom (24);
					}
				} else {
					if (iPoP2DoorRoom[iChangeEvent] > 1)
					{
						iPoP2DoorRoom[iChangeEvent]--;
					} else {
						iPoP2DoorRoom[iChangeEvent] = 32;
					}
					PlaySound ("wav/check_box.wav");
					iChanged++;
				}
				break;
		}
	}

	if (strcmp (sAction, "right bracket") == 0)
	{
		switch (iScreen)
		{
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					iMovingNewBusy = 0;
					switch (iMovingRoom)
					{
						case 0: iMovingRoom = 1; break;
						case 24:
							if (iEditPoP != 2) { iMovingRoom = 1; }
								else { iMovingRoom++; } break;
						case 32: iMovingRoom = 1; break;
						default: iMovingRoom++; break;
					}
				}
				break;
			case 3:
				if (iEditPoP != 2)
				{
					iEventRoom = EventInfo (iChangeEvent, 1);
					if ((iEventRoom >= 1) && (iEventRoom <= 23))
					{
						EventRoom (iEventRoom + 1);
					} else {
						EventRoom (1);
					}
				} else {
					if (iPoP2DoorRoom[iChangeEvent] < 32)
					{
						iPoP2DoorRoom[iChangeEvent]++;
					} else {
						iPoP2DoorRoom[iChangeEvent] = 1;
					}
					PlaySound ("wav/check_box.wav");
					iChanged++;
				}
				break;
		}
	}

	if (strcmp (sAction, "enter") == 0)
	{
		switch (iScreen)
		{
			case 1:
				ChangePos (iSelected, ascreen);
				break;
			case 2:
				if (iBrokenRoomLinks == 0)
				{
					if (iMovingRoom != 0)
					{
						if (iRoomArray[iMovingNewX][iMovingNewY] == 0)
						{
							RemoveOldRoom();
							AddNewRoom (iMovingNewX, iMovingNewY, iMovingRoom);
							iChanged++;
						}
						iMovingRoom = 0; iMovingNewBusy = 0;
					}
				} else {
					LinkPlus();
				}
				break;
		}
	}

	if (strcmp (sAction, "env") == 0)
	{
		switch (iEditPoP)
		{
			case 1:
				if ((strcmp (sEXEType, "missing") != 0) &&
					(strcmp (sEXEType, "unknown") != 0))
				{
					EXELoad_F2_1();
					switch (cCurType)
					{
						case 'd':
							cCurType = 'p'; iEXEEnv[(int)luLevelNr] = 1; break;
						case 'p':
							cCurType = 'd'; iEXEEnv[(int)luLevelNr] = 0; break;
					}
					EXESave_F2_1();
					PlaySound ("wav/extras.wav");
				} else {
					printf ("[ INFO ] %s does not exist or has an unknown"
						" executable type.\n", POP1_EXECUTABLE);
				}
				break;
			case 2:
				switch (iEXEEnvPoP2)
				{
					case 0x01: iEXEEnvPoP2 = 0x02; cCurType = 't'; break;
					case 0x02: iEXEEnvPoP2 = 0x03; cCurType = 'c'; break;
					case 0x03: iEXEEnvPoP2 = 0x04; cCurType = 'r'; break;
					case 0x04: iEXEEnvPoP2 = 0x05; cCurType = 'o'; break;
					case 0x05: iEXEEnvPoP2 = 0x06; cCurType = 'o'; break;
					case 0x06: iEXEEnvPoP2 = 0x01; cCurType = 'o'; break;
				}
				iChanged++;
				PlaySound ("wav/extras.wav");
				break;
			case 3:
				EXELoad_F2_3();
				switch (cCurType)
				{
					case 'b':
						cCurType = 'f';
						iEXEEnvL[luLevelNr] = 0x01;
						iEXEEnvO[luLevelNr] = 0x01;
						iEXEEnvF[luLevelNr] = 50572;
						break;
					case 'f':
						cCurType = 's';
						iEXEEnvL[luLevelNr] = 0x02;
						iEXEEnvO[luLevelNr] = 0x02;
						iEXEEnvF[luLevelNr] = 50580;
						break;
					case 's':
						cCurType = 'l';
						iEXEEnvL[luLevelNr] = 0x03;
						iEXEEnvO[luLevelNr] = 0x03;
						iEXEEnvF[luLevelNr] = 50588;
						break;
					case 'l':
						cCurType = 'g';
						iEXEEnvL[luLevelNr] = 0x04;
						iEXEEnvO[luLevelNr] = 0x04;
						iEXEEnvF[luLevelNr] = 50596;
						break;
					case 'g':
						cCurType = 'u';
						iEXEEnvL[luLevelNr] = 0x05;
						iEXEEnvO[luLevelNr] = 0x05;
						iEXEEnvF[luLevelNr] = 50604;
						break;
					case 'u':
						cCurType = 'm';
						iEXEEnvL[luLevelNr] = 0x06;
						iEXEEnvO[luLevelNr] = 0x06;
						iEXEEnvF[luLevelNr] = 50612;
						break;
					case 'm':
						cCurType = 'h';
						iEXEEnvL[luLevelNr] = 0x07;
						iEXEEnvO[luLevelNr] = 0x07;
						iEXEEnvF[luLevelNr] = 50620;
						break;
					case 'h':
						cCurType = 'j';
						iEXEEnvL[luLevelNr] = 0x08;
						iEXEEnvO[luLevelNr] = 0x08;
						iEXEEnvF[luLevelNr] = 50620;
						break;
					case 'j':
						cCurType = 'i';
						iEXEEnvL[luLevelNr] = 0x09;
						iEXEEnvO[luLevelNr] = 0x06; /*** It uses marble. ***/
						iEXEEnvF[luLevelNr] = 50612;
						break;
					case 'i':
						cCurType = 'b';
						iEXEEnvL[luLevelNr] = 0x00;
						iEXEEnvO[luLevelNr] = 0x00;
						iEXEEnvF[luLevelNr] = 50564;
						break;
				}
				EXESave_F2_3();
				ForceSpecialsToMatchEnv();
				GiveAnimationGroups();
				PlaySound ("wav/extras.wav");
				break;
		}
	}
}
/*****************************************************************************/
void InitScreen (void)
/*****************************************************************************/
{
	SDL_Event event;
	SDL_Surface *imgicon;
	SDL_AudioSpec fmt;
	int iTemp2;
	int iOldXPos, iOldYPos;
	const Uint8 *keystate;
	SDL_Rect barbox;
	Uint32 newticks;
	Uint32 oldticks;
	char sImage[MAX_IMG + 2];
	int iTemp;
	int iJoyNr;
	int iXJoy1, iYJoy1, iXJoy2, iYJoy2;
	int iBackTemp;
	char sBackTemp[7 + 2];
	int iTileNr;
	int iBack;
	int iButton;
	char sFileName[MAX_FILE + 2];
	char sSixBit[7 + 2];
	char sEXELoc[MAX_FILE + 2];
	int iYesNo;
	/***/
	DIR *dDir;
	struct dirent *stDirent;
	char sString[MAX_DATA + 2];
	unsigned long luGroup, luVariant;

	/*** Used for looping. ***/
	int iSixBitLoop;
	int iLoopFrame;

	if (SDL_Init (SDL_INIT_AUDIO|SDL_INIT_VIDEO|
		SDL_INIT_GAMECONTROLLER|SDL_INIT_HAPTIC) < 0)
	{
		printf ("[FAILED] Unable to init SDL: %s!\n", SDL_GetError());
		exit (EXIT_ERROR);
	}
	atexit (SDL_Quit);

	/*** main window ***/
	window = SDL_CreateWindow (EDITOR_NAME " " EDITOR_VERSION,
		SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
		(WINDOW_WIDTH) * iScale, (WINDOW_HEIGHT) * iScale, iFullscreen);
	if (window == NULL)
	{
		printf ("[FAILED] Unable to create main window: %s!\n", SDL_GetError());
		exit (EXIT_ERROR);
	}
	iWindowID = SDL_GetWindowID (window);
	iActiveWindowID = iWindowID;
	ascreen = SDL_CreateRenderer (window, -1, 0);
	if (ascreen == NULL)
	{
		printf ("[FAILED] Unable to set video mode: %s!\n", SDL_GetError());
		exit (EXIT_ERROR);
	}

	/*** Map window ***/
	windowmap = SDL_CreateWindow ("Map", SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED, 1291, 858, SDL_WINDOW_HIDDEN);
	if (windowmap == NULL)
	{
		printf ("[FAILED] Unable to create Map window: %s!\n", SDL_GetError());
		exit (EXIT_ERROR);
	}
	iWindowMapID = SDL_GetWindowID (windowmap);
	mscreen = SDL_CreateRenderer (windowmap, -1, 0);
	if (mscreen == NULL)
	{
		printf ("[FAILED] Unable to set video mode: %s!\n", SDL_GetError());
		exit (EXIT_ERROR);
	}

	/*** Some people may prefer linear, but we're going old school. ***/
	SDL_SetHint (SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
	if (iFullscreen != 0)
	{
		SDL_RenderSetLogicalSize (ascreen, (WINDOW_WIDTH) * iScale,
			(WINDOW_HEIGHT) * iScale);
	}

	if (TTF_Init() == -1)
	{
		exit (EXIT_ERROR);
	}

	LoadFonts();

	curArrow = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_ARROW);
	curWait = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_WAIT);
	curHand = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_HAND);
	curText = SDL_CreateSystemCursor (SDL_SYSTEM_CURSOR_IBEAM);

	if (iNoAudio != 1)
	{
		PrIfDe ("[  OK  ] Initializing Audio\n");
		fmt.freq = 44100;
		fmt.format = AUDIO_S16;
		fmt.channels = 2;
		fmt.samples = 512;
		fmt.callback = MixAudio;
		fmt.userdata = NULL;
		if (SDL_OpenAudio (&fmt, NULL) < 0)
		{
			printf ("[FAILED] Unable to open audio: %s!\n", SDL_GetError());
			exit (EXIT_ERROR);
		}
		SDL_PauseAudio (0);
	}

	/*** main window icon ***/
	snprintf (sImage, MAX_IMG, "%s%s", PNG_VARIOUS, "apoplexy_icon.png");
	imgicon = IMG_Load (sImage);
	SDL_SetWindowIcon (window, imgicon);

	/*** Map window icon ***/
	snprintf (sImage, MAX_IMG, "%s%s", PNG_VARIOUS, "map_icon.png");
	imgicon = IMG_Load (sImage);
	SDL_SetWindowIcon (windowmap, imgicon);

	/*** Open the first available controller. ***/
	iController = 0;
	if (iNoController != 1)
	{
		for (iJoyNr = 0; iJoyNr < SDL_NumJoysticks(); iJoyNr++)
		{
			if (SDL_IsGameController (iJoyNr))
			{
				controller = SDL_GameControllerOpen (iJoyNr);
				if (controller)
				{
					snprintf (sControllerName, MAX_CON, "%s",
						SDL_GameControllerName (controller));
					if (iDebug == 1)
					{
						printf ("[ INFO ] Found a controller \"%s\"; \"%s\".\n",
							sControllerName, SDL_GameControllerNameForIndex (iJoyNr));
					}
					joystick = SDL_GameControllerGetJoystick (controller);
					iController = 1;

					/*** Just for fun, use haptic. ***/
					if (SDL_JoystickIsHaptic (joystick))
					{
						haptic = SDL_HapticOpenFromJoystick (joystick);
						if (SDL_HapticRumbleInit (haptic) == 0)
						{
							SDL_HapticRumblePlay (haptic, 1.0, 1000);
						} else {
							printf ("[ WARN ] Could not initialize the haptic device: %s\n",
								SDL_GetError());
						}
					} else {
						PrIfDe ("[ INFO ] The game controller is not haptic.\n");
					}
				} else {
					printf ("[ WARN ] Could not open game controller %i: %s\n",
						iController, SDL_GetError());
				}
			}
		}
		if (iController != 1) { PrIfDe ("[ INFO ] No controller found.\n"); }
	} else {
		PrIfDe ("[ INFO ] Using keyboard and mouse.\n");
	}

	/*** PoP select ***/
	if (iEditPoP == 0)
	{
		PreLoad (PNG_VARIOUS, "PoP1_PoP2.png", &imgpop);
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "PoP1_disabled.png", &imgpop1dis);
			PreLoad (PNG_VARIOUS, "PoP1_off.png", &imgpop1off);
			PreLoad (PNG_VARIOUS, "PoP1_on.png", &imgpop1on);
			PreLoad (PNG_VARIOUS, "PoP2_disabled.png", &imgpop2dis);
			PreLoad (PNG_VARIOUS, "PoP2_off.png", &imgpop2off);
			PreLoad (PNG_VARIOUS, "PoP2_on.png", &imgpop2on);
			PreLoad (PNG_VARIOUS, "PoP1SNES_disabled.png", &imgpop1snesdis);
			PreLoad (PNG_VARIOUS, "PoP1SNES_off.png", &imgpop1snesoff);
			PreLoad (PNG_VARIOUS, "PoP1SNES_on.png", &imgpop1sneson);
			/***/
			PreLoad (PNG_BUTTONS, "Download1.png", &imgdownload1[1]);
			PreLoad (PNG_BUTTONS, "sel_Download1.png", &imgdownload1[2]);
			PreLoad (PNG_BUTTONS, "Download2.png", &imgdownload2[1]);
			PreLoad (PNG_BUTTONS, "sel_Download2.png", &imgdownload2[2]);
			PreLoad (PNG_BUTTONS, "Download3.png", &imgdownload3[1]);
			PreLoad (PNG_BUTTONS, "sel_Download3.png", &imgdownload3[2]);
		} else {
			PreLoad (PNG_CONTROLLER, "PoP1_disabled.png", &imgpop1dis);
			PreLoad (PNG_CONTROLLER, "PoP1_off.png", &imgpop1off);
			PreLoad (PNG_CONTROLLER, "PoP1_on.png", &imgpop1on);
			PreLoad (PNG_CONTROLLER, "PoP2_disabled.png", &imgpop2dis);
			PreLoad (PNG_CONTROLLER, "PoP2_off.png", &imgpop2off);
			PreLoad (PNG_CONTROLLER, "PoP2_on.png", &imgpop2on);
			PreLoad (PNG_CONTROLLER, "PoP1SNES_disabled.png", &imgpop1snesdis);
			PreLoad (PNG_CONTROLLER, "PoP1SNES_off.png", &imgpop1snesoff);
			PreLoad (PNG_CONTROLLER, "PoP1SNES_on.png", &imgpop1sneson);
			/***/
			PreLoad (PNG_CONTROLLER, "Download1.png", &imgdownload1[1]);
			PreLoad (PNG_CONTROLLER, "sel_Download1.png", &imgdownload1[2]);
			PreLoad (PNG_CONTROLLER, "Download2.png", &imgdownload2[1]);
			PreLoad (PNG_CONTROLLER, "sel_Download2.png", &imgdownload2[2]);
			PreLoad (PNG_CONTROLLER, "Download3.png", &imgdownload3[1]);
			PreLoad (PNG_CONTROLLER, "sel_Download3.png", &imgdownload3[2]);
		}
		PreLoad (PNG_VARIOUS, "PR_problem.png", &imgprprob);
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "controller_no.png", &imgcontroller);
		} else {
			PreLoad (PNG_VARIOUS, "controller_yes.png", &imgcontroller);
		}
		PreLoad (PNG_VARIOUS, "upgrade_available.png", &imgupgrade);
		PoP1OrPoP2();
		PlaySound ("wav/ok_close.wav");
	}

	/*** loading ***/
	SDL_SetCursor (curWait);
	PreLoad (PNG_VARIOUS, "black.png", &imgblack);
	PreLoad (PNG_VARIOUS, "hourglass.png", &imghourglass);
	PreLoad (PNG_VARIOUS, "hourglass_sprite.png", &imghourglasssprite);
	PreLoad (PNG_VARIOUS, "sand_sprite.png", &imgsandsprite);
	ShowImage (-4, (int[]){1, 0, 0, 0}, ascreen, 31, 0, 0, 692, 455);
	ShowImage (-4, (int[]){2, 0, 0, 0}, ascreen, 46, 0, 0, 93, 89);
	SDL_SetRenderDrawColor (ascreen, 0x22, 0x22, 0x22, SDL_ALPHA_OPAQUE);
	barbox.x = 10 * iScale;
	barbox.y = 10 * iScale;
	barbox.w = 20 * iScale;
	barbox.h = 435 * iScale;
	SDL_RenderFillRect (ascreen, &barbox);
	iHourglassFrame = 1;
	iSandFrame = 1;

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);

	/*****************************/
	/* Preload all other images. */
	/*****************************/

	iPreLoaded = 0;
	iCurrentBarHeight = 0;
	iStartMilli = SDL_GetTicks();
	switch (iEditPoP)
	{
		/*** These values can be obtained via debug mode. ***/
		case 1: iNrToPreLoad = 925; break;
		case 2: iNrToPreLoad = 872; break;
		case 3: iNrToPreLoad = 4961; break;
	}

	/*** locations; dungeon ***/
	if (iEditPoP == 1)
	{
		PreLoadSet (PNG_DUNGEON, 'd', "0_0", imgd0_0);
		PreLoadSet (PNG_DUNGEON, 'd', "0_1", imgd0_1);
		PreLoadSet (PNG_DUNGEON, 'd', "0_2", imgd0_2);
		PreLoadSet (PNG_DUNGEON, 'd', "0_3", imgd0_3);
		PreLoadSet (PNG_DUNGEON, 'd', "0_255", imgd0_255);
		PreLoadSet (PNG_DUNGEON, 'd', "1_0", imgd1_0);
		PreLoadSet (PNG_DUNGEON, 'd', "1_1", imgd1_1);
		PreLoadSet (PNG_DUNGEON, 'd', "1_2", imgd1_2);
		PreLoadSet (PNG_DUNGEON, 'd', "1_3", imgd1_3);
		PreLoadSet (PNG_DUNGEON, 'd', "1_255", imgd1_255);
		PreLoadSet (PNG_DUNGEON, 'd', "2_0", imgd2_0);
		PreLoadSet (PNG_DUNGEON, 'd', "2_1", imgd2_1);
		PreLoadSet (PNG_DUNGEON, 'd', "2_2", imgd2_2);
		PreLoadSet (PNG_DUNGEON, 'd', "2_3", imgd2_3);
		PreLoadSet (PNG_DUNGEON, 'd', "2_4", imgd2_4);
		PreLoadSet (PNG_DUNGEON, 'd', "2_5", imgd2_5);
		PreLoadSet (PNG_DUNGEON, 'd', "2_6", imgd2_6);
		PreLoadSet (PNG_DUNGEON, 'd', "2_7", imgd2_7);
		PreLoadSet (PNG_DUNGEON, 'd', "2_8", imgd2_8);
		PreLoadSet (PNG_DUNGEON, 'd', "2_9", imgd2_9);
		PreLoadSet (PNG_DUNGEON, 'd', "3_0", imgd3_0);
		PreLoadSet (PNG_DUNGEON, 'd', "4_0", imgd4_0);
		PreLoadSet (PNG_DUNGEON, 'd', "4_1", imgd4_1);
		PreLoadSet (PNG_DUNGEON, 'd', "5_0", imgd5_0);
		PreLoadSet (PNG_DUNGEON, 'd', "6", imgd6);
		PreLoadSet (PNG_DUNGEON, 'd', "7_0", imgd7_0);
		PreLoadSet (PNG_DUNGEON, 'd', "7_1", imgd7_1);
		PreLoadSet (PNG_DUNGEON, 'd', "7_2", imgd7_2);
		PreLoadSet (PNG_DUNGEON, 'd', "7_3", imgd7_3);
		PreLoadSet (PNG_DUNGEON, 'd', "8_0", imgd8_0);
		PreLoadSet (PNG_DUNGEON, 'd', "9_0", imgd9_0);
		PreLoadSet (PNG_DUNGEON, 'd', "10_0", imgd10_0);
		PreLoadSet (PNG_DUNGEON, 'd', "10_1", imgd10_1);
		PreLoadSet (PNG_DUNGEON, 'd', "10_2", imgd10_2);
		PreLoadSet (PNG_DUNGEON, 'd', "10_3", imgd10_3);
		PreLoadSet (PNG_DUNGEON, 'd', "10_4", imgd10_4);
		PreLoadSet (PNG_DUNGEON, 'd', "10_5", imgd10_5);
		PreLoadSet (PNG_DUNGEON, 'd', "10_6", imgd10_6);
		PreLoadSet (PNG_DUNGEON, 'd', "11_0", imgd11_0);
		PreLoadSet (PNG_DUNGEON, 'd', "12_0", imgd12_0);
		PreLoadSet (PNG_DUNGEON, 'd', "12_1", imgd12_1);
		PreLoadSet (PNG_DUNGEON, 'd', "12_2", imgd12_2);
		PreLoadSet (PNG_DUNGEON, 'd', "12_3", imgd12_3);
		PreLoadSet (PNG_DUNGEON, 'd', "12_4", imgd12_4);
		PreLoadSet (PNG_DUNGEON, 'd', "12_5", imgd12_5);
		PreLoadSet (PNG_DUNGEON, 'd', "12_6", imgd12_6);
		PreLoadSet (PNG_DUNGEON, 'd', "12_7", imgd12_7);
		PreLoadSet (PNG_DUNGEON, 'd', "13_0", imgd13_0);
		PreLoadSet (PNG_DUNGEON, 'd', "14_0", imgd14_0);
		PreLoadSet (PNG_DUNGEON, 'd', "15", imgd15);
		PreLoadSet (PNG_DUNGEON, 'd', "16_0", imgd16_0);
		PreLoadSet (PNG_DUNGEON, 'd', "17_0", imgd17_0);
		PreLoadSet (PNG_DUNGEON, 'd', "18_0", imgd18_0);
		PreLoadSet (PNG_DUNGEON, 'd', "18_1", imgd18_1);
		PreLoadSet (PNG_DUNGEON, 'd', "18_2", imgd18_2);
		PreLoadSet (PNG_DUNGEON, 'd', "18_3", imgd18_3);
		PreLoadSet (PNG_DUNGEON, 'd', "18_4", imgd18_4);
		PreLoadSet (PNG_DUNGEON, 'd', "18_5", imgd18_5);
		PreLoadSet (PNG_DUNGEON, 'd', "19_0", imgd19_0);
		PreLoadSet (PNG_DUNGEON, 'd', "20_0", imgd20_0);
		PreLoadSet (PNG_DUNGEON, 'd', "20_1", imgd20_1);
		PreLoadSet (PNG_DUNGEON, 'd', "21_0", imgd21_0);
		PreLoadSet (PNG_DUNGEON, 'd', "22_0", imgd22_0);
		PreLoadSet (PNG_DUNGEON, 'd', "23_0", imgd23_0);
		PreLoadSet (PNG_DUNGEON, 'd', "24_0", imgd24_0);
		PreLoadSet (PNG_DUNGEON, 'd', "25_0", imgd25_0);
		PreLoadSet (PNG_DUNGEON, 'd', "26_0", imgd26_0);
		PreLoadSet (PNG_DUNGEON, 'd', "27_0", imgd27_0);
		PreLoadSet (PNG_DUNGEON, 'd', "28_0", imgd28_0);
		PreLoadSet (PNG_DUNGEON, 'd', "29_0", imgd29_0);
		PreLoadSet (PNG_DUNGEON, 'd', "30_0", imgd30_0);
		PreLoadSet (PNG_DUNGEON, 'd', "43_0", imgd43_0);
		PreLoad (PNG_DUNGEON, "d_19_0_sprite.png", &spriteflamed1);
		PreLoad (PNG_DUNGEON, "d_30_0_sprite.png", &spriteflamed2);
		PreLoad (PNG_DUNGEON, "d_18_0_sprite.png", &spritechomperd);
		PreLoad (PNG_DUNGEON, "d_sel_18_0_sprite.png", &spritechomperdsel);
		PreLoad (PNG_DUNGEON, "d_22_0_sprite.png", &spriteswordd);
		PreLoad (PNG_DUNGEON, "d_sel_22_0_sprite.png", &spritesworddsel);

		/*** native ***/
		PreLoadSet (PNG_DUNGEON, 'd', "0_4", imgd0_4);
		PreLoadSet (PNG_DUNGEON, 'd', "0_5", imgd0_5);
		PreLoadSet (PNG_DUNGEON, 'd', "0_12", imgd0_12);
		PreLoadSet (PNG_DUNGEON, 'd', "0_13", imgd0_13);
		PreLoadSet (PNG_DUNGEON, 'd', "0_50", imgd0_50);
		PreLoadSet (PNG_DUNGEON, 'd', "0_51", imgd0_51);
		PreLoadSet (PNG_DUNGEON, 'd', "0_52", imgd0_52);
		PreLoadSet (PNG_DUNGEON, 'd', "0_53", imgd0_53);
		PreLoadSet (PNG_DUNGEON, 'd', "1_4", imgd1_4);
		PreLoadSet (PNG_DUNGEON, 'd', "1_5", imgd1_5);
		PreLoadSet (PNG_DUNGEON, 'd', "1_6", imgd1_6);
		PreLoadSet (PNG_DUNGEON, 'd', "1_7", imgd1_7);
		PreLoadSet (PNG_DUNGEON, 'd', "1_8", imgd1_8);
		PreLoadSet (PNG_DUNGEON, 'd', "1_9", imgd1_9);
		PreLoadSet (PNG_DUNGEON, 'd', "1_13", imgd1_13);
		PreLoadSet (PNG_DUNGEON, 'd', "1_14", imgd1_14);
		PreLoadSet (PNG_DUNGEON, 'd', "1_50", imgd1_50);
		PreLoadSet (PNG_DUNGEON, 'd', "1_51", imgd1_51);
		PreLoadSet (PNG_DUNGEON, 'd', "1_52", imgd1_52);
		PreLoadSet (PNG_DUNGEON, 'd', "1_53", imgd1_53);
		PreLoadSet (PNG_DUNGEON, 'd', "19", imgd19);
		PreLoadSet (PNG_DUNGEON, 'd', "20_4", imgd20_4);
		PreLoadSet (PNG_DUNGEON, 'd', "20_6", imgd20_6);
		PreLoadSet (PNG_DUNGEON, 'd', "20_12", imgd20_12);
		PreLoadSet (PNG_DUNGEON, 'd', "20_14", imgd20_14);
		PreLoadSet (PNG_DUNGEON, 'd', "23", imgd23);
		PreLoadSet (PNG_DUNGEON, 'd', "24", imgd24);
		PreLoadSet (PNG_DUNGEON, 'd', "30", imgd30);
		PreLoadSet (PNG_DUNGEON, 'd', "31_0", imgd31_0);
		PreLoad (PNG_DUNGEON, "d_19_sprite.png", &spriteflamed3);
		PreLoad (PNG_DUNGEON, "d_30_sprite.png", &spriteflamed4);
	}

	/*** locations; palace ***/
	if (iEditPoP == 1)
	{
		PreLoadSet (PNG_PALACE, 'p', "0_0", imgp0_0);
		PreLoadSet (PNG_PALACE, 'p', "0_1", imgp0_1);
		PreLoadSet (PNG_PALACE, 'p', "0_2", imgp0_2);
		PreLoadSet (PNG_PALACE, 'p', "0_3", imgp0_3);
		PreLoadSet (PNG_PALACE, 'p', "0_255", imgp0_255);
		PreLoadSet (PNG_PALACE, 'p', "1_0", imgp1_0);
		PreLoadSet (PNG_PALACE, 'p', "1_1", imgp1_1);
		PreLoadSet (PNG_PALACE, 'p', "1_2", imgp1_2);
		PreLoadSet (PNG_PALACE, 'p', "1_3", imgp1_3);
		PreLoadSet (PNG_PALACE, 'p', "1_255", imgp1_255);
		PreLoadSet (PNG_PALACE, 'p', "2_0", imgp2_0);
		PreLoadSet (PNG_PALACE, 'p', "2_1", imgp2_1);
		PreLoadSet (PNG_PALACE, 'p', "2_2", imgp2_2);
		PreLoadSet (PNG_PALACE, 'p', "2_3", imgp2_3);
		PreLoadSet (PNG_PALACE, 'p', "2_4", imgp2_4);
		PreLoadSet (PNG_PALACE, 'p', "2_5", imgp2_5);
		PreLoadSet (PNG_PALACE, 'p', "2_6", imgp2_6);
		PreLoadSet (PNG_PALACE, 'p', "2_7", imgp2_7);
		PreLoadSet (PNG_PALACE, 'p', "2_8", imgp2_8);
		PreLoadSet (PNG_PALACE, 'p', "2_9", imgp2_9);
		PreLoadSet (PNG_PALACE, 'p', "3_0", imgp3_0);
		PreLoadSet (PNG_PALACE, 'p', "4_0", imgp4_0);
		PreLoadSet (PNG_PALACE, 'p', "4_1", imgp4_1);
		PreLoadSet (PNG_PALACE, 'p', "5_0", imgp5_0);
		PreLoadSet (PNG_PALACE, 'p', "6", imgp6);
		PreLoadSet (PNG_PALACE, 'p', "7_0", imgp7_0);
		PreLoadSet (PNG_PALACE, 'p', "7_1", imgp7_1);
		PreLoadSet (PNG_PALACE, 'p', "7_2", imgp7_2);
		PreLoadSet (PNG_PALACE, 'p', "7_3", imgp7_3);
		PreLoadSet (PNG_PALACE, 'p', "8_0", imgp8_0);
		PreLoadSet (PNG_PALACE, 'p', "9_0", imgp9_0);
		PreLoadSet (PNG_PALACE, 'p', "10_0", imgp10_0);
		PreLoadSet (PNG_PALACE, 'p', "10_1", imgp10_1);
		PreLoadSet (PNG_PALACE, 'p', "10_2", imgp10_2);
		PreLoadSet (PNG_PALACE, 'p', "10_3", imgp10_3);
		PreLoadSet (PNG_PALACE, 'p', "10_4", imgp10_4);
		PreLoadSet (PNG_PALACE, 'p', "10_5", imgp10_5);
		PreLoadSet (PNG_PALACE, 'p', "10_6", imgp10_6);
		PreLoadSet (PNG_PALACE, 'p', "11_0", imgp11_0);
		PreLoadSet (PNG_PALACE, 'p', "12_0", imgp12_0);
		PreLoadSet (PNG_PALACE, 'p', "12_1", imgp12_1);
		PreLoadSet (PNG_PALACE, 'p', "12_2", imgp12_2);
		PreLoadSet (PNG_PALACE, 'p', "12_3", imgp12_3);
		PreLoadSet (PNG_PALACE, 'p', "12_4", imgp12_4);
		PreLoadSet (PNG_PALACE, 'p', "12_5", imgp12_5);
		PreLoadSet (PNG_PALACE, 'p', "12_6", imgp12_6);
		PreLoadSet (PNG_PALACE, 'p', "12_7", imgp12_7);
		PreLoadSet (PNG_PALACE, 'p', "13_0", imgp13_0);
		PreLoadSet (PNG_PALACE, 'p', "14_0", imgp14_0);
		PreLoadSet (PNG_PALACE, 'p', "15", imgp15);
		PreLoadSet (PNG_PALACE, 'p', "16_0", imgp16_0);
		PreLoadSet (PNG_PALACE, 'p', "17_0", imgp17_0);
		PreLoadSet (PNG_PALACE, 'p', "18_0", imgp18_0);
		PreLoadSet (PNG_PALACE, 'p', "18_1", imgp18_1);
		PreLoadSet (PNG_PALACE, 'p', "18_2", imgp18_2);
		PreLoadSet (PNG_PALACE, 'p', "18_3", imgp18_3);
		PreLoadSet (PNG_PALACE, 'p', "18_4", imgp18_4);
		PreLoadSet (PNG_PALACE, 'p', "18_5", imgp18_5);
		PreLoadSet (PNG_PALACE, 'p', "19_0", imgp19_0);
		PreLoadSet (PNG_PALACE, 'p', "20_0", imgp20_0);
		PreLoadSet (PNG_PALACE, 'p', "20_1", imgp20_1);
		PreLoadSet (PNG_PALACE, 'p', "21_0", imgp21_0);
		PreLoadSet (PNG_PALACE, 'p', "22_0", imgp22_0);
		PreLoadSet (PNG_PALACE, 'p', "23_0", imgp23_0);
		PreLoadSet (PNG_PALACE, 'p', "24_0", imgp24_0);
		PreLoadSet (PNG_PALACE, 'p', "25_0", imgp25_0);
		PreLoadSet (PNG_PALACE, 'p', "26_0", imgp26_0);
		PreLoadSet (PNG_PALACE, 'p', "27_0", imgp27_0);
		PreLoadSet (PNG_PALACE, 'p', "28_0", imgp28_0);
		PreLoadSet (PNG_PALACE, 'p', "29_0", imgp29_0);
		PreLoadSet (PNG_PALACE, 'p', "30_0", imgp30_0);
		PreLoadSet (PNG_PALACE, 'p', "43_0", imgp43_0);
		PreLoad (PNG_PALACE, "p_19_0_sprite.png", &spriteflamep1);
		PreLoad (PNG_PALACE, "p_30_0_sprite.png", &spriteflamep2);
		PreLoad (PNG_PALACE, "p_18_0_sprite.png", &spritechomperp);
		PreLoad (PNG_PALACE, "p_sel_18_0_sprite.png", &spritechomperpsel);
		PreLoad (PNG_PALACE, "p_22_0_sprite.png", &spriteswordp);
		PreLoad (PNG_PALACE, "p_sel_22_0_sprite.png", &spriteswordpsel);
		PreLoad (PNG_PALACE, "p_26_0_with_lattice.png", &imgp26_0_wl[1]);
		PreLoad (PNG_PALACE, "p_sel_26_0.png", &imgp26_0_wl[2]);

		/*** native ***/
		PreLoadSet (PNG_PALACE, 'p', "0_4", imgp0_4);
		PreLoadSet (PNG_PALACE, 'p', "0_5", imgp0_5);
		PreLoadSet (PNG_PALACE, 'p', "0_12", imgp0_12);
		PreLoadSet (PNG_PALACE, 'p', "0_13", imgp0_13);
		PreLoadSet (PNG_PALACE, 'p', "0_50", imgp0_50);
		PreLoadSet (PNG_PALACE, 'p', "0_51", imgp0_51);
		PreLoadSet (PNG_PALACE, 'p', "0_52", imgp0_52);
		PreLoadSet (PNG_PALACE, 'p', "0_53", imgp0_53);
		PreLoadSet (PNG_PALACE, 'p', "1_4", imgp1_4);
		PreLoadSet (PNG_PALACE, 'p', "1_5", imgp1_5);
		PreLoadSet (PNG_PALACE, 'p', "1_6", imgp1_6);
		PreLoadSet (PNG_PALACE, 'p', "1_7", imgp1_7);
		PreLoadSet (PNG_PALACE, 'p', "1_8", imgp1_8);
		PreLoadSet (PNG_PALACE, 'p', "1_9", imgp1_9);
		PreLoadSet (PNG_PALACE, 'p', "1_13", imgp1_13);
		PreLoadSet (PNG_PALACE, 'p', "1_14", imgp1_14);
		PreLoadSet (PNG_PALACE, 'p', "1_50", imgp1_50);
		PreLoadSet (PNG_PALACE, 'p', "1_51", imgp1_51);
		PreLoadSet (PNG_PALACE, 'p', "1_52", imgp1_52);
		PreLoadSet (PNG_PALACE, 'p', "1_53", imgp1_53);
		PreLoadSet (PNG_PALACE, 'p', "19", imgp19);
		PreLoadSet (PNG_PALACE, 'p', "20_4", imgp20_4);
		PreLoadSet (PNG_PALACE, 'p', "20_6", imgp20_6);
		PreLoadSet (PNG_PALACE, 'p', "20_12", imgp20_12);
		PreLoadSet (PNG_PALACE, 'p', "20_14", imgp20_14);
		PreLoadSet (PNG_PALACE, 'p', "23", imgp23);
		PreLoadSet (PNG_PALACE, 'p', "24", imgp24);
		PreLoadSet (PNG_PALACE, 'p', "30", imgp30);
		PreLoadSet (PNG_PALACE, 'p', "31_0", imgp31_0);
		PreLoad (PNG_PALACE, "p_19_sprite.png", &spriteflamep3);
		PreLoad (PNG_PALACE, "p_30_sprite.png", &spriteflamep4);
	}

	/*** locations; rooftops, desert, final ***/
	if (iEditPoP == 2)
	{
		PreLoadSet (PNG_OTH, 'o', "0", imgo0);
		PreLoadSet (PNG_OTH, 'o', "1", imgo1);
		PreLoadSet (PNG_OTH, 'o', "2", imgo2);
		PreLoadSet (PNG_OTH, 'o', "3", imgo3);
		PreLoadSet (PNG_OTH, 'o', "4", imgo4);
		PreLoadSet (PNG_OTH, 'o', "5", imgo5);
		PreLoadSet (PNG_OTH, 'o', "6", imgo6);
		PreLoadSet (PNG_OTH, 'o', "7_0", imgo7_0);
		PreLoadSet (PNG_OTH, 'o', "7_1", imgo7_1);
		PreLoadSet (PNG_OTH, 'o', "7_2", imgo7_2);
		PreLoadSet (PNG_OTH, 'o', "7_3", imgo7_3);
		PreLoadSet (PNG_OTH, 'o', "8", imgo8);
		PreLoadSet (PNG_OTH, 'o', "9", imgo9);
		PreLoadSet (PNG_OTH, 'o', "10_0", imgo10_0);
		PreLoadSet (PNG_OTH, 'o', "10_32", imgo10_32);
		PreLoadSet (PNG_OTH, 'o', "10_64", imgo10_64);
		PreLoadSet (PNG_OTH, 'o', "10_96", imgo10_96);
		PreLoadSet (PNG_OTH, 'o', "10_128", imgo10_128);
		PreLoadSet (PNG_OTH, 'o', "10_160", imgo10_160);
		PreLoadSet (PNG_OTH, 'o', "10_192", imgo10_192);
		PreLoadSet (PNG_OTH, 'o', "10_224", imgo10_224);
		PreLoadSet (PNG_OTH, 'o', "11", imgo11);
		PreLoadSet (PNG_OTH, 'o', "12", imgo12);
		PreLoadSet (PNG_OTH, 'o', "13", imgo13);
		PreLoadSet (PNG_OTH, 'o', "14", imgo14);
		PreLoadSet (PNG_OTH, 'o', "15", imgo15);
		PreLoadSet (PNG_OTH, 'o', "16", imgo16);
		PreLoadSet (PNG_OTH, 'o', "17", imgo17);
		PreLoadSet (PNG_OTH, 'o', "18", imgo18);
		PreLoadSet (PNG_OTH, 'o', "19", imgo19);
		PreLoadSet (PNG_OTH, 'o', "20", imgo20);
		PreLoadSet (PNG_OTH, 'o', "21", imgo21);
		PreLoadSet (PNG_OTH, 'o', "22_0", imgo22_0);
		PreLoadSet (PNG_OTH, 'o', "22_1", imgo22_1);
		PreLoadSet (PNG_OTH, 'o', "23", imgo23);
		PreLoadSet (PNG_OTH, 'o', "24", imgo24);
		PreLoadSet (PNG_OTH, 'o', "25", imgo25);
		PreLoadSet (PNG_OTH, 'o', "26", imgo26);
		PreLoadSet (PNG_OTH, 'o', "27", imgo27);
		PreLoadSet (PNG_OTH, 'o', "28", imgo28);
		PreLoadSet (PNG_OTH, 'o', "29", imgo29);
		PreLoadSet (PNG_OTH, 'o', "30", imgo30);
		PreLoadSet (PNG_OTH, 'o', "31", imgo31);
		PreLoadSet (PNG_OTH, 'o', "32", imgo32);
		PreLoadSet (PNG_OTH, 'o', "33", imgo33);
		PreLoadSet (PNG_OTH, 'o', "34", imgo34);
		PreLoadSet (PNG_OTH, 'o', "35", imgo35);
		PreLoadSet (PNG_OTH, 'o', "36", imgo36);
		PreLoadSet (PNG_OTH, 'o', "37", imgo37);
		PreLoadSet (PNG_OTH, 'o', "38", imgo38);
		PreLoadSet (PNG_OTH, 'o', "39", imgo39);
		PreLoadSet (PNG_OTH, 'o', "40", imgo40);
		PreLoadSet (PNG_OTH, 'o', "41", imgo41);
		PreLoadSet (PNG_OTH, 'o', "43", imgo43);
		PreLoadSet (PNG_OTH, 'o', "44", imgo44);
	}

	/*** locations; caverns ***/
	if (iEditPoP == 2)
	{
		PreLoadSet (PNG_CAVERNS, 'c', "0_0", imgc0_0);
		PreLoadSet (PNG_CAVERNS, 'c', "0_1", imgc0_1);
		PreLoadSet (PNG_CAVERNS, 'c', "0_2", imgc0_2);
		PreLoadSet (PNG_CAVERNS, 'c', "0_3", imgc0_3);
		PreLoadSet (PNG_CAVERNS, 'c', "0_4", imgc0_4);
		PreLoadSet (PNG_CAVERNS, 'c', "1_0", imgc1_0);
		PreLoadSet (PNG_CAVERNS, 'c', "1_1", imgc1_1);
		PreLoadSet (PNG_CAVERNS, 'c', "1_2", imgc1_2);
		PreLoadSet (PNG_CAVERNS, 'c', "2_0", imgc2_0);
		PreLoadSet (PNG_CAVERNS, 'c', "2_5", imgc2_5);
		PreLoadSet (PNG_CAVERNS, 'c', "3", imgc3);
		PreLoadSet (PNG_CAVERNS, 'c', "4_0", imgc4_0);
		PreLoadSet (PNG_CAVERNS, 'c', "4_100", imgc4_100);
		PreLoadSet (PNG_CAVERNS, 'c', "4_200", imgc4_200);
		PreLoadSet (PNG_CAVERNS, 'c', "8_0", imgc8_0);
		PreLoadSet (PNG_CAVERNS, 'c', "8_1", imgc8_1);
		PreLoadSet (PNG_CAVERNS, 'c', "8_2", imgc8_2);
		PreLoadSet (PNG_CAVERNS, 'c', "9", imgc9);
		PreLoadSet (PNG_CAVERNS, 'c', "10_0", imgc10_0);
		PreLoadSet (PNG_CAVERNS, 'c', "10_32", imgc10_32);
		PreLoadSet (PNG_CAVERNS, 'c', "10_64", imgc10_64);
		PreLoadSet (PNG_CAVERNS, 'c', "10_96", imgc10_96);
		PreLoadSet (PNG_CAVERNS, 'c', "10_128", imgc10_128);
		PreLoadSet (PNG_CAVERNS, 'c', "10_160", imgc10_160);
		PreLoadSet (PNG_CAVERNS, 'c', "10_192", imgc10_192);
		PreLoadSet (PNG_CAVERNS, 'c', "10_224", imgc10_224);
		PreLoadSet (PNG_CAVERNS, 'c', "11_0", imgc11_0);
		PreLoadSet (PNG_CAVERNS, 'c', "11_128", imgc11_128);
		PreLoadSet (PNG_CAVERNS, 'c', "14_0", imgc14_0);
		PreLoadSet (PNG_CAVERNS, 'c', "14_1", imgc14_1);
		PreLoadSet (PNG_CAVERNS, 'c', "14_2", imgc14_2);
		PreLoadSet (PNG_CAVERNS, 'c', "16", imgc16);
		PreLoadSet (PNG_CAVERNS, 'c', "17_0", imgc17_0);
		PreLoadSet (PNG_CAVERNS, 'c', "17_21", imgc17_21);
		PreLoadSet (PNG_CAVERNS, 'c', "17_42", imgc17_42);
		PreLoadSet (PNG_CAVERNS, 'c', "18", imgc18);
		PreLoadSet (PNG_CAVERNS, 'c', "19", imgc19);
		PreLoadSet (PNG_CAVERNS, 'c', "20_0", imgc20_0);
		PreLoadSet (PNG_CAVERNS, 'c', "20_1", imgc20_1);
		PreLoadSet (PNG_CAVERNS, 'c', "20_2", imgc20_2);
		PreLoadSet (PNG_CAVERNS, 'c', "20_3", imgc20_3);
		PreLoadSet (PNG_CAVERNS, 'c', "20_4", imgc20_4);
		PreLoadSet (PNG_CAVERNS, 'c', "20_5", imgc20_5);
		PreLoadSet (PNG_CAVERNS, 'c', "20_6", imgc20_6);
		PreLoadSet (PNG_CAVERNS, 'c', "20_7", imgc20_7);
		PreLoadSet (PNG_CAVERNS, 'c', "20_8", imgc20_8);
		PreLoadSet (PNG_CAVERNS, 'c', "20_9", imgc20_9);
		PreLoadSet (PNG_CAVERNS, 'c', "20_10", imgc20_10);
		PreLoadSet (PNG_CAVERNS, 'c', "20_128", imgc20_128);
		PreLoadSet (PNG_CAVERNS, 'c', "20_129", imgc20_129);
		PreLoadSet (PNG_CAVERNS, 'c', "20_130", imgc20_130);
		PreLoadSet (PNG_CAVERNS, 'c', "20_131", imgc20_131);
		PreLoadSet (PNG_CAVERNS, 'c', "20_132", imgc20_132);
		PreLoadSet (PNG_CAVERNS, 'c', "20_133", imgc20_133);
		PreLoadSet (PNG_CAVERNS, 'c', "20_134", imgc20_134);
		PreLoadSet (PNG_CAVERNS, 'c', "20_135", imgc20_135);
		PreLoadSet (PNG_CAVERNS, 'c', "20_136", imgc20_136);
		PreLoadSet (PNG_CAVERNS, 'c', "20_137", imgc20_137);
		PreLoadSet (PNG_CAVERNS, 'c', "20_138", imgc20_138);
		PreLoadSet (PNG_CAVERNS, 'c', "23", imgc23);
		PreLoadSet (PNG_CAVERNS, 'c', "24", imgc24);
		PreLoadSet (PNG_CAVERNS, 'c', "28", imgc28);
		PreLoadSet (PNG_CAVERNS, 'c', "32", imgc32);
		PreLoadSet (PNG_CAVERNS, 'c', "33", imgc33);
		PreLoadSet (PNG_CAVERNS, 'c', "34_E_0", imgc34_E_0);
		PreLoadSet (PNG_CAVERNS, 'c', "34_E_8", imgc34_E_8);
		PreLoadSet (PNG_CAVERNS, 'c', "35", imgc35);
		PreLoadSet (PNG_CAVERNS, 'c', "36", imgc36);
		PreLoadSet (PNG_CAVERNS, 'c', "44", imgc44);
		PreLoad (PNG_CAVERNS, "c_19_sprite.png", &spriteflamec1);
		PreLoad (PNG_CAVERNS, "c_32_sprite.png", &spriteflamec2);
	}

	/*** locations; ruins ***/
	if (iEditPoP == 2)
	{
		PreLoadSet (PNG_RUINS, 'r', "0", imgr0);
		PreLoadSet (PNG_RUINS, 'r', "1_0", imgr1_0);
		PreLoadSet (PNG_RUINS, 'r', "1_1", imgr1_1);
		PreLoadSet (PNG_RUINS, 'r', "1_2", imgr1_2);
		PreLoadSet (PNG_RUINS, 'r', "1_3", imgr1_3);
		PreLoadSet (PNG_RUINS, 'r', "2", imgr2);
		PreLoadSet (PNG_RUINS, 'r', "3_0", imgr3_0);
		PreLoadSet (PNG_RUINS, 'r', "3_1", imgr3_1);
		PreLoadSet (PNG_RUINS, 'r', "3_2", imgr3_2);
		PreLoadSet (PNG_RUINS, 'r', "4_0", imgr4_0);
		PreLoadSet (PNG_RUINS, 'r', "4_100", imgr4_100);
		PreLoadSet (PNG_RUINS, 'r', "4_200", imgr4_200);
		PreLoadSet (PNG_RUINS, 'r', "5_E_0", imgr5_E_0);
		PreLoadSet (PNG_RUINS, 'r', "5_E_8", imgr5_E_8);
		PreLoadSet (PNG_RUINS, 'r', "6_E_0", imgr6_E_0);
		PreLoadSet (PNG_RUINS, 'r', "6_E_8", imgr6_E_8);
		PreLoadSet (PNG_RUINS, 'r', "7_0", imgr7_0);
		PreLoadSet (PNG_RUINS, 'r', "7_1", imgr7_1);
		PreLoadSet (PNG_RUINS, 'r', "7_2", imgr7_2);
		PreLoadSet (PNG_RUINS, 'r', "7_3", imgr7_3);
		PreLoadSet (PNG_RUINS, 'r', "8", imgr8);
		PreLoadSet (PNG_RUINS, 'r', "9", imgr9);
		PreLoadSet (PNG_RUINS, 'r', "10_0", imgr10_0);
		PreLoadSet (PNG_RUINS, 'r', "10_32", imgr10_32);
		PreLoadSet (PNG_RUINS, 'r', "10_64", imgr10_64);
		PreLoadSet (PNG_RUINS, 'r', "10_96", imgr10_96);
		PreLoadSet (PNG_RUINS, 'r', "10_128", imgr10_128);
		PreLoadSet (PNG_RUINS, 'r', "10_160", imgr10_160);
		PreLoadSet (PNG_RUINS, 'r', "10_192", imgr10_192);
		PreLoadSet (PNG_RUINS, 'r', "10_224", imgr10_224);
		PreLoadSet (PNG_RUINS, 'r', "11", imgr11);
		PreLoadSet (PNG_RUINS, 'r', "12_0", imgr12_0);
		PreLoadSet (PNG_RUINS, 'r', "12_128", imgr12_128);
		PreLoadSet (PNG_RUINS, 'r', "12_160", imgr12_160);
		PreLoadSet (PNG_RUINS, 'r', "12_32", imgr12_32);
		PreLoadSet (PNG_RUINS, 'r', "13_0", imgr13_0);
		PreLoadSet (PNG_RUINS, 'r', "13_32", imgr13_32);
		PreLoadSet (PNG_RUINS, 'r', "14_16", imgr14_16);
		PreLoadSet (PNG_RUINS, 'r', "14_32", imgr14_32);
		PreLoadSet (PNG_RUINS, 'r', "14_64", imgr14_64);
		PreLoadSet (PNG_RUINS, 'r', "15_0", imgr15_0);
		PreLoadSet (PNG_RUINS, 'r', "15_1", imgr15_1);
		PreLoadSet (PNG_RUINS, 'r', "15_2", imgr15_2);
		PreLoadSet (PNG_RUINS, 'r', "15_3", imgr15_3);
		PreLoadSet (PNG_RUINS, 'r', "16", imgr16);
		PreLoadSet (PNG_RUINS, 'r', "17_0", imgr17_0);
		PreLoadSet (PNG_RUINS, 'r', "17_21", imgr17_21);
		PreLoadSet (PNG_RUINS, 'r', "17_42", imgr17_42);
		PreLoadSet (PNG_RUINS, 'r', "18", imgr18);
		PreLoadSet (PNG_RUINS, 'r', "20_0", imgr20_0);
		PreLoadSet (PNG_RUINS, 'r', "20_1", imgr20_1);
		PreLoadSet (PNG_RUINS, 'r', "20_2", imgr20_2);
		PreLoadSet (PNG_RUINS, 'r', "20_4", imgr20_4);
		PreLoadSet (PNG_RUINS, 'r', "20_5", imgr20_5);
		PreLoadSet (PNG_RUINS, 'r', "20_6", imgr20_6);
		PreLoadSet (PNG_RUINS, 'r', "20_8", imgr20_8);
		PreLoadSet (PNG_RUINS, 'r', "20_9", imgr20_9);
		PreLoadSet (PNG_RUINS, 'r', "20_10", imgr20_10);
		PreLoadSet (PNG_RUINS, 'r', "20_12", imgr20_12);
		PreLoadSet (PNG_RUINS, 'r', "20_13", imgr20_13);
		PreLoadSet (PNG_RUINS, 'r', "20_14", imgr20_14);
		PreLoadSet (PNG_RUINS, 'r', "21", imgr21);
		PreLoadSet (PNG_RUINS, 'r', "22_1", imgr22_1);
		PreLoadSet (PNG_RUINS, 'r', "22_2", imgr22_2);
	}

	/*** locations; temple ***/
	if (iEditPoP == 2)
	{
		PreLoadSet (PNG_TEMPLE, 't', "0", imgt0);
		PreLoadSet (PNG_TEMPLE, 't', "1_0", imgt1_0);
		PreLoadSet (PNG_TEMPLE, 't', "1_1", imgt1_1);
		PreLoadSet (PNG_TEMPLE, 't', "2_0", imgt2_0);
		PreLoadSet (PNG_TEMPLE, 't', "2_5", imgt2_5);
		PreLoadSet (PNG_TEMPLE, 't', "3_0", imgt3_0);
		PreLoadSet (PNG_TEMPLE, 't', "3_1", imgt3_1);
		PreLoadSet (PNG_TEMPLE, 't', "4_0", imgt4_0);
		PreLoadSet (PNG_TEMPLE, 't', "4_100", imgt4_100);
		PreLoadSet (PNG_TEMPLE, 't', "4_200", imgt4_200);
		PreLoadSet (PNG_TEMPLE, 't', "5_E_0", imgt5_E_0);
		PreLoadSet (PNG_TEMPLE, 't', "5_E_8", imgt5_E_8);
		PreLoadSet (PNG_TEMPLE, 't', "6_E_0", imgt6_E_0);
		PreLoadSet (PNG_TEMPLE, 't', "6_E_8", imgt6_E_8);
		PreLoadSet (PNG_TEMPLE, 't', "8", imgt8);
		PreLoadSet (PNG_TEMPLE, 't', "9", imgt9);
		PreLoadSet (PNG_TEMPLE, 't', "10_0", imgt10_0);
		PreLoadSet (PNG_TEMPLE, 't', "10_32", imgt10_32);
		PreLoadSet (PNG_TEMPLE, 't', "10_64", imgt10_64);
		PreLoadSet (PNG_TEMPLE, 't', "10_96", imgt10_96);
		PreLoadSet (PNG_TEMPLE, 't', "10_128", imgt10_128);
		PreLoadSet (PNG_TEMPLE, 't', "10_160", imgt10_160);
		PreLoadSet (PNG_TEMPLE, 't', "10_192", imgt10_192);
		PreLoadSet (PNG_TEMPLE, 't', "10_224", imgt10_224);
		PreLoadSet (PNG_TEMPLE, 't', "11", imgt11);
		PreLoadSet (PNG_TEMPLE, 't', "12_0", imgt12_0);
		PreLoadSet (PNG_TEMPLE, 't', "12_128", imgt12_128);
		PreLoadSet (PNG_TEMPLE, 't', "12_160", imgt12_160);
		PreLoadSet (PNG_TEMPLE, 't', "12_32", imgt12_32);
		PreLoadSet (PNG_TEMPLE, 't', "13_0", imgt13_0);
		PreLoadSet (PNG_TEMPLE, 't', "13_32", imgt13_32);
		PreLoadSet (PNG_TEMPLE, 't', "14_0", imgt14_0);
		PreLoadSet (PNG_TEMPLE, 't', "14_1", imgt14_1);
		PreLoadSet (PNG_TEMPLE, 't', "16", imgt16);
		PreLoadSet (PNG_TEMPLE, 't', "17_0", imgt17_0);
		PreLoadSet (PNG_TEMPLE, 't', "17_21", imgt17_21);
		PreLoadSet (PNG_TEMPLE, 't', "17_42", imgt17_42);
		PreLoadSet (PNG_TEMPLE, 't', "18", imgt18);
		PreLoadSet (PNG_TEMPLE, 't', "19", imgt19);
		PreLoadSet (PNG_TEMPLE, 't', "20_0", imgt20_0);
		PreLoadSet (PNG_TEMPLE, 't', "20_1", imgt20_1);
		PreLoadSet (PNG_TEMPLE, 't', "20_2", imgt20_2);
		PreLoadSet (PNG_TEMPLE, 't', "25_0", imgt25_0);
		PreLoadSet (PNG_TEMPLE, 't', "25_1", imgt25_1);
		PreLoadSet (PNG_TEMPLE, 't', "25_2", imgt25_2);
		PreLoadSet (PNG_TEMPLE, 't', "26", imgt26);
		PreLoadSet (PNG_TEMPLE, 't', "32", imgt32);
		PreLoad (PNG_TEMPLE, "t_19_sprite.png", &spriteflamet1);
		PreLoad (PNG_TEMPLE, "t_32_sprite.png", &spriteflamet2);
	}

	if (iEditPoP == 3)
	{
		PreLoadTilesSNES ('b'); /*** blue ***/
		PreLoadTilesSNES ('f'); /*** fawn ***/
		PreLoadTilesSNES ('s'); /*** silver ***/
		PreLoadTilesSNES ('l'); /*** lava ***/
		PreLoadTilesSNES ('g'); /*** green ***/
		PreLoadTilesSNES ('u'); /*** umber ***/
		PreLoadTilesSNES ('m'); /*** marble ***/
		PreLoadTilesSNES ('h'); /*** hallway ***/
		PreLoadTilesSNES ('j'); /*** jaffar ***/
		PreLoadTilesSNES ('i'); /*** intro ***/
	}

	if (iEditPoP == 1)
	{
		/*** PoP1 guards ***/
		PreLoad (PNG_LIVING1, "guard_darkblue_beige_l.png", &imggdb[1]);
		PreLoad (PNG_LIVING1, "guard_darkblue_beige_r.png", &imggdb[2]);
		PreLoad (PNG_LIVING1, "guard_green_yellow_l.png", &imgggy[1]);
		PreLoad (PNG_LIVING1, "guard_green_yellow_r.png", &imgggy[2]);
		PreLoad (PNG_LIVING1, "guard_lightblue_pink_l.png", &imgglp[1]);
		PreLoad (PNG_LIVING1, "guard_lightblue_pink_r.png", &imgglp[2]);
		PreLoad (PNG_LIVING1, "guard_orange_yellow_l.png", &imggoy[1]);
		PreLoad (PNG_LIVING1, "guard_orange_yellow_r.png", &imggoy[2]);
		PreLoad (PNG_LIVING1, "guard_purple_beige_l.png", &imggpb[1]);
		PreLoad (PNG_LIVING1, "guard_purple_beige_r.png", &imggpb[2]);
		PreLoad (PNG_LIVING1, "guard_red_purple_l.png", &imggrp[1]);
		PreLoad (PNG_LIVING1, "guard_red_purple_r.png", &imggrp[2]);
		PreLoad (PNG_LIVING1, "guard_yellow_orange_l.png", &imggyo[1]);
		PreLoad (PNG_LIVING1, "guard_yellow_orange_r.png", &imggyo[2]);
		PreLoad (PNG_LIVING1, "guard_unknown_colors_l.png", &imgguc[1]);
		PreLoad (PNG_LIVING1, "guard_unknown_colors_r.png", &imgguc[2]);
		PreLoad (PNG_LIVING1, "skeleton_left.png", &imgskel[1]);
		PreLoad (PNG_LIVING1, "skeleton_right.png", &imgskel[2]);
		PreLoad (PNG_LIVING1, "jaffar_left.png", &imgjaffar[1]);
		PreLoad (PNG_LIVING1, "jaffar_right.png", &imgjaffar[2]);
		PreLoad (PNG_LIVING1, "guard_fat_l.png", &imgfat[1]);
		PreLoad (PNG_LIVING1, "guard_fat_r.png", &imgfat[2]);
		PreLoad (PNG_LIVING1, "shadow_left.png", &imgshadow[1]);
		PreLoad (PNG_LIVING1, "shadow_right.png", &imgshadow[2]);

		/*** PoP1 guards, selected ***/
		PreLoad (PNG_LIVING1, "sel_guard_left.png", &imggsel[1]);
		PreLoad (PNG_LIVING1, "sel_guard_right.png", &imggsel[2]);
		PreLoad (PNG_LIVING1, "sel_skeleton_left.png", &imgskelsel[1]);
		PreLoad (PNG_LIVING1, "sel_skeleton_right.png", &imgskelsel[2]);
		PreLoad (PNG_LIVING1, "sel_jaffar_left.png", &imgjaffarsel[1]);
		PreLoad (PNG_LIVING1, "sel_jaffar_right.png", &imgjaffarsel[2]);
		PreLoad (PNG_LIVING1, "sel_guard_fat_l.png", &imgfatsel[1]);
		PreLoad (PNG_LIVING1, "sel_guard_fat_r.png", &imgfatsel[2]);
		PreLoad (PNG_LIVING1, "sel_shadow_left.png", &imgshadowsel[1]);
		PreLoad (PNG_LIVING1, "sel_shadow_right.png", &imgshadowsel[2]);
	}

	if (iEditPoP == 2)
	{
		/*** PoP2 guards ***/
		PreLoad (PNG_LIVING2, "birdman_l.png", &imgbirdman[1]);
		PreLoad (PNG_LIVING2, "birdman_r.png", &imgbirdman[2]);
		PreLoad (PNG_LIVING2, "fake_prince_l.png", &imgfakeprince[1]);
		PreLoad (PNG_LIVING2, "fake_prince_r.png", &imgfakeprince[2]);
		PreLoad (PNG_LIVING2, "guard_black_l.png", &imgguardblack[1]);
		PreLoad (PNG_LIVING2, "guard_black_r.png", &imgguardblack[2]);
		PreLoad (PNG_LIVING2, "guard_blue_l.png", &imgguardblue[1]);
		PreLoad (PNG_LIVING2, "guard_blue_r.png", &imgguardblue[2]);
		PreLoad (PNG_LIVING2, "guard_red_l.png", &imgguardred[1]);
		PreLoad (PNG_LIVING2, "guard_red_r.png", &imgguardred[2]);
		PreLoad (PNG_LIVING2, "head_long_hair_l.png", &imgheadlong[1]);
		PreLoad (PNG_LIVING2, "head_long_hair_r.png", &imgheadlong[2]);
		PreLoad (PNG_LIVING2, "head_short_hair_l.png", &imgheadshort[1]);
		PreLoad (PNG_LIVING2, "head_short_hair_r.png", &imgheadshort[2]);
		PreLoad (PNG_LIVING2, "skeleton_awake_l.png", &imgskelawake[1]);
		PreLoad (PNG_LIVING2, "skeleton_awake_r.png", &imgskelawake[2]);
		PreLoad (PNG_LIVING2, "skeleton_awakes_l.png", &imgskelawakes[1]);
		PreLoad (PNG_LIVING2, "skeleton_awakes_r.png", &imgskelawakes[2]);
		PreLoad (PNG_LIVING2, "skeleton_awakes_sws_l.png", &imgskelawakessws[1]);
		PreLoad (PNG_LIVING2, "skeleton_awakes_sws_r.png", &imgskelawakessws[2]);
		PreLoad (PNG_LIVING2, "skeleton_sleeps_l.png", &imgskelsleeps[1]);
		PreLoad (PNG_LIVING2, "skeleton_sleeps_r.png", &imgskelsleeps[2]);
		PreLoad (PNG_LIVING2, "snake_l.png", &imgsnake[1]);
		PreLoad (PNG_LIVING2, "snake_r.png", &imgsnake[2]);
		PreLoad (PNG_LIVING2, "sword_l.png", &imgsword[1]);
		PreLoad (PNG_LIVING2, "sword_r.png", &imgsword[2]);
	}

	if (iEditPoP == 3)
	{
		/*** PoP1 for SNES guards (regular and selected) ***/
		PreLoad (PNG_LIVING3, "02_dead_pink_guard_l.png", &imgsg02[1]);
		PreLoad (PNG_LIVING3, "02_dead_pink_guard_r.png", &imgsg02[2]);
		PreLoad (PNG_LIVING3, "sel_02_dead_pink_guard_l.png", &imgsg02sel[1]);
		PreLoad (PNG_LIVING3, "sel_02_dead_pink_guard_r.png", &imgsg02sel[2]);
		PreLoad (PNG_LIVING3, "03_silver_skeleton_l.png", &imgsg03[1]);
		PreLoad (PNG_LIVING3, "03_silver_skeleton_r.png", &imgsg03[2]);
		PreLoad (PNG_LIVING3, "sel_03_silver_skeleton_l.png", &imgsg03sel[1]);
		PreLoad (PNG_LIVING3, "sel_03_silver_skeleton_r.png", &imgsg03sel[2]);
		PreLoad (PNG_LIVING3, "04_bronze_skeleton_l.png", &imgsg04[1]);
		PreLoad (PNG_LIVING3, "04_bronze_skeleton_r.png", &imgsg04[2]);
		PreLoad (PNG_LIVING3, "sel_04_bronze_skeleton_l.png", &imgsg04sel[1]);
		PreLoad (PNG_LIVING3, "sel_04_bronze_skeleton_r.png", &imgsg04sel[2]);
		PreLoad (PNG_LIVING3, "05_golden_skeleton_l.png", &imgsg05[1]);
		PreLoad (PNG_LIVING3, "05_golden_skeleton_r.png", &imgsg05[2]);
		PreLoad (PNG_LIVING3, "sel_05_golden_skeleton_l.png", &imgsg05sel[1]);
		PreLoad (PNG_LIVING3, "sel_05_golden_skeleton_r.png", &imgsg05sel[2]);
		PreLoad (PNG_LIVING3, "06_female_l.png", &imgsg06[1]);
		PreLoad (PNG_LIVING3, "06_female_r.png", &imgsg06[2]);
		PreLoad (PNG_LIVING3, "sel_06_female_l.png", &imgsg06sel[1]);
		PreLoad (PNG_LIVING3, "sel_06_female_r.png", &imgsg06sel[2]);
		PreLoad (PNG_LIVING3, "07_fat_l.png", &imgsg07[1]);
		PreLoad (PNG_LIVING3, "07_fat_r.png", &imgsg07[2]);
		PreLoad (PNG_LIVING3, "sel_07_fat_l.png", &imgsg07sel[1]);
		PreLoad (PNG_LIVING3, "sel_07_fat_r.png", &imgsg07sel[2]);
		PreLoad (PNG_LIVING3, "08_shadow_l.png", &imgsg08[1]);
		PreLoad (PNG_LIVING3, "08_shadow_r.png", &imgsg08[2]);
		PreLoad (PNG_LIVING3, "sel_08_shadow_l.png", &imgsg08sel[1]);
		PreLoad (PNG_LIVING3, "sel_08_shadow_r.png", &imgsg08sel[2]);
		PreLoad (PNG_LIVING3, "09_green_guard_l.png", &imgsg09[1]);
		PreLoad (PNG_LIVING3, "09_green_guard_r.png", &imgsg09[2]);
		PreLoad (PNG_LIVING3, "sel_09_green_guard_l.png", &imgsg09sel[1]);
		PreLoad (PNG_LIVING3, "sel_09_green_guard_r.png", &imgsg09sel[2]);
		PreLoad (PNG_LIVING3, "0a_greenish_blue_guard_l.png", &imgsg0a[1]);
		PreLoad (PNG_LIVING3, "0a_greenish_blue_guard_r.png", &imgsg0a[2]);
		PreLoad (PNG_LIVING3, "sel_0a_greenish_blue_guard_l.png", &imgsg0asel[1]);
		PreLoad (PNG_LIVING3, "sel_0a_greenish_blue_guard_r.png", &imgsg0asel[2]);
		PreLoad (PNG_LIVING3, "0b_blue_guard_l.png", &imgsg0b[1]);
		PreLoad (PNG_LIVING3, "0b_blue_guard_r.png", &imgsg0b[2]);
		PreLoad (PNG_LIVING3, "sel_0b_blue_guard_l.png", &imgsg0bsel[1]);
		PreLoad (PNG_LIVING3, "sel_0b_blue_guard_r.png", &imgsg0bsel[2]);
		PreLoad (PNG_LIVING3, "0c_red_guard_l.png", &imgsg0c[1]);
		PreLoad (PNG_LIVING3, "0c_red_guard_r.png", &imgsg0c[2]);
		PreLoad (PNG_LIVING3, "sel_0c_red_guard_l.png", &imgsg0csel[1]);
		PreLoad (PNG_LIVING3, "sel_0c_red_guard_r.png", &imgsg0csel[2]);
		PreLoad (PNG_LIVING3, "0d_purple_guard_l.png", &imgsg0d[1]);
		PreLoad (PNG_LIVING3, "0d_purple_guard_r.png", &imgsg0d[2]);
		PreLoad (PNG_LIVING3, "sel_0d_purple_guard_l.png", &imgsg0dsel[1]);
		PreLoad (PNG_LIVING3, "sel_0d_purple_guard_r.png", &imgsg0dsel[2]);
		PreLoad (PNG_LIVING3, "0e_blue_faced_guard_l.png", &imgsg0e[1]);
		PreLoad (PNG_LIVING3, "0e_blue_faced_guard_r.png", &imgsg0e[2]);
		PreLoad (PNG_LIVING3, "sel_0e_blue_faced_guard_l.png", &imgsg0esel[1]);
		PreLoad (PNG_LIVING3, "sel_0e_blue_faced_guard_r.png", &imgsg0esel[2]);
		PreLoad (PNG_LIVING3, "0f_red_knight_l.png", &imgsg0f[1]);
		PreLoad (PNG_LIVING3, "0f_red_knight_r.png", &imgsg0f[2]);
		PreLoad (PNG_LIVING3, "sel_0f_red_knight_l.png", &imgsg0fsel[1]);
		PreLoad (PNG_LIVING3, "sel_0f_red_knight_r.png", &imgsg0fsel[2]);
		PreLoad (PNG_LIVING3, "10_blue_knight_l.png", &imgsg10[1]);
		PreLoad (PNG_LIVING3, "10_blue_knight_r.png", &imgsg10[2]);
		PreLoad (PNG_LIVING3, "sel_10_blue_knight_l.png", &imgsg10sel[1]);
		PreLoad (PNG_LIVING3, "sel_10_blue_knight_r.png", &imgsg10sel[2]);
		PreLoad (PNG_LIVING3, "11_sinbad_kali_idol_l.png", &imgsg11[1]);
		PreLoad (PNG_LIVING3, "11_sinbad_kali_idol_r.png", &imgsg11[2]);
		PreLoad (PNG_LIVING3, "sel_11_sinbad_kali_idol_l.png", &imgsg11sel[1]);
		PreLoad (PNG_LIVING3, "sel_11_sinbad_kali_idol_r.png", &imgsg11sel[2]);
		PreLoad (PNG_LIVING3, "12_jaffar_l.png", &imgsg12[1]);
		PreLoad (PNG_LIVING3, "12_jaffar_r.png", &imgsg12[2]);
		PreLoad (PNG_LIVING3, "sel_12_jaffar_l.png", &imgsg12sel[1]);
		PreLoad (PNG_LIVING3, "sel_12_jaffar_r.png", &imgsg12sel[2]);
		PreLoad (PNG_LIVING3, "13_dead_white_guard_l.png", &imgsg13[1]);
		PreLoad (PNG_LIVING3, "13_dead_white_guard_r.png", &imgsg13[2]);
		PreLoad (PNG_LIVING3, "sel_13_dead_white_guard_l.png", &imgsg13sel[1]);
		PreLoad (PNG_LIVING3, "sel_13_dead_white_guard_r.png", &imgsg13sel[2]);
	}

	/*** various ***/
	if (iEditPoP == 1)
	{
		PreLoad (PNG_VARIOUS, "no_other.png", &imgdother);
		PreLoad (PNG_VARIOUS, "no_jaffar.png", &imgdjaffar);
		PreLoad (PNG_VARIOUS, "no_guards.png", &imgdguards);
	}
	PreLoad (PNG_VARIOUS, "prince_warning.png", &imgprincew);
	switch (iEditPoP)
	{
		case 1:
			PreLoad (PNG_VARIOUS, "unknown.png", &imgunk[1]);
			PreLoad (PNG_VARIOUS, "sel_unknown.png", &imgunk[2]);
			break;
		case 2:
			PreLoad (PNG_VARIOUS, "unknown_pop2.png", &imgunk[1]);
			PreLoad (PNG_VARIOUS, "sel_unknown_pop2.png", &imgunk[2]);
			break;
		case 3:
			PreLoad (PNG_VARIOUS, "unknown_snes.png", &imgunk[1]);
			PreLoad (PNG_VARIOUS, "sel_unknown_snes.png", &imgunk[2]);
			break;
	}
	PreLoad (PNG_BUTTONS, "up_0.png", &imgup_0);
	PreLoad (PNG_BUTTONS, "up_1.png", &imgup_1);
	PreLoad (PNG_BUTTONS, "down_0.png", &imgdown_0);
	PreLoad (PNG_BUTTONS, "down_1.png", &imgdown_1);
	PreLoad (PNG_BUTTONS, "left_0.png", &imgleft_0);
	PreLoad (PNG_BUTTONS, "left_1.png", &imgleft_1);
	PreLoad (PNG_BUTTONS, "right_0.png", &imgright_0);
	PreLoad (PNG_BUTTONS, "right_1.png", &imgright_1);
	PreLoad (PNG_BUTTONS, "up_down_no.png", &imgudno);
	PreLoad (PNG_BUTTONS, "left_right_no.png", &imglrno);
	if (iController != 1)
	{
		PreLoad (PNG_BUTTONS, "up_down_no_nfo.png", &imgudnonfo);
		PreLoad (PNG_BUTTONS, "previous_on_0.png", &imgprevon_0);
		PreLoad (PNG_BUTTONS, "previous_on_1.png", &imgprevon_1);
		PreLoad (PNG_BUTTONS, "next_on_0.png", &imgnexton_0);
		PreLoad (PNG_BUTTONS, "next_on_1.png", &imgnexton_1);
		PreLoad (PNG_BUTTONS, "previous_off.png", &imgprevoff);
		PreLoad (PNG_BUTTONS, "next_off.png", &imgnextoff);
	} else {
		PreLoad (PNG_CONTROLLER, "up_down_no_nfo.png", &imgudnonfo);
		PreLoad (PNG_CONTROLLER, "previous_on_0.png", &imgprevon_0);
		PreLoad (PNG_CONTROLLER, "previous_on_1.png", &imgprevon_1);
		PreLoad (PNG_CONTROLLER, "next_on_0.png", &imgnexton_0);
		PreLoad (PNG_CONTROLLER, "next_on_1.png", &imgnexton_1);
		PreLoad (PNG_CONTROLLER, "previous_off.png", &imgprevoff);
		PreLoad (PNG_CONTROLLER, "next_off.png", &imgnextoff);
	}
	if (iEditPoP != 3)
	{
		PreLoad (PNG_VARIOUS, "distort.png", &imgdistort);
	} else {
		PreLoad (PNG_VARIOUS, "tooltip.png", &imgtooltip);
	}
	if (iEditPoP == 1)
	{
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "level_bar.png", &imgbar);
		} else {
			PreLoad (PNG_CONTROLLER, "level_bar.png", &imgbar);
		}
	}
	if (iEditPoP == 2)
	{
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "level_bar_pop2.png", &imgbar);
		} else {
			PreLoad (PNG_CONTROLLER, "level_bar_pop2.png", &imgbar);
		}
		PreLoad (PNG_VARIOUS, "guard_row.png", &imgguard_row);
		PreLoad (PNG_VARIOUS, "guard_entry.png", &imgguard_entry);
		PreLoad (PNG_VARIOUS, "faded_dynamic_guard.png", &imgfadeddg);
		PreLoad (PNG_VARIOUS, "faded_static_guard_left.png", &imgfadedsgl);
		PreLoad (PNG_VARIOUS, "faded_static_guard_right.png", &imgfadedsgr);
		PreLoad (PNG_VARIOUS, "X-coordinate_tooltip.png", &imgxtooltip);
		PreLoad (PNG_VARIOUS, "level_10_warning.png", &imgl10warn);
		PreLoad (PNG_VARIOUS, "guardwarn_255.png", &imggw_255);
		PreLoad (PNG_VARIOUS, "guardwarn_2.png", &imggw_2);
		PreLoad (PNG_VARIOUS, "guardwarn_5.png", &imggw_5);
		PreLoad (PNG_VARIOUS, "guardwarn_7.png", &imggw_7);
		PreLoad (PNG_VARIOUS, "guardwarn_0.png", &imggw_0);
		PreLoad (PNG_VARIOUS, "guardwarn_dynamic.png", &imggw_dynamic);
		PreLoad (PNG_VARIOUS, "sel_back.png", &imgsb);
		PreLoad (PNG_VARIOUS, "hi_back.png", &imghb);
	}
	if (iEditPoP == 3)
	{
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "level_bar_snes.png", &imgbar);
		} else {
			PreLoad (PNG_CONTROLLER, "level_bar_snes.png", &imgbar);
		}
		PreLoad (PNG_VARIOUS, "sel_back_snes.png", &imgsb);
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "hi_back_snes.png", &imghb);
		} else {
			PreLoad (PNG_CONTROLLER, "hi_back_snes.png", &imghb);
		}
		PreLoad (PNG_VARIOUS, "level_21_warning.png", &imgl21warn);
		PreLoad (PNG_VARIOUS, "skill_tooltip.png", &imgstooltip);
		PreLoad (PNG_VARIOUS, "ZSNES.png", &imgzsnes);
		PreLoad (PNG_VARIOUS, "jaffar_tooltip.png", &imgjtooltip);
	}
	PreLoad (PNG_VARIOUS, "hi_check.png", &imghc);

	if (iEditPoP == 3)
	{
		PreLoad (PNG_VARIOUS, "dotted_back.png", &imgsbs);
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "custom_snes.png", &imgcustoms);
		} else {
			PreLoad (PNG_CONTROLLER, "custom_snes.png", &imgcustoms);
		}
	}

	if (iEditPoP == 2)
	{
		PreLoad (PNG_INCOMING, "incomingl0.png", &imgincomingl[0]);
		PreLoad (PNG_INCOMING, "incomingl1.png", &imgincomingl[1]);
		PreLoad (PNG_INCOMING, "incomingl2.png", &imgincomingl[2]);
		PreLoad (PNG_INCOMING, "incomingl3.png", &imgincomingl[3]);
		PreLoad (PNG_INCOMING, "incomingl4.png", &imgincomingl[4]);
		PreLoad (PNG_INCOMING, "incomingl5.png", &imgincomingl[5]);
		PreLoad (PNG_INCOMING, "incomingl6.png", &imgincomingl[6]);
		PreLoad (PNG_INCOMING, "incomingl7.png", &imgincomingl[7]);
		PreLoad (PNG_INCOMING, "incomingl8.png", &imgincomingl[8]);
		PreLoad (PNG_INCOMING, "incomingl9.png", &imgincomingl[9]);
		PreLoad (PNG_INCOMING, "incomingl-.png", &imgincomingl[10]);
		PreLoad (PNG_INCOMING, "incomingr0.png", &imgincomingr[0]);
		PreLoad (PNG_INCOMING, "incomingr1.png", &imgincomingr[1]);
		PreLoad (PNG_INCOMING, "incomingr2.png", &imgincomingr[2]);
		PreLoad (PNG_INCOMING, "incomingr3.png", &imgincomingr[3]);
		PreLoad (PNG_INCOMING, "incomingr4.png", &imgincomingr[4]);
		PreLoad (PNG_INCOMING, "incomingr5.png", &imgincomingr[5]);
		PreLoad (PNG_INCOMING, "incomingr6.png", &imgincomingr[6]);
		PreLoad (PNG_INCOMING, "incomingr7.png", &imgincomingr[7]);
		PreLoad (PNG_INCOMING, "incomingr8.png", &imgincomingr[8]);
		PreLoad (PNG_INCOMING, "incomingr9.png", &imgincomingr[9]);
		PreLoad (PNG_INCOMING, "incomingr-.png", &imgincomingr[10]);
	}

	/*** extras ***/
	PreLoad (PNG_EXTRAS, "extras_00.png", &extras_0);
	PreLoad (PNG_EXTRAS, "extras_01.png", &extras_1);
	PreLoad (PNG_EXTRAS, "extras_02.png", &extras_2);
	PreLoad (PNG_EXTRAS, "extras_03.png", &extras_3);
	PreLoad (PNG_EXTRAS, "extras_04.png", &extras_4);
	PreLoad (PNG_EXTRAS, "extras_05.png", &extras_5);
	PreLoad (PNG_EXTRAS, "extras_06.png", &extras_6);
	PreLoad (PNG_EXTRAS, "extras_07.png", &extras_7);
	PreLoad (PNG_EXTRAS, "extras_08.png", &extras_8);
	PreLoad (PNG_EXTRAS, "extras_09.png", &extras_9);
	PreLoad (PNG_EXTRAS, "extras_10.png", &extras_10);

	if (iController != 1)
	{
		PreLoad (PNG_BUTTONS, "rooms_on_0.png", &imgroomson_0);
		PreLoad (PNG_BUTTONS, "rooms_on_1.png", &imgroomson_1);
		PreLoad (PNG_BUTTONS, "rooms_off.png", &imgroomsoff);
		PreLoad (PNG_BUTTONS, "broken_rooms_on_0.png", &imgbroomson_0);
		PreLoad (PNG_BUTTONS, "broken_rooms_on_1.png", &imgbroomson_1);
		PreLoad (PNG_BUTTONS, "broken_rooms_off.png", &imgbroomsoff);
		/***/
		PreLoad (PNG_BUTTONS, "events_on_0.png", &imgeventson_0);
		PreLoad (PNG_BUTTONS, "events_on_1.png", &imgeventson_1);
		PreLoad (PNG_BUTTONS, "events_off.png", &imgeventsoff);
		PreLoad (PNG_BUTTONS, "save_on_0.png", &imgsaveon_0);
		PreLoad (PNG_BUTTONS, "save_on_1.png", &imgsaveon_1);
		PreLoad (PNG_BUTTONS, "save_off.png", &imgsaveoff);
		PreLoad (PNG_BUTTONS, "save_off_perm.png", &imgsoffp);
		PreLoad (PNG_BUTTONS, "quit_0.png", &imgquit_0);
		PreLoad (PNG_BUTTONS, "quit_1.png", &imgquit_1);
		PreLoad (PNG_VARIOUS, "room_links.png", &imgrl);
		PreLoad (PNG_VARIOUS, "broken_room_links.png", &imgbrl);
		if (iEditPoP == 2)
		{
			PreLoad (PNG_VARIOUS, "room_links_25-32.png", &imgrl2);
			PreLoad (PNG_VARIOUS, "broken_room_links_25-32.png", &imgbrl2);
		}
	} else {
		PreLoad (PNG_CONTROLLER, "rooms_on_0.png", &imgroomson_0);
		PreLoad (PNG_CONTROLLER, "rooms_on_1.png", &imgroomson_1);
		PreLoad (PNG_CONTROLLER, "rooms_off.png", &imgroomsoff);
		PreLoad (PNG_CONTROLLER, "broken_rooms_on_0.png", &imgbroomson_0);
		PreLoad (PNG_CONTROLLER, "broken_rooms_on_1.png", &imgbroomson_1);
		PreLoad (PNG_CONTROLLER, "broken_rooms_off.png", &imgbroomsoff);
		/***/
		PreLoad (PNG_CONTROLLER, "events_on_0.png", &imgeventson_0);
		PreLoad (PNG_CONTROLLER, "events_on_1.png", &imgeventson_1);
		PreLoad (PNG_CONTROLLER, "events_off.png", &imgeventsoff);
		PreLoad (PNG_CONTROLLER, "save_on_0.png", &imgsaveon_0);
		PreLoad (PNG_CONTROLLER, "save_on_1.png", &imgsaveon_1);
		PreLoad (PNG_CONTROLLER, "save_off.png", &imgsaveoff);
		PreLoad (PNG_CONTROLLER, "save_off_perm.png", &imgsoffp);
		PreLoad (PNG_CONTROLLER, "quit_0.png", &imgquit_0);
		PreLoad (PNG_CONTROLLER, "quit_1.png", &imgquit_1);
		PreLoad (PNG_CONTROLLER, "room_links.png", &imgrl);
		PreLoad (PNG_CONTROLLER, "broken_room_links.png", &imgbrl);
		if (iEditPoP == 2)
		{
			PreLoad (PNG_CONTROLLER, "room_links_25-32.png", &imgrl2);
			PreLoad (PNG_CONTROLLER, "broken_room_links_25-32.png", &imgbrl2);
		}
	}
	PreLoad (PNG_VARIOUS, "sel_room_current.png", &imgsrc);
	PreLoad (PNG_VARIOUS, "sel_room_start.png", &imgsrs);
	PreLoad (PNG_VARIOUS, "sel_room_moving.png", &imgsrm);
	PreLoad (PNG_VARIOUS, "sel_room_cross.png", &imgsrp);
	PreLoad (PNG_VARIOUS, "sel_room_broken.png", &imgsrb);
	if (iEditPoP == 3)
	{
		PreLoad (PNG_VARIOUS, "sel_room_outdoor.png", &imgsro);
		PreLoad (PNG_VARIOUS, "broken_room_links_outdoor.png", &imgbrl3);
	}

	switch (iEditPoP)
	{
		case 1:
			PreLoad (PNG_LIVING1, "kid_right.png", &imgkidr[1]);
			PreLoad (PNG_LIVING1, "sel_kid_right.png", &imgkidr[2]);
			PreLoad (PNG_LIVING1, "kid_left.png", &imgkidl[1]);
			PreLoad (PNG_LIVING1, "sel_kid_left.png", &imgkidl[2]);
			break;
		case 2:
			PreLoad (PNG_LIVING2, "kid_right.png", &imgkidr[1]);
			PreLoad (PNG_LIVING2, "sel_kid_right.png", &imgkidr[2]);
			PreLoad (PNG_LIVING2, "kid_left.png", &imgkidl[1]);
			PreLoad (PNG_LIVING2, "sel_kid_left.png", &imgkidl[2]);
			break;
		case 3:
			PreLoad (PNG_LIVING3, "kid_right.png", &imgkidr[1]);
			PreLoad (PNG_LIVING3, "sel_kid_right.png", &imgkidr[2]);
			PreLoad (PNG_LIVING3, "kid_left.png", &imgkidl[1]);
			PreLoad (PNG_LIVING3, "sel_kid_left.png", &imgkidl[2]);
			PreLoad (PNG_LIVING3, "kid_right_red.png", &imgkidrr[1]);
			PreLoad (PNG_LIVING3, "sel_kid_right_red.png", &imgkidrr[2]);
			PreLoad (PNG_LIVING3, "kid_left_red.png", &imgkidlr[1]);
			PreLoad (PNG_LIVING3, "sel_kid_left_red.png", &imgkidlr[2]);
			break;
	}

	if (iEditPoP != 2)
	{
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "events.png", &imgevents);
		} else {
			PreLoad (PNG_CONTROLLER, "events.png", &imgevents);
		}
	} else {
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "events_pop2.png", &imgevents);
		} else {
			PreLoad (PNG_CONTROLLER, "events_pop2.png", &imgevents);
		}
	}
	PreLoad (PNG_VARIOUS, "event_unused.png", &imgeventu);
	PreLoad (PNG_VARIOUS, "chk_black.png", &imgchkb);
	PreLoad (PNG_VARIOUS, "chk_green.png", &imgchkg);

	/*** tiles screens ***/
	if (iEditPoP == 1)
	{
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "dungeon.png", &imgdungeon);
			PreLoad (PNG_VARIOUS, "palace.png", &imgpalace);
		} else {
			PreLoad (PNG_CONTROLLER, "dungeon.png", &imgdungeon);
			PreLoad (PNG_CONTROLLER, "palace.png", &imgpalace);
		}
		PreLoad (PNG_VARIOUS, "event_hover.png", &imgeventh);
	} else if (iEditPoP == 2) {
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "oth.png", &imgoth);
			PreLoad (PNG_VARIOUS, "caverns.png", &imgcaverns);
			PreLoad (PNG_VARIOUS, "ruins.png", &imgruins);
		} else {
			PreLoad (PNG_CONTROLLER, "oth.png", &imgoth);
			PreLoad (PNG_CONTROLLER, "caverns.png", &imgcaverns);
			PreLoad (PNG_CONTROLLER, "ruins.png", &imgruins);
		}
		PreLoad (PNG_VARIOUS, "ruins_back.png", &imgruins_back);
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "temple.png", &imgtemple);
		} else {
			PreLoad (PNG_CONTROLLER, "temple.png", &imgtemple);
		}
		PreLoad (PNG_VARIOUS, "temple_back.png", &imgtemple_back);
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "guards.png", &imgguards);
			PreLoad (PNG_VARIOUS, "music.png", &imgmusic);
		} else {
			PreLoad (PNG_CONTROLLER, "guards.png", &imgguards);
			PreLoad (PNG_CONTROLLER, "music.png", &imgmusic);
		}
		PreLoad (PNG_MUSIC, "music_note.png", &imgmusic_note);
		PreLoad (PNG_MUSIC, "music_all_0.png", &imgm_all_0);
		PreLoad (PNG_MUSIC, "music_all_1.png", &imgm_all_1);
		PreLoad (PNG_MUSIC, "music_none_0.png", &imgm_none_0);
		PreLoad (PNG_MUSIC, "music_none_1.png", &imgm_none_1);
		PreLoad (PNG_MUSIC, "music_left_0.png", &imgm_left_0);
		PreLoad (PNG_MUSIC, "music_left_1.png", &imgm_left_1);
		PreLoad (PNG_MUSIC, "music_right_0.png", &imgm_right_0);
		PreLoad (PNG_MUSIC, "music_right_1.png", &imgm_right_1);
		PreLoad (PNG_MUSIC, "music_top_0.png", &imgm_top_0);
		PreLoad (PNG_MUSIC, "music_top_1.png", &imgm_top_1);
		PreLoad (PNG_MUSIC, "music_middle_0.png", &imgm_middle_0);
		PreLoad (PNG_MUSIC, "music_middle_1.png", &imgm_middle_1);
		PreLoad (PNG_MUSIC, "music_bottom_0.png", &imgm_bottom_0);
		PreLoad (PNG_MUSIC, "music_bottom_1.png", &imgm_bottom_1);
		PreLoad (PNG_MUSIC, "music_invert_0.png", &imgm_invert_0);
		PreLoad (PNG_MUSIC, "music_invert_1.png", &imgm_invert_1);
	} else {
		if (iController != 1)
		{
			PreLoad (PNG_VARIOUS, "blue.png", &imgblue);
			PreLoad (PNG_VARIOUS, "fawn.png", &imgfawn);
			PreLoad (PNG_VARIOUS, "silver.png", &imgsilver);
			PreLoad (PNG_VARIOUS, "lava.png", &imglava);
			PreLoad (PNG_VARIOUS, "green.png", &imggreen);
			PreLoad (PNG_VARIOUS, "umber.png", &imgumber);
			PreLoad (PNG_VARIOUS, "marble.png", &imgmarble);
			PreLoad (PNG_VARIOUS, "hallway.png", &imghallway);
			PreLoad (PNG_VARIOUS, "jaffar.png", &imgjaffart);
			PreLoad (PNG_VARIOUS, "intro.png", &imgintro);
			/***/
			PreLoad (PNG_VARIOUS, "snes_back.png", &imgsnesback);
			PreLoad (PNG_VARIOUS, "snes_temp.png", &imgsnestemp);
		} else {
			PreLoad (PNG_CONTROLLER, "blue.png", &imgblue);
			PreLoad (PNG_CONTROLLER, "fawn.png", &imgfawn);
			PreLoad (PNG_CONTROLLER, "silver.png", &imgsilver);
			PreLoad (PNG_CONTROLLER, "lava.png", &imglava);
			PreLoad (PNG_CONTROLLER, "green.png", &imggreen);
			PreLoad (PNG_CONTROLLER, "umber.png", &imgumber);
			PreLoad (PNG_CONTROLLER, "marble.png", &imgmarble);
			PreLoad (PNG_CONTROLLER, "hallway.png", &imghallway);
			PreLoad (PNG_CONTROLLER, "jaffar.png", &imgjaffart);
			PreLoad (PNG_CONTROLLER, "intro.png", &imgintro);
			/***/
			PreLoad (PNG_CONTROLLER, "snes_back.png", &imgsnesback);
			PreLoad (PNG_CONTROLLER, "snes_temp.png", &imgsnestemp);
		}
		PreLoad (PNG_VARIOUS, "animated_back.png", &imganimback);
		PreLoad (PNG_BACKSS, "blue.png", &imgblueb);
		PreLoad (PNG_BACKSS, "fawn.png", &imgfawnb);
		PreLoad (PNG_BACKSS, "silver.png", &imgsilverb);
		PreLoad (PNG_BACKSS, "lava.png", &imglavab);
		PreLoad (PNG_BACKSS, "green.png", &imggreenb);
		PreLoad (PNG_BACKSS, "umber.png", &imgumberb);
		PreLoad (PNG_BACKSS, "marble.png", &imgmarbleb);
		PreLoad (PNG_BACKSS, "hallway.png", &imghallwayb);
		PreLoad (PNG_BACKSS, "jaffar.png", &imgjaffarb);
		PreLoad (PNG_BACKSS, "intro.png", &imgintrob);
		PreLoad (PNG_TEMPS, "blue.png", &imgtempb);
		PreLoad (PNG_TEMPS, "fawn.png", &imgtempf);
		PreLoad (PNG_TEMPS, "silver.png", &imgtemps);
		PreLoad (PNG_TEMPS, "lava.png", &imgtempl);
		PreLoad (PNG_TEMPS, "green.png", &imgtempg);
		PreLoad (PNG_TEMPS, "umber.png", &imgtempu);
		PreLoad (PNG_TEMPS, "marble.png", &imgtempm);
		PreLoad (PNG_TEMPS, "hallway.png", &imgtemph);
		PreLoad (PNG_TEMPS, "jaffar.png", &imgtempj);
		PreLoad (PNG_TEMPS, "intro.png", &imgtempi);
	}

	if (iEditPoP == 2)
	{
		PreLoad (PNG_BACK, "PoP2_l1r1.png", &backl1r1);
		PreLoad (PNG_BACK, "PoP2_l1r2.png", &backl1r2);
		PreLoad (PNG_BACK, "PoP2_l1r3.png", &backl1r3);
		PreLoad (PNG_BACK, "PoP2_l1r4.png", &backl1r4);
		PreLoad (PNG_BACK, "PoP2_l1r5.png", &backl1r5);
		PreLoad (PNG_BACK, "PoP2_l1r10.png", &backl1r10);
		PreLoad (PNG_BACK, "PoP2_l1r11.png", &backl1r11);
		PreLoad (PNG_BACK, "PoP2_l1r12.png", &backl1r12);
		PreLoad (PNG_BACK, "PoP2_l1r15.png", &backl1r15);
		PreLoad (PNG_BACK, "PoP2_l1r16.png", &backl1r16);
		PreLoad (PNG_BACK, "PoP2_l1r19.png", &backl1r19);
		PreLoad (PNG_BACK, "PoP2_l2r1.png", &backl2r1);
		PreLoad (PNG_BACK, "PoP2_l2r2.png", &backl2r2);
		PreLoad (PNG_BACK, "PoP2_l2r3.png", &backl2r3);
		PreLoad (PNG_BACK, "PoP2_l14r1.png", &backl14r1);
		PreLoad (PNG_BACK, "PoP2_l14r2.png", &backl14r2);
		PreLoad (PNG_BACK, "PoP2_l14r3.png", &backl14r3);
		PreLoad (PNG_BACK, "PoP2_l14r4.png", &backl14r4);
		PreLoad (PNG_BACK, "PoP2_l14r5.png", &backl14r5);
		PreLoad (PNG_BACK, "PoP2_l14r6.png", &backl14r6);
		PreLoad (PNG_BACK, "PoP2_l14r7.png", &backl14r7);
		PreLoad (PNG_BACK, "PoP2_l14r8.png", &backl14r8);
		PreLoad (PNG_BACK, "PoP2_l6r27.png", &backl6r27);
		PreLoad (PNG_BACK, "PoP2_l9r2.png", &backl9r2);
		PreLoad (PNG_BACK, "PoP2_l9r11.png", &backl9r11);
		PreLoad (PNG_BACK, "PoP2_l9r12.png", &backl9r12);
		PreLoad (PNG_BACK, "PoP2_l9r13.png", &backl9r13);
		PreLoad (PNG_BACK, "PoP2_l9r14.png", &backl9r14);
		PreLoad (PNG_BACK, "PoP2_l9r15.png", &backl9r15);
		PreLoad (PNG_BACK, "PoP2_l9r16.png", &backl9r16);
		PreLoad (PNG_BACK, "PoP2_l13r4.png", &backl13r4);
		PreLoad (PNG_BACK, "PoP2_l8r9.png", &backl8r9);

		PreLoad (PNG_RUINSD, "crack1.png", &crack1[1]);
		PreLoad (PNG_RUINSD, "crack3.png", &crack3[1]);
		PreLoad (PNG_RUINSD, "crack4.png", &crack4[1]);
		PreLoad (PNG_RUINSD, "crack5.png", &crack5[1]);
		PreLoad (PNG_RUINSD, "crack6.png", &crack6[1]);
		PreLoad (PNG_RUINSD, "crack7.png", &crack7[1]);
		PreLoad (PNG_RUINSD, "crack8.png", &crack8[1]);
		PreLoad (PNG_RUINSD, "crack9.png", &crack9[1]);
		PreLoad (PNG_RUINSD, "crack10.png", &crack10[1]);
		PreLoad (PNG_RUINSD, "crack11.png", &crack11[1]);
		PreLoad (PNG_RUINSD, "crack12.png", &crack12[1]);
		PreLoad (PNG_RUINSD, "symbol16.png", &symbol16[1]);
		PreLoad (PNG_RUINSD, "symbol32.png", &symbol32[1]);
		PreLoad (PNG_RUINSD, "symbol48.png", &symbol48[1]);
		PreLoad (PNG_RUINSD, "sel_crack1.png", &crack1[2]);
		PreLoad (PNG_RUINSD, "sel_crack3.png", &crack3[2]);
		PreLoad (PNG_RUINSD, "sel_crack4.png", &crack4[2]);
		PreLoad (PNG_RUINSD, "sel_crack5.png", &crack5[2]);
		PreLoad (PNG_RUINSD, "sel_crack6.png", &crack6[2]);
		PreLoad (PNG_RUINSD, "sel_crack7.png", &crack7[2]);
		PreLoad (PNG_RUINSD, "sel_crack8.png", &crack8[2]);
		PreLoad (PNG_RUINSD, "sel_crack9.png", &crack9[2]);
		PreLoad (PNG_RUINSD, "sel_crack10.png", &crack10[2]);
		PreLoad (PNG_RUINSD, "sel_crack11.png", &crack11[2]);
		PreLoad (PNG_RUINSD, "sel_crack12.png", &crack12[2]);
		PreLoad (PNG_RUINSD, "sel_symbol16.png", &symbol16[2]);
		PreLoad (PNG_RUINSD, "sel_symbol32.png", &symbol32[2]);
		PreLoad (PNG_RUINSD, "sel_symbol48.png", &symbol48[2]);

		PreLoad (PNG_CAVERNSD, "bottom1.png", &bottom1[1]);
		PreLoad (PNG_CAVERNSD, "bottom2.png", &bottom2[1]);
		PreLoad (PNG_CAVERNSD, "bottom3.png", &bottom3[1]);
		PreLoad (PNG_CAVERNSD, "bottom4.png", &bottom4[1]);
		PreLoad (PNG_CAVERNSD, "bottom5.png", &bottom5[1]);
		PreLoad (PNG_CAVERNSD, "bottom6.png", &bottom6[1]);
		PreLoad (PNG_CAVERNSD, "bottom7.png", &bottom7[1]);
		PreLoad (PNG_CAVERNSD, "stalactite8.png", &stalactite8[1]);
		PreLoad (PNG_CAVERNSD, "stalactite16.png", &stalactite16[1]);
		PreLoad (PNG_CAVERNSD, "stalactite24.png", &stalactite24[1]);
		PreLoad (PNG_CAVERNSD, "stalactite32.png", &stalactite32[1]);
		PreLoad (PNG_CAVERNSD, "stalactite40.png", &stalactite40[1]);
		PreLoad (PNG_CAVERNSD, "stalactite48.png", &stalactite48[1]);
		PreLoad (PNG_CAVERNSD, "stalactite56.png", &stalactite56[1]);
		PreLoad (PNG_CAVERNSD, "sel_bottom1.png", &bottom1[2]);
		PreLoad (PNG_CAVERNSD, "sel_bottom2.png", &bottom2[2]);
		PreLoad (PNG_CAVERNSD, "sel_bottom3.png", &bottom3[2]);
		PreLoad (PNG_CAVERNSD, "sel_bottom4.png", &bottom4[2]);
		PreLoad (PNG_CAVERNSD, "sel_bottom5.png", &bottom5[2]);
		PreLoad (PNG_CAVERNSD, "sel_bottom6.png", &bottom6[2]);
		PreLoad (PNG_CAVERNSD, "sel_bottom7.png", &bottom7[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite8.png", &stalactite8[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite16.png", &stalactite16[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite24.png", &stalactite24[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite32.png", &stalactite32[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite40.png", &stalactite40[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite48.png", &stalactite48[2]);
		PreLoad (PNG_CAVERNSD, "sel_stalactite56.png", &stalactite56[2]);

		PreLoad (PNG_TEMPLEB, "0.png", &templeb[0]);
		PreLoad (PNG_TEMPLEB, "1.png", &templeb[1]);
		PreLoad (PNG_TEMPLEB, "2.png", &templeb[2]);
		PreLoad (PNG_TEMPLEB, "3.png", &templeb[3]);
		PreLoad (PNG_TEMPLEB, "4.png", &templeb[4]);
		PreLoad (PNG_TEMPLEB, "5.png", &templeb[5]);
		PreLoad (PNG_TEMPLEB, "6.png", &templeb[6]);
		PreLoad (PNG_TEMPLEB, "7.png", &templeb[7]);
		PreLoad (PNG_TEMPLEB, "8.png", &templeb[8]);
		PreLoad (PNG_TEMPLEB, "9.png", &templeb[9]);
		PreLoad (PNG_TEMPLEB, "10.png", &templeb[10]);
		PreLoad (PNG_TEMPLEB, "11.png", &templeb[11]);
		PreLoad (PNG_TEMPLEB, "12.png", &templeb[12]);
		PreLoad (PNG_TEMPLEB, "13.png", &templeb[13]);
		PreLoad (PNG_TEMPLEB, "14.png", &templeb[14]);
		PreLoad (PNG_TEMPLEB, "15.png", &templeb[15]);
		PreLoad (PNG_TEMPLEB, "16.png", &templeb[16]);
		PreLoad (PNG_TEMPLEB, "17.png", &templeb[17]);
		PreLoad (PNG_TEMPLEB, "18.png", &templeb[18]);
		PreLoad (PNG_TEMPLEB, "19.png", &templeb[19]);
		PreLoad (PNG_TEMPLEB, "20.png", &templeb[20]);
		PreLoad (PNG_TEMPLEB, "21.png", &templeb[21]);
		PreLoad (PNG_TEMPLEB, "22.png", &templeb[22]);
		PreLoad (PNG_TEMPLEB, "23.png", &templeb[23]);
		PreLoad (PNG_TEMPLEB, "24.png", &templeb[24]);
		PreLoad (PNG_TEMPLEB, "25.png", &templeb[25]);
		PreLoad (PNG_TEMPLEB, "26.png", &templeb[26]);
		PreLoad (PNG_TEMPLEB, "27.png", &templeb[27]);
		PreLoad (PNG_TEMPLEB, "28.png", &templeb[28]);
		PreLoad (PNG_TEMPLEB, "29.png", &templeb[29]);
		PreLoad (PNG_TEMPLEB, "30.png", &templeb[30]);
		PreLoad (PNG_TEMPLEB, "31.png", &templeb[31]);

		iTempleBHeight[0] = 1;
		iTempleBHeight[1] = 1;
		iTempleBHeight[2] = 1;
		iTempleBHeight[3] = 1;
		iTempleBHeight[4] = 1;
		iTempleBHeight[5] = 1;
		iTempleBHeight[6] = 1;
		iTempleBHeight[7] = 1;
		iTempleBHeight[8] = 1;
		iTempleBHeight[9] = 1;
		iTempleBHeight[10] = 1;
		iTempleBHeight[11] = 1;
		iTempleBHeight[12] = 1;
		iTempleBHeight[13] = 1;
		iTempleBHeight[14] = 1;
		iTempleBHeight[15] = 1;
		iTempleBHeight[16] = 1;
		iTempleBHeight[17] = 1;
		iTempleBHeight[18] = 1;
		iTempleBHeight[19] = 2;
		iTempleBHeight[20] = 2;
		iTempleBHeight[21] = 1;
		iTempleBHeight[22] = 1;
		iTempleBHeight[23] = 1;
		iTempleBHeight[24] = 1;
		iTempleBHeight[25] = 1;
		iTempleBHeight[26] = 1;
		iTempleBHeight[27] = 1;
		iTempleBHeight[28] = 1;
		iTempleBHeight[29] = 1;
		iTempleBHeight[30] = 1;
		iTempleBHeight[31] = 1;

		PreLoad (PNG_RUINSB, "0.png", &ruinsb[0]);
		PreLoad (PNG_RUINSB, "1.png", &ruinsb[1]);
		PreLoad (PNG_RUINSB, "2.png", &ruinsb[2]);
		PreLoad (PNG_RUINSB, "3.png", &ruinsb[3]);
		PreLoad (PNG_RUINSB, "4.png", &ruinsb[4]);
		PreLoad (PNG_RUINSB, "5.png", &ruinsb[5]);
		PreLoad (PNG_RUINSB, "6.png", &ruinsb[6]);
		PreLoad (PNG_RUINSB, "7.png", &ruinsb[7]);
		PreLoad (PNG_RUINSB, "8.png", &ruinsb[8]);
		PreLoad (PNG_RUINSB, "9.png", &ruinsb[9]);
		PreLoad (PNG_RUINSB, "10.png", &ruinsb[10]);
		PreLoad (PNG_RUINSB, "12.png", &ruinsb[12]);
		PreLoad (PNG_RUINSB, "13.png", &ruinsb[13]);
		PreLoad (PNG_RUINSB, "14.png", &ruinsb[14]);
		PreLoad (PNG_RUINSB, "15.png", &ruinsb[15]);
		PreLoad (PNG_RUINSB, "16.png", &ruinsb[16]);
		PreLoad (PNG_RUINSB, "17.png", &ruinsb[17]);
		PreLoad (PNG_RUINSB, "18.png", &ruinsb[18]);
		PreLoad (PNG_RUINSB, "19.png", &ruinsb[19]);
		PreLoad (PNG_RUINSB, "20.png", &ruinsb[20]);
		PreLoad (PNG_RUINSB, "22.png", &ruinsb[22]);
		PreLoad (PNG_RUINSB, "23.png", &ruinsb[23]);
		PreLoad (PNG_RUINSB, "24.png", &ruinsb[24]);
		PreLoad (PNG_RUINSB, "25.png", &ruinsb[25]);
		PreLoad (PNG_RUINSB, "26.png", &ruinsb[26]);
		PreLoad (PNG_RUINSB, "30.png", &ruinsb[30]);
		PreLoad (PNG_RUINSB, "31.png", &ruinsb[31]);

		iRuinsBHeight[0] = 1;
		iRuinsBHeight[1] = 2;
		iRuinsBHeight[2] = 2;
		iRuinsBHeight[3] = 2;
		iRuinsBHeight[4] = 2;
		iRuinsBHeight[5] = 2;
		iRuinsBHeight[6] = 3;
		iRuinsBHeight[7] = 2;
		iRuinsBHeight[8] = 2;
		iRuinsBHeight[9] = 1;
		iRuinsBHeight[10] = 1;
		iRuinsBHeight[12] = 1;
		iRuinsBHeight[13] = 1;
		iRuinsBHeight[14] = 1;
		iRuinsBHeight[15] = 1;
		iRuinsBHeight[16] = 1;
		iRuinsBHeight[17] = 1;
		iRuinsBHeight[18] = 1;
		iRuinsBHeight[19] = 1;
		iRuinsBHeight[20] = 1;
		iRuinsBHeight[22] = 1;
		iRuinsBHeight[23] = 1;
		iRuinsBHeight[24] = 1;
		iRuinsBHeight[25] = 1;
		iRuinsBHeight[26] = 1;
		iRuinsBHeight[30] = 1;
		iRuinsBHeight[31] = 1;

		PreLoad (PNG_VARIOUS, "level_10_horse.png", &imghorse);
		PreLoad (PNG_VARIOUS, "level_6_arrow.png", &imgarrow);
		PreLoad (PNG_VARIOUS, "invisible.png", &imginvisible);
	}

	if (iEditPoP == 3)
	{
		PreLoad (PNG_VARIOUS, "curtain_left.png", &imgcurtainl);
		PreLoad (PNG_VARIOUS, "curtain_right.png", &imgcurtainr);
		PreLoad (PNG_VARIOUS, "gates.png", &imggates);
	}

	PreLoad (PNG_VARIOUS, "exit_left.png", &imgexitl);
	PreLoad (PNG_VARIOUS, "exit_right.png", &imgexitr);
	PreLoad (PNG_VARIOUS, "exit_up.png", &imgexitu);
	PreLoad (PNG_VARIOUS, "exit_down.png", &imgexitd);
	PreLoad (PNG_VARIOUS, "checkp_left.png", &imgcheckpl);
	PreLoad (PNG_VARIOUS, "checkp_right.png", &imgcheckpr);
	PreLoad (PNG_VARIOUS, "checkp_up.png", &imgcheckpu);
	PreLoad (PNG_VARIOUS, "checkp_down.png", &imgcheckpd);

	if (iEditPoP == 3)
	{
		/*** blue backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x53; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_BLUEB, sBackTemp, &blueb[iBackTemp]);
		}

		/*** fawn backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x60; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_FAWNB, sBackTemp, &fawnb[iBackTemp]);
		}

		/*** silver backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x36; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_SILVERB, sBackTemp, &silverb[iBackTemp]);
		}

		/*** lava backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x36; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_LAVAB, sBackTemp, &lavab[iBackTemp]);
		}

		/*** green backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x62; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_GREENB, sBackTemp, &greenb[iBackTemp]);
		}

		/*** umber backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x53; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_UMBERB, sBackTemp, &umberb[iBackTemp]);
		}
		for (iBackTemp = 0x54; iBackTemp <= 0x59; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp + 0xa5);
			PreLoad (PNG_UMBERB, sBackTemp, &umberb[iBackTemp]);
		}

		/*** marble backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x75; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_MARBLEB, sBackTemp, &marbleb[iBackTemp]);
		}

		/*** hallway backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x21; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_HALLWAYB, sBackTemp, &hallwayb[iBackTemp]);
		}

		/*** jaffar backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x0f; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_JAFFARB, sBackTemp, &jaffarb[iBackTemp]);
		}

		/*** intro backgrounds ***/
		for (iBackTemp = 0; iBackTemp <= 0x65; iBackTemp++)
		{
			snprintf (sBackTemp, 7, "%02x.png", iBackTemp);
			PreLoad (PNG_INTROB, sBackTemp, &introb[iBackTemp]);
		}
	}

	if (iController != 1)
	{
		PreLoad (PNG_BUTTONS, "close_0.png", &imgclose_0);
		PreLoad (PNG_BUTTONS, "close_1.png", &imgclose_1);
		PreLoad (PNG_BUTTONS, "close_big_0.png", &imgclosebig_0);
		PreLoad (PNG_BUTTONS, "close_big_1.png", &imgclosebig_1);
	} else {
		PreLoad (PNG_CONTROLLER, "close_0.png", &imgclose_0);
		PreLoad (PNG_CONTROLLER, "close_1.png", &imgclose_1);
		PreLoad (PNG_CONTROLLER, "close_big_0.png", &imgclosebig_0);
		PreLoad (PNG_CONTROLLER, "close_big_1.png", &imgclosebig_1);
	}
	if (iEditPoP == 2)
	{
		if (iController != 1)
		{
			PreLoad (PNG_BUTTONS, "guards_0.png", &imgguards_0);
			PreLoad (PNG_BUTTONS, "guards_1.png", &imgguards_1);
			PreLoad (PNG_BUTTONS, "music_0.png", &imgmusic_0);
			PreLoad (PNG_BUTTONS, "music_1.png", &imgmusic_1);
		} else {
			PreLoad (PNG_CONTROLLER, "guards_0.png", &imgguards_0);
			PreLoad (PNG_CONTROLLER, "guards_1.png", &imgguards_1);
			PreLoad (PNG_CONTROLLER, "music_0.png", &imgmusic_0);
			PreLoad (PNG_CONTROLLER, "music_1.png", &imgmusic_1);
		}
		PreLoad (PNG_BUTTONS, "edit_event_0.png", &imgee_0);
		PreLoad (PNG_BUTTONS, "edit_event_1.png", &imgee_1);
		PreLoad (PNG_BUTTONS, "end_chain_0.png", &imgec_0);
		PreLoad (PNG_BUTTONS, "end_chain_1.png", &imgec_1);
	}
	if (iEditPoP != 1)
	{
		if (iController != 1)
		{
			PreLoad (PNG_BUTTONS, "background_0.png", &imgback_0);
			PreLoad (PNG_BUTTONS, "background_1.png", &imgback_1);
		} else {
			PreLoad (PNG_CONTROLLER, "background_0.png", &imgback_0);
			PreLoad (PNG_CONTROLLER, "background_1.png", &imgback_1);
		}
	}
	if (iEditPoP == 3)
	{
		if (iController != 1)
		{
			PreLoad (PNG_BUTTONS, "template_0.png", &imgtemp_0);
			PreLoad (PNG_BUTTONS, "template_1.png", &imgtemp_1);
		} else {
			PreLoad (PNG_CONTROLLER, "template_0.png", &imgtemp_0);
			PreLoad (PNG_CONTROLLER, "template_1.png", &imgtemp_1);
		}
		PreLoad (PNG_BUTTONS, "kid_color_0.png", &imgcolor_0);
		PreLoad (PNG_BUTTONS, "kid_color_1.png", &imgcolor_1);
		PreLoad (PNG_VARIOUS, "border_room.png", &imgborderr);
	}
	if (iController != 1)
	{
		PreLoad (PNG_VARIOUS, "border_big.png", &imgborderb);
		PreLoad (PNG_VARIOUS, "border_small.png", &imgborders);
	} else {
		PreLoad (PNG_CONTROLLER, "border_big.png", &imgborderb);
		PreLoad (PNG_CONTROLLER, "border_small.png", &imgborders);
	}
	PreLoad (PNG_VARIOUS, "border_small_live.png", &imgbordersl);
	PreLoad (PNG_VARIOUS, "border_big_live.png", &imgborderbl);

	/*** custom ***/
	if (iController != 1)
	{
		PreLoad (PNG_BUTTONS, "custom_active_0.png", &imgcustoma0);
		PreLoad (PNG_BUTTONS, "custom_inactive_0.png", &imgcustomi0);
		PreLoad (PNG_BUTTONS, "custom_active_1.png", &imgcustoma1);
		PreLoad (PNG_BUTTONS, "custom_inactive_1.png", &imgcustomi1);
		PreLoad (PNG_VARIOUS, "custom.png", &imgcustom);
		PreLoad (PNG_BUTTONS, "custom_0.png", &imgcustom_0);
		PreLoad (PNG_BUTTONS, "custom_1.png", &imgcustom_1);
	} else {
		PreLoad (PNG_CONTROLLER, "custom_active_0.png", &imgcustoma0);
		PreLoad (PNG_CONTROLLER, "custom_inactive_0.png", &imgcustomi0);
		PreLoad (PNG_CONTROLLER, "custom_active_1.png", &imgcustoma1);
		PreLoad (PNG_CONTROLLER, "custom_inactive_1.png", &imgcustomi1);
		PreLoad (PNG_CONTROLLER, "custom.png", &imgcustom);
		PreLoad (PNG_CONTROLLER, "custom_0.png", &imgcustom_0);
		PreLoad (PNG_CONTROLLER, "custom_1.png", &imgcustom_1);
	}

	/*** popup things ***/
	PreLoad (PNG_VARIOUS, "faded_l.png", &imgfadedl);
	if (iController != 1)
	{
		PreLoad (PNG_VARIOUS, "popup.png", &imgpopup);
		PreLoad (PNG_BUTTONS, "OK.png", &imgok[1]);
		PreLoad (PNG_BUTTONS, "sel_OK.png", &imgok[2]);
		PreLoad (PNG_BUTTONS, "Save.png", &imgsave[1]);
		PreLoad (PNG_BUTTONS, "sel_Save.png", &imgsave[2]);
	} else {
		PreLoad (PNG_CONTROLLER, "popup.png", &imgpopup);
		PreLoad (PNG_CONTROLLER, "OK.png", &imgok[1]);
		PreLoad (PNG_CONTROLLER, "sel_OK.png", &imgok[2]);
		PreLoad (PNG_CONTROLLER, "Save.png", &imgsave[1]);
		PreLoad (PNG_CONTROLLER, "sel_Save.png", &imgsave[2]);
	}
	PreLoad (PNG_VARIOUS, "popup_yn.png", &imgpopup_yn);
	if (iController != 1)
	{
		PreLoad (PNG_BUTTONS, "Yes.png", &imgyes[1]);
		PreLoad (PNG_BUTTONS, "sel_Yes.png", &imgyes[2]);
		PreLoad (PNG_BUTTONS, "No.png", &imgno[1]);
		PreLoad (PNG_BUTTONS, "sel_No.png", &imgno[2]);
	} else {
		PreLoad (PNG_CONTROLLER, "Yes.png", &imgyes[1]);
		PreLoad (PNG_CONTROLLER, "sel_Yes.png", &imgyes[2]);
		PreLoad (PNG_CONTROLLER, "No.png", &imgno[1]);
		PreLoad (PNG_CONTROLLER, "sel_No.png", &imgno[2]);
	}
	PreLoad (PNG_VARIOUS, "help.png", &imghelp);
	if (iEditPoP == 1)
	{
		PreLoad (PNG_VARIOUS, "exe.png", &imgexe);
		PreLoad (PNG_VARIOUS, "exe_F3.png", &imgexef3);
		PreLoad (PNG_VARIOUS, "exe_F4.png", &imgexef4);
		PreLoad (PNG_VARIOUS, "exe_F5.png", &imgexef5);
		PreLoad (PNG_VARIOUS, "exe_packed.png", &imgexepacked);
		PreLoad (PNG_VARIOUS, "exe_guard_details.png", &imgexedetails);
		PreLoad (PNG_VARIOUS, "exe_packed2.png", &imgexepacked2);
		PreLoad (PNG_VARIOUS, "exe_packed3.png", &imgexepacked3);
		PreLoad (PNG_VARIOUS, "exe_action_R.png", &imgexeactionr);
		PreLoad (PNG_VARIOUS, "exe_action_F.png", &imgexeactionf);
		PreLoad (PNG_VARIOUS, "exe_action_B.png", &imgexeactionb);
		PreLoad (PNG_VARIOUS, "exe_action_U.png", &imgexeactionu);
		PreLoad (PNG_VARIOUS, "exe_action_D.png", &imgexeactiond);
		PreLoad (PNG_VARIOUS, "exe_action_J.png", &imgexeactionj);
		PreLoad (PNG_VARIOUS, "exe_action_S.png", &imgexeactions);
		PreLoad (PNG_VARIOUS, "exe_action_H.png", &imgexeactionh);
		PreLoad (PNG_VARIOUS, "exe_action_E.png", &imgexeactione);
	}
	if (iEditPoP == 2)
	{
		PreLoad (PNG_VARIOUS, "exe_pop2.png", &imgexe);
	}
	if (iEditPoP == 3)
	{
		PreLoad (PNG_VARIOUS, "exe_snes.png", &imgexe);
		PreLoad (PNG_VARIOUS, "exe_snes_music_yes.png", &imgexemusicyes);
		PreLoad (PNG_VARIOUS, "exe_snes_music_no.png", &imgexemusicno);
		PreLoad (PNG_VARIOUS, "exe_snes_haze_yes.png", &imgexehazeyes);
		PreLoad (PNG_VARIOUS, "exe_snes_haze_no.png", &imgexehazeno);
		PreLoad (PNG_VARIOUS, "exe_skel_dis.png", &imgexeskeldis);
		PreLoad (PNG_VARIOUS, "exe_F5_snes.png", &imgexef5);
		PreLoad (PNG_VARIOUS, "no_marker.png", &imgnomarker);
		PreLoad (PNG_VARIOUS, "red_prince.png", &imgredp);
		PreLoad (PNG_VARIOUS, "kid_colors.png", &imgkcolors);
		PreLoad (PNG_VARIOUS, "kid_colors_black.png", &imgkcolorsb);
		PreLoad (PNG_VARIOUS, "kid_colors_white.png", &imgkcolorsw);
		PreLoad (PNG_VARIOUS, "kid_r.png", &imgkcolorsr);
		PreLoad (PNG_VARIOUS, "kid_l.png", &imgkcolorsl);
		PreLoad (PNG_VARIOUS, "kid_f.png", &imgkcolorsf);
		PreLoad (PNG_VARIOUS, "guard_sprites_gray.png", &imggs[1]);
		PreLoad (PNG_VARIOUS, "guard_sprites_blue.png", &imggs[2]);
		/***/
		PreLoad (PNG_VARIOUS, "automatic_snes.png", &imgautomatic);
		PreLoad (PNG_VARIOUS, "sel_automatic_snes.png", &imgautomaticsel);
		for (iLoopFrame = 0; iLoopFrame <= 15; iLoopFrame++)
		{
			snprintf (sFileName, MAX_FILE, "f_%i.png", iLoopFrame);
			PreLoad (PNG_AUTOMATIC, sFileName, &imgautof[iLoopFrame]);
		}
		PreLoad (PNG_AUTOMATIC, "k_0.png", &imgautok[0]);
		PreLoad (PNG_AUTOMATIC, "k_1.png", &imgautok[1]);
		PreLoad (PNG_AUTOMATIC, "k_2.png", &imgautok[2]);
		PreLoad (PNG_AUTOMATIC, "k_4.png", &imgautok[4]);
		PreLoad (PNG_AUTOMATIC, "k_5.png", &imgautok[5]);
		PreLoad (PNG_AUTOMATIC, "k_6.png", &imgautok[6]);
		PreLoad (PNG_AUTOMATIC, "k_8.png", &imgautok[8]);
		PreLoad (PNG_AUTOMATIC, "k_9.png", &imgautok[9]);
		PreLoad (PNG_AUTOMATIC, "k_10.png", &imgautok[10]);
		PreLoad (PNG_AUTOMATIC, "k_32.png", &imgautok[32]);
		PreLoad (PNG_AUTOMATIC, "k_33.png", &imgautok[33]);
		PreLoad (PNG_AUTOMATIC, "k_34.png", &imgautok[34]);
		PreLoad (PNG_AUTOMATIC, "k_36.png", &imgautok[36]);
		PreLoad (PNG_AUTOMATIC, "k_37.png", &imgautok[37]);
		PreLoad (PNG_AUTOMATIC, "k_38.png", &imgautok[38]);
		PreLoad (PNG_AUTOMATIC, "k_40.png", &imgautok[40]);
		PreLoad (PNG_AUTOMATIC, "k_41.png", &imgautok[41]);
		PreLoad (PNG_AUTOMATIC, "k_42.png", &imgautok[42]);
		PreLoad (PNG_AUTOMATIC, "k_255.png", &imgautok[255]);
		PreLoad (PNG_AUTOMATIC, "k_unknown.png", &imgautokunk);
	}
	if (iEditPoP != 2)
	{
		PreLoad (PNG_VARIOUS, "exe_tab.png", &imgexetab);
	}
	PreLoad (PNG_VARIOUS, "statusbar_sprite.png", &imgstatusbarsprite);
	PreLoad (PNG_VARIOUS, "hexeditor.png", &imghexeditor);
	PreLoad (PNG_VARIOUS, "sel_hex_black.png", &imgshb);
	PreLoad (PNG_VARIOUS, "sel_hex_green.png", &imgshg);
	PreLoad (PNG_VARIOUS, "sel_hex_jump.png", &imgshj);
	PreLoad (PNG_VARIOUS, "sel_hex_find.png", &imgshf);
	if (iController != 1)
	{
		PreLoad (PNG_BUTTONS, "Close.png", &imgclosea[1]);
		PreLoad (PNG_BUTTONS, "sel_Close.png", &imgclosea[2]);
	} else {
		PreLoad (PNG_CONTROLLER, "Close.png", &imgclosea[1]);
		PreLoad (PNG_CONTROLLER, "sel_Close.png", &imgclosea[2]);
	}

	/*** faded tiles ***/
	switch (iEditPoP)
	{
		case 1: PreLoad (PNG_VARIOUS, "faded_s.png", &imgfadeds); break;
		case 2: PreLoad (PNG_VARIOUS, "faded_s_pop2.png", &imgfadeds); break;
		case 3: PreLoad (PNG_VARIOUS, "faded_s_snes.png", &imgfadeds); break;
	}

	/*** room thingies, 14x14 ***/
	PreLoad (PNG_ROOMS, "room1.png", &imgroom1);
	PreLoad (PNG_ROOMS, "room2.png", &imgroom2);
	PreLoad (PNG_ROOMS, "room3.png", &imgroom3);
	PreLoad (PNG_ROOMS, "room4.png", &imgroom4);
	PreLoad (PNG_ROOMS, "room5.png", &imgroom5);
	PreLoad (PNG_ROOMS, "room6.png", &imgroom6);
	PreLoad (PNG_ROOMS, "room7.png", &imgroom7);
	PreLoad (PNG_ROOMS, "room8.png", &imgroom8);
	PreLoad (PNG_ROOMS, "room9.png", &imgroom9);
	PreLoad (PNG_ROOMS, "room10.png", &imgroom10);
	PreLoad (PNG_ROOMS, "room11.png", &imgroom11);
	PreLoad (PNG_ROOMS, "room12.png", &imgroom12);
	PreLoad (PNG_ROOMS, "room13.png", &imgroom13);
	PreLoad (PNG_ROOMS, "room14.png", &imgroom14);
	PreLoad (PNG_ROOMS, "room15.png", &imgroom15);
	PreLoad (PNG_ROOMS, "room16.png", &imgroom16);
	PreLoad (PNG_ROOMS, "room17.png", &imgroom17);
	PreLoad (PNG_ROOMS, "room18.png", &imgroom18);
	PreLoad (PNG_ROOMS, "room19.png", &imgroom19);
	PreLoad (PNG_ROOMS, "room20.png", &imgroom20);
	PreLoad (PNG_ROOMS, "room21.png", &imgroom21);
	PreLoad (PNG_ROOMS, "room22.png", &imgroom22);
	PreLoad (PNG_ROOMS, "room23.png", &imgroom23);
	PreLoad (PNG_ROOMS, "room24.png", &imgroom24);
	if (iEditPoP == 2)
	{
		PreLoad (PNG_ROOMS, "room25.png", &imgroom25);
		PreLoad (PNG_ROOMS, "room26.png", &imgroom26);
		PreLoad (PNG_ROOMS, "room27.png", &imgroom27);
		PreLoad (PNG_ROOMS, "room28.png", &imgroom28);
		PreLoad (PNG_ROOMS, "room29.png", &imgroom29);
		PreLoad (PNG_ROOMS, "room30.png", &imgroom30);
		PreLoad (PNG_ROOMS, "room31.png", &imgroom31);
		PreLoad (PNG_ROOMS, "room32.png", &imgroom32);
	}

	/*** native ***/
	if (iEditPoP == 1)
	{
		PreLoad (PNG_NATIVE, "off.png", &imgnativeoff);
		PreLoad (PNG_NATIVE, "on_0.png", &imgnativeon_0);
		PreLoad (PNG_NATIVE, "on_1.png", &imgnativeon_1);
		PreLoad (PNG_NATIVE, "found.png", &imgnative_f);
		for (iButton = 1; iButton <= 12; iButton++)
		{
			snprintf (sFileName, MAX_FILE, "tab_0_%i.png", iButton);
			PreLoad (PNG_NATIVE, sFileName, &imgnativetab_0[iButton]);
			snprintf (sFileName, MAX_FILE, "tab_1_%i.png", iButton);
			PreLoad (PNG_NATIVE, sFileName, &imgnativetab_1[iButton]);
			snprintf (sFileName, MAX_FILE, "tab_0a_%i.png", iButton);
			PreLoad (PNG_NATIVE, sFileName, &imgnativetab_0a[iButton]);
		}
		PreLoad (PNG_NATIVE, "main.png", &imgnative);
		PreLoad (PNG_NATIVE, "border_big.png", &imgnative_bb);
		PreLoad (PNG_NATIVE, "border_big_live.png", &imgnative_bbl);
		for (iButton = 1; iButton <= 12; iButton++)
		{
			snprintf (sFileName, MAX_FILE, "dungeon_%i.png", iButton);
			PreLoad (PNG_NATIVE, sFileName, &imgnative_d[iButton]);
			snprintf (sFileName, MAX_FILE, "palace_%i.png", iButton);
			PreLoad (PNG_NATIVE, sFileName, &imgnative_p[iButton]);
		}
		PreLoad (PNG_NATIVE, "SDLPoP.png", &imgnative_s);
		PreLoad (PNG_NATIVE, "MININIM.png", &imgnative_m);
		PreLoad (PNG_NATIVE, "both.png", &imgnative_b);
		PreLoad (PNG_NATIVE, "Puny_Prince.png", &imgnative_y);
		for (iSixBitLoop = 0; iSixBitLoop <= 0x3f; iSixBitLoop++)
		{
			snprintf (sSixBit, 7, "%02x.png", iSixBitLoop);
			PreLoad (PNG_SIXBITRGB, sSixBit, &six_bit_rgb[iSixBitLoop]);
		}
	}

	/*** playtest ***/
	if (iEditPoP == 1)
	{
		PreLoad (PNG_PLAYTEST, "playtest.png", &imgpt);
		PreLoad (PNG_PLAYTEST, "DOSBox_disabled.png", &imgptdosboxdis);
		PreLoad (PNG_PLAYTEST, "DOSBox_off.png", &imgptdosboxoff);
		PreLoad (PNG_PLAYTEST, "DOSBox_on.png", &imgptdosboxon);
		PreLoad (PNG_PLAYTEST, "SDLPoP_disabled.png", &imgptsdlpopdis);
		PreLoad (PNG_PLAYTEST, "SDLPoP_off.png", &imgptsdlpopoff);
		PreLoad (PNG_PLAYTEST, "SDLPoP_on.png", &imgptsdlpopon);
		PreLoad (PNG_PLAYTEST, "MININIM_disabled.png", &imgptmininimdis);
		PreLoad (PNG_PLAYTEST, "MININIM_off.png", &imgptmininimoff);
		PreLoad (PNG_PLAYTEST, "MININIM_on.png", &imgptmininimon);
		PreLoad (PNG_PLAYTEST, "native_off.png", &imgptnativeoff);
		PreLoad (PNG_PLAYTEST, "native_on.png", &imgptnativeon);
		if (iController != 1)
		{
			PreLoad (PNG_PLAYTEST, "DOSBox_key.png", &imgptdosboxkey);
			PreLoad (PNG_PLAYTEST, "SDLPoP_key.png", &imgptsdlpopkey);
			PreLoad (PNG_PLAYTEST, "MININIM_key.png", &imgptmininimkey);
			PreLoad (PNG_BUTTONS, "Downloads.png", &imgdownloads[1]);
			PreLoad (PNG_BUTTONS, "sel_Downloads.png", &imgdownloads[2]);
			PreLoad (PNG_BUTTONS, "Downloadm.png", &imgdownloadm[1]);
			PreLoad (PNG_BUTTONS, "sel_Downloadm.png", &imgdownloadm[2]);
		} else {
			PreLoad (PNG_CONTROLLER, "DOSBox_key.png", &imgptdosboxkey);
			PreLoad (PNG_CONTROLLER, "SDLPoP_key.png", &imgptsdlpopkey);
			PreLoad (PNG_CONTROLLER, "MININIM_key.png", &imgptmininimkey);
			PreLoad (PNG_CONTROLLER, "Downloads.png", &imgdownloads[1]);
			PreLoad (PNG_CONTROLLER, "sel_Downloads.png", &imgdownloads[2]);
			PreLoad (PNG_CONTROLLER, "Downloadm.png", &imgdownloadm[1]);
			PreLoad (PNG_CONTROLLER, "sel_Downloadm.png", &imgdownloadm[2]);
		}
	}

	/*** Map window ***/
	if ((iEditPoP == 1) || (iEditPoP == 3))
	{
		PreLoadMap (PNG_VARIOUS, "map.png", &imgmap);
		PreLoadMap (PNG_VARIOUS, "map_grid.png", &imgmapgrid);
		PreLoadMap (PNG_VARIOUS, "map_sel_tile.png", &imgmapseltile);
		if (iEditPoP == 1)
		{
			PreLoadMap (PNG_VARIOUS, "map_panel_1.png", &imgmappanel);
			/***/
			dDir = opendir (PNG_MINI1);
			while ((stDirent = readdir (dDir)) != NULL)
			{
				if ((strcmp (stDirent->d_name, ".") != 0) &&
					(strcmp (stDirent->d_name, "..") != 0))
				{
					snprintf (sString, MAX_DATA, "0x%c%c",
						stDirent->d_name[0], stDirent->d_name[1]);
					luGroup = strtoul (sString, NULL, 16);
					snprintf (sString, MAX_DATA, "0x%c%c",
						stDirent->d_name[3], stDirent->d_name[4]);
					luVariant = strtoul (sString, NULL, 16);
					PreLoadMap (PNG_MINI1, stDirent->d_name,
						&imgmini1[luGroup][luVariant]);
				}
			}
			closedir (dDir);
		}
		if (iEditPoP == 3)
		{
			PreLoadMap (PNG_VARIOUS, "map_panel_3.png", &imgmappanel);
			/***/
			PreLoadMap (PNG_MINI3, "0.png", &imgmini3[0][0]); /*** custom ***/
			PreLoadMap (PNG_MINI3, "1.png", &imgmini3[1][0]); /*** space ***/
			PreLoadMap (PNG_MINI3, "2.png", &imgmini3[2][0]); /*** floor ***/
			PreLoadMap (PNG_MINI3, "2_3.png", &imgmini3[2][3]); /*** floor ? ***/
			PreLoadMap (PNG_MINI3, "2_4.png", &imgmini3[2][4]); /*** floor ? ***/
			PreLoadMap (PNG_MINI3, "2_7.png", &imgmini3[2][7]); /*** floor ? ***/
			PreLoadMap (PNG_MINI3, "2_255.png", &imgmini3[2][255]); /*** floor ? ***/
			PreLoadMap (PNG_MINI3, "3.png", &imgmini3[3][0]); /*** wall ***/
			PreLoadMap (PNG_MINI3, "3_255.png", &imgmini3[3][255]); /*** wall ? ***/
			PreLoadMap (PNG_MINI3, "4.png", &imgmini3[4][0]); /*** pillar ***/
			PreLoadMap (PNG_MINI3, "5.png", &imgmini3[5][0]); /*** loose ***/
			PreLoadMap (PNG_MINI3, "5_1.png", &imgmini3[5][1]); /*** loose hl ***/
			PreLoadMap (PNG_MINI3, "6.png", &imgmini3[6][0]); /*** debris ***/
			PreLoadMap (PNG_MINI3, "7.png", &imgmini3[7][0]); /*** fake fl; s ***/
			PreLoadMap (PNG_MINI3, "8.png", &imgmini3[8][0]); /*** fake fl; sdo ***/
			PreLoadMap (PNG_MINI3, "9.png", &imgmini3[9][0]); /*** fake wl; s ***/
			PreLoadMap (PNG_MINI3, "10.png", &imgmini3[10][0]); /*** fake s; fl ***/
			PreLoadMap (PNG_MINI3, "11.png", &imgmini3[11][0]); /*** fake wl; fl ***/
			PreLoadMap (PNG_MINI3, "12.png", &imgmini3[12][0]); /*** fake s; wl ***/
			PreLoadMap (PNG_MINI3, "13.png", &imgmini3[13][0]); /*** fake fl; wl ***/
			PreLoadMap (PNG_MINI3, "14.png", &imgmini3[14][0]); /*** raise ***/
			PreLoadMap (PNG_MINI3, "15.png", &imgmini3[15][0]); /*** drop ***/
			PreLoadMap (PNG_MINI3, "16.png", &imgmini3[16][0]); /*** gate; cl. ***/
			PreLoadMap (PNG_MINI3, "17.png", &imgmini3[17][0]); /*** gate; % ***/
			PreLoadMap (PNG_MINI3, "18.png", &imgmini3[18][0]); /*** gate; open ***/
			PreLoadMap (PNG_MINI3, "19.png", &imgmini3[19][0]); /*** gate top ***/
			PreLoadMap (PNG_MINI3, "20.png", &imgmini3[20][0]); /*** lv dr b (1) ***/
			/*** NO 21.png ***/
			PreLoadMap (PNG_MINI3, "22.png", &imgmini3[22][0]); /*** lv dr e (1) ***/
			/*** NO 23.png ***/
			PreLoadMap (PNG_MINI3, "24.png", &imgmini3[24][0]); /*** tele (1) ***/
			/*** NO 25.png ***/
			PreLoadMap (PNG_MINI3, "26.png", &imgmini3[26][0]); /*** sword ***/
			PreLoadMap (PNG_MINI3, "27.png", &imgmini3[27][0]); /*** chomper ***/
			PreLoadMap (PNG_MINI3, "27_2.png", &imgmini3[27][2]); /*** chomp hf ***/
			PreLoadMap (PNG_MINI3, "27_5.png", &imgmini3[27][5]); /*** chomp hl ***/
			PreLoadMap (PNG_MINI3, "28.png", &imgmini3[28][0]); /*** spike ***/
			PreLoadMap (PNG_MINI3, "28_4.png", &imgmini3[28][4]); /*** spike hf ***/
			PreLoadMap (PNG_MINI3, "28_9.png", &imgmini3[28][9]); /*** spike hl ***/
			PreLoadMap (PNG_MINI3, "29.png", &imgmini3[29][0]); /*** guillotine ***/
			PreLoadMap (PNG_MINI3, "29_1.png", &imgmini3[29][1]); /*** guil hl ***/
			PreLoadMap (PNG_MINI3, "29_2.png", &imgmini3[29][2]); /*** guil hf ***/
			PreLoadMap (PNG_MINI3, "30.png", &imgmini3[30][0]); /*** crusher ***/
			PreLoadMap (PNG_MINI3, "30_1.png", &imgmini3[30][1]); /*** crush hl ***/
			PreLoadMap (PNG_MINI3, "30_3.png", &imgmini3[30][3]); /*** crush hf ***/
			PreLoadMap (PNG_MINI3, "31.png", &imgmini3[31][0]); /*** lava ***/
			PreLoadMap (PNG_MINI3, "32.png", &imgmini3[32][0]); /*** fire ***/
			PreLoadMap (PNG_MINI3, "33.png", &imgmini3[33][0]); /*** spin. log ***/
			PreLoadMap (PNG_MINI3, "33_1.png", &imgmini3[33][1]); /*** spin hl ***/
			PreLoadMap (PNG_MINI3, "33_3.png", &imgmini3[33][3]); /*** spin hf ***/
			PreLoadMap (PNG_MINI3, "34.png", &imgmini3[34][0]); /*** stars ***/
			PreLoadMap (PNG_MINI3, "35.png", &imgmini3[35][0]); /*** mirror ***/
			PreLoadMap (PNG_MINI3, "36.png", &imgmini3[36][0]); /*** <<< ***/
			PreLoadMap (PNG_MINI3, "37.png", &imgmini3[37][0]); /*** >>> ***/
			PreLoadMap (PNG_MINI3, "38.png", &imgmini3[38][0]); /*** skeleton ***/
			PreLoadMap (PNG_MINI3, "39.png", &imgmini3[39][0]); /*** skeleton c ***/
			PreLoadMap (PNG_MINI3, "40.png", &imgmini3[40][0]); /*** heal potion ***/
			PreLoadMap (PNG_MINI3, "41.png", &imgmini3[41][0]); /*** life potion ***/
			PreLoadMap (PNG_MINI3, "42.png", &imgmini3[42][0]); /*** hurt potion ***/
			PreLoadMap (PNG_MINI3, "43.png", &imgmini3[43][0]); /*** flip potion ***/
			PreLoadMap (PNG_MINI3, "44.png", &imgmini3[44][0]); /*** flt potion ***/
			PreLoadMap (PNG_MINI3, "45.png", &imgmini3[45][0]); /*** warp potion ***/
			PreLoadMap (PNG_MINI3, "46.png", &imgmini3[46][0]); /*** kill potion ***/
			PreLoadMap (PNG_MINI3, "47.png", &imgmini3[47][0]); /*** torch (fl) ***/
			PreLoadMap (PNG_MINI3, "48.png", &imgmini3[48][0]); /*** torch (s) ***/
		}
		PreLoadMap (PNG_MINIM, "guard.png", &imgminiguard);
		PreLoadMap (PNG_MINIM, "prince.png", &imgminiprince);
		PreLoadMap (PNG_MINIM, "hover.png", &imgminihover);
		PreLoadMap (PNG_MINIM, "related.png", &imgminirelated);
		PreLoadMap (PNG_MINIM, "unknown.png", &imgminiunknown);
		/***/
		PreLoadMap (PNG_BUTTONS, "zoom-1_on_0.png", &imgzoom1on_0);
		PreLoadMap (PNG_BUTTONS, "zoom-1_on_1.png", &imgzoom1on_1);
		PreLoadMap (PNG_BUTTONS, "zoom-1_off.png", &imgzoom1off);
		PreLoadMap (PNG_BUTTONS, "zoom-fit_on_0.png", &imgzoomfiton_0);
		PreLoadMap (PNG_BUTTONS, "zoom-fit_on_1.png", &imgzoomfiton_1);
		PreLoadMap (PNG_BUTTONS, "zoom-fit_off.png", &imgzoomfitoff);
		PreLoadMap (PNG_BUTTONS, "zoom-in_on_0.png", &imgzoominon_0);
		PreLoadMap (PNG_BUTTONS, "zoom-in_on_1.png", &imgzoominon_1);
		PreLoadMap (PNG_BUTTONS, "zoom-in_off.png", &imgzoominoff);
		PreLoadMap (PNG_BUTTONS, "zoom-out_on_0.png", &imgzoomouton_0);
		PreLoadMap (PNG_BUTTONS, "zoom-out_on_1.png", &imgzoomouton_1);
		PreLoadMap (PNG_BUTTONS, "zoom-out_off.png", &imgzoomoutoff);
		PreLoadMap (PNG_BUTTONS, "arrow_down_off.png", &imgarrowdoff);
		PreLoadMap (PNG_BUTTONS, "arrow_down_on_0.png", &imgarrowdon_0);
		PreLoadMap (PNG_BUTTONS, "arrow_down_on_1.png", &imgarrowdon_1);
		PreLoadMap (PNG_BUTTONS, "arrow_left_off.png", &imgarrowloff);
		PreLoadMap (PNG_BUTTONS, "arrow_left_on_0.png", &imgarrowlon_0);
		PreLoadMap (PNG_BUTTONS, "arrow_left_on_1.png", &imgarrowlon_1);
		PreLoadMap (PNG_BUTTONS, "arrow_right_off.png", &imgarrowroff);
		PreLoadMap (PNG_BUTTONS, "arrow_right_on_0.png", &imgarrowron_0);
		PreLoadMap (PNG_BUTTONS, "arrow_right_on_1.png", &imgarrowron_1);
		PreLoadMap (PNG_BUTTONS, "arrow_up_off.png", &imgarrowuoff);
		PreLoadMap (PNG_BUTTONS, "arrow_up_on_0.png", &imgarrowuon_0);
		PreLoadMap (PNG_BUTTONS, "arrow_up_on_1.png", &imgarrowuon_1);
		PreLoadMap (PNG_VARIOUS, "border_mroom_active.png", &imgbmrooma);
		PreLoadMap (PNG_VARIOUS, "border_mroom_hover.png", &imgbmroomh);
		PreLoadMap (PNG_VARIOUS, "chk_black.png", &imgchkbmap);
		if (iController != 1)
		{
			PreLoad (PNG_BUTTONS, "map_on_0.png", &imgmapon_0);
			PreLoad (PNG_BUTTONS, "map_on_1.png", &imgmapon_1);
			PreLoad (PNG_BUTTONS, "map_off.png", &imgmapoff);
			PreLoadMap (PNG_BUTTONS, "Close.png", &imgclosem[1]);
			PreLoadMap (PNG_BUTTONS, "sel_Close.png", &imgclosem[2]);
		} else {
			PreLoad (PNG_CONTROLLER, "map_on_0.png", &imgmapon_0);
			PreLoad (PNG_CONTROLLER, "map_on_1.png", &imgmapon_1);
			PreLoad (PNG_CONTROLLER, "map_off.png", &imgmapoff);
			PreLoadMap (PNG_CONTROLLER, "Close.png", &imgclosem[1]);
			PreLoadMap (PNG_CONTROLLER, "sel_Close.png", &imgclosem[2]);
		}
	} else {
		PreLoad (PNG_VARIOUS, "grid_fragment.png", &imggrid);
	}

	/*** text ***/
	PreLoad (PNG_VARIOUS, "text.png", &imgtext);
	PreLoad (PNG_VARIOUS, "text_none.png", &imgtextnone);
	PreLoad (PNG_VARIOUS, "text_hover.png", &imgtexthover);

	/*** jump to room ***/
	PreLoad (PNG_VARIOUS, "jump_to.png", &imgjump);
	if (iEditPoP != 2)
	{
		PreLoad (PNG_VARIOUS, "jump_disable_25-32.png", &imgjumpdis25);
	}
	switch (iEditPoP)
	{
		case 1:
			PreLoad (PNG_VARIOUS, "jump_disable_16-32.png", &imgjumpdis16);
			break;
		case 2:
			PreLoad (PNG_VARIOUS, "jump_disable_29-32.png", &imgjumpdis29);
			break;
		case 3:
			PreLoad (PNG_VARIOUS, "jump_disable_28-32.png", &imgjumpdis28);
			break;
	}
	PreLoad (PNG_VARIOUS, "sel_jump.png", &imgseljump);

	/*** kid button and screen ***/
	if (iEditPoP == 1)
	{
		PreLoad (PNG_VARIOUS, "kid.png", &imgkid);
		PreLoad (PNG_VARIOUS, "kid_pos.png", &imgkidp);
		PreLoad (PNG_VARIOUS, "faded_kid.png", &imgkidf);
		PreLoad (PNG_VARIOUS, "faded_kid_P1.png", &imgkidfp1);
		PreLoad (PNG_VARIOUS, "border_kid.png", &imgkidb);
		PreLoad (PNG_VARIOUS, "border_kid_live.png", &imgkidbl);
		PreLoad (PNG_VARIOUS, "border_kid_button.png", &imgkidbb);
		PreLoad (PNG_BUTTONS, "kid_0.png", &imgkid0);
		PreLoad (PNG_BUTTONS, "kid_1.png", &imgkid1);
	}

	if (iDebug == 1)
		{ printf ("[ INFO ] Preloaded images: %i\n", iPreLoaded); }

	iDownAt = 0;
	iDownAtMap = 0;

	/*** Start with a centered map. ***/
	iXPosMapMoveOffset = 0;
	iYPosMapMoveOffset = 0;
	iMovingMap = 0;
	iDrawingOnMap = 0;

	iSelected = 1; /*** Start with the upper left selected. ***/
	iScreen = 1;

	switch (iEditPoP)
	{
		case 1: PoP1Basics(); break;
		case 2: PoP2Basics(); break;
		case 3: PoP1SNESBasics(); break;
	}
	if (iDebug == 1)
		printf ("[ INFO ] Starting in level: %i\n", iStartLevel);

	LoadLevel (iStartLevel);
	iChangeEvent = 0;
	iChangeStuck = 0;
	iChangeMarker = 0x0d;
	iChangeJumps = 3;
	iChangeFrame = 0;
	iChangePercent = 50;
	iChangeWall = 1;
	iFlameFrameDP = 1;
	iChomperFrameDP = 1;
	iChomped = 0;
	iSwordFrameDP = 1;
	iFlameFrameC = 1;
	iFlameFrameT = 1;
	oldticks = 0;
	iGuardTooltip = 0;
	iEXEDetails = 0;
	if (iEditPoP == 3) { iEXETab = 7; } else { iEXETab = 1; }
	iNativeTab = 1;
	SDL_SetCursor (curArrow);

	ShowScreen (iScreen, ascreen);
	InitPopUp();
	while (1)
	{
		if (iNoAnim == 0)
		{
			/*** This is for the animation; 12 fps (1000/83) is fine for PoP. ***/
			newticks = SDL_GetTicks();
			if (newticks > oldticks + 83)
			{
				iFlameFrameDP++;
				if (iFlameFrameDP == 10) { iFlameFrameDP = 1; }
				iChomperFrameDP++;
				if (iChomperFrameDP == 14) { iChomperFrameDP = 1; }
				iSwordFrameDP++;
				if (iSwordFrameDP == 49) { iSwordFrameDP = 1; }
				iFlameFrameC++;
				if (iFlameFrameC == 9) { iFlameFrameC = 1; }
				iFlameFrameT++;
				if (iFlameFrameT == 5) { iFlameFrameT = 1; }
				ShowScreen (iScreen, ascreen);
				oldticks = newticks;
			}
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
							InitScreenAction ("enter");
							break;
						case SDL_CONTROLLER_BUTTON_B:
							switch (iScreen)
							{
								case 1:
									Quit(); break;
								case 2:
									iBrokenRoomLinks = BrokenRoomLinks (0);
									iScreen = 1; break;
								case 3:
									iScreen = 1; break;
							}
							break;
						case SDL_CONTROLLER_BUTTON_X:
							if (iScreen != 2)
							{
								iScreen = 2;
								iMovingRoom = 0;
								iMovingNewBusy = 0;
								iChangingBrokenRoom = iCurRoom;
								iChangingBrokenSide = 1;
								PlaySound ("wav/screen2or3.wav");
							} else if (iBrokenRoomLinks == 0) {
								iBrokenRoomLinks = 1;
								PlaySound ("wav/screen2or3.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_Y:
							if (iScreen == 2)
							{
								iBrokenRoomLinks = BrokenRoomLinks (0);
							}
							if (iScreen != 3)
							{
								iScreen = 3;
								PlaySound ("wav/screen2or3.wav");
							}
							break;
						case SDL_CONTROLLER_BUTTON_BACK:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								if ((iUsesNative != 0) ||
									(iFoundSDLPoP != 0) || (iFoundMININIM != 0))
								{
									Native (iSelected, ascreen, 0);
								} else {
									printf ("[ WARN ] No native PoP1 found!\n");
								}
							}
							if (iScreen == 2)
							{
								if (iBrokenRoomLinks == 1)
								{
									LinkMinus();
								} else {
									if ((iEditPoP == 1) || (iEditPoP == 3)) { MapShow(); }
								}
							}
							if ((iScreen == 3) && (iEditPoP != 2))
							{
								if (EventInfo (iChangeEvent, 3) == 0) /*** if "n" ***/
									{ EventNext (0); } /*** "y" ***/
										else { EventNext (1); } /*** "n" ***/
							}
							break;
						case SDL_CONTROLLER_BUTTON_GUIDE:
							if (iChanged != 0) { CallSave (0); } break;
						case SDL_CONTROLLER_BUTTON_START:
							if (iEditPoP == 1)
							{
								AutoUse ((int)luLevelNr);
							} else {
								RunLevel ((int)luLevelNr);
							}
							break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
							if ((int)luLevelNr != 1)
							{
								if ((iChanged != 0) && (iNoSave == 0))
									{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
								if (iYesNo != 0)
								{
									if (iYesNo == 2) { CallSave (0); }
									Prev ((int)luLevelNr);
								}
							}
							break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
							if (((int)luLevelNr != 0) && ((int)luLevelNr != 28))
							{
								if ((iChanged != 0) && (iNoSave == 0))
									{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
								if (iYesNo != 0)
								{
									if (iYesNo == 2) { CallSave (0); }
									Next ((int)luLevelNr);
								}
							}
							break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							InitScreenAction ("left"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							InitScreenAction ("right"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							InitScreenAction ("up"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							InitScreenAction ("down"); break;
					}
					ShowScreen (iScreen, ascreen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iYJoy1 = SDL_JoystickGetAxis (joystick, 1);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					iYJoy2 = SDL_JoystickGetAxis (joystick, 4);
					if ((iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if ((SDL_GetTicks() - joyleft) > 300)
						{
							switch (iScreen)
							{
								case 1:
									if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
										(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
										(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
									{
										iCurRoom = iRoomConnections[iCurRoom][1];
										PlaySound ("wav/scroll.wav");
									}
									break;
								case 3:
									ChangeEvent (-1, 0);
									break;
							}
							joyleft = SDL_GetTicks();
						}
					}
					if ((iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if ((SDL_GetTicks() - joyright) > 300)
						{
							switch (iScreen)
							{
								case 1:
									if ((iRoomConnections[iCurRoom][2] != 0) && /*** DOS ***/
										(iRoomConnections[iCurRoom][2] != 254) && /*** SNES ***/
										(iRoomConnections[iCurRoom][2] != 255)) /*** SNES ***/
									{
										iCurRoom = iRoomConnections[iCurRoom][2];
										PlaySound ("wav/scroll.wav");
									}
									break;
								case 3:
									ChangeEvent (1, 0);
									break;
							}
							joyright = SDL_GetTicks();
						}
					}
					if ((iYJoy1 < -30000) || (iYJoy2 < -30000)) /*** up ***/
					{
						if ((SDL_GetTicks() - joyup) > 300)
						{
							switch (iScreen)
							{
								case 1:
									if ((iRoomConnections[iCurRoom][3] != 0) && /*** DOS ***/
										(iRoomConnections[iCurRoom][3] != 254) && /*** SNES ***/
										(iRoomConnections[iCurRoom][3] != 255)) /*** SNES ***/
									{
										iCurRoom = iRoomConnections[iCurRoom][3];
										PlaySound ("wav/scroll.wav");
									}
									break;
								case 3:
									ChangeEvent (10, 0);
									break;
							}
							joyup = SDL_GetTicks();
						}
					}
					if ((iYJoy1 > 30000) || (iYJoy2 > 30000)) /*** down ***/
					{
						if ((SDL_GetTicks() - joydown) > 300)
						{
							switch (iScreen)
							{
								case 1:
									if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
										(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
										(iRoomConnections[iCurRoom][4] != 255)) /*** SNES ***/
									{
										iCurRoom = iRoomConnections[iCurRoom][4];
										PlaySound ("wav/scroll.wav");
									}
									break;
								case 3:
									ChangeEvent (-10, 0);
									break;
							}
							joydown = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT)
					{
						if ((SDL_GetTicks() - trigleft) > 300)
						{
							InitScreenAction ("left bracket");
							trigleft = SDL_GetTicks();
						}
					}
					if (event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT)
					{
						if ((SDL_GetTicks() - trigright) > 300)
						{
							InitScreenAction ("right bracket");
							trigright = SDL_GetTicks();
						}
					}
					ShowScreen (iScreen, ascreen);
					break;
				case SDL_KEYDOWN: /*** https://wiki.libsdl.org/SDL_Keycode ***/
					switch (event.key.keysym.sym)
					{
						case SDLK_F1:
							if (iScreen == 1)
							{
								Help();
							}
							break;
						case SDLK_F2:
							if (iScreen == 1)
							{
								if (iEditPoP != 2)
								{
									snprintf (sEXELoc, MAX_FILE, "%s", POP1_EXECUTABLE);
								} else {
									snprintf (sEXELoc, MAX_FILE, "%s", POP2_EXECUTABLE);
								}
								if (strcmp (sEXEType, "missing") == 0)
								{
									printf ("[ INFO ] %s does not exist.\n", sEXELoc);
								} else if (strcmp (sEXEType, "unknown") == 0) {
									printf ("[ INFO ] %s has an unknown executable type.\n",
										sEXELoc);
								} else {
									EXE();
								}
							}
							break;
						case SDLK_F3:
							if (iScreen == 1)
							{
								if (iEditPoP == 1)
								{
									if ((strcmp (sEXEType, "missing") != 0) &&
										(strcmp (sEXEType, "unknown") != 0))
									{
										EXE_F3();
									} else {
										printf ("[ INFO ] Missing or unknown executable.\n");
									}
								}
								if (iEditPoP == 3)
								{
									if ((strcmp (sEXEType, "US") == 0) ||
										(strcmp (sEXEType, "EU") == 0))
									{
										Text();
									} else {
										printf ("[ INFO ] %s has an incompatible"
											" executable type.\n", sSNESFile);
									}
								}
							}
							break;
						case SDLK_F4:
							if (iScreen == 1)
							{
								if (iEditPoP == 1)
								{
									if ((strcmp (sEXEType, "missing") != 0) &&
										(strcmp (sEXEType, "unknown") != 0))
									{
										/* This if() prevents the program from reacting to the
										 * closure of other windows, such as SDLPoP, with Alt+F4.
										 */
										if ((!(event.key.keysym.mod & KMOD_LALT)) &&
											(!(event.key.keysym.mod & KMOD_RALT)))
											{ EXE_F4(); }
									} else {
										printf ("[ INFO ] Missing or unknown executable.\n");
									}
								}
								if (iEditPoP == 3) { Automatic(); }
							}
							break;
						case SDLK_F5:
							if (iScreen == 1)
							{
								if (iEditPoP != 2)
								{
									if ((strcmp (sEXEType, "missing") != 0) &&
										(strcmp (sEXEType, "unknown") != 0))
									{
										EXE_F5();
									} else {
										printf ("[ INFO ] Missing or unknown executable.\n");
									}
								}
							}
							break;
						case SDLK_F12:
							if (iScreen == 1)
							{
								if ((strcmp (sEXEType, "missing") != 0) &&
									(strcmp (sEXEType, "unknown") != 0))
								{
									switch (iEditPoP)
									{
										case 1:
											snprintf (sHexPathFile, MAX_FILE, "%s", POP1_EXECUTABLE);
											break;
										case 2:
											snprintf (sHexPathFile, MAX_FILE, "%s", POP2_EXECUTABLE);
											break;
										case 3:
											snprintf (sHexPathFile, MAX_FILE, "%s", sSNESFile);
											break;
									}
									HexEditor();
								} else {
									printf ("[ INFO ] Missing or unknown executable.\n");
								}
							}
							break;
						case SDLK_LEFTBRACKET:
							InitScreenAction ("left bracket");
							break;
						case SDLK_RIGHTBRACKET:
							InitScreenAction ("right bracket");
							break;
						case SDLK_d:
							if (iEditPoP == 1)
							{
								AutoUse ((int)luLevelNr);
							} else {
								RunLevel ((int)luLevelNr);
							}
							break;
						case SDLK_SLASH:
							if (iScreen == 1) { ClearRoom(); }
							break;
						case SDLK_BACKSLASH:
							if (iScreen == 1)
							{
								/*** Randomize the entire level. ***/
								iYesNo = InitPopUpYN (2);
								if (iYesNo == 2)
								{
									for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
									{
										for (iTemp = 1; iTemp <= 30; iTemp++)
										{
											UseTile (-1, iTemp, iTemp2, 0);
										}
									}
									iChanged++;
									PlaySound ("wav/ok_close.wav");
								}
							}
							break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							if (((event.key.keysym.mod & KMOD_LALT) ||
								(event.key.keysym.mod & KMOD_RALT)) && (iScreen == 1))
							{
								Zoom (1);
								iExtras = 0;
								PlaySound ("wav/extras.wav");
							} else {
								InitScreenAction ("enter");
							}
							break;
						case SDLK_BACKSPACE:
							if ((iScreen == 2) && (iBrokenRoomLinks == 1))
							{
								LinkMinus();
							}
							break;
						case SDLK_ESCAPE:
						case SDLK_q:
							switch (iScreen)
							{
								case 1:
									Quit(); break;
								case 2:
									iBrokenRoomLinks = BrokenRoomLinks (0);
									iScreen = 1; break;
								case 3:
									iScreen = 1; break;
							}
							break;
						case SDLK_LEFT:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								switch (iScreen)
								{
									case 1:
										if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
											(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
											(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
										{
											iCurRoom = iRoomConnections[iCurRoom][1];
											PlaySound ("wav/scroll.wav");
										}
										break;
									case 3:
										ChangeEvent (-1, 0);
										break;
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iScreen == 3)
								{
									ChangeEvent (-10, 0);
								}
							} else {
								InitScreenAction ("left");
							}
							break;
						case SDLK_RIGHT:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								switch (iScreen)
								{
									case 1:
										if ((iRoomConnections[iCurRoom][2] != 0) && /*** DOS ***/
											(iRoomConnections[iCurRoom][2] != 254) && /*** SNES ***/
											(iRoomConnections[iCurRoom][2] != 255)) /*** SNES ***/
										{
											iCurRoom = iRoomConnections[iCurRoom][2];
											PlaySound ("wav/scroll.wav");
										}
										break;
									case 3:
										ChangeEvent (1, 0);
										break;
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iScreen == 3)
								{
									ChangeEvent (10, 0);
								}
							} else {
								InitScreenAction ("right");
							}
							break;
						case SDLK_UP:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iScreen == 1)
								{
									if ((iRoomConnections[iCurRoom][3] != 0) && /*** DOS ***/
										(iRoomConnections[iCurRoom][3] != 254) && /*** SNES ***/
										(iRoomConnections[iCurRoom][3] != 255)) /*** SNES ***/
									{
										iCurRoom = iRoomConnections[iCurRoom][3];
										PlaySound ("wav/scroll.wav");
									}
								}
							} else {
								InitScreenAction ("up");
							}
							break;
						case SDLK_DOWN:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iScreen == 1)
								{
									if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
										(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
										(iRoomConnections[iCurRoom][4] != 255)) /*** SNES ***/
									{
										iCurRoom = iRoomConnections[iCurRoom][4];
										PlaySound ("wav/scroll.wav");
									}
								}
							} else {
								InitScreenAction ("down");
							}
							break;
						case SDLK_y:
							if ((iEditPoP != 2) && (iScreen == 3))
							{
								if (EventInfo (iChangeEvent, 3) == 0) { EventNext (0); }
							}
							break;
						case SDLK_n:
							if ((iEditPoP != 2) && (iScreen == 3))
							{
								if (EventInfo (iChangeEvent, 3) == 1) { EventNext (1); }
							}
							break;
						case SDLK_t:
							if (iScreen == 1) { InitScreenAction ("env"); }
							break;
						case SDLK_MINUS:
						case SDLK_KP_MINUS:
							if ((int)luLevelNr != 1)
							{
								if ((iChanged != 0) && (iNoSave == 0))
									{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
								if (iYesNo != 0)
								{
									if (iYesNo == 2) { CallSave (0); }
									Prev ((int)luLevelNr);
								}
							}
							break;
						case SDLK_KP_PLUS:
						case SDLK_EQUALS:
							if (((int)luLevelNr != 0) && ((int)luLevelNr != 28))
							{
								if ((iChanged != 0) && (iNoSave == 0))
									{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
								if (iYesNo != 0)
								{
									if (iYesNo == 2) { CallSave (0); }
									Next ((int)luLevelNr);
								}
							}
							break;
						case SDLK_r:
							if (iScreen != 2)
							{
								iScreen = 2;
								iMovingRoom = 0;
								iMovingNewBusy = 0;
								iChangingBrokenRoom = iCurRoom;
								iChangingBrokenSide = 1;
								PlaySound ("wav/screen2or3.wav");
							} else if (iBrokenRoomLinks == 0) {
								iBrokenRoomLinks = 1;
								PlaySound ("wav/screen2or3.wav");
							}
							break;
						case SDLK_e:
							if (iScreen == 2)
							{
								iBrokenRoomLinks = BrokenRoomLinks (0);
							}
							if (iScreen != 3)
							{
								iScreen = 3;
								PlaySound ("wav/screen2or3.wav");
							}
							break;
						case SDLK_s:
							if (iChanged != 0) { CallSave (0); } break;
						case SDLK_z:
							if (iScreen == 1)
							{
								Zoom (0);
								iExtras = 0;
								PlaySound ("wav/extras.wav");
							}
							break;
						case SDLK_f:
							if (iScreen == 1)
							{
								Zoom (1);
								iExtras = 0;
								PlaySound ("wav/extras.wav");
							}
							break;
						case SDLK_QUOTE:
							if (iScreen == 1)
							{
								if ((event.key.keysym.mod & KMOD_LSHIFT) ||
									(event.key.keysym.mod & KMOD_RSHIFT))
								{
									iYesNo = InitPopUpYN (3);
									if (iYesNo == 2)
									{
										Sprinkle();
										PlaySound ("wav/extras.wav");
										iChanged++;
									}
								} else {
									if (iEditPoP != 3)
									{
										SetLocation (iCurRoom, iSelected, iLastThing,
											iLastModifier[1], iLastModifier[2],
											iLastModifier[3], iLastModifier[4]);
									} else {
										/* If we would only use SetLocationSNES(), the tile
										 * transformation based on what is under the tile
										 * would not happen.
										 */
										iTileNr = GetTileNrSNES (iLastThingSNES[1],
											iLastThingSNES[2], iLastThingSNES[3],
											iLastThingSNES[4], iLastModifierSNES);
										if (iTileNr != 0) /*** If it is not a custom tile... ***/
										{
											UseTile (iTileNr, iSelected, iCurRoom, 0);
										} else {
											SetLocationSNES (iCurRoom, iSelected, iLastThingSNES[1],
												iLastThingSNES[2], iLastThingSNES[3],
												iLastThingSNES[4], iLastModifierSNES, 0);
										}
									}
									PlaySound ("wav/ok_close.wav");
									iChanged++;
								}
							}
							break;
						case SDLK_h:
							if (iScreen == 1)
							{
								FlipRoom (iCurRoom, 1);
								PlaySound ("wav/extras.wav");
								iChanged++;
							}
							break;
						case SDLK_v:
							if (iScreen == 1)
							{
								if ((event.key.keysym.mod & KMOD_LCTRL) ||
									(event.key.keysym.mod & KMOD_RCTRL))
								{
									CopyPaste (iCurRoom, 2);
									PlaySound ("wav/extras.wav");
									iChanged++;
								} else {
									FlipRoom (iCurRoom, 2);
									PlaySound ("wav/extras.wav");
									iChanged++;
								}
							}
							break;
						case SDLK_c:
							if (iScreen == 1)
							{
								if ((event.key.keysym.mod & KMOD_LCTRL) ||
									(event.key.keysym.mod & KMOD_RCTRL))
								{
									CopyPaste (iCurRoom, 1);
									PlaySound ("wav/extras.wav");
								}
							}
							break;
						case SDLK_i:
							if (iScreen == 1)
							{
								if (iInfo == 0) { iInfo = 1; } else { iInfo = 0; }
							}
							break;
						case SDLK_0: /*** empty ***/
						case SDLK_KP_0:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 0, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (1, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_1: /*** floor ***/
						case SDLK_KP_1:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								if (cCurType == 'd')
								{
									SetLocation (iCurRoom, iSelected, 1, 0, -1, -1, -1);
								} else {
									SetLocation (iCurRoom, iSelected, 1, 1, -1, -1, -1);
								}
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (2, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_2: /*** loose floor ***/
						case SDLK_KP_2:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 11, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (5, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_3: /*** closed gate ***/
						case SDLK_KP_3:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 4, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (16, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_4: /*** open gate ***/
						case SDLK_KP_4:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 4, 1, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (18, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_5: /*** flame ***/
						case SDLK_KP_5:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 19, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (47, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_6: /*** spike ***/
						case SDLK_KP_6:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 2, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (28, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_7: /*** small pillar ***/
						case SDLK_KP_7:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 3, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (4, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_8: /*** chomper ***/
						case SDLK_KP_8:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 18, 0, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (27, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_9: /*** wall ***/
						case SDLK_KP_9:
							if ((iScreen == 1) && (iEditPoP == 1))
							{
								SetLocation (iCurRoom, iSelected, 20, 1, -1, -1, -1);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							if ((iScreen == 1) && (iEditPoP == 3))
							{
								UseTile (3, iSelected, iCurRoom, 0);
								PlaySound ("wav/ok_close.wav"); iChanged++;
							}
							break;
						case SDLK_p:
							if (iScreen == 1)
							{
								if ((event.key.keysym.mod & KMOD_LCTRL) ||
									(event.key.keysym.mod & KMOD_RCTRL))
								{
									/*** Print template data. ***/
									if (iEditPoP == 3)
									{
										for (iTemp = 0; iTemp < 30; iTemp++)
										{
											iBack = iBackA[iCurRoom][iTemp];
											if (((iEXEType == 1) || (iEXEType == 2)) &&
												(cCurType == 'f') &&
												((iBack >= 0x80) && (iBack <= 0x97)))
											{
												/*** fawn cloud backgrounds for US and EU ***/
												iBack-=0x55;
											} else if ((cCurType == 'u') &&
												((iBack >= 0xf9) && (iBack <= 0xfe))) {
												/*** umber bus error occurred ***/
												iBack-=0xa5;
											}
											printf ("%02x %02x %02x %02x %02x %02x\n",
												iBlock1A[iCurRoom][iTemp],
												iBlock2A[iCurRoom][iTemp],
												iBlock3A[iCurRoom][iTemp],
												iBlock4A[iCurRoom][iTemp],
												iModifierA[iCurRoom][iTemp][1],
												iBack);
										}
									}
								}
							}
							break;
						case SDLK_x:
							if ((iEditPoP == 1) && (iScreen == 1))
							{
								if ((iUsesNative != 0) ||
									(iFoundSDLPoP != 0) || (iFoundMININIM != 0))
								{
									Native (iSelected, ascreen, 0);
								} else {
									printf ("[ WARN ] No native PoP1 found!\n");
								}
							}
							break;
						case SDLK_m:
							/*** && (iScreen == 2) ***/
							if ((iEditPoP == 1) || (iEditPoP == 3))
							{
								if (iBrokenRoomLinks == 0)
								{
									if (iMapOpen == 0)
									{
										MapShow();
									} else {
										SDL_RaiseWindow (windowmap);
									}
								}
							}
							break;
						case SDLK_j:
							JumpTo (1);
							break;
						case SDLK_l:
							JumpTo (2);
							break;
						default: break;
					}
					ShowScreen (iScreen, ascreen);
					break;
				case SDL_MOUSEMOTION:
					iOldXPos = iXPos;
					iOldYPos = iYPos;
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if ((iOldXPos == iXPos) && (iOldYPos == iYPos)) { break; }

					if (iScreen == 2)
					{
						if (iMovingRoom != 0) { ShowScreen (2, ascreen); }
					}

					/*** Level 10 warning. ***/
					if ((iEditPoP == 2) && ((luLevelNr == 10) ||
						(luLevelNr == 24)) && (arKidRoom[1] == 22))
					{
						if (OnLevelBar() == 1)
						{
							if (iLvlWarning != 10)
								{ iLvlWarning = 10; ShowScreen (iScreen, ascreen); }
						} else {
							if (iLvlWarning != 0)
								{ iLvlWarning = 0; ShowScreen (iScreen, ascreen); }
						}
					}

					/*** Level 21 warning. ***/
					if ((iEditPoP == 3) && (luLevelNr == 21))
					{
						if (OnLevelBar() == 1)
						{
							if (iLvlWarning != 21)
								{ iLvlWarning = 21; ShowScreen (iScreen, ascreen); }
						} else {
							if (iLvlWarning != 0)
								{ iLvlWarning = 0; ShowScreen (iScreen, ascreen); }
						}
					}

					/*** ZSNES ***/
					if (iEditPoP == 3)
					{
						if (OnLevelBar() == 1)
						{
							if (iZSNES != 1)
								{ iZSNES = 1; ShowScreen (iScreen, ascreen); }
						} else {
							if (iZSNES != 0)
								{ iZSNES = 0; ShowScreen (iScreen, ascreen); }
						}
					}

					if (iScreen == 1)
					{
						/*** User hovers over tiles in the upper row. ***/
						if ((InArea (iHor1, iVer1 + iTTP1, iHor2, iVer2 + iTTPO)
							== 1) && (iSelected != 1))
							{ iSelected = 1; ShowScreen (1, ascreen); }
						else if ((InArea (iHor2, iVer1 + iTTP1, iHor3, iVer2 + iTTPO)
							== 1) && (iSelected != 2))
							{ iSelected = 2; ShowScreen (1, ascreen); }
						else if ((InArea (iHor3, iVer1 + iTTP1, iHor4, iVer2 + iTTPO)
							== 1) && (iSelected != 3))
							{ iSelected = 3; ShowScreen (1, ascreen); }
						else if ((InArea (iHor4, iVer1 + iTTP1, iHor5, iVer2 + iTTPO)
							== 1) && (iSelected != 4))
							{ iSelected = 4; ShowScreen (1, ascreen); }
						else if ((InArea (iHor5, iVer1 + iTTP1, iHor6, iVer2 + iTTPO)
							== 1) && (iSelected != 5))
							{ iSelected = 5; ShowScreen (1, ascreen); }
						else if ((InArea (iHor6, iVer1 + iTTP1, iHor7, iVer2 + iTTPO)
							== 1) && (iSelected != 6))
							{ iSelected = 6; ShowScreen (1, ascreen); }
						else if ((InArea (iHor7, iVer1 + iTTP1, iHor8, iVer2 + iTTPO)
							== 1) && (iSelected != 7))
							{ iSelected = 7; ShowScreen (1, ascreen); }
						else if ((InArea (iHor8, iVer1 + iTTP1, iHor9, iVer2 + iTTPO)
							== 1) && (iSelected != 8))
							{ iSelected = 8; ShowScreen (1, ascreen); }
						else if ((InArea (iHor9, iVer1 + iTTP1, iHor10, iVer2 + iTTPO)
							== 1) && (iSelected != 9))
							{ iSelected = 9; ShowScreen (1, ascreen); }
						else if ((InArea (iHor10, iVer1 + iTTP1, iHor10 + iDX,
							iVer2 + iTTPO) == 1) && (iSelected != 10))
						{ iSelected = 10; ShowScreen (1, ascreen); }

						/*** User hovers over tiles in the middle row. ***/
						else if ((InArea (iHor1, iVer2 + iTTPO, iHor2, iVer3 + iTTPO)
							== 1) && (iSelected != 11))
							{ iSelected = 11; ShowScreen (1, ascreen); }
						else if ((InArea (iHor2, iVer2 + iTTPO, iHor3, iVer3 + iTTPO)
							== 1) && (iSelected != 12))
							{ iSelected = 12; ShowScreen (1, ascreen); }
						else if ((InArea (iHor3, iVer2 + iTTPO, iHor4, iVer3 + iTTPO)
							== 1) && (iSelected != 13))
							{ iSelected = 13; ShowScreen (1, ascreen); }
						else if ((InArea (iHor4, iVer2 + iTTPO, iHor5, iVer3 + iTTPO)
							== 1) && (iSelected != 14))
							{ iSelected = 14; ShowScreen (1, ascreen); }
						else if ((InArea (iHor5, iVer2 + iTTPO, iHor6, iVer3 + iTTPO)
							== 1) && (iSelected != 15))
							{ iSelected = 15; ShowScreen (1, ascreen); }
						else if ((InArea (iHor6, iVer2 + iTTPO, iHor7, iVer3 + iTTPO)
							== 1) && (iSelected != 16))
							{ iSelected = 16; ShowScreen (1, ascreen); }
						else if ((InArea (iHor7, iVer2 + iTTPO, iHor8, iVer3 + iTTPO)
							== 1) && (iSelected != 17))
							{ iSelected = 17; ShowScreen (1, ascreen); }
						else if ((InArea (iHor8, iVer2 + iTTPO, iHor9, iVer3 + iTTPO)
							== 1) && (iSelected != 18))
							{ iSelected = 18; ShowScreen (1, ascreen); }
						else if ((InArea (iHor9, iVer2 + iTTPO, iHor10, iVer3 + iTTPO)
							== 1) && (iSelected != 19))
							{ iSelected = 19; ShowScreen (1, ascreen); }
						else if ((InArea (iHor10, iVer2 + iTTPO, iHor10 + iDX,
							iVer3 + iTTPO) == 1) && (iSelected != 20))
						{ iSelected = 20; ShowScreen (1, ascreen); }

						/*** User hovers over tiles in the bottom row. ***/
						else if ((InArea (iHor1, iVer3 + iTTPO, iHor2, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 21))
							{ iSelected = 21; ShowScreen (1, ascreen); }
						else if ((InArea (iHor2, iVer3 + iTTPO, iHor3, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 22))
							{ iSelected = 22; ShowScreen (1, ascreen); }
						else if ((InArea (iHor3, iVer3 + iTTPO, iHor4, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 23))
							{ iSelected = 23; ShowScreen (1, ascreen); }
						else if ((InArea (iHor4, iVer3 + iTTPO, iHor5, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 24))
							{ iSelected = 24; ShowScreen (1, ascreen); }
						else if ((InArea (iHor5, iVer3 + iTTPO, iHor6, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 25))
							{ iSelected = 25; ShowScreen (1, ascreen); }
						else if ((InArea (iHor6, iVer3 + iTTPO, iHor7, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 26))
							{ iSelected = 26; ShowScreen (1, ascreen); }
						else if ((InArea (iHor7, iVer3 + iTTPO, iHor8, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 27))
							{ iSelected = 27; ShowScreen (1, ascreen); }
						else if ((InArea (iHor8, iVer3 + iTTPO, iHor9, iVer3 + iDY + iTTPO)
							== 1) && (iSelected != 28))
							{ iSelected = 28; ShowScreen (1, ascreen); }
						else if ((InArea (iHor9, iVer3 + iTTPO, iHor10, iVer3 + iDY +
							iTTPO) == 1) && (iSelected != 29))
							{ iSelected = 29; ShowScreen (1, ascreen); }
						else if ((InArea (iHor10, iVer3 + iTTPO, iHor10 + iDX,
							iVer3 + iDY + iTTPO) == 1) && (iSelected != 30))
						{ iSelected = 30; ShowScreen (1, ascreen); }

						/*** extras ***/
						if ((InArea (610, 3, 619, 12) == 1) && (iExtras != 1))
							{ iExtras = 1; ShowScreen (1, ascreen); }
						else if ((InArea (620, 3, 629, 12) == 1) && (iExtras != 2))
							{ iExtras = 2; ShowScreen (1, ascreen); }
						else if ((InArea (630, 3, 639, 12) == 1) && (iExtras != 3))
							{ iExtras = 3; ShowScreen (1, ascreen); }
						else if ((InArea (640, 3, 649, 12) == 1) && (iExtras != 4))
							{ iExtras = 4; ShowScreen (1, ascreen); }
						else if ((InArea (650, 3, 659, 12) == 1) && (iExtras != 5))
							{ iExtras = 5; ShowScreen (1, ascreen); }
						else if ((InArea (610, 13, 619, 22) == 1) && (iExtras != 6))
							{ iExtras = 6; ShowScreen (1, ascreen); }
						else if ((InArea (620, 13, 629, 22) == 1) && (iExtras != 7))
							{ iExtras = 7; ShowScreen (1, ascreen); }
						else if ((InArea (630, 13, 639, 22) == 1) && (iExtras != 8))
							{ iExtras = 8; ShowScreen (1, ascreen); }
						else if ((InArea (640, 13, 649, 22) == 1) && (iExtras != 9))
							{ iExtras = 9; ShowScreen (1, ascreen); }
						else if ((InArea (650, 13, 659, 22) == 1) && (iExtras != 10))
							{ iExtras = 10; ShowScreen (1, ascreen); }
						else if ((InArea (610, 3, 659, 22) == 0) && (iExtras != 0))
							{ iExtras = 0; ShowScreen (1, ascreen); }
					}

					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (0, 50, 25, 430) == 1) /*** left arrow ***/
						{
							if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][1] != 255)) /*** SNES ***/
								iDownAt = 1;
						}
						if (InArea (667, 50, 692, 430) == 1) /*** right arrow ***/
						{
							if ((iRoomConnections[iCurRoom][2] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][2] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][2] != 255)) /*** SNES ***/
								iDownAt = 2;
						}
						if (InArea (25, 25, 667, 50) == 1) /*** up arrow ***/
						{
							if ((iRoomConnections[iCurRoom][3] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][3] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][3] != 255)) /*** SNES ***/
								iDownAt = 3;
						}
						if (InArea (25, 430, 667, 455) == 1) /*** down arrow ***/
						{
							if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][4] != 255)) /*** SNES ***/
								iDownAt = 4;
						}
						if (InArea (0, 25, 25, 50) == 1) /*** rooms ***/
						{
							if (iBrokenRoomLinks == 0)
							{
								iDownAt = 5;
							} else {
								iDownAt = 11;
							}
						}
						if (InArea (667, 25, 692, 50) == 1) /*** events ***/
						{
							iDownAt = 6;
						}
						if (InArea (0, 430, 25, 455) == 1) /*** save ***/
						{
							iDownAt = 7;
						}
						if (InArea (667, 430, 692, 455) == 1) /*** quit ***/
						{
							iDownAt = 8;
						}
						if (InArea (0, 0, 25, 25) == 1) /*** previous ***/
						{
							iDownAt = 9;
						}
						if (InArea (667, 0, 692, 25) == 1) /*** next ***/
						{
							iDownAt = 10;
						}

						if (iScreen == 2)
						{
							if (iBrokenRoomLinks == 0)
							{
								for (iTemp = 0; iTemp < iRooms; iTemp++) /*** x ***/
								{
									for (iTemp2 = 0; iTemp2 < iRooms; iTemp2++) /*** y ***/
									{
										if (InArea (297 + (iTemp * 15), 61 + (iTemp2 * 15),
											310 + (iTemp * 15), 74 + (iTemp2 * 15)) == 1)
										{
											if (iRoomArray[iTemp + 1][iTemp2 + 1] != 0)
											{
												iMovingNewBusy = 0;
												iMovingRoom = iRoomArray[iTemp + 1][iTemp2 + 1];
											}
										}
									}
								}
								for (iTemp2 = 0; iTemp2 < iRooms; iTemp2++) /*** y ***/
								{
									if (iTemp2 < 24) /*** right pane ***/
									{
										if (InArea (272, 61 + (iTemp2 * 15),
											272 + 14, 61 + 14 + (iTemp2 * 15)) == 1)
										{
											if (iRoomArray[25][iTemp2 + 1] != 0)
											{
												iMovingNewBusy = 0;
												iMovingRoom = iRoomArray[25][iTemp2 + 1];
											}
										}
									} else { /*** left pane ***/
										if ((InArea (247, 301 + ((iTemp2 - 24) * 15),
											247 + 14, 301 + 14 + ((iTemp2 - 24) * 15)) == 1) &&
											(iEditPoP == 2))
										{
											if (iRoomArray[25][iTemp2 + 1] != 0)
											{
												iMovingNewBusy = 0;
												iMovingRoom = iRoomArray[25][iTemp2 + 1];
											}
										}
									}
								}

								/*** Map window ***/
								if (InArea (599, 63, 599 + 25, 63 + 25) == 1)
								{
									iDownAt = 12;
								}

								/*** rooms broken ***/
								if (InArea (629, 63, 654, 88) == 1)
								{
									iDownAt = 11;
								}
							} else {
								MouseSelectAdj();
							}
						}

						if (iScreen == 3) /*** events ***/
						{
							if (InArea (251, 254, 336, 286) == 1) /*** edit left ***/
								{ if (iEditLeftOn != 1) { iEditLeftOn = 1; } }
							if (InArea (346, 254, 431, 286) == 1) /*** end left ***/
								{ if (iEndLeftOn != 1) { iEndLeftOn = 1; } }
							if (InArea (476, 254, 561, 286) == 1) /*** edit right ***/
								{ if (iEditRightOn != 1) { iEditRightOn = 1; } }
							if (InArea (571, 254, 656, 286) == 1) /*** end right ***/
								{ if (iEndRightOn != 1) { iEndRightOn = 1; } }
						}
					}
					ShowScreen (iScreen, ascreen);
					break;
				case SDL_MOUSEBUTTONUP:
					iDownAt = 0;
					iEditLeftOn = 0;
					iEndLeftOn = 0;
					iEditRightOn = 0;
					iEndRightOn = 0;
					if (event.button.button == 1) /*** left mouse button, change ***/
					{
						if (InArea (0, 50, 25, 430) == 1) /*** left arrow ***/
						{
							if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][1] != 255)) { /*** SNES ***/
								iCurRoom = iRoomConnections[iCurRoom][1];
								PlaySound ("wav/scroll.wav"); }
						}
						if (InArea (667, 50, 692, 430) == 1) /*** right arrow ***/
						{
							if ((iRoomConnections[iCurRoom][2] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][2] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][2] != 255)) { /*** SNES ***/
								iCurRoom = iRoomConnections[iCurRoom][2];
								PlaySound ("wav/scroll.wav"); }
						}
						if (InArea (25, 25, 667, 50) == 1) /*** up arrow ***/
						{
							if ((iRoomConnections[iCurRoom][3] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][3] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][3] != 255)) { /*** SNES ***/
								iCurRoom = iRoomConnections[iCurRoom][3];
								PlaySound ("wav/scroll.wav"); }
						}
						if (InArea (25, 430, 667, 455) == 1) /*** down arrow ***/
						{
							if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
								(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
								(iRoomConnections[iCurRoom][4] != 255)) { /*** SNES ***/
								iCurRoom = iRoomConnections[iCurRoom][4];
								PlaySound ("wav/scroll.wav"); }
						}
						if (InArea (0, 25, 25, 50) == 1) /*** rooms ***/
						{
							if (iScreen != 2)
							{
								iScreen = 2; iMovingRoom = 0; iMovingNewBusy = 0;
								iChangingBrokenRoom = iCurRoom;
								iChangingBrokenSide = 1;
								PlaySound ("wav/screen2or3.wav");
							}
						}
						if (InArea (667, 25, 692, 50) == 1) /*** events ***/
						{
							if (iScreen == 2)
							{
								iBrokenRoomLinks = BrokenRoomLinks (0);
							}
							if (iScreen != 3)
							{
								iScreen = 3;
								PlaySound ("wav/screen2or3.wav");
							}
						}
						if (InArea (0, 430, 25, 455) == 1) /*** save ***/
						{
							if (iChanged != 0) { CallSave (0); }
						}
						if (InArea (667, 430, 692, 455) == 1) /*** quit ***/
						{
							switch (iScreen)
							{
								case 1:
									Quit(); break;
								case 2:
									iBrokenRoomLinks = BrokenRoomLinks (0);
									iScreen = 1; break;
								case 3:
									iScreen = 1; break;
							}
						}
						if (InArea (0, 0, 25, 25) == 1) /*** previous ***/
						{
							if ((iChanged != 0) && (iNoSave == 0))
								{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
							if (iYesNo != 0)
							{
								if (iYesNo == 2) { CallSave (0); }
								Prev ((int)luLevelNr);
								ShowScreen (iScreen, ascreen);
							}
							break; /*** Stop processing SDL_MOUSEBUTTONUP. ***/
						}
						if (InArea (667, 0, 692, 25) == 1) /*** next ***/
						{
							if ((iChanged != 0) && (iNoSave == 0))
								{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
							if (iYesNo != 0)
							{
								if (iYesNo == 2) { CallSave (0); }
								Next ((int)luLevelNr);
								ShowScreen (iScreen, ascreen);
							}
							break; /*** Stop processing SDL_MOUSEBUTTONUP. ***/
						}
						if (OnLevelBar() == 1) /*** level bar ***/
						{
							if (iEditPoP == 1)
							{
								AutoUse ((int)luLevelNr);
								break; /*** Stop processing SDL_MOUSEBUTTONUP. ***/
							} else {
								RunLevel ((int)luLevelNr);
							}
						}

						if (iScreen == 1)
						{
							if (InArea (iHor1, iVer1 + iTTP1, iHor10 + iDX,
								iVer3 + iDY + iTTPO) == 1) /*** middle field ***/
							{
								keystate = SDL_GetKeyboardState (NULL);
								if ((keystate[SDL_SCANCODE_LSHIFT]) ||
									(keystate[SDL_SCANCODE_RSHIFT]))
								{
									if (iEditPoP != 3)
									{
										SetLocation (iCurRoom, iSelected, iLastThing,
											iLastModifier[1], iLastModifier[2], iLastModifier[3],
											iLastModifier[4]);
									} else {
										/* If we would only use SetLocationSNES(), the tile
										 * transformation based on what is under the tile
										 * would not happen.
										 */
										iTileNr = GetTileNrSNES (iLastThingSNES[1],
											iLastThingSNES[2], iLastThingSNES[3],
											iLastThingSNES[4], iLastModifierSNES);
										if (iTileNr != 0) /*** If it is not a custom tile... ***/
										{
											UseTile (iTileNr, iSelected, iCurRoom, 0);
										} else {
											SetLocationSNES (iCurRoom, iSelected, iLastThingSNES[1],
												iLastThingSNES[2], iLastThingSNES[3],
												iLastThingSNES[4], iLastModifierSNES, 0);
										}
									}
									PlaySound ("wav/ok_close.wav");
									iChanged++;
								} else if ((keystate[SDL_SCANCODE_LCTRL]) ||
									(keystate[SDL_SCANCODE_RCTRL])) {
									if (iEditPoP == 1)
									{
										if ((iUsesNative != 0) ||
											(iFoundSDLPoP != 0) || (iFoundMININIM != 0))
										{
											Native (iSelected, ascreen, 0);
										} else {
											printf ("[ WARN ] No native PoP1 found!\n");
										}
									}
								} else {
									ChangePos (iSelected, ascreen);
									ShowScreen (iScreen, ascreen); break;
								}
							}

							/*** 1 ***/
							if (InArea (610, 3, 619, 12) == 1)
							{
								Zoom (0);
								iExtras = 0;
								PlaySound ("wav/extras.wav");
							}

							/*** 4 ***/
							if (InArea (640, 3, 649, 12) == 1)
							{
								InitScreenAction ("env");
							}

							/*** 6 ***/
							if (InArea (610, 13, 619, 22) == 1)
							{
								iYesNo = InitPopUpYN (3);
								if (iYesNo == 2)
								{
									Sprinkle();
									PlaySound ("wav/extras.wav");
									iChanged++;
								}
							}

							/*** 8 ***/
							if (InArea (630, 13, 639, 22) == 1)
							{
								FlipRoom (iCurRoom, 1);
								PlaySound ("wav/extras.wav");
								iChanged++;
							}

							/*** 3 ***/
							if (InArea (630, 3, 639, 12) == 1)
							{
								FlipRoom (iCurRoom, 2);
								PlaySound ("wav/extras.wav");
								iChanged++;
							}

							/*** 2 ***/
							if (InArea (620, 3, 629, 12) == 1)
							{
								CopyPaste (iCurRoom, 1);
								PlaySound ("wav/extras.wav");
							}

							/*** 7 ***/
							if (InArea (620, 13, 629, 22) == 1)
							{
								CopyPaste (iCurRoom, 2);
								PlaySound ("wav/extras.wav");
								iChanged++;
							}

							/*** 5 ***/
							if (InArea (650, 3, 659, 12) == 1)
							{
								Help();
							}

							/*** 10 ***/
							if (InArea (650, 13, 659, 22) == 1)
							{
								if (iEditPoP != 2)
								{
									snprintf (sEXELoc, MAX_FILE, "%s", POP1_EXECUTABLE);
								} else {
									snprintf (sEXELoc, MAX_FILE, "%s", POP2_EXECUTABLE);
								}
								if (strcmp (sEXEType, "missing") == 0)
								{
									printf ("[ INFO ] %s does not exist.\n", sEXELoc);
								} else if (strcmp (sEXEType, "unknown") == 0) {
									printf ("[ INFO ] %s has an unknown executable type.\n",
										sEXELoc);
								} else {
									EXE();
								}
							}
						}

						if (iScreen == 2) /*** room links screen ***/
						{
							if (iBrokenRoomLinks == 0)
							{
								for (iTemp = 0; iTemp < iRooms; iTemp++) /*** x ***/
								{
									for (iTemp2 = 0; iTemp2 < iRooms; iTemp2++) /*** y ***/
									{
										if (InArea (297 + (iTemp * 15), 61 + (iTemp2 * 15),
											310 + (iTemp * 15), 74 + (iTemp2 * 15)) == 1)
										{
											if (iMovingRoom != 0)
											{
												if (iRoomArray[iTemp + 1][iTemp2 + 1] == 0)
												{
													RemoveOldRoom();
													AddNewRoom (iTemp + 1, iTemp2 + 1, iMovingRoom);
													iChanged++;
												}
												iMovingRoom = 0; iMovingNewBusy = 0;
											}
										}
									}
								}
								for (iTemp2 = 0; iTemp2 < iRooms; iTemp2++) /*** y ***/
								{
									if (iTemp2 < 24) /*** right pane ***/
									{
										if (InArea (272, 61 + (iTemp2 * 15),
											272 + 14, 61 + 14 + (iTemp2 * 15)) == 1)
										{
											if (iMovingRoom != 0)
											{
												if (iRoomArray[25][iTemp2 + 1] == 0)
												{
													RemoveOldRoom();
													AddNewRoom (25, iTemp2 + 1, iMovingRoom);
													iChanged++;
												}
												iMovingRoom = 0; iMovingNewBusy = 0;
											}
										}
									} else { /*** left pane ***/
										if ((InArea (247, 301 + ((iTemp2 - 24) * 15),
											247 + 14, 301 + 14 + ((iTemp2 - 24) * 15)) == 1) &&
											(iEditPoP == 2))
										{
											if (iMovingRoom != 0)
											{
												if (iRoomArray[25][iTemp2 + 1] == 0)
												{
													RemoveOldRoom();
													AddNewRoom (25, iTemp2 + 1, iMovingRoom);
													iChanged++;
												}
												iMovingRoom = 0; iMovingNewBusy = 0;
											}
										}
									}
								}

								/*** Map window ***/
								if (((iEditPoP == 1) || (iEditPoP == 3)) && (iMapOpen == 0))
								{
									if (InArea (599, 63, 599 + 25, 63 + 25) == 1)
									{
										MapShow();
									}
								}

								/*** rooms broken ***/
								if (InArea (629, 63, 654, 88) == 1)
								{
									iBrokenRoomLinks = 1;
									PlaySound ("wav/screen2or3.wav");
								}
							} else {
								if (MouseSelectAdj() == 1)
								{
									LinkPlus();
								}
							}
						}

						if (iScreen == 3) /*** events screen ***/
						{
							/*** Change event number ***/
							if (InArea (343, 60, 355, 79) == 1)
								{ ChangeEvent (-10, 0); }
							if (InArea (358, 60, 370, 79) == 1)
								{ ChangeEvent (-1, 0); }
							if (InArea (428, 60, 440, 79) == 1)
								{ ChangeEvent (1, 0); }
							if (InArea (443, 60, 455, 79) == 1)
								{ ChangeEvent (10, 0); }

							/*** room (1-24) ***/
							if ((iYPos >= 115 * iScale) &&
								(iYPos <= 129 * iScale))
							{
								for (iTemp = 1; iTemp <= 24; iTemp++)
								{
									if ((iXPos >= (297 + ((iTemp - 1) * 15)) * iScale)
										&& (iXPos <= (311 + ((iTemp - 1) * 15)) * iScale))
									{
										if (iEditPoP != 2)
										{
											EventRoom (iTemp);
										} else {
											iPoP2DoorRoom[iChangeEvent] = iTemp;
											PlaySound ("wav/check_box.wav");
											iChanged++;
										}
									}
								}
							}
							/*** room (25-32) ***/
							if ((iYPos >= 150 * iScale) &&
								(iYPos <= 164 * iScale) && (iEditPoP == 2))
							{
								for (iTemp = 25; iTemp <= 32; iTemp++)
								{
									if ((iXPos >= (297 + ((iTemp - 25) * 15)) * iScale)
										&& (iXPos <= (311 + ((iTemp - 25) * 15)) * iScale))
									{
										iPoP2DoorRoom[iChangeEvent] = iTemp;
										PlaySound ("wav/check_box.wav");
										iChanged++;
									}
								}
							}

							/*** location ***/
							for (iTemp2 = 1; iTemp2 <= 3; iTemp2++)
							{
								for (iTemp = 1; iTemp <= 10; iTemp++)
								{
									if ((iXPos >= (462 + ((iTemp - 1) * 15)) * iScale)
										&& (iXPos <= (475 + ((iTemp - 1) * 15)) * iScale))
									{
										if ((iYPos >= (155 + ((iTemp2 - 1) * 15)) * iScale)
											&& (iYPos <= (168 + ((iTemp2 - 1) * 15)) * iScale))
										{
											if (iEditPoP != 2)
											{
												EventDoor (iTemp, iTemp2);
											} else {
												iPoP2DoorLocation[iChangeEvent] =
													((iTemp2 - 1) * 10) + iTemp - 1;
												PlaySound ("wav/check_box.wav");
												iChanged++;
											}
										}
									}
								}
							}

							if (iEditPoP != 2)
							{
								/*** next ***/
								if (InArea (582, 225, 595, 238) == 1) { EventNext (1); }
								if (InArea (597, 225, 610, 238) == 1) { EventNext (0); }
							} else {
								/*** left chain ***/
								PlusMinus (&iPoP2DoorLeft[iChangeEvent],
									319, 224, 0, 255, -10, 1);
								PlusMinus (&iPoP2DoorLeft[iChangeEvent],
									334, 224, 0, 255, -1, 1);
								PlusMinus (&iPoP2DoorLeft[iChangeEvent],
									404, 224, 0, 255, 1, 1);
								PlusMinus (&iPoP2DoorLeft[iChangeEvent],
									419, 224, 0, 255, 10, 1);
								/*** right chain ***/
								PlusMinus (&iPoP2DoorRight[iChangeEvent],
									544, 224, 0, 255, -10, 1);
								PlusMinus (&iPoP2DoorRight[iChangeEvent],
									559, 224, 0, 255, -1, 1);
								PlusMinus (&iPoP2DoorRight[iChangeEvent],
									629, 224, 0, 255, 1, 1);
								PlusMinus (&iPoP2DoorRight[iChangeEvent],
									644, 224, 0, 255, 10, 1);

								if (InArea (251, 254, 336, 286) == 1)
								{ /*** edit left ***/
									iChangeEvent = iPoP2DoorLeft[iChangeEvent];
									PlaySound ("wav/screen2or3.wav");
								}
								if (InArea (346, 254, 431, 286) == 1)
								{ /*** end left ***/
									iPoP2DoorLeft[iChangeEvent] = 253;
									PlaySound ("wav/screen2or3.wav");
									iChanged++;
								}
								if (InArea (476, 254, 561, 286) == 1)
								{ /*** edit right ***/
									iChangeEvent = iPoP2DoorRight[iChangeEvent];
									PlaySound ("wav/screen2or3.wav");
								}
								if (InArea (571, 254, 656, 286) == 1)
								{ /*** end right ***/
									iPoP2DoorRight[iChangeEvent] = 253;
									PlaySound ("wav/screen2or3.wav");
									iChanged++;
								}

								/*** checkpoints ***/
								PlusMinus (&iCheckPoints[0], 306, 301, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[0], 376, 301, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[1], 391, 301, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[1], 461, 301, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[2], 306, 325, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[2], 376, 325, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[3], 391, 325, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[3], 461, 325, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[4], 306, 349, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[4], 376, 349, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[5], 391, 349, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[5], 461, 349, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[6], 306, 373, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[6], 376, 373, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[7], 391, 373, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[7], 461, 373, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[8], 306, 397, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[8], 376, 397, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[9], 391, 397, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[9], 461, 397, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[10], 484, 325, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[10], 554, 325, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[11], 569, 325, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[11], 639, 325, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[12], 484, 349, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[12], 554, 349, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[13], 569, 349, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[13], 639, 349, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[14], 484, 373, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[14], 554, 373, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[15], 569, 373, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[15], 639, 373, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[16], 484, 397, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[16], 554, 397, 0, 99, 1, 1);
								PlusMinus (&iCheckPoints[17], 569, 397, 0, 99, -1, 1);
								PlusMinus (&iCheckPoints[17], 639, 397, 0, 99, 1, 1);
							}
						}
					}
					if (event.button.button == 2) /*** middle mouse button, clear ***/
					{
						if (iScreen == 1) { ClearRoom(); }
					}
					if (event.button.button == 3) /*** right mouse button ***/
					{
						if (iScreen == 1)
						{
							/*** Randomize the entire level. ***/
							iYesNo = InitPopUpYN (2);
							if (iYesNo == 2)
							{
								for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
								{
									for (iTemp = 1; iTemp <= 30; iTemp++)
									{
										UseTile (-1, iTemp, iTemp2, 0);
									}
								}
								PlaySound ("wav/ok_close.wav");
								iChanged++;
							}
						}
						if (iScreen == 2)
						{
							if (iBrokenRoomLinks == 1)
							{
								if (MouseSelectAdj() == 1)
								{
									LinkMinus();
								}
							}
						}
					}
					ShowScreen (iScreen, ascreen);
					break;
				case SDL_MOUSEWHEEL:
					if (event.wheel.y > 0) /*** scroll wheel up ***/
					{
						if (InArea (iHor1, iVer1 + iTTP1, iHor10 + iDX,
							iVer3 + iDY + iTTPO) == 1) /*** middle field ***/
						{
							keystate = SDL_GetKeyboardState (NULL);
							if ((keystate[SDL_SCANCODE_LSHIFT]) ||
								(keystate[SDL_SCANCODE_RSHIFT]))
							{ /*** right ***/
								if ((iRoomConnections[iCurRoom][2] != 0) && /*** DOS ***/
									(iRoomConnections[iCurRoom][2] != 254) && /*** SNES ***/
									(iRoomConnections[iCurRoom][2] != 255)) { /*** SNES ***/
									iCurRoom = iRoomConnections[iCurRoom][2];
									PlaySound ("wav/scroll.wav"); }
							} else { /*** up ***/
								if ((iRoomConnections[iCurRoom][3] != 0) && /*** DOS ***/
									(iRoomConnections[iCurRoom][3] != 254) && /*** SNES ***/
									(iRoomConnections[iCurRoom][3] != 255)) { /*** SNES ***/
									iCurRoom = iRoomConnections[iCurRoom][3];
									PlaySound ("wav/scroll.wav"); }
							}
						}
					}
					if (event.wheel.y < 0) /*** scroll wheel down ***/
					{
						if (InArea (iHor1, iVer1 + iTTP1, iHor10 + iDX,
							iVer3 + iDY + iTTPO) == 1) /*** middle field ***/
						{
							keystate = SDL_GetKeyboardState (NULL);
							if ((keystate[SDL_SCANCODE_LSHIFT]) ||
								(keystate[SDL_SCANCODE_RSHIFT]))
							{ /*** left ***/
								if ((iRoomConnections[iCurRoom][1] != 0) && /*** DOS ***/
									(iRoomConnections[iCurRoom][1] != 254) && /*** SNES ***/
									(iRoomConnections[iCurRoom][1] != 255)) { /*** SNES ***/
									iCurRoom = iRoomConnections[iCurRoom][1];
									PlaySound ("wav/scroll.wav"); }
							} else { /*** down ***/
								if ((iRoomConnections[iCurRoom][4] != 0) && /*** DOS ***/
									(iRoomConnections[iCurRoom][4] != 254) && /*** SNES ***/
									(iRoomConnections[iCurRoom][4] != 255)) { /*** SNES ***/
									iCurRoom = iRoomConnections[iCurRoom][4];
									PlaySound ("wav/scroll.wav"); }
							}
						}
					}
					ShowScreen (iScreen, ascreen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowScreen (iScreen, ascreen); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
				default:
					break;
			}
		}
		PreventCPUEating();
	}
}
