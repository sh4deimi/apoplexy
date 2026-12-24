/* Map, text, and utility interfaces. */
/*****************************************************************************/
void MapAction (char *sAction)
/*****************************************************************************/
{
	float fLowest;

	if (strcmp (sAction, "left") == 0)
	{
		if (MapGridStartX() < 33)
		{
			iXPosMapMoveOffset += (51 * ZoomGet());
			PlaySound ("wav/screen2or3.wav");
		}
	}

	if (strcmp (sAction, "up") == 0)
	{
		if (MapGridStartY() < 33)
		{
			iYPosMapMoveOffset += (31 * ZoomGet());
			PlaySound ("wav/screen2or3.wav");
		}
	}

	if (strcmp (sAction, "down") == 0)
	{
		fLowest = 33 - (MAP_BIG_AREA_H * (ZoomGet() - 1));
		if (MapGridStartY() > fLowest)
		{
			iYPosMapMoveOffset -= (31 * ZoomGet());
			PlaySound ("wav/screen2or3.wav");
		}
	}

	if (strcmp (sAction, "right") == 0)
	{
		fLowest = 33 - (MAP_BIG_AREA_W * (ZoomGet() - 1));
		if (MapGridStartX() > fLowest)
		{
			iXPosMapMoveOffset -= (51 * ZoomGet());
			PlaySound ("wav/screen2or3.wav");
		}
	}

	if (strcmp (sAction, "in") == 0)
	{
		if (ZoomGet() < MAX_ZOOM)
		{
			ZoomIncrease();
			/*** Back to a centered map. ***/
			iXPosMapMoveOffset = 0;
			iYPosMapMoveOffset = 0;
			PlaySound ("wav/screen2or3.wav");
		}
	}

	if (strcmp (sAction, "out") == 0)
	{
		if (ZoomGet() > 1)
		{
			ZoomDecrease();
			/*** Back to a centered map. ***/
			iXPosMapMoveOffset = 0;
			iYPosMapMoveOffset = 0;
			PlaySound ("wav/screen2or3.wav");
		}
	}
}
/*****************************************************************************/
int MapEvents (SDL_Event event)
/*****************************************************************************/
{
	int iIsMapEvent;
	const Uint8 *keystate;

	iIsMapEvent = 0;

	switch (event.type)
	{
		case SDL_CONTROLLERBUTTONDOWN:
			/*** This event has no windowID. ***/
			if (iActiveWindowID == iWindowMapID)
			{
				MapControllerDown (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_CONTROLLERBUTTONUP:
			/*** This event has no windowID. ***/
			if (iActiveWindowID == iWindowMapID)
			{
				MapControllerUp (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_CONTROLLERAXISMOTION:
			/*** This event has no windowID. ***/
			if (iActiveWindowID == iWindowMapID)
			{
				MapControllerMotion (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_KEYDOWN:
			if (event.key.windowID == iWindowMapID)
			{
				MapKeyDown (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_KEYUP:
			if (event.key.windowID == iWindowMapID)
			{
				MapKeyUp (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_MOUSEMOTION:
			if (event.motion.windowID == iWindowMapID)
			{
				MapMouseMotion (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			if (event.button.windowID == iWindowMapID)
			{
				MapButtonDown (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_MOUSEBUTTONUP:
			if (event.button.windowID == iWindowMapID)
			{
				MapButtonUp (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_MOUSEWHEEL:
			if (event.wheel.windowID == iWindowMapID)
			{
				MapMouseWheel (event);
				iIsMapEvent = 1;
			}
			break;
		case SDL_WINDOWEVENT:
			if (event.window.windowID == iWindowMapID)
			{
				switch (event.window.event)
				{
					case SDL_WINDOWEVENT_EXPOSED:
						if (iEditPoP != 2) { ShowMap(); } break;
					case SDL_WINDOWEVENT_CLOSE:
						MapHide(); break;
					case SDL_WINDOWEVENT_FOCUS_GAINED:
						iActiveWindowID = iWindowMapID;
						keystate = SDL_GetKeyboardState (NULL);
						if (keystate[SDL_SCANCODE_TAB]) { iIgnoreTab = 1; }
						break;
				}
				iIsMapEvent = 1;
			}
			break;
		case SDL_QUIT:
			/*** This event has no windowID, probably. ***/
			if (iActiveWindowID == iWindowMapID)
			{
				Quit();
				iIsMapEvent = 1;
			}
			break;
	}

	return (iIsMapEvent);
}
/*****************************************************************************/
void MapControllerDown (SDL_Event event)
/*****************************************************************************/
{
	if (event.cbutton.button != 0) { } /*** To prevent warnings. ***/

	/*** Nothing for now. ***/
}
/*****************************************************************************/
void MapControllerUp (SDL_Event event)
/*****************************************************************************/
{
	switch (event.cbutton.button)
	{
		case SDL_CONTROLLER_BUTTON_B:
			MapHide();
			break;
		case SDL_CONTROLLER_BUTTON_GUIDE:
			if (iMapShowNumbers == 0)
				{ iMapShowNumbers = 1; }
					else { iMapShowNumbers = 0; }
			PlaySound ("wav/check_box.wav");
			break;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER: MapAction ("out"); break;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER: MapAction ("in"); break;
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT: MapAction ("left"); break;
		case SDL_CONTROLLER_BUTTON_DPAD_UP: MapAction ("up"); break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN: MapAction ("down"); break;
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT: MapAction ("right"); break;
	}
}
/*****************************************************************************/
void MapControllerMotion (SDL_Event event)
/*****************************************************************************/
{
	if (event.caxis.axis != 0) { } /*** To prevent warnings. ***/

	/*** Nothing for now. ***/
}
/*****************************************************************************/
void MapButtonDown (SDL_Event event)
/*****************************************************************************/
{
	float fLowest;
	int iTileNr;

	if (event.button.button == 1)
	{
		if (InAreaMap (1189, 809, 1189 + 85, 809 + 32) == 1) /*** Close ***/
			{ iDownAtMap = 1; }
		if (InAreaMap (17, 809, 17 + 32, 809 + 32) == 1) /*** Zoom: in ***/
			{ if (ZoomGet() < MAX_ZOOM) { iDownAtMap = 2; } }
		if (InAreaMap (64, 809, 64 + 32, 809 + 32) == 1) /*** Zoom: out ***/
			{ if (ZoomGet() > 1) { iDownAtMap = 3; } }
		if (InAreaMap (111, 809, 111 + 32, 809 + 32) == 1) /*** Zoom: 1 ***/
			{ if (ZoomGet() != DEFAULT_ZOOM) { iDownAtMap = 4; } }
		if (InAreaMap (158, 809, 158 + 32, 809 + 32) == 1) /*** Zoom: fit ***/
			{ if (iZoom != 0) { iDownAtMap = 5; } }
		if (InAreaMap (252, 809, 252 + 32, 809 + 32) == 1) /*** arrow left ***/
		{
			if (MapGridStartX() < 33)
			{
				iDownAtMap = 6;
			}
		}
		if (InAreaMap (299, 809, 299 + 32, 809 + 32) == 1) /*** arrow up ***/
		{
			if (MapGridStartY() < 33)
			{
				iDownAtMap = 7;
			}
		}
		if (InAreaMap (346, 809, 346 + 32, 809 + 32) == 1) /*** arrow down ***/
		{
			fLowest = 33 - (MAP_BIG_AREA_H * (ZoomGet() - 1));
			if (MapGridStartY() > fLowest)
			{
				iDownAtMap = 8;
			}
		}
		if (InAreaMap (393, 809, 393 + 32, 809 + 32) == 1) /*** arrow right ***/
		{
			fLowest = 33 - (MAP_BIG_AREA_W * (ZoomGet() - 1));
			if (MapGridStartX() > fLowest)
			{
				iDownAtMap = 9;
			}
		}
		if (iMapEditPanel == 0)
		{
			if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
				33 + MAP_BIG_AREA_H) == 1) /*** big area ***/
			{
				/*** Start map movement. ***/
				if (iMovingMap == 0)
				{
					iXPosMapMoveStart = iXPosMap;
					iYPosMapMoveStart = iYPosMap;
					iMovingMap = 1;

					iMapMoved = 0;
				}
			}
		} else {
			if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
				33 + 477) == 1) /*** big area ABOVE PANEL ***/
			{
				if (iEditPoP == 1)
				{
					iDrawingOnMap = 1;
					/***/
					iTileNr = GetTileNr (iThingA[iMapHoverRoom][iMapHoverTile - 1],
						iModifierA[iMapHoverRoom][iMapHoverTile - 1][1]);
					if (iTileNr != iMapSelTile)
					{
						UseTile (iMapSelTile, iMapHoverTile, iMapHoverRoom, 0);
						PlaySound ("wav/ok_close.wav");
						iChanged++;
					}
				}
			}
		}
	}
	ShowMap();
}
/*****************************************************************************/
void MapButtonUp (SDL_Event event)
/*****************************************************************************/
{
	iDownAtMap = 0;

	/*** Used for looping. ***/
	int iLoopTile;

	/*** Stop map movement. ***/
	if (iMovingMap == 1)
	{
		iMovingMap = 0;
		SDL_SetCursor (curArrow);
		/*** No sound here. ***/
	}

	if (event.button.button == 1)
	{
		if (InAreaMap (1189, 809, 1189 + 85, 809 + 32) == 1) /*** Close ***/
			{ MapHide(); }
		if (InAreaMap (17, 809, 17 + 32, 809 + 32) == 1) /*** Zoom: in ***/
			{ MapAction ("in"); }
		if (InAreaMap (64, 809, 64 + 32, 809 + 32) == 1) /*** Zoom: out ***/
			{ MapAction ("out"); }
		if (InAreaMap (111, 809, 111 + 32, 809 + 32) == 1) /*** Zoom: 1 ***/
		{
			if (ZoomGet() != DEFAULT_ZOOM)
			{
				iZoom = DEFAULT_ZOOM;
				/*** Back to a centered map. ***/
				iXPosMapMoveOffset = 0;
				iYPosMapMoveOffset = 0;
				PlaySound ("wav/screen2or3.wav");
			}
		}
		if (InAreaMap (158, 809, 158 + 32, 809 + 32) == 1) /*** Zoom: fit ***/
		{
			if (iZoom != 0)
			{
				iZoom = 0;
				/*** Back to a centered map. ***/
				iXPosMapMoveOffset = 0;
				iYPosMapMoveOffset = 0;
				PlaySound ("wav/screen2or3.wav");
			}
		}
		if (InAreaMap (252, 809, 252 + 32, 809 + 32) == 1) /*** arrow left ***/
			{ MapAction ("left"); }
		if (InAreaMap (299, 809, 299 + 32, 809 + 32) == 1) /*** arrow up ***/
			{ MapAction ("up"); }
		if (InAreaMap (346, 809, 346 + 32, 809 + 32) == 1) /*** arrow down ***/
			{ MapAction ("down"); }
		if (InAreaMap (393, 809, 393 + 32, 809 + 32) == 1) /*** arrow right ***/
			{ MapAction ("right"); }
		if (iMapEditPanel == 0)
		{
			if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
				33 + MAP_BIG_AREA_H) == 1) /*** big area ***/
			{
				if ((iMapHoverRoom != 0) && (iMapMoved == 0))
				{
					iCurRoom = iMapHoverRoom;
					SDL_RaiseWindow (window);
					PlaySound ("wav/scroll.wav");
				}
			}
		} else {
			if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
				33 + 477) == 1) /*** big area ABOVE PANEL ***/
			{
				if (iEditPoP == 1)
				{
					iDrawingOnMap = 0;
				}
			}
		}
		if (InAreaMap (636, 807, 636 + 14,
			807 + 14) == 1) /*** show room numbers ***/
		{
			if (iMapShowNumbers == 0)
				{ iMapShowNumbers = 1; }
					else { iMapShowNumbers = 0; }
			PlaySound ("wav/check_box.wav");
		}
		if (InAreaMap (636, 829, 636 + 14, 829 + 14) == 1) /*** edit panel ***/
		{
			if (iMapEditPanel == 0)
				{ iMapEditPanel = 1; }
					else { iMapEditPanel = 0; }
			PlaySound ("wav/check_box.wav");
		}
		if (iMapEditPanel == 1)
		{
			if (iEditPoP == 1) { SetMapSelTile(); } /*** tiles ***/
		}
	}
	if (event.button.button == 2)
	{
		if (iMapEditPanel == 1)
		{
			if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
				33 + 477) == 1) /*** big area ABOVE PANEL ***/
			{
				if (iEditPoP == 1)
				{
					if (iMapHoverRoom != 0)
					{
						for (iLoopTile = 1; iLoopTile <= 30; iLoopTile++)
						{
							UseTile (iMapSelTile, iLoopTile, iMapHoverRoom, 0);
						}
						PlaySound ("wav/ok_close.wav");
						iChanged++;
					}
				}
			}
		}
	}
	ShowMap();
}
/*****************************************************************************/
void MapKeyDown (SDL_Event event)
/*****************************************************************************/
{
	switch (event.key.keysym.sym)
	{
		case SDLK_0: /*** empty ***/
		case SDLK_KP_0:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 1;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_1: /*** floor ***/
		case SDLK_KP_1:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				if (cCurType == 'd') { iMapSelTile = 6; } else { iMapSelTile = 7; }
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_2: /*** loose floor ***/
		case SDLK_KP_2:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 39;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_3: /*** closed gate ***/
		case SDLK_KP_3:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 22;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_4: /*** open gate ***/
		case SDLK_KP_4:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 23;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_5: /*** flame ***/
		case SDLK_KP_5:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 59;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_6: /*** spike ***/
		case SDLK_KP_6:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 11;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_7: /*** small pillar ***/
		case SDLK_KP_7:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 21;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_8: /*** chomper ***/
		case SDLK_KP_8:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 53;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_9: /*** wall ***/
		case SDLK_KP_9:
			if ((iEditPoP == 1) && (iMapEditPanel == 1))
			{
				iMapSelTile = 61;
				PlaySound ("wav/hum_adj.wav");
			}
			break;
		case SDLK_LEFT: MapAction ("left"); break;
		case SDLK_UP: MapAction ("up"); break;
		case SDLK_DOWN: MapAction ("down"); break;
		case SDLK_RIGHT: MapAction ("right"); break;
		/*** case SDLK_ESCAPE: ***/
		case SDLK_c:
			MapHide();
			break;
		case SDLK_n:
			if (iMapShowNumbers == 0)
				{ iMapShowNumbers = 1; }
					else { iMapShowNumbers = 0; }
			PlaySound ("wav/check_box.wav");
			break;
		case SDLK_TAB:
		case SDLK_KP_TAB:
			if (iIgnoreTab == 1) { break; }
			if ((!(event.key.keysym.mod & KMOD_LALT)) &&
				(!(event.key.keysym.mod & KMOD_RALT)))
			{
				if (iMapEditPanel == 0)
					{ iMapEditPanel = 1; }
						else { iMapEditPanel = 0; }
				PlaySound ("wav/check_box.wav");
			}
			break;
		default: break;
	}
	ShowMap();
}
/*****************************************************************************/
void MapKeyUp (SDL_Event event)
/*****************************************************************************/
{
	switch (event.key.keysym.sym)
	{
		case SDLK_TAB:
		case SDLK_KP_TAB:
			iIgnoreTab = 0;
			break;
	}
}
/*****************************************************************************/
void MapMouseMotion (SDL_Event event)
/*****************************************************************************/
{
	int iOldXPos, iOldYPos;
	int iTileNr;

	iOldXPos = iXPosMap;
	iOldYPos = iYPosMap;
	iXPosMap = event.motion.x;
	iYPosMap = event.motion.y;
	if ((iOldXPos == iXPosMap) && (iOldYPos == iYPosMap)) { return; }

	if (iMapEditPanel == 0)
	{
		if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
			33 + MAP_BIG_AREA_H) == 0) /*** (not) big area ***/
		{
			/*** Stop map movement. ***/
			iMovingMap = 0;
			SDL_SetCursor (curArrow);
		}
	} else {
		if (InAreaMap (33, 33, 33 + MAP_BIG_AREA_W,
			33 + 477) == 0) /*** (not) big area ABOVE PANEL ***/
		{
			if (iEditPoP == 1)
			{
				iDrawingOnMap = 0;
			}
		}
	}

	if (iMovingMap == 1)
	{
		iXPosMapMoveOffset += (iXPosMap - iXPosMapMoveStart);
		iYPosMapMoveOffset += (iYPosMap - iYPosMapMoveStart);
		iXPosMapMoveStart = iXPosMap;
		iYPosMapMoveStart = iYPosMap;

		iMapMoved = 1;
		SDL_SetCursor (curHand);
	}
	if (iDrawingOnMap == 1)
	{
		iTileNr = GetTileNr (iThingA[iMapHoverRoom][iMapHoverTile - 1],
			iModifierA[iMapHoverRoom][iMapHoverTile - 1][1]);
		if (iTileNr != iMapSelTile)
		{
			UseTile (iMapSelTile, iMapHoverTile, iMapHoverRoom, 0);
			PlaySound ("wav/ok_close.wav");
			iChanged++;
		}
	}
	ShowMap();
}
/*****************************************************************************/
void MapMouseWheel (SDL_Event event)
/*****************************************************************************/
{
	if (event.wheel.y > 0) /*** scroll wheel up ***/
		{ MapAction ("in"); }
	if (event.wheel.y < 0) /*** scroll wheel down ***/
		{ MapAction ("out"); }
	ShowMap();
}
/*****************************************************************************/
void MapShow (void)
/*****************************************************************************/
{
	if (iMapOpen != 1)
	{
		/* On X11, this does not work with SDL versions below 2.0.6.
		 * https://bugzilla.libsdl.org/show_bug.cgi?id=2818
		 */
		SDL_ShowWindow (windowmap);
		iMapOpen = 1;
	}
	/*** SDL_RaiseWindow (window); ***/
	PlaySound ("wav/screen2or3.wav");
}
/*****************************************************************************/
void MapHide (void)
/*****************************************************************************/
{
	/*** iVisible = (SDL_GetWindowFlags (windowmap) & SDL_WINDOW_SHOWN); ***/
	if (iMapOpen != 0)
	{
		SDL_HideWindow (windowmap);

		/*** Back to a centered map. ***/
		iXPosMapMoveOffset = 0;
		iYPosMapMoveOffset = 0;
		iMovingMap = 0;
		iDrawingOnMap = 0;
		SDL_SetCursor (curArrow);

		iMapOpen = 0;
		iMapHoverRoom = 0;
	}
}
/*****************************************************************************/
void ShowMap (void)
/*****************************************************************************/
{
	int iTemp;
	float fLowest;
	SDL_Rect header;
	SDL_Rect accent;
	SDL_Color headerColor;
	char sLevelInfo[MAX_TEXT + 2];
	char sActiveRoom[MAX_TEXT + 2];
	char sHoverInfo[MAX_TEXT + 2];
	char sZoomInfo[MAX_TEXT + 2];

	ShowImageBasic (imgmapgrid, MapGridStartX(), MapGridStartY(),
		"imgmapgrid", mscreen, ZoomGet(), 0);
	WhereToStart();

	/*** Get hover. ***/
	iMapHoverYes = 0;
	for (iTemp = 1; iTemp <= iRooms; iTemp++) { iDone[iTemp] = 0; }
	SetMapHover (arKidRoom[1], iStartRoomsX, iStartRoomsY);
	if (iMapHoverYes == 0) { iMapHoverRoom = 0; }

	for (iTemp = 1; iTemp <= iRooms; iTemp++) { iDone[iTemp] = 0; }
	ShowRoomsMap (arKidRoom[1], iStartRoomsX, iStartRoomsY);

	ShowImageBasic (imgmap, 0, 0, "imgmap", mscreen, 1, 1);

	/*** Modern map status header ***/
	header.x = 0; header.y = 0;
	header.w = MAP_BIG_AREA_W + 66; header.h = 33;
	accent.x = 0; accent.y = 31;
	accent.w = header.w; accent.h = 2;
	headerColor.r = 0x20; headerColor.g = 0x25;
	headerColor.b = 0x30; headerColor.a = SDL_ALPHA_OPAQUE;
	SDL_SetRenderDrawColor (mscreen, headerColor.r, headerColor.g,
		headerColor.b, headerColor.a);
	SDL_RenderFillRect (mscreen, &header);
	SDL_SetRenderDrawColor (mscreen, 0x49, 0xc5, 0xb6, SDL_ALPHA_OPAQUE);
	SDL_RenderFillRect (mscreen, &accent);
	SDL_SetRenderDrawColor (mscreen, 0xff, 0xff, 0xff, SDL_ALPHA_OPAQUE);

	snprintf (sLevelInfo, MAX_TEXT, "LEVEL %lu  |  %i ROOMS",
		luLevelNr, iRooms);
	snprintf (sActiveRoom, MAX_TEXT, "ACTIVE ROOM  %i", iCurRoom);
	if (iMapHoverRoom != 0)
	{
		snprintf (sHoverInfo, MAX_TEXT, "HOVER  ROOM %i / TILE %i",
			iMapHoverRoom, iMapHoverTile);
	} else {
		snprintf (sHoverInfo, MAX_TEXT, "HOVER  --");
	}
	snprintf (sZoomInfo, MAX_TEXT, "ZOOM  %.0f%%", ZoomGet() * 100.0);
	DisplayTextLine (18, 9, "LEVEL MAP", font1,
		color_wh, headerColor, 1);
	DisplayTextLine (145, 11, sLevelInfo, font2,
		color_gb, headerColor, 1);
	DisplayTextLine (510, 11, sActiveRoom, font2,
		color_tooltip, headerColor, 1);
	DisplayTextLine (760, 11, sHoverInfo, font2,
		color_wh, headerColor, 1);
	DisplayTextLine (1144, 11, sZoomInfo, font2,
		color_gb, headerColor, 1);

	/*** Close ***/
	if (iDownAtMap == 1)
	{ /*** down ***/
		ShowImageBasic (imgclosem[2], 1189, 809, "imgclosem[2]", mscreen, 1, 1);
	} else { /*** up ***/
		ShowImageBasic (imgclosem[1], 1189, 809, "imgclosem[1]", mscreen, 1, 1);
	}

	/*** Zoom: in ***/
	if (ZoomGet() == MAX_ZOOM)
	{ /*** off ***/
		ShowImageBasic (imgzoominoff, 17, 809, "imgzoominoff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 2)
		{
			ShowImageBasic (imgzoominon_1, 17, 809, "imgzoominon_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgzoominon_0, 17, 809, "imgzoominon_0", mscreen, 1, 1);
		}
	}

	/*** Zoom: out ***/
	if (ZoomGet() == 1)
	{ /*** off ***/
		ShowImageBasic (imgzoomoutoff, 64, 809, "imgzoomoutoff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 3)
		{
			ShowImageBasic (imgzoomouton_1, 64, 809,
				"imgzoomouton_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgzoomouton_0, 64, 809,
				"imgzoomouton_0", mscreen, 1, 1);
		}
	}

	/*** Zoom: 1 ***/
	if (ZoomGet() == DEFAULT_ZOOM)
	{ /*** off ***/
		ShowImageBasic (imgzoom1off, 111, 809, "imgzoom1off", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 4)
		{
			ShowImageBasic (imgzoom1on_1, 111, 809, "imgzoom1on_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgzoom1on_0, 111, 809, "imgzoom1on_0", mscreen, 1, 1);
		}
	}

	/*** Zoom: fit ***/
	if (iZoom == 0)
	{ /*** off ***/
		ShowImageBasic (imgzoomfitoff, 158, 809, "imgzoomfitoff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 5)
		{
			ShowImageBasic (imgzoomfiton_1, 158, 809,
				"imgzoomfiton_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgzoomfiton_0, 158, 809,
				"imgzoomfiton_0", mscreen, 1, 1);
		}
	}

	/*** arrow left ***/
	if (MapGridStartX() == 33)
	{
		ShowImageBasic (imgarrowloff, 252, 809, "imgarrowloff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 6)
		{
			ShowImageBasic (imgarrowlon_1, 252, 809, "imgarrowlon_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgarrowlon_0, 252, 809, "imgarrowlon_0", mscreen, 1, 1);
		}
	}

	/*** arrow up ***/
	if (MapGridStartY() == 33)
	{
		ShowImageBasic (imgarrowuoff, 299, 809, "imgarrowuoff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 7)
		{
			ShowImageBasic (imgarrowuon_1, 299, 809, "imgarrowuon_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgarrowuon_0, 299, 809, "imgarrowuon_0", mscreen, 1, 1);
		}
	}

	/*** arrow down ***/
	fLowest = 33 - (MAP_BIG_AREA_H * (ZoomGet() - 1));
	if (MapGridStartY() == fLowest)
	{
		ShowImageBasic (imgarrowdoff, 346, 809, "imgarrowdoff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 8)
		{
			ShowImageBasic (imgarrowdon_1, 346, 809, "imgarrowdon_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgarrowdon_0, 346, 809, "imgarrowdon_0", mscreen, 1, 1);
		}
	}

	/*** arrow right ***/
	fLowest = 33 - (MAP_BIG_AREA_W * (ZoomGet() - 1));
	if (MapGridStartX() == fLowest)
	{
		ShowImageBasic (imgarrowroff, 393, 809, "imgarrowroff", mscreen, 1, 1);
	} else {
		if (iDownAtMap == 9)
		{
			ShowImageBasic (imgarrowron_1, 393, 809, "imgarrowron_1", mscreen, 1, 1);
		} else {
			ShowImageBasic (imgarrowron_0, 393, 809, "imgarrowron_0", mscreen, 1, 1);
		}
	}

	/*** show room numbers ***/
	if (iMapShowNumbers == 1)
	{
		ShowImageBasic (imgchkbmap, 636, 807, "imgchkbmap", mscreen, 1, 1);
	}

	/*** edit panel ***/
	if (iMapEditPanel == 1)
	{
		ShowImageBasic (imgchkbmap, 636, 829, "imgchkbmap", mscreen, 1, 1);
		ShowImageBasic (imgmappanel, 31, 31, "imgmappanel", mscreen, 1, 1);
		if (iEditPoP == 1)
		{
			ShowImageBasic (imgmapseltile, GetMapSelTileXY (1),
				GetMapSelTileXY (2), "imgmapseltile", mscreen, 1, 1);
		}
	}

	/*** refresh screen ***/
	SDL_RenderPresent (mscreen);
}
/*****************************************************************************/
int MapGridStartX (void)
/*****************************************************************************/
{
	float fReturn;
	float fLowest;

	fReturn = 33 - ((MAP_BIG_AREA_W / 2) * (ZoomGet() - 1));
	fReturn += (float)iXPosMapMoveOffset;
	if (fReturn > 33) { fReturn = 33; }
	fLowest = 33 - (MAP_BIG_AREA_W * (ZoomGet() - 1));
	if (fReturn < fLowest) { fReturn = fLowest; }

	return (round (fReturn));
}
/*****************************************************************************/
int MapGridStartY (void)
/*****************************************************************************/
{
	float fReturn;
	float fLowest;

	fReturn = 33 - ((MAP_BIG_AREA_H / 2) * (ZoomGet() - 1));
	fReturn += (float)iYPosMapMoveOffset;
	if (fReturn > 33) { fReturn = 33; }
	fLowest = 33 - (MAP_BIG_AREA_H * (ZoomGet() - 1));
	if (fReturn < fLowest) { fReturn = fLowest; }

	return (round (fReturn));
}
/*****************************************************************************/
float ZoomGet (void)
/*****************************************************************************/
{
	float fMinXZoom, fMinYZoom, fZoom;

	if (iZoom == 0)
	{
		fMinXZoom = 24 / (((float)iMaxX - (float)iMinX) + 1);
		fMinYZoom = 24 / (((float)iMaxY - (float)iMinY) + 1);
		fZoom = fMinXZoom;
		if (fMinYZoom < fMinXZoom) { fZoom = fMinYZoom; }
	} else {
		fZoom = iZoom;
	}

	return (fZoom);
}
/*****************************************************************************/
void ZoomIncrease (void)
/*****************************************************************************/
{
	float fCurrent, fNew;

	fCurrent = ZoomGet();
	fNew = ceil (fCurrent);
	if (fNew == fCurrent) { fNew++; }

	iZoom = fNew;
}
/*****************************************************************************/
void ZoomDecrease (void)
/*****************************************************************************/
{
	float fCurrent, fNew;

	fCurrent = ZoomGet();
	fNew = floor (fCurrent);
	if (fNew == fCurrent) { fNew--; }

	iZoom = fNew;
}
/*****************************************************************************/
int RelatedToHover1 (int iRoom, int iTile)
/*****************************************************************************/
{
	int iRelated;
	int iHoverThing, iTileThing;
	int iHoverModifier, iTileModifier;
	int iStartEvent;

	iRelated = 0;

	/*** If the hover is a button... ***/
	iHoverThing = iThingA[iMapHoverRoom][iMapHoverTile - 1];
	iHoverModifier = iModifierA[iMapHoverRoom][iMapHoverTile - 1][1];
	if ((iHoverThing == 6) || (iHoverThing == 38) ||
		(iHoverThing == 15) || (iHoverThing == 47))
	{
		iStartEvent = iHoverModifier;
		do {
			iStartEvent++;
			if ((EventInfo (iStartEvent - 1, 1) == iRoom) &&
				(EventInfo (iStartEvent - 1, 2) == iTile))
			{
				iRelated = 1;
			}
		} while ((EventInfo (iStartEvent - 1, 3) == 1) && (iStartEvent != 256));
	}
	/*** If the hover is a special blue potion... ***/
	if (((iHoverThing == 10) || (iHoverThing == 42)) && (iHoverModifier == 6))
	{
		if ((iRoom == 8) && (iTile == 1)) { iRelated = 1; }
	}

	/*** If this tile is a button, check whether it triggers the hover. ***/
	iTileThing = iThingA[iRoom][iTile - 1];
	iTileModifier = iModifierA[iRoom][iTile - 1][1];
	if ((iTileThing == 6) || (iTileThing == 38) ||
		(iTileThing == 15) || (iTileThing == 47))
	{
		iStartEvent = iTileModifier;
		do {
			iStartEvent++;
			if ((EventInfo (iStartEvent - 1, 1) == iMapHoverRoom) &&
				(EventInfo (iStartEvent - 1, 2) == iMapHoverTile))
			{
				iRelated = 1;
			}
		} while ((EventInfo (iStartEvent - 1, 3) == 1) && (iStartEvent != 256));
	}
	/* If this tile is a special blue potion,
	 * check whether the hover is in room 8 upper left.
	 */
	if (((iTileThing == 10) || (iTileThing == 42)) && (iTileModifier == 6))
	{
		if ((iMapHoverRoom == 8) && (iMapHoverTile == 1)) { iRelated = 1; }
	}

	return (iRelated);
}
/*****************************************************************************/
int RelatedToHover3 (int iRoom, int iTile)
/*****************************************************************************/
{
	int iRelated;
	int iB1, iB2, iB3, iB4;
	int iHoverThing, iTileThing;
	int iHoverModifier, iTileModifier;
	int iStartEvent;

	iRelated = 0;

	/*** If the hover is a button... ***/
	iB1 = iBlock1A[iMapHoverRoom][iMapHoverTile - 1];
	iB2 = iBlock2A[iMapHoverRoom][iMapHoverTile - 1];
	iB3 = iBlock3A[iMapHoverRoom][iMapHoverTile - 1];
	iB4 = iBlock4A[iMapHoverRoom][iMapHoverTile - 1];
	iHoverModifier = iModifierA[iMapHoverRoom][iMapHoverTile - 1][1];
	CurTypeBlocks(); /*** Maybe not necessary. ***/
	iHoverThing = GetTileNrSNES (iB1, iB2, iB3, iB4, iHoverModifier);
	if (iHoverThing == 0)
		{ iHoverThing = GetTileNrSNESApprox (iB3, iB4, iHoverModifier); }
	if ((iHoverThing == 14) || (iHoverThing == 15))
	{
		iStartEvent = iHoverModifier;
		do {
			iStartEvent++;
			if ((EventInfo (iStartEvent - 1, 1) == iRoom) &&
				(EventInfo (iStartEvent - 1, 2) == iTile))
			{
				iRelated = 1;
			}
		} while ((EventInfo (iStartEvent - 1, 3) == 1) && (iStartEvent != 256));
	}

	/*** If this tile is a button, check whether it triggers the hover. ***/
	iB1 = iBlock1A[iRoom][iTile - 1];
	iB2 = iBlock2A[iRoom][iTile - 1];
	iB3 = iBlock3A[iRoom][iTile - 1];
	iB4 = iBlock4A[iRoom][iTile - 1];
	iTileModifier = iModifierA[iRoom][iTile - 1][1];
	CurTypeBlocks(); /*** Maybe not necessary. ***/
	iTileThing = GetTileNrSNES (iB1, iB2, iB3, iB4, iTileModifier);
	if (iTileThing == 0)
		{ iTileThing = GetTileNrSNESApprox (iB3, iB4, iTileModifier); }
	if ((iTileThing == 14) || (iTileThing == 15))
	{
		iStartEvent = iTileModifier;
		do {
			iStartEvent++;
			if ((EventInfo (iStartEvent - 1, 1) == iMapHoverRoom) &&
				(EventInfo (iStartEvent - 1, 2) == iMapHoverTile))
			{
				iRelated = 1;
			}
		} while ((EventInfo (iStartEvent - 1, 3) == 1) && (iStartEvent != 256));
	}

	return (iRelated);
}
/*****************************************************************************/
size_t WriteData (void *ptr, size_t size, size_t nmemb, FILE *stream)
/*****************************************************************************/
{
	size_t written;

	written = fwrite (ptr, size, nmemb, stream);

	return (written);
}
/*****************************************************************************/
int DownloadAndUnzipTo (char *sURLBase, char *sURLFile, char *sDir)
/*****************************************************************************/
{
	struct zip *zip;
	struct zip_stat zips;
	struct zip_file *zipf;
	/***/
	CURL *curl;
	CURLcode res;
	FILE *fFile;
	int iError;
	int iNrFiles;
	char sLocation[MAX_LOCATION + 2];
	int iLength;
	int iFd;
	unsigned long ulTotal;
	int iChars;
	char sBuffer[100];
	int iDeleted;
	char sError[MAX_ERROR + 2];
	char sURL[500 + 2];
	char sWarning[MAX_WARNING + 2];

	/*** Used for looping. ***/
	int iFileLoop;

	/*** Create directory. ***/
	CreateDir (sDir);

	/*** Step 1: get the file as "temp.zip". ***/
	curl = curl_easy_init();
	if (curl == NULL)
	{
		printf ("[ WARN ] Could not initialize cURL: %s!\n",
			strerror (errno));
		return (0);
	} else {
		fFile = fopen ("temp.zip", "wb");
		snprintf (sURL, 500, "%s%s", sURLBase, sURLFile);
		curl_easy_setopt (curl, CURLOPT_URL, sURL);
		curl_easy_setopt (curl, CURLOPT_WRITEFUNCTION, WriteData);
		curl_easy_setopt (curl, CURLOPT_WRITEDATA, fFile);
		curl_easy_setopt (curl, CURLOPT_FAILONERROR, 1L);
		/* Without this, the Windows port will say "Peer certificate cannot be
		 * authenticated with given CA certificates!". This may be related to
		 * the (old?) cURL version.
		 */
		curl_easy_setopt (curl, CURLOPT_SSL_VERIFYPEER, 0L);
		/*** Without this, the connect timeout will be 300 seconds. ***/
		curl_easy_setopt (curl, CURLOPT_CONNECTTIMEOUT, 5L);
		res = curl_easy_perform (curl);
		curl_easy_cleanup (curl);
		fclose (fFile);
		if (res != CURLE_OK)
		{
			snprintf (sWarning, MAX_WARNING, "Could not download \"%s\": %s!\n"
				"Perhaps Popot.org is down?\n"
				"Try again later, or manually unzip %s to %s.",
				sURLFile, curl_easy_strerror (res), sURLFile, sDir);
			printf ("[ WARN ] %s\n", sWarning);
			SDL_ShowSimpleMessageBox (SDL_MESSAGEBOX_ERROR,
				"Warning", sWarning, NULL);
		}
	}

	/*** Step 2: unpack "temp.zip" in sDir, WITHOUT its top-level dir. ***/
	zip = zip_open ("temp.zip", 0, &iError);
	if (zip == NULL)
	{
		zip_error_t zipError;
		zip_error_init_with_code (&zipError, iError);
		snprintf (sError, sizeof (sError), "%s", zip_error_strerror (&zipError));
		printf ("[ WARN ] Cannot open \"temp.zip\": %s!\n", sError);
		return (0);
	} else {
		iNrFiles = zip_get_num_entries (zip, 0);
		for (iFileLoop = 0; iFileLoop < iNrFiles; iFileLoop++)
		{
			if (zip_stat_index (zip, iFileLoop, 0, &zips) == 0)
			{
				/*** sZipsName is zips.name without the top-level directory. ***/
				char sZipsName[MAX_LOCATION + 2];
				const char *sFromSlash = strchr (zips.name, '/');
				if (sFromSlash == NULL) { continue; }
				int iOffset = (int)(sFromSlash - zips.name + 1);
				iLength = strlen (zips.name) - iOffset;
				memcpy (sZipsName, &zips.name[iOffset], iLength);
				sZipsName[iLength] = '\0';

				snprintf (sLocation, MAX_LOCATION, "%s%s%s",
					sDir, SLASH, sZipsName);
				iLength = strlen (sZipsName);
				if (sZipsName[iLength - 1] == '/')
				{
					CreateDir (sLocation);
				} else {
					zipf = zip_fopen_index (zip, iFileLoop, 0);
					iFd = open (sLocation, O_WRONLY|O_TRUNC|O_CREAT|O_BINARY, 0600);
					ulTotal = 0;
					while (ulTotal != zips.size)
					{
						iChars = zip_fread (zipf, sBuffer, 100);
						write (iFd, sBuffer, iChars);
						ulTotal+=iChars;
					}
					close (iFd);
					zip_fclose (zipf);
				}
			}
		}
		zip_close (zip);
	}

	/*** Step 3: delete "temp.zip". ***/
	iDeleted = unlink ("temp.zip");
	if (iDeleted == -1)
	{
		printf ("[ WARN ] Could not delete \"temp.zip\": %s!\n",
			strerror (errno));
		return (0);
	}

	return (1);
}
/*****************************************************************************/
void CreateDir (char *sDir)
/*****************************************************************************/
{
	struct stat stStatus;

	if (stat (sDir, &stStatus) == -1)
	{
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
mkdir (sDir);
#else
mkdir (sDir, 0700);
#endif
	}
}
/*****************************************************************************/
void PlaytestAction (char *sAction, int iLevel)
/*****************************************************************************/
{
	if (strcmp (sAction, "one") == 0)
	{
		if (iFoundDOSBox != 0)
		{
			if (iAutoUseChk == 1) { iAutoUse = 1; }
			iPlaytest = -1;
			RunLevel (iLevel);
		}
	}

	if (strcmp (sAction, "two") == 0)
	{
		if (iFoundSDLPoP != 0)
		{
			if (iAutoUseChk == 1) { iAutoUse = 2; }
			iPlaytest = -1;
			RunLevelS (iLevel);
		} else {
			/*** s Download ***/
			SDL_SetCursor (curWait);
			DownloadAndUnzipTo ("https://www.popot.org/get_the_games/"
				"software/SDLPoP/", "SDLPoP-latest.zip", SDLPOP_DIR);
			SDL_SetCursor (curArrow);
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
#else
chmod (SDLPOP_DIR SLASH "prince", 0700);
#endif
			CheckPlaytestFiles();
		}
	}

	if (strcmp (sAction, "three") == 0)
	{
		if (iFoundMININIM != 0)
		{
			if (iAutoUseChk == 1) { iAutoUse = 3; }
			iPlaytest = -1;
			RunLevelM (iLevel);
		} else {
			/*** m Download ***/
			SDL_SetCursor (curWait);
			DownloadAndUnzipTo ("https://www.popot.org/get_the_games/"
				"software/MININIM/", "mininim-latest.zip", MININIM_DIR);
			SDL_SetCursor (curArrow);
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
#else
chmod (MININIM_DIR SLASH "mininim", 0700);
#endif
			CheckPlaytestFiles();
		}
	}
}
/*****************************************************************************/
void Playtest (int iLevel)
/*****************************************************************************/
{
	SDL_Event event;
	int iXJoy1, iXJoy2;

	CheckPlaytestFiles();
	iPlaytest = 1;
	iAutoUseChk = 0;

	PlaySound ("wav/popup.wav");
	ShowPlaytest();
	while (iPlaytest == 1)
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
							/*** DOSBox ***/
							if ((iFoundDOSBox != 0) && (iOnDOSBox == 1))
							{
								PlaytestAction ("one", iLevel);
							}
							/*** SDLPoP ***/
							if ((iFoundSDLPoP != 0) && (iOnSDLPoP == 1))
							{
								PlaytestAction ("two", iLevel);
							}
							/*** MININIM ***/
							if ((iFoundMININIM != 0) && (iOnMININIM == 1))
							{
								PlaytestAction ("three", iLevel);
							}
							break;
						case SDL_CONTROLLER_BUTTON_B:
						case SDL_CONTROLLER_BUTTON_BACK:
							iPlaytest = 0; break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							if (iOnMININIM == 1)
							{
								if (iFoundSDLPoP != 0) /*** SDLPoP <- MININIM ***/
								{
									iOnMININIM = 0; iOnSDLPoP = 1;
									ShowPlaytest();
								} else if (iFoundDOSBox != 0) { /*** DOSBox <- MININIM ***/
									iOnMININIM = 0; iOnDOSBox = 1;
									ShowPlaytest();
								}
							} else if (iOnSDLPoP == 1) {
								if (iFoundDOSBox != 0) /*** DOSBox <- SDLPoP ***/
								{
									iOnSDLPoP = 0; iOnDOSBox = 1;
									ShowPlaytest();
								}
							}
							break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							if (iOnDOSBox == 1)
							{
								if (iFoundSDLPoP != 0) /*** DOSBox -> SDLPoP ***/
								{
									iOnDOSBox = 0; iOnSDLPoP = 1;
									ShowPlaytest();
								} else if (iFoundMININIM != 0) { /*** DOSBox -> MININIM ***/
									iOnDOSBox = 0; iOnMININIM = 1;
									ShowPlaytest();
								}
							} else if (iOnSDLPoP == 1) {
								if (iFoundMININIM != 0) /*** SDLPoP -> MININIM ***/
								{
									iOnSDLPoP = 0; iOnMININIM = 1;
									ShowPlaytest();
								}
							}
							break;
						case SDL_CONTROLLER_BUTTON_X:
							PlaytestAction ("one", iLevel);
							break;
						case SDL_CONTROLLER_BUTTON_Y:
							PlaytestAction ("two", iLevel);
							break;
						case SDL_CONTROLLER_BUTTON_GUIDE:
							PlaytestAction ("three", iLevel);
							break;
					}
					ShowPlaytest();
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					if ((event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERLEFT) ||
						(iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if (iOnMININIM == 1)
						{
							if (iFoundSDLPoP != 0) /*** SDLPoP <- MININIM ***/
							{
								iOnMININIM = 0; iOnSDLPoP = 1;
								ShowPlaytest();
							} else if (iFoundDOSBox != 0) { /*** DOSBox <- MININIM ***/
								iOnMININIM = 0; iOnDOSBox = 1;
								ShowPlaytest();
							}
						} else if (iOnSDLPoP == 1) {
							if (iFoundDOSBox != 0) /*** DOSBox <- SDLPoP ***/
							{
								iOnSDLPoP = 0; iOnDOSBox = 1;
								ShowPlaytest();
							}
						}
					}
					if ((event.caxis.axis == SDL_CONTROLLER_AXIS_TRIGGERRIGHT) ||
						(iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if (iOnDOSBox == 1)
						{
							if (iFoundSDLPoP != 0) /*** DOSBox -> SDLPoP ***/
							{
								iOnDOSBox = 0; iOnSDLPoP = 1;
								ShowPlaytest();
							} else if (iFoundMININIM != 0) { /*** DOSBox -> MININIM ***/
								iOnDOSBox = 0; iOnMININIM = 1;
								ShowPlaytest();
							}
						} else if (iOnSDLPoP == 1) {
							if (iFoundMININIM != 0) /*** SDLPoP -> MININIM ***/
							{
								iOnSDLPoP = 0; iOnMININIM = 1;
								ShowPlaytest();
							}
						}
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iPlaytest = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							/*** DOSBox ***/
							if ((iFoundDOSBox != 0) && (iOnDOSBox == 1))
							{
								PlaytestAction ("one", iLevel);
							}
							/*** SDLPoP ***/
							if ((iFoundSDLPoP != 0) && (iOnSDLPoP == 1))
							{
								PlaytestAction ("two", iLevel);
							}
							/*** MININIM ***/
							if ((iFoundMININIM != 0) && (iOnMININIM == 1))
							{
								PlaytestAction ("three", iLevel);
							}
							break;
						case SDLK_a: /*** checkbox ***/
							if (iAutoUseChk == 0)
								{ iAutoUseChk = 1; } else { iAutoUseChk = 0; }
							PlaySound ("wav/check_box.wav");
							break;
						case SDLK_d: /*** DOSBox ***/
							PlaytestAction ("one", iLevel);
							break;
						case SDLK_s: /*** SDLPoP ***/
							PlaytestAction ("two", iLevel);
							break;
						case SDLK_m: /*** MININIM ***/
							PlaytestAction ("three", iLevel);
							break;
						case SDLK_LEFT:
							if (iOnMININIM == 1)
							{
								if (iFoundSDLPoP != 0) /*** SDLPoP <- MININIM ***/
								{
									iOnMININIM = 0; iOnSDLPoP = 1;
									ShowPlaytest();
								} else if (iFoundDOSBox != 0) { /*** DOSBox <- MININIM ***/
									iOnMININIM = 0; iOnDOSBox = 1;
									ShowPlaytest();
								}
							} else if (iOnSDLPoP == 1) {
								if (iFoundDOSBox != 0) /*** DOSBox <- SDLPoP ***/
								{
									iOnSDLPoP = 0; iOnDOSBox = 1;
									ShowPlaytest();
								}
							}
							break;
						case SDLK_RIGHT:
							if (iOnDOSBox == 1)
							{
								if (iFoundSDLPoP != 0) /*** DOSBox -> SDLPoP ***/
								{
									iOnDOSBox = 0; iOnSDLPoP = 1;
									ShowPlaytest();
								} else if (iFoundMININIM != 0) { /*** DOSBox -> MININIM ***/
									iOnDOSBox = 0; iOnMININIM = 1;
									ShowPlaytest();
								}
							} else if (iOnSDLPoP == 1) {
								if (iFoundMININIM != 0) /*** SDLPoP -> MININIM ***/
								{
									iOnSDLPoP = 0; iOnMININIM = 1;
									ShowPlaytest();
								}
							}
							break;
						default: break;
					}
					ShowPlaytest();
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if ((InArea (286, 127, 345, 143) == 1) ||
						(InArea (353, 127, 407, 143) == 1) ||
						(InArea (431, 127, 494, 143) == 1))
					{
						SDL_SetCursor (curHand);
					} else {
						SDL_SetCursor (curArrow);
					}
					if (InArea (119, 162, 119 + 140, 162 + 140) == 1)
					{
						if ((iFoundDOSBox != 0) && (iOnDOSBox != 1))
						{
							iOnDOSBox = 1; iOnSDLPoP = 0; iOnMININIM = 0;
						}
					} else if (InArea (276, 162, 276 + 140, 162 + 140) == 1) {
						if ((iFoundSDLPoP != 0) && (iOnSDLPoP != 1))
						{
							iOnDOSBox = 0; iOnSDLPoP = 1; iOnMININIM = 0;
						}
					} else if (InArea (433, 162, 433 + 140, 162 + 140) == 1) {
						if ((iFoundMININIM != 0) && (iOnMININIM != 1))
						{
							iOnDOSBox = 0; iOnSDLPoP = 0; iOnMININIM = 1;
						}
					} else {
						iOnDOSBox = 0; iOnSDLPoP = 0; iOnMININIM = 0;
					}
					ShowPlaytest();
					break;
				case SDL_MOUSEBUTTONDOWN:
					if ((iFoundSDLPoP == 0) &&
						(InArea (288, 216, 288 + 115, 216 + 32) == 1))
					{
						/*** s Download ***/
						iDownAt = 2;
					}
					if ((iFoundMININIM == 0) &&
						(InArea (445, 216, 445 + 115, 216 + 32) == 1))
					{
						/*** m Download ***/
						iDownAt = 3;
					}
					ShowPlaytest();
					break;
				case SDL_MOUSEBUTTONUP:
					iOnDOSBox = 0;
					iOnSDLPoP = 0;
					iOnMININIM = 0;
					iDownAt = 0;
					if (event.button.button == 1)
					{
						if (InArea (286, 127, 345, 143) == 1)
							{ OpenURL ("https://www.dosbox.com/"); }
						if (InArea (353, 127, 407, 143) == 1)
							{ OpenURL ("https://www.popot.org/get_the_games.php?"
								"game=SDLPoP"); }
						if (InArea (431, 127, 494, 143) == 1)
							{ OpenURL ("https://oitofelix.github.io/mininim/"); }
						/*** checkbox ***/
						if (InArea (121, 320, 121 + 14, 320 + 14) == 1)
						{
							if (iAutoUseChk == 0)
								{ iAutoUseChk = 1; } else { iAutoUseChk = 0; }
							PlaySound ("wav/check_box.wav");
						}
						if ((iFoundDOSBox != 0) &&
							(InArea (119, 162, 119 + 140, 162 + 140) == 1))
						{ /*** DOSBox ***/
							PlaytestAction ("one", iLevel);
						}
						if (((iFoundSDLPoP != 0) &&
							(InArea (276, 162, 276 + 140, 162 + 140) == 1)) ||
							((iFoundSDLPoP == 0) &&
							(InArea (288, 216, 288 + 115, 216 + 32) == 1)))
						{ /*** SDLPoP ***/
							PlaytestAction ("two", iLevel);
						}
						if (((iFoundMININIM != 0) &&
							(InArea (433, 162, 433 + 140, 162 + 140) == 1)) ||
							((iFoundMININIM == 0) &&
							(InArea (445, 216, 445 + 115, 216 + 32) == 1)))
						{ /*** MININIM ***/
							PlaytestAction ("three", iLevel);
						}
					}
					ShowPlaytest();
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowPlaytest(); break;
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
	if (iPlaytest == 0) { PlaySound ("wav/popup_close.wav"); }
	SDL_SetCursor (curArrow);
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowPlaytest (void)
/*****************************************************************************/
{
	ShowScreen (iScreen, ascreen);

	/*** faded background ***/
	ShowImageBasic (imgfadedl, 0, 0, "imgfadedl", ascreen, iScale, 1);

	/*** playtest background ***/
	ShowImageBasic (imgpt, 100, 100, "imgpt", ascreen, iScale, 1);

	/*** DOSBox (including optional native) ***/
	if (iFoundDOSBox == 0)
	{
		/*** disabled ***/
		ShowImageBasic (imgptdosboxdis, 119, 162, "imgptdosboxdis",
			ascreen, iScale, 1);
		/*** No download. ***/
	} else if (iOnDOSBox == 0) {
		/*** off ***/
		if (iUsesNative == 0)
		{
			ShowImageBasic (imgptdosboxoff, 119, 162, "imgptdosboxoff",
				ascreen, iScale, 1);
		} else {
			ShowImageBasic (imgptnativeoff, 119, 162, "imgptnativeoff",
				ascreen, iScale, 1);
		}
	} else {
		/*** on ***/
		if (iUsesNative == 0)
		{
			ShowImageBasic (imgptdosboxon, 119, 162, "imgptdosboxon",
				ascreen, iScale, 1);
		} else {
			ShowImageBasic (imgptnativeon, 119, 162, "imgptnativeon",
				ascreen, iScale, 1);
		}
	}
	if (iFoundDOSBox != 0)
	{
		ShowImageBasic (imgptdosboxkey, 240, 283, "imgptdosboxkey",
			ascreen, iScale, 1);
	}

	/*** SDLPoP ***/
	if (iFoundSDLPoP == 0)
	{
		/*** disabled ***/
		ShowImageBasic (imgptsdlpopdis, 276, 162, "imgptsdlpopdis",
			ascreen, iScale, 1);
		if (iDownAt != 2)
		{
			ShowImageBasic (imgdownloads[1], 288, 216,
				"imgdownloads[1]", ascreen, iScale, 1);
		} else {
			ShowImageBasic (imgdownloads[2], 288, 216,
				"imgdownloads[2]", ascreen, iScale, 1);
		}
	} else if (iOnSDLPoP == 0) {
		/*** off ***/
		ShowImageBasic (imgptsdlpopoff, 276, 162, "imgptsdlpopoff",
			ascreen, iScale, 1);
	} else {
		/*** on ***/
		ShowImageBasic (imgptsdlpopon, 276, 162, "imgptsdlpopon",
			ascreen, iScale, 1);
	}
	if (iFoundSDLPoP != 0)
	{
		ShowImageBasic (imgptsdlpopkey, 397, 283, "imgptsdlpopkey",
			ascreen, iScale, 1);
	}

	/*** MININIM ***/
	if (iFoundMININIM == 0)
	{
		/*** disabled ***/
		ShowImageBasic (imgptmininimdis, 433, 162, "imgptmininimdis",
			ascreen, iScale, 1);
		if (iDownAt != 3)
		{
			ShowImageBasic (imgdownloadm[1], 445, 216,
				"imgdownloadm[1]", ascreen, iScale, 1);
		} else {
			ShowImageBasic (imgdownloadm[2], 445, 216,
				"imgdownloadm[2]", ascreen, iScale, 1);
		}
	} else if (iOnMININIM == 0) {
		/*** off ***/
		ShowImageBasic (imgptmininimoff, 433, 162, "imgptmininimoff",
			ascreen, iScale, 1);
	} else {
		ShowImageBasic (imgptmininimon, 433, 162, "imgptmininimon",
			ascreen, iScale, 1);
	}
	if (iFoundMININIM != 0)
	{
		ShowImageBasic (imgptmininimkey, 554, 283, "imgptmininimkey",
			ascreen, iScale, 1);
	}

	/*** checkbox ***/
	if (iAutoUseChk == 1)
	{
		ShowImageBasic (imgchkb, 121, 320, "imgchkb", ascreen, iScale, 1);
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void CheckPlaytestFiles (void)
/*****************************************************************************/
{
	/*** iFoundDOSBox (including optional native) ***/
	iUsesNative = UsesNative (1, "prince");
	if ((access (POP1_EXECUTABLE, R_OK) == -1) && (iUsesNative == 0))
		{ iFoundDOSBox = 0; } else { iFoundDOSBox = 1; }

	/*** iFoundSDLPoP ***/
	iFoundSDLPoP = UsesNative (2, "prince");

	/*** iFoundMININIM ***/
	iFoundMININIM = UsesNative (3, "mininim");
}
/*****************************************************************************/
void AutoUse (int iLevel)
/*****************************************************************************/
{
	switch (iAutoUse)
	{
		case 0: Playtest (iLevel); break;
		case 1: RunLevel (iLevel); break;
		case 2: RunLevelS (iLevel); break;
		case 3: RunLevelM (iLevel); break;
	}
}
/*****************************************************************************/
void Text (void)
/*****************************************************************************/
{
	int iText;
	SDL_Event event;
	int iHoverX, iHoverY;
	char cAdd;
	char sTempLine[MAX_DATA + 2];

	/*** Used for looping. ***/
	int iLoopHover;
	int iLoopTab;

	iText = 1;
	iStatusBarFrame = 1;
	snprintf (sStatus, MAX_STATUS, "%s", "");
	iTextTab = 1;

	TextLoadSNES();

	PlaySound ("wav/popup.wav");
	ShowText();
	while (iText == 1)
	{
		if (iNoAnim == 0)
		{
			/*** We use the global REFRESH. No need for newticks/oldticks. ***/
			iStatusBarFrame++;
			if (iStatusBarFrame == 19) { iStatusBarFrame = 1; }
			ShowText();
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
							TextSaveSNES();
							iText = 0; break;
						case SDL_CONTROLLER_BUTTON_B:
						case SDL_CONTROLLER_BUTTON_BACK:
							iText = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iText = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							if (iTextHover == 0)
							{
								TextSaveSNES();
								iText = 0;
							}
							break;
						case SDLK_1: case SDLK_KP_1:
							if (iTextHover == 0) { iTextTab = 1; }
							break;
						case SDLK_2: case SDLK_KP_2:
							if (iTextHover == 0) { iTextTab = 2; }
							break;
						case SDLK_3: case SDLK_KP_3:
							if (iTextHover == 0) { iTextTab = 3; }
							break;
						case SDLK_4: case SDLK_KP_4:
							if (iTextHover == 0) { iTextTab = 4; }
							break;
						case SDLK_5: case SDLK_KP_5:
							if (iTextHover == 0) { iTextTab = 5; }
							break;
						case SDLK_6: case SDLK_KP_6:
							if (iTextHover == 0) { iTextTab = 6; }
							break;
						case SDLK_7: case SDLK_KP_7:
							if (iTextHover == 0) { iTextTab = 7; }
							break;
						case SDLK_8: case SDLK_KP_8:
							if (iTextHover == 0) { iTextTab = 8; }
							break;
						case SDLK_9: case SDLK_KP_9:
							if (iTextHover == 0) { iTextTab = 9; }
							break;
						case SDLK_0: case SDLK_KP_0:
							if (iTextHover == 0) { iTextTab = 10; }
							break;
						case SDLK_TAB:
						case SDLK_KP_TAB:
							do {
								iTextHover++;
								/*** Do NOT move straight to 1. ***/
								if (iTextHover == 31) { iTextHover = 0; }
							} while ((iTextHover != 0) &&
								(arTextOffsets[iTextTab - 1][iTextHover - 1] == 0x00));
							/*** stop/start input ***/
							if (iTextHover == 0)
							{
								SDL_SetCursor (curArrow);
								SDL_StopTextInput();
							} else {
								SDL_SetCursor (curText);
								SDL_StartTextInput();
							}
							break;
						case SDLK_BACKSPACE:
							if ((iTextHover != 0) &&
								(strlen (arTextS[iTextTab][iTextHover]) > 0))
							{
								arTextS[iTextTab][iTextHover]
									[strlen (arTextS[iTextTab][iTextHover]) - 1] = '\0';
								PlaySound ("wav/hum_adj.wav");
							}
							break;
					}
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;

					iTextHover = 0;
					for (iLoopHover = 1; iLoopHover <= 30; iLoopHover++)
					{
						if (arTextOffsets[iTextTab - 1][iLoopHover - 1] != 0x00)
						{
							if (iLoopHover > 15)
							{
								iHoverX = 362;
								iHoverY = iLoopHover - 15;
							} else {
								iHoverX = 59;
								iHoverY = iLoopHover;
							}
							if (InArea (iHoverX, 12 + (iHoverY * 23),
								iHoverX + 295, 12 + (iHoverY * 23) + 15) == 1)
								{ iTextHover = iLoopHover; }
						}
					}
					/*** stop/start input ***/
					if (iTextHover == 0)
					{
						SDL_SetCursor (curArrow);
						SDL_StopTextInput();
					} else {
						SDL_SetCursor (curText);
						SDL_StartTextInput();
					}

					UpdateStatusBar_F3_3();
					ShowText();
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** Save ***/
						{
							if (iTextSave != 1) { iTextSave = 1; }
							ShowText();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iTextSave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							TextSaveSNES();
							iText = 0;
						}

						/*** tab ***/
						for (iLoopTab = 1; iLoopTab <= 10; iLoopTab++)
						{
							if (InArea (19, -11 + (iLoopTab * 30),
								19 + 14, -11 + (iLoopTab * 30) + 14) == 1)
								{ iTextTab = iLoopTab; }
						}
					}
					ShowText(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowText(); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
				case SDL_TEXTINPUT:
					if ((iTextHover != 0) &&
						(strlen (arTextS[iTextTab][iTextHover]) <
						strlen (arTextTab[iTextTab - 1][iTextHover - 1])))
					{
						cAdd = event.text.text[0];
						if (((cAdd >= 'a') && (cAdd <= 'z')) ||
							((cAdd >= 'A') && (cAdd <= 'Z')) ||
							((cAdd >= '0') && (cAdd <= '9')) ||
							(cAdd == ' ') || (cAdd == ',') ||
							(cAdd == '.') || (cAdd == '!') ||
							(cAdd == '\'') || (cAdd == ':') ||
							(cAdd == '+') || (cAdd == '-') ||
							(cAdd == '(') || (cAdd == ')'))
						{
							snprintf (sTempLine, MAX_DATA, "%s",
								arTextS[iTextTab][iTextHover]);
							snprintf (arTextS[iTextTab][iTextHover], MAX_DATA, "%s%c",
								sTempLine, cAdd);
							PlaySound ("wav/hum_adj.wav");
						}
					}
					ShowText();
					break;
			}
		}
		PreventCPUEating();
	}
	PlaySound ("wav/popup_close.wav");
	SDL_SetCursor (curArrow);
	SDL_StopTextInput();
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void TextLoadSNES (void)
/*****************************************************************************/
{
	int iFdText;

	/*** Used for looping. ***/
	int iLoopTab;
	int iLoopText;

	iFdText = open (sSNESFile, O_RDONLY|O_BINARY);

	for (iLoopTab = 1; iLoopTab <= 10; iLoopTab++)
	{
		for (iLoopText = 1; iLoopText <= 30; iLoopText++)
		{
			if (arTextOffsets[iLoopTab - 1][iLoopText - 1] != 0x00)
			{
				LSeek (iFdText, arTextOffsets[iLoopTab - 1][iLoopText - 1]);
				ReadFromFile (iFdText, "",
					strlen (arTextTab[iLoopTab - 1][iLoopText - 1]),
					(unsigned char*)arTextS[iLoopTab][iLoopText]);
			} else {
				arTextS[iLoopTab][iLoopText][0] = '\0';
			}
		}
	}

	close (iFdText);
}
/*****************************************************************************/
void TextSaveSNES (void)
/*****************************************************************************/
{
	int iFdText;

	/*** Used for looping. ***/
	int iLoopTab;
	int iLoopText;
	int iLoopSpace;

	iFdText = open (sSNESFile, O_RDWR|O_BINARY);

	for (iLoopTab = 1; iLoopTab <= 10; iLoopTab++)
	{
		for (iLoopText = 1; iLoopText <= 30; iLoopText++)
		{
			if (arTextOffsets[iLoopTab - 1][iLoopText - 1] != 0x00)
			{
				LSeek (iFdText, arTextOffsets[iLoopTab - 1][iLoopText - 1]);
				WriteCharByChar (iFdText, (unsigned char*)arTextS[iLoopTab][iLoopText],
					strlen (arTextS[iLoopTab][iLoopText]));
				for (iLoopSpace = (strlen (arTextTab[iLoopTab - 1][iLoopText - 1])) -
					(strlen (arTextS[iLoopTab][iLoopText]));
					iLoopSpace > 0; iLoopSpace--)
				{
					write (iFdText, " ", 1);
				}
			}
		}
	}

	close (iFdText);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void ShowText (void)
/*****************************************************************************/
{
	int iCheckX, iCheckY;
	int iTextX, iTextY;
	SDL_Color color;

	/*** Used for looping. ***/
	int iLoopText;

	/*** background ***/
	ShowImageBasic (imgtext, 0, 0, "imgtext", ascreen, iScale, 1);

	/*** status bar ***/
	if (strcmp (sStatus, "") != 0)
	{
		/*** bulb ***/
		ShowImageBasic (imgstatusbarsprite, 23, 411, "imgstatusbarsprite",
			ascreen, iScale, 1);
		/*** text ***/
		DisplayTextLine (50, 415, sStatus, font2, color_bl, color_f4, 0);
	} else {
		DisplayTextLine (104, 415, "Type (characters, Backspace) while the mouse"
			" cursor is on text.", font2, color_g8, color_f4, 0);
	}

	/*** save ***/
	switch (iTextSave)
	{
		case 0:
			/*** Save off ***/
			ShowImageBasic (imgsave[1], 590, 405, "imgsave[1]",
				ascreen, iScale, 1); break;
		case 1:
			/*** Save on ***/
			ShowImageBasic (imgsave[2], 590, 405, "imgsave[2]",
				ascreen, iScale, 1); break;
	}

	/*** check ***/
	iCheckX = 19;
	iCheckY = -11 + (iTextTab * 30);
	ShowImageBasic (imgsrc, iCheckX, iCheckY, "imgsrc", ascreen, iScale, 1);

	/*** text ***/
	for (iLoopText = 1; iLoopText <= 30; iLoopText++)
	{
		if (iLoopText > 15)
		{
			iTextX = 362;
			iTextY = 12 + ((iLoopText - 15) * 23);
		} else {
			iTextX = 59;
			iTextY = 12 + (iLoopText * 23);
		}
		if (arTextOffsets[iTextTab - 1][iLoopText - 1] != 0x00)
		{
			if (strlen (arTextS[iTextTab][iLoopText]) > 0)
			{
				if (strcmp (arTextS[iTextTab][iLoopText],
					arTextTab[iTextTab - 1][iLoopText - 1]) == 0)
					{ color = color_cc; } else { color = color_melrose; }
				DisplayTextLine (iTextX, iTextY, arTextS[iTextTab][iLoopText],
					font5, color_bl, color, 0);
			}
		} else {
			ShowImageBasic (imgtextnone, iTextX - 1, iTextY - 1,
				"imgtextnone", ascreen, iScale, 1);
		}
	}

	/*** hover ***/
	if (iTextHover > 0)
	{
		if (arTextOffsets[iTextTab - 1][iTextHover - 1] != 0x00)
		{
			if (iTextHover > 15)
			{
				ShowImageBasic (imgtexthover, 362, 11 + ((iTextHover - 15) * 23),
					"imgtexthover", ascreen, iScale, 1);
			} else {
				ShowImageBasic (imgtexthover, 58, 11 + (iTextHover * 23),
					"imgtexthover", ascreen, iScale, 1);
			}
		}
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void AutomaticLoadSNES (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sData[MAX_DATA + 2];

	/*** Used for looping. ***/
	int iLoopAutomatic;

	iFdEXE = open (sSNESFile, O_RDONLY|O_BINARY);

	LSeek (iFdEXE, 0xE49B);
	for (iLoopAutomatic = 1; iLoopAutomatic <= AUTOMATIC_SNES; iLoopAutomatic++)
	{
		ReadFromFile (iFdEXE, "", 1, sData);
		iAutomaticSNESKeys[iLoopAutomatic] = BytesAsLU (sData, 1);
		ReadFromFile (iFdEXE, "", 1, sData);
		iAutomaticSNESFrames[iLoopAutomatic] = BytesAsLU (sData, 1);
	}

	close (iFdEXE);
}
/*****************************************************************************/
void AutomaticSaveSNES (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sBytes[1 + 2];

	/*** Used for looping. ***/
	int iLoopAutomatic;

	iFdEXE = open (sSNESFile, O_RDWR|O_BINARY);

	LSeek (iFdEXE, 0xE49B);
	for (iLoopAutomatic = 1; iLoopAutomatic <= AUTOMATIC_SNES; iLoopAutomatic++)
	{
		sBytes[0] = iAutomaticSNESKeys[iLoopAutomatic];
		WriteCharByChar (iFdEXE, sBytes, 1);
		sBytes[0] = iAutomaticSNESFrames[iLoopAutomatic];
		WriteCharByChar (iFdEXE, sBytes, 1);
	}

	close (iFdEXE);

	PlaySound ("wav/save.wav");
}
/*****************************************************************************/
void AutomaticAction (char *sAction)
/*****************************************************************************/
{
	int iKeys;

	iKeys = iAutomaticSNESKeys[iAutomaticSel];

	if (strcmp (sAction, "right") == 0)
	{
		if (iKeys == 255)
		{
			iAutomaticSNESKeys[iAutomaticSel] = 0;
			iAutomaticSNESFrames[iAutomaticSel] = 0;
			iKeys = 0;
		}
		if (iKeys & (1 << 0)) /*** 1 ***/
		{
			iAutomaticSNESKeys[iAutomaticSel]-=1;
		} else {
			iAutomaticSNESKeys[iAutomaticSel]+=1;
		}
		PlaySound ("wav/check_box.wav");
	}

	if (strcmp (sAction, "left") == 0)
	{
		if (iKeys == 255)
		{
			iAutomaticSNESKeys[iAutomaticSel] = 0;
			iAutomaticSNESFrames[iAutomaticSel] = 0;
			iKeys = 0;
		}
		if (iKeys & (1 << 1)) /*** 2 ***/
		{
			iAutomaticSNESKeys[iAutomaticSel]-=2;
		} else {
			iAutomaticSNESKeys[iAutomaticSel]+=2;
		}
		PlaySound ("wav/check_box.wav");
	}

	if (strcmp (sAction, "down") == 0)
	{
		if (iKeys == 255)
		{
			iAutomaticSNESKeys[iAutomaticSel] = 0;
			iAutomaticSNESFrames[iAutomaticSel] = 0;
			iKeys = 0;
		}
		if (iKeys & (1 << 2)) /*** 4 ***/
		{
			iAutomaticSNESKeys[iAutomaticSel]-=4;
		} else {
			iAutomaticSNESKeys[iAutomaticSel]+=4;
		}
		PlaySound ("wav/check_box.wav");
	}

	if (strcmp (sAction, "up") == 0)
	{
		if (iKeys == 255)
		{
			iAutomaticSNESKeys[iAutomaticSel] = 0;
			iAutomaticSNESFrames[iAutomaticSel] = 0;
			iKeys = 0;
		}
		if (iKeys & (1 << 3)) /*** 8 ***/
		{
			iAutomaticSNESKeys[iAutomaticSel]-=8;
		} else {
			iAutomaticSNESKeys[iAutomaticSel]+=8;
		}
		PlaySound ("wav/check_box.wav");
	}

	if (strcmp (sAction, "a") == 0)
	{
		if (iKeys == 255)
		{
			iAutomaticSNESKeys[iAutomaticSel] = 0;
			iAutomaticSNESFrames[iAutomaticSel] = 0;
			iKeys = 0;
		}
		if (iKeys & (1 << 5)) /*** 32 ***/
		{
			iAutomaticSNESKeys[iAutomaticSel]-=32;
		} else {
			iAutomaticSNESKeys[iAutomaticSel]+=32;
		}
		PlaySound ("wav/check_box.wav");
	}

	if (strcmp (sAction, "end") == 0)
	{
		if (iKeys == 255)
		{
			iAutomaticSNESKeys[iAutomaticSel] = 0;
			iAutomaticSNESFrames[iAutomaticSel] = 0;
		} else {
			iAutomaticSNESKeys[iAutomaticSel] = 255;
			iAutomaticSNESFrames[iAutomaticSel] = 255;
		}
		PlaySound ("wav/check_box.wav");
	}

	if (strcmp (sAction, "prev") == 0)
	{
		iAutomaticSel--;
		if (iAutomaticSel == 0) { iAutomaticSel = AUTOMATIC_SNES; }
		PlaySound ("wav/extras.wav");
	}

	if (strcmp (sAction, "next") == 0)
	{
		iAutomaticSel++;
		if (iAutomaticSel == (AUTOMATIC_SNES + 1)) { iAutomaticSel = 1; }
		PlaySound ("wav/extras.wav");
	}
}
/*****************************************************************************/
void Automatic (void)
/*****************************************************************************/
{
	int iAutomatic;
	SDL_Event event;

	/*** Used for looping. ***/
	int iLoopAutomatic;

	iAutomatic = 1;
	AutomaticLoadSNES();
	PlaySound ("wav/popup.wav");
	ShowAutomatic();
	while (iAutomatic == 1)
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
						case SDL_CONTROLLER_BUTTON_B:
							iAutomatic = 0; break;
						case SDL_CONTROLLER_BUTTON_A:
							AutomaticSaveSNES();
							iAutomatic = 0; break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							AutomaticAction ("left"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							AutomaticAction ("right"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							AutomaticAction ("up"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							AutomaticAction ("down"); break;
						case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
							AutomaticAction ("prev"); break;
						case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
							AutomaticAction ("next"); break;
						case SDL_CONTROLLER_BUTTON_BACK:
							AutomaticAction ("end"); break;
						case SDL_CONTROLLER_BUTTON_Y:
							AutomaticAction ("a"); break;
					}
					ShowAutomatic();
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iAutomatic = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
						case SDLK_s:
							AutomaticSaveSNES();
							iAutomatic = 0; break;
						case SDLK_LEFT:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iAutomaticSNESFrames[iAutomaticSel] != 0)
								{
									iAutomaticSNESFrames[iAutomaticSel]--;
									if (iAutomaticSNESFrames[iAutomaticSel] < 0)
										{ iAutomaticSNESFrames[iAutomaticSel] = 0; }
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iAutomaticSNESFrames[iAutomaticSel] != 0)
								{
									iAutomaticSNESFrames[iAutomaticSel]-=10;
									if (iAutomaticSNESFrames[iAutomaticSel] < 0)
										{ iAutomaticSNESFrames[iAutomaticSel] = 0; }
									PlaySound ("wav/plus_minus.wav");
								}
							} else {
								AutomaticAction ("left");
							}
							break;
						case SDLK_RIGHT:
							if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								if (iAutomaticSNESFrames[iAutomaticSel] != 255)
								{
									iAutomaticSNESFrames[iAutomaticSel]++;
									if (iAutomaticSNESFrames[iAutomaticSel] > 255)
										{ iAutomaticSNESFrames[iAutomaticSel] = 255; }
									PlaySound ("wav/plus_minus.wav");
								}
							} else if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if (iAutomaticSNESFrames[iAutomaticSel] != 255)
								{
									iAutomaticSNESFrames[iAutomaticSel]+=10;
									if (iAutomaticSNESFrames[iAutomaticSel] > 255)
										{ iAutomaticSNESFrames[iAutomaticSel] = 255; }
									PlaySound ("wav/plus_minus.wav");
								}
							} else {
								AutomaticAction ("right");
							}
							break;
						case SDLK_DOWN:
							AutomaticAction ("down"); break;
						case SDLK_UP:
							AutomaticAction ("up"); break;
						case SDLK_a:
							AutomaticAction ("a"); break;
						case SDLK_PERIOD: case SDLK_KP_PERIOD:
							AutomaticAction ("end"); break;
						case SDLK_MINUS: case SDLK_KP_MINUS:
							AutomaticAction ("prev"); break;
						case SDLK_KP_PLUS: case SDLK_EQUALS:
							AutomaticAction ("next"); break;
						default: break;
					}
					ShowAutomatic();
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
							if (iAutomaticSave != 1) { iAutomaticSave = 1; }
							ShowAutomatic();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iAutomaticSave = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** Save ***/
						if (InArea (590, 405, 674, 436) == 1)
						{
							AutomaticSaveSNES();
							iAutomatic = 0;
						}

						/*** frames ***/
						PlusMinus (&iAutomaticSNESFrames[iAutomaticSel],
							333, 409, 0, 255, -10, 0);
						PlusMinus (&iAutomaticSNESFrames[iAutomaticSel],
							348, 409, 0, 255, -1, 0);
						PlusMinus (&iAutomaticSNESFrames[iAutomaticSel],
							418, 409, 0, 255, +1, 0);
						PlusMinus (&iAutomaticSNESFrames[iAutomaticSel],
							433, 409, 0, 255, +10, 0);

						for (iLoopAutomatic = 1; iLoopAutomatic <= AUTOMATIC_SNES;
							iLoopAutomatic++)
						{
							if (InArea (arAutomaticXY[iLoopAutomatic - 1][0],
								arAutomaticXY[iLoopAutomatic - 1][1],
								arAutomaticXY[iLoopAutomatic - 1][0] + 23,
								arAutomaticXY[iLoopAutomatic - 1][1] + 17) == 1)
							{
								if (iAutomaticSel != iLoopAutomatic)
								{
									iAutomaticSel = iLoopAutomatic;
									PlaySound ("wav/extras.wav");
								}
							}
						}

						if (InArea (28, 412, 28 + 14, 412 + 14) == 1)
							{ AutomaticAction ("right"); }
						if (InArea (68, 412, 68 + 14, 412 + 14) == 1)
							{ AutomaticAction ("left"); }
						if (InArea (108, 412, 108 + 14, 412 + 14) == 1)
							{ AutomaticAction ("down"); }
						if (InArea (148, 412, 148 + 14, 412 + 14) == 1)
							{ AutomaticAction ("up"); }
						if (InArea (188, 412, 188 + 14, 412 + 14) == 1)
							{ AutomaticAction ("a"); }
						if (InArea (228, 412, 228 + 14, 412 + 14) == 1)
							{ AutomaticAction ("end"); }
					}
					ShowAutomatic(); break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowAutomatic(); break;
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
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowAutomatic (void)
/*****************************************************************************/
{
	SDL_Texture *imgshow;
	int iKeys;

	/*** Used for looping. ***/
	int iLoopAutomatic;

	/*** automatic ***/
	ShowImageBasic (imgautomatic, 0, 0, "imgautomatic", ascreen, iScale, 1);

	/*** save ***/
	switch (iAutomaticSave)
	{
		case 0: /*** Save off ***/
			ShowImageBasic (imgsave[1], 590, 405, "imgsave[1]",
				ascreen, iScale, 1); break;
		case 1: /*** Save on ***/
			ShowImageBasic (imgsave[2], 590, 405, "imgsave[2]",
				ascreen, iScale, 1); break;
	}

	for (iLoopAutomatic = 1; iLoopAutomatic <= AUTOMATIC_SNES; iLoopAutomatic++)
	{
		/*** keys ***/
		switch (iAutomaticSNESKeys[iLoopAutomatic])
		{
			case 0: case 1: case 2: case 4: case 5:
			case 6: case 8: case 9: case 10: case 32:
			case 33: case 34: case 36: case 37: case 38:
			case 40: case 41: case 42: case 255:
				imgshow = imgautok[iAutomaticSNESKeys[iLoopAutomatic]]; break;
			default:
				imgshow = imgautokunk; break;
		}
		ShowImageBasic (imgshow, arAutomaticXY[iLoopAutomatic - 1][0] + 1,
			arAutomaticXY[iLoopAutomatic - 1][1] + 1, "imgshow",
			ascreen, iScale, 1);

		/*** frames ***/
		switch (iAutomaticSNESFrames[iLoopAutomatic])
		{
			case 0: case 1: case 2: case 3: case 4:
			case 5: case 6: case 7: case 8: case 9:
			case 10: case 11: case 12: case 13: case 14:
			case 15:
				imgshow = imgautof[iAutomaticSNESFrames[iLoopAutomatic]]; break;
			default:
				imgshow = imgautof[15]; break;
		}
		ShowImageBasic (imgshow, arAutomaticXY[iLoopAutomatic - 1][0] + 14,
			arAutomaticXY[iLoopAutomatic - 1][1] + 1, "imgshow",
			ascreen, iScale, 1);

		/*** selected ***/
		if (iLoopAutomatic == iAutomaticSel)
		{
			ShowImageBasic (imgautomaticsel,
				arAutomaticXY[iLoopAutomatic - 1][0] - 2,
				arAutomaticXY[iLoopAutomatic - 1][1] - 2,
				"imgautomaticsel", ascreen, iScale, 1);

			CenterNumber (ascreen, iAutomaticSNESFrames[iLoopAutomatic],
				361, 409, color_bl, color_wh, 0);

			iKeys = iAutomaticSNESKeys[iLoopAutomatic];
			if (iKeys == 255)
			{
				ShowImageBasic (imgchkb, 228, 412, "imgchkb", ascreen, iScale, 1);
			} else {
				if (iKeys & (1 << 5)) /*** 32 ***/
				{
					ShowImageBasic (imgchkb, 188, 412, "imgchkb", ascreen, iScale, 1);
				}
				if (iKeys & (1 << 3)) /*** 8 ***/
				{
					ShowImageBasic (imgchkb, 148, 412, "imgchkb", ascreen, iScale, 1);
				}
				if (iKeys & (1 << 2)) /*** 4 ***/
				{
					ShowImageBasic (imgchkb, 108, 412, "imgchkb", ascreen, iScale, 1);
				}
				if (iKeys & (1 << 1)) /*** 2 ***/
				{
					ShowImageBasic (imgchkb, 68, 412, "imgchkb", ascreen, iScale, 1);
				}
				if (iKeys & (1 << 0)) /*** 1 ***/
				{
					ShowImageBasic (imgchkb, 28, 412, "imgchkb", ascreen, iScale, 1);
				}
			}
		}
	}

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void JumpToAction (int iType, char *sAction)
/*****************************************************************************/
{
	int iLoopMax;

	/*** Used for looping. ***/
	int iLoopNr;

	if (strcmp (sAction, "left") == 0)
	{
		do {
			switch (iJumpSel)
			{
				case 1: iJumpSel = 8; break;
				case 9: iJumpSel = 16; break;
				case 17: iJumpSel = 24; break;
				case 25: iJumpSel = 32; break;
				default: iJumpSel--; break;
			}
		} while (JumpAllowed (iType, iJumpSel) == 0);
	}

	if (strcmp (sAction, "right") == 0)
	{
		do {
			switch (iJumpSel)
			{
				case 8: iJumpSel = 1; break;
				case 16: iJumpSel = 9; break;
				case 24: iJumpSel = 17; break;
				case 32: iJumpSel = 25; break;
				default: iJumpSel++; break;
			}
		} while (JumpAllowed (iType, iJumpSel) == 0);
	}

	if (strcmp (sAction, "up") == 0)
	{
		do {
			iJumpSel-=8;
			if (iJumpSel < 1) { iJumpSel += (8 * 4); }
		} while (JumpAllowed (iType, iJumpSel) == 0);
	}

	if (strcmp (sAction, "down") == 0)
	{
		do {
			iJumpSel+=8;
			if (iJumpSel > 32) { iJumpSel -= (8 * 4); }
		} while (JumpAllowed (iType, iJumpSel) == 0);
	}

	if (strcmp (sAction, "apply") == 0)
	{
		switch (iType)
		{
			case 1: /*** room ***/
				iLoopMax = iRooms;
				break;
			case 2: /*** level ***/
				switch (iEditPoP)
				{
					case 1: iLoopMax = 15; break;
					case 2: iLoopMax = 28; break;
					case 3: iLoopMax = 27; break;
					default:
						printf ("[FAILED] Impossible iEditPoP value: %i!\n",
						iEditPoP); exit (EXIT_ERROR); break;
				}
				break;
			default: iLoopMax = 32; break; /*** Fallback. ***/
		}
		for (iLoopNr = 1; iLoopNr <= iLoopMax; iLoopNr++)
		{
			if (InArea (JumpLoc (iLoopNr, 1),
				JumpLoc (iLoopNr, 2),
				JumpLoc (iLoopNr, 1) + 40,
				JumpLoc (iLoopNr, 2) + 40) == 1)
			{
				if (JumpAllowed (iType, iJumpSel) == 1)
					{ JumpDo (iType, iJumpSel); iJumpTo = 0; }
			}
		}
	}
}
/*****************************************************************************/
void JumpTo (int iType)
/*****************************************************************************/
{
	SDL_Event event;
	int iOnNr;
	int iLoopMax;

	/*** Used for looping. ***/
	int iLoopNr;

	if (JumpAllowed (iType, iJumpSel) == 0) { iJumpSel = 1; }

	iJumpTo = 1;

	PlaySound ("wav/popup.wav");
	ShowJumpTo (iType);
	while (iJumpTo == 1)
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
							/*** Do not use JumpToAction(). ***/
							if (JumpAllowed (iType, iJumpSel) == 1)
								{ JumpDo (iType, iJumpSel); iJumpTo = 0; } break;
						case SDL_CONTROLLER_BUTTON_B:
						case SDL_CONTROLLER_BUTTON_BACK:
							iJumpTo = 0; break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							JumpToAction (iType, "left"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							JumpToAction (iType, "right"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							JumpToAction (iType, "up"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							JumpToAction (iType, "down"); break;
					}
					ShowJumpTo (iType);
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							iJumpTo = 0; break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							/*** Do not use JumpToAction(). ***/
							if (JumpAllowed (iType, iJumpSel) == 1)
								{ JumpDo (iType, iJumpSel); iJumpTo = 0; } break;
						case SDLK_LEFT:
							JumpToAction (iType, "left");
							break;
						case SDLK_RIGHT:
							JumpToAction (iType, "right");
							break;
						case SDLK_UP:
							JumpToAction (iType, "up");
							break;
						case SDLK_DOWN:
							JumpToAction (iType, "down");
							break;
						case SDLK_1: case SDLK_KP_1: if (JumpAllowed (iType, 1) == 1)
							{ JumpDo (iType, 1); iJumpTo = 0; } break;
						case SDLK_2: case SDLK_KP_2: if (JumpAllowed (iType, 2) == 1)
							{ JumpDo (iType, 2); iJumpTo = 0; } break;
						case SDLK_3: case SDLK_KP_3: if (JumpAllowed (iType, 3) == 1)
							{ JumpDo (iType, 3); iJumpTo = 0; } break;
						case SDLK_4: case SDLK_KP_4: if (JumpAllowed (iType, 4) == 1)
							{ JumpDo (iType, 4); iJumpTo = 0; } break;
						case SDLK_5: case SDLK_KP_5: if (JumpAllowed (iType, 5) == 1)
							{ JumpDo (iType, 5); iJumpTo = 0; } break;
						case SDLK_6: case SDLK_KP_6: if (JumpAllowed (iType, 6) == 1)
							{ JumpDo (iType, 6); iJumpTo = 0; } break;
						case SDLK_7: case SDLK_KP_7: if (JumpAllowed (iType, 7) == 1)
							{ JumpDo (iType, 7); iJumpTo = 0; } break;
						case SDLK_8: case SDLK_KP_8: if (JumpAllowed (iType, 8) == 1)
							{ JumpDo (iType, 8); iJumpTo = 0; } break;
						case SDLK_9: case SDLK_KP_9: if (JumpAllowed (iType, 9) == 1)
							{ JumpDo (iType, 9); iJumpTo = 0; } break;
						case SDLK_a: if (JumpAllowed (iType, 10) == 1)
							{ JumpDo (iType, 10); iJumpTo = 0; } break;
						case SDLK_b: if (JumpAllowed (iType, 11) == 1)
							{ JumpDo (iType, 11); iJumpTo = 0; } break;
						case SDLK_c: if (JumpAllowed (iType, 12) == 1)
							{ JumpDo (iType, 12); iJumpTo = 0; } break;
						case SDLK_d: if (JumpAllowed (iType, 13) == 1)
							{ JumpDo (iType, 13); iJumpTo = 0; } break;
						case SDLK_e: if (JumpAllowed (iType, 14) == 1)
							{ JumpDo (iType, 14); iJumpTo = 0; } break;
						case SDLK_f: if (JumpAllowed (iType, 15) == 1)
							{ JumpDo (iType, 15); iJumpTo = 0; } break;
						case SDLK_g: if (JumpAllowed (iType, 16) == 1)
							{ JumpDo (iType, 16); iJumpTo = 0; } break;
						case SDLK_h: if (JumpAllowed (iType, 17) == 1)
							{ JumpDo (iType, 17); iJumpTo = 0; } break;
						case SDLK_i: if (JumpAllowed (iType, 18) == 1)
							{ JumpDo (iType, 18); iJumpTo = 0; } break;
						case SDLK_j: if (JumpAllowed (iType, 19) == 1)
							{ JumpDo (iType, 19); iJumpTo = 0; } break;
						case SDLK_k: if (JumpAllowed (iType, 20) == 1)
							{ JumpDo (iType, 20); iJumpTo = 0; } break;
						case SDLK_l: if (JumpAllowed (iType, 21) == 1)
							{ JumpDo (iType, 21); iJumpTo = 0; } break;
						case SDLK_m: if (JumpAllowed (iType, 22) == 1)
							{ JumpDo (iType, 22); iJumpTo = 0; } break;
						case SDLK_n: if (JumpAllowed (iType, 23) == 1)
							{ JumpDo (iType, 23); iJumpTo = 0; } break;
						case SDLK_o: if (JumpAllowed (iType, 24) == 1)
							{ JumpDo (iType, 24); iJumpTo = 0; } break;
						case SDLK_p: if (JumpAllowed (iType, 25) == 1)
							{ JumpDo (iType, 25); iJumpTo = 0; } break;
						case SDLK_q: if (JumpAllowed (iType, 26) == 1)
							{ JumpDo (iType, 26); iJumpTo = 0; } break;
						case SDLK_r: if (JumpAllowed (iType, 27) == 1)
							{ JumpDo (iType, 27); iJumpTo = 0; } break;
						case SDLK_s: if (JumpAllowed (iType, 28) == 1)
							{ JumpDo (iType, 28); iJumpTo = 0; } break;
						case SDLK_t: if (JumpAllowed (iType, 29) == 1)
							{ JumpDo (iType, 29); iJumpTo = 0; } break;
						case SDLK_u: if (JumpAllowed (iType, 30) == 1)
							{ JumpDo (iType, 30); iJumpTo = 0; } break;
						case SDLK_v: if (JumpAllowed (iType, 31) == 1)
							{ JumpDo (iType, 31); iJumpTo = 0; } break;
						case SDLK_w: if (JumpAllowed (iType, 32) == 1)
							{ JumpDo (iType, 32); iJumpTo = 0; } break;
						default: break;
					}
					ShowJumpTo (iType);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					iOnNr = 0;
					switch (iType)
					{
						case 1: /*** room ***/
							iLoopMax = iRooms;
							break;
						case 2: /*** level ***/
							switch (iEditPoP)
							{
								case 1: iLoopMax = 15; break;
								case 2: iLoopMax = 28; break;
								case 3: iLoopMax = 27; break;
								default:
									printf ("[FAILED] Impossible iEditPoP value: %i!\n",
									iEditPoP); exit (EXIT_ERROR); break;
							}
							break;
						default: iLoopMax = 32; break; /*** Fallback. ***/
					}
					for (iLoopNr = 1; iLoopNr <= iLoopMax; iLoopNr++)
					{
						if (InArea (JumpLoc (iLoopNr, 1),
							JumpLoc (iLoopNr, 2),
							JumpLoc (iLoopNr, 1) + 40,
							JumpLoc (iLoopNr, 2) + 40) == 1)
						{
							iOnNr = iLoopNr;
						}
					}
					if (iOnNr != 0)
					{
						SDL_SetCursor (curHand);
						iJumpSel = iOnNr;
					} else {
						SDL_SetCursor (curArrow);
					}
					ShowJumpTo (iType);
					break;
				case SDL_MOUSEBUTTONUP:
					if (event.button.button == 1)
					{
						JumpToAction (iType, "apply");
					}
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowJumpTo (iType); break;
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
void ShowJumpTo (int iType)
/*****************************************************************************/
{
	ShowScreen (iScreen, ascreen);

	/*** faded background ***/
	ShowImageBasic (imgfadedl, 0, 0, "imgfadedl", ascreen, iScale, 1);

	/*** background ***/
	ShowImageBasic (imgjump, 100, 100, "imgjump", ascreen, iScale, 1);

	/*** text ***/
	switch (iType)
	{
		case 1: /*** room ***/
			DisplayTextLine (258, 124, "Jump to which room?",
				font1, color_bl, color_wh, 0);
			if (iEditPoP != 2)
			{
				ShowImageBasic (imgjumpdis25, 120, 297, "imgjumpdis25",
					ascreen, iScale, 1);
			}
			break;
		case 2: /*** level ***/
			DisplayTextLine (258, 124, "Jump to which level?",
				font1, color_bl, color_wh, 0);
			switch (iEditPoP)
			{
				case 1:
					ShowImageBasic (imgjumpdis16, 120, 201, "imgjumpdis16",
						ascreen, iScale, 1); break;
				case 2:
					ShowImageBasic (imgjumpdis29, 312, 297, "imgjumpdis29",
						ascreen, iScale, 1); break;
				case 3:
					ShowImageBasic (imgjumpdis28, 264, 297, "imgjumpdis28",
						ascreen, iScale, 1); break;
			}
			break;
	}

	ShowImageBasic (imgseljump, JumpLoc (iJumpSel, 1),
		JumpLoc (iJumpSel, 2), "imgseljump", ascreen, iScale, 1);

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
int JumpLoc (int iNr, int iAxis)
/*****************************************************************************/
{
	if (iAxis == 1) /*** x ***/
	{
		if ((iNr == 1) || (iNr == 9) || (iNr == 17) || (iNr == 25))
			{ return (120); }
		if ((iNr == 2) || (iNr == 10) || (iNr == 18) || (iNr == 26))
			{ return (168); }
		if ((iNr == 3) || (iNr == 11) || (iNr == 19) || (iNr == 27))
			{ return (216); }
		if ((iNr == 4) || (iNr == 12) || (iNr == 20) || (iNr == 28))
			{ return (264); }
		if ((iNr == 5) || (iNr == 13) || (iNr == 21) || (iNr == 29))
			{ return (312); }
		if ((iNr == 6) || (iNr == 14) || (iNr == 22) || (iNr == 30))
			{ return (360); }
		if ((iNr == 7) || (iNr == 15) || (iNr == 23) || (iNr == 31))
			{ return (408); }
		if ((iNr == 8) || (iNr == 16) || (iNr == 24) || (iNr == 32))
			{ return (456); }
	}
	if (iAxis == 2) /*** y ***/
	{
		if ((iNr >= 1) && (iNr <= 8)) { return (153); }
		if ((iNr >= 9) && (iNr <= 16)) { return (201); }
		if ((iNr >= 17) && (iNr <= 24)) { return (249); }
		if ((iNr >= 25) && (iNr <= 32)) { return (297); }
	}

	printf ("[ WARN ] Unknown iNr: %i\n", iNr);
	return (153); /*** Fallback. ***/
}
/*****************************************************************************/
int JumpAllowed (int iType, int iNr)
/*****************************************************************************/
{
	/*** Returns 1 if allowed, 0 if NOT allowed. ***/

	switch (iType)
	{
		case 1: /*** room ***/
			if ((iNr >= 1) && (iNr <= iRooms)) { return (1); }
			break;
		case 2: /*** level ***/
			if ((iEditPoP == 1) && (iNr >= 1) && (iNr <= 15)) { return (1); }
			if ((iEditPoP == 2) && (iNr >= 1) && (iNr <= 28)) { return (1); }
			if ((iEditPoP == 3) && (iNr >= 1) && (iNr <= 27)) { return (1); }
			break;
	}

	return (0);
}
/*****************************************************************************/
void JumpDo (int iType, int iNr)
/*****************************************************************************/
{
	int iYesNo;

	switch (iType)
	{
		case 1: /*** room ***/
			iCurRoom = iNr;
			break;
		case 2: /*** level ***/
			if ((iChanged != 0) && (iNoSave == 0))
				{ iYesNo = InitPopUpYN (1); } else { iYesNo = 1; }
			if (iYesNo != 0)
			{
				if (iYesNo == 2) { CallSave (0); }
				LoadLevel (iNr);
				/*** PlaySound ("wav/level_change.wav"); ***/
			}
			break;
	}
}
/*****************************************************************************/
void ShowAction (int iAction, int iX, int iY)
/*****************************************************************************/
{
	SDL_Texture *imgshow;

	switch (iAction)
	{
		case 0: imgshow = imgexeactionr; break;
		case 1: imgshow = imgexeactionf; break;
		case 2: imgshow = imgexeactionb; break;
		case 3: imgshow = imgexeactionu; break;
		case 4: imgshow = imgexeactiond; break;
		case 5: imgshow = imgexeactionj; break;
		case 6: imgshow = imgexeactions; break;
		case 7: imgshow = imgexeactionh; break;
		case END_SHADOW: imgshow = imgexeactione; break;
		case END_PRINCE: imgshow = imgexeactione; break;
		default:
			printf ("[ WARN ] Incorrect action value; %i!\n", iAction);
			imgshow = imgexeactione; break; /*** Fallback. ***/
	}
	ShowImageBasic (imgshow, iX, iY, "imgshow", ascreen, iScale, 1);
}
/*****************************************************************************/
void Move (int *iTime, int *iAction, int iX, int iY, int iEnd)
/*****************************************************************************/
{
	PlusMinus (iTime, iX, iY, 1, 255, -10, 0);
	PlusMinus (iTime, iX + 15, iY, 1, 255, -1, 0);
	PlusMinus (iTime, iX + 85, iY, 1, 255, +1, 0);
	PlusMinus (iTime, iX + 100, iY, 1, 255, +10, 0);
	if (InArea (iX + 116, iY + 3, iX + 116 + 14, iY + 3 + 14) == 1)
	{
		if (iEnd == END_SHADOW)
		{
			switch (*iAction)
			{
				case 0: *iAction = 1; break;
				case 1: *iAction = 2; break;
				case 2: *iAction = 3; break;
				case 3: *iAction = 4; break;
				case 4: *iAction = 5; break;
				case 5: *iAction = 6; break;
				case 6: *iAction = 7; break;
				case 7: *iAction = END_SHADOW; break;
				case END_SHADOW: *iAction = 0; break;
			}
		} else {
			switch (*iAction)
			{
				case 0: *iAction = 1; break;
				case 1: *iAction = 2; break;
				case 2: *iAction = 3; break;
				case 3: *iAction = 4; break;
				case 4: *iAction = 5; break;
				case 5: *iAction = 6; break;
				case 6: *iAction = 7; break;
				case 7: *iAction = END_PRINCE; break;
				case END_PRINCE: *iAction = 0; break;
			}
		}
		PlaySound ("wav/hum_adj.wav");
	}
}
/*****************************************************************************/
void KidAction (char *sAction, int iLocation)
/*****************************************************************************/
{
	if (strcmp (sAction, "right") == 0)
	{
		switch (iKidHover)
		{
			case 1: iKidHover = 2; break;
			case 2: if (iNrPlayers >= 5) { iKidHover = 9; }
				else { iKidHover = 1; } break;
			case 3: iKidHover = 4; break;
			case 4: if (iNrPlayers >= 6) { iKidHover = 11; }
				else { iKidHover = 3; } break;
			case 5: iKidHover = 6; break;
			case 6: if (iNrPlayers >= 7) { iKidHover = 13; }
				else { iKidHover = 5; } break;
			case 7: iKidHover = 8; break;
			case 8: if (iNrPlayers == 8) { iKidHover = 15; }
				else { iKidHover = 7; } break;
			case 9: iKidHover = 10; break;
			case 10: iKidHover = 1; break;
			case 11: iKidHover = 12; break;
			case 12: iKidHover = 3; break;
			case 13: iKidHover = 14; break;
			case 14: iKidHover = 5; break;
			case 15: iKidHover = 16; break;
			case 16: iKidHover = 7; break;
		}
	}

	if (strcmp (sAction, "left") == 0)
	{
		switch (iKidHover)
		{
			case 1: if (iNrPlayers >= 5) { iKidHover = 10; }
				else { iKidHover = 2; } break;
			case 2: iKidHover = 1; break;
			case 3: if (iNrPlayers >= 6) { iKidHover = 12; }
				else { iKidHover = 4; } break;
			case 4: iKidHover = 3; break;
			case 5: if (iNrPlayers >= 7) { iKidHover = 14; }
				else { iKidHover = 6; } break;
			case 6: iKidHover = 5; break;
			case 7: if (iNrPlayers == 8) { iKidHover = 16; }
				else { iKidHover = 8; } break;
			case 8: iKidHover = 7; break;
			case 9: iKidHover = 2; break;
			case 10: iKidHover = 9; break;
			case 11: iKidHover = 4; break;
			case 12: iKidHover = 11; break;
			case 13: iKidHover = 6; break;
			case 14: iKidHover = 13; break;
			case 15: iKidHover = 8; break;
			case 16: iKidHover = 15; break;
		}
	}

	if (strcmp (sAction, "up") == 0)
	{
		switch (iKidHover)
		{
			case 1:
				switch (iNrPlayers)
				{
					case 1: /*** Do nothing. ***/ break;
					case 2: iKidHover = 3; break;
					case 3: iKidHover = 5; break;
					default: iKidHover = 7; break;
				}
				break;
			case 2:
				switch (iNrPlayers)
				{
					case 1: /*** Do nothing. ***/ break;
					case 2: iKidHover = 4; break;
					case 3: iKidHover = 6; break;
					default: iKidHover = 8; break;
				}
				break;
			case 3: iKidHover = 1; break;
			case 4: iKidHover = 2; break;
			case 5: iKidHover = 3; break;
			case 6: iKidHover = 4; break;
			case 7: iKidHover = 5; break;
			case 8: iKidHover = 6; break;
			case 9:
				switch (iNrPlayers)
				{
					case 6: iKidHover = 11; break;
					case 7: iKidHover = 13; break;
					case 8: iKidHover = 15; break;
					default: /*** Do nothing. ***/ break;
				}
				break;
			case 10:
				switch (iNrPlayers)
				{
					case 6: iKidHover = 12; break;
					case 7: iKidHover = 14; break;
					case 8: iKidHover = 16; break;
					default: /*** Do nothing. ***/ break;
				}
				break;
			case 11: iKidHover = 9; break;
			case 12: iKidHover = 10; break;
			case 13: iKidHover = 11; break;
			case 14: iKidHover = 12; break;
			case 15: iKidHover = 13; break;
			case 16: iKidHover = 14; break;
		}
	}

	if (strcmp (sAction, "down") == 0)
	{
		switch (iKidHover)
		{
			case 1: if (iNrPlayers >= 2) { iKidHover = 3; } break;
			case 2: if (iNrPlayers >= 2) { iKidHover = 4; } break;
			case 3: if (iNrPlayers >= 3) { iKidHover = 5; }
				else { iKidHover = 1; } break;
			case 4: if (iNrPlayers >= 3) { iKidHover = 6; }
				else { iKidHover = 2; } break;
			case 5: if (iNrPlayers >= 4) { iKidHover = 7; }
				else { iKidHover = 1; } break;
			case 6: if (iNrPlayers >= 4) { iKidHover = 8; }
				else { iKidHover = 2; } break;
			case 7: iKidHover = 1; break;
			case 8: iKidHover = 2; break;
			case 9: if (iNrPlayers >= 6) { iKidHover = 11; } break;
			case 10: if (iNrPlayers >= 6) { iKidHover = 12; } break;
			case 11: if (iNrPlayers >= 7) { iKidHover = 13; }
				else { iKidHover = 9; } break;
			case 12: if (iNrPlayers >= 7) { iKidHover = 14; }
				else { iKidHover = 10; } break;
			case 13: if (iNrPlayers == 8) { iKidHover = 15; }
				else { iKidHover = 9; } break;
			case 14: if (iNrPlayers == 8) { iKidHover = 16; }
				else { iKidHover = 10; } break;
			case 15: iKidHover = 9; break;
			case 16: iKidHover = 10; break;
		}
	}

	if (strcmp (sAction, "apply") == 0)
	{
		if ((iKidHover == 1) || (iKidHover == 2))
		{
			arKidRoom[1] = iCurRoom;
			arKidPos[1] = iLocation;
			if (iKidHover == 1) { arKidDir[1] = 0; } else { arKidDir[1] = 255; }
		}
		if ((iKidHover == 3) || (iKidHover == 4))
		{
			arKidRoom[2] = iCurRoom;
			arKidPos[2] = iLocation;
			if (iKidHover == 3) { arKidDir[2] = 0; } else { arKidDir[2] = 255; }
		}
		if ((iKidHover == 5) || (iKidHover == 6))
		{
			arKidRoom[3] = iCurRoom;
			arKidPos[3] = iLocation;
			if (iKidHover == 5) { arKidDir[3] = 0; } else { arKidDir[3] = 255; }
		}
		if ((iKidHover == 7) || (iKidHover == 8))
		{
			arKidRoom[4] = iCurRoom;
			arKidPos[4] = iLocation;
			if (iKidHover == 7) { arKidDir[4] = 0; } else { arKidDir[4] = 255; }
		}
		if ((iKidHover == 9) || (iKidHover == 10))
		{
			arKidRoom[5] = iCurRoom;
			arKidPos[5] = iLocation;
			if (iKidHover == 9) { arKidDir[5] = 0; } else { arKidDir[5] = 255; }
		}
		if ((iKidHover == 11) || (iKidHover == 12))
		{
			arKidRoom[6] = iCurRoom;
			arKidPos[6] = iLocation;
			if (iKidHover == 11) { arKidDir[6] = 0; } else { arKidDir[6] = 255; }
		}
		if ((iKidHover == 13) || (iKidHover == 14))
		{
			arKidRoom[7] = iCurRoom;
			arKidPos[7] = iLocation;
			if (iKidHover == 13) { arKidDir[7] = 0; } else { arKidDir[7] = 255; }
		}
		if ((iKidHover == 15) || (iKidHover == 16))
		{
			arKidRoom[8] = iCurRoom;
			arKidPos[8] = iLocation;
			if (iKidHover == 15) { arKidDir[8] = 0; } else { arKidDir[8] = 255; }
		}
	}
}
/*****************************************************************************/
int Kid (int iLocation, SDL_Renderer *screen)
/*****************************************************************************/
{
	SDL_Event event;
	int iKid;
	int iChanging;
	int iHoverSX, iHoverSY;
	int iKidHoverOld;

	/*** Used for looping. ***/
	int iLoopPlayer;

	/*** arLiveX and arLiveY; do NOT move to ShowKid() ***/
	arLiveX[1] = 0; arLiveY[1] = 0;
	if ((iCurRoom == arKidRoom[1]) && (iLocation == arKidPos[1]))
	{
		if (arKidDir[1] == 0)
			{ arLiveX[1] = 52; arLiveY[1] = 50; } /*** facing right ***/
				else { arLiveX[1] = 75; arLiveY[1] = 50; } /*** facing left ***/
	}
	arLiveX[2] = 0; arLiveY[2] = 0;
	if ((iCurRoom == arKidRoom[2]) && (iLocation == arKidPos[2]))
	{
		if (arKidDir[2] == 0)
			{ arLiveX[2] = 52; arLiveY[2] = 151; } /*** facing right ***/
				else { arLiveX[2] = 75; arLiveY[2] = 151; } /*** facing left ***/
	}
	arLiveX[3] = 0; arLiveY[3] = 0;
	if ((iCurRoom == arKidRoom[3]) && (iLocation == arKidPos[3]))
	{
		if (arKidDir[3] == 0)
			{ arLiveX[3] = 52; arLiveY[3] = 252; } /*** facing right ***/
				else { arLiveX[3] = 75; arLiveY[3] = 252; } /*** facing left ***/
	}
	arLiveX[4] = 0; arLiveY[4] = 0;
	if ((iCurRoom == arKidRoom[4]) && (iLocation == arKidPos[4]))
	{
		if (arKidDir[4] == 0)
			{ arLiveX[4] = 52; arLiveY[4] = 353; } /*** facing right ***/
				else { arLiveX[4] = 75; arLiveY[4] = 353; } /*** facing left ***/
	}
	arLiveX[5] = 0; arLiveY[5] = 0;
	if ((iCurRoom == arKidRoom[5]) && (iLocation == arKidPos[5]))
	{
		if (arKidDir[5] == 0)
			{ arLiveX[5] = 372; arLiveY[5] = 50; } /*** facing right ***/
				else { arLiveX[5] = 395; arLiveY[5] = 50; } /*** facing left ***/
	}
	arLiveX[6] = 0; arLiveY[6] = 0;
	if ((iCurRoom == arKidRoom[6]) && (iLocation == arKidPos[6]))
	{
		if (arKidDir[6] == 0)
			{ arLiveX[6] = 372; arLiveY[6] = 151; } /*** facing right ***/
				else { arLiveX[6] = 395; arLiveY[6] = 151; } /*** facing left ***/
	}
	arLiveX[7] = 0; arLiveY[7] = 0;
	if ((iCurRoom == arKidRoom[7]) && (iLocation == arKidPos[7]))
	{
		if (arKidDir[7] == 0)
			{ arLiveX[7] = 372; arLiveY[7] = 252; } /*** facing right ***/
				else { arLiveX[7] = 395; arLiveY[7] = 252; } /*** facing left ***/
	}
	arLiveX[8] = 0; arLiveY[8] = 0;
	if ((iCurRoom == arKidRoom[8]) && (iLocation == arKidPos[8]))
	{
		if (arKidDir[8] == 0)
			{ arLiveX[8] = 372; arLiveY[8] = 353; } /*** facing right ***/
				else { arLiveX[8] = 395; arLiveY[8] = 353; } /*** facing left ***/
	}

	iChanging = 1;

	iKid = 1;

	iKidHover = 1;
	ShowKid (screen);
	while (iKid == 1)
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
						case SDL_CONTROLLER_BUTTON_B:
							iKid = 0; break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							KidAction ("right", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							KidAction ("left", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							KidAction ("up", iLocation); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							KidAction ("down", iLocation); break;
						case SDL_CONTROLLER_BUTTON_A:
							KidAction ("apply", iLocation);
							iChanged++; iKid = 0; iChanging = 0; break;
					}
					ShowKid (screen);
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_RIGHT: KidAction ("right", iLocation); break;
						case SDLK_LEFT: KidAction ("left", iLocation); break;
						case SDLK_UP: KidAction ("up", iLocation); break;
						case SDLK_DOWN: KidAction ("down", iLocation); break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							KidAction ("apply", iLocation);
							iChanged++; iKid = 0; iChanging = 0;
							break;
						case SDLK_ESCAPE:
							iKid = 0; break;
						case SDLK_1:
						case SDLK_KP_1:
							if (iNrPlayers != 1)
							{
								iNrPlayers = 1;
								if (iKidHover > 2) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_2:
						case SDLK_KP_2:
							if (iNrPlayers != 2)
							{
								iNrPlayers = 2;
								if (iKidHover > 4) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_3:
						case SDLK_KP_3:
							if (iNrPlayers != 3)
							{
								iNrPlayers = 3;
								if (iKidHover > 6) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_4:
						case SDLK_KP_4:
							if (iNrPlayers != 4)
							{
								iNrPlayers = 4;
								if (iKidHover > 8) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_5:
						case SDLK_KP_5:
							if (iNrPlayers != 5)
							{
								iNrPlayers = 5;
								if (iKidHover > 10) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_6:
						case SDLK_KP_6:
							if (iNrPlayers != 6)
							{
								iNrPlayers = 6;
								if (iKidHover > 12) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_7:
						case SDLK_KP_7:
							if (iNrPlayers != 7)
							{
								iNrPlayers = 7;
								if (iKidHover > 14) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						case SDLK_8:
						case SDLK_KP_8:
							if (iNrPlayers != 8)
							{
								iNrPlayers = 8;
								if (iKidHover > 16) { iKidHover = 1; }
								iChanged++;
								PlaySound ("wav/check_box.wav");
							}
							break;
						default: break;
					}
					ShowKid (screen);
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;

					/*** hover ***/
					iKidHoverOld = iKidHover;
					if (InArea (52, 50, 52 + 21, 50 + 39) == 1) { iKidHover = 1; }
					if (InArea (75, 50, 75 + 21, 50 + 39) == 1) { iKidHover = 2; }
					if (iNrPlayers >= 2)
					{
						if (InArea (52, 151, 52 + 21, 151 + 39) == 1) { iKidHover = 3; }
						if (InArea (75, 151, 75 + 21, 151 + 39) == 1) { iKidHover = 4; }
					}
					if (iNrPlayers >= 3)
					{
						if (InArea (52, 252, 52 + 21, 252 + 39) == 1) { iKidHover = 5; }
						if (InArea (75, 252, 75 + 21, 252 + 39) == 1) { iKidHover = 6; }
					}
					if (iNrPlayers >= 4)
					{
						if (InArea (52, 353, 52 + 21, 353 + 39) == 1) { iKidHover = 7; }
						if (InArea (75, 353, 75 + 21, 353 + 39) == 1) { iKidHover = 8; }
					}
					if (iNrPlayers >= 5)
					{
						if (InArea (372, 50, 372 + 21, 50 + 39) == 1) { iKidHover = 9; }
						if (InArea (395, 50, 395 + 21, 50 + 39) == 1) { iKidHover = 10; }
					}
					if (iNrPlayers >= 6)
					{
						if (InArea (372, 151, 372 + 21, 151 + 39) == 1) { iKidHover = 11; }
						if (InArea (395, 151, 395 + 21, 151 + 39) == 1) { iKidHover = 12; }
					}
					if (iNrPlayers >= 7)
					{
						if (InArea (372, 252, 372 + 21, 252 + 39) == 1) { iKidHover = 13; }
						if (InArea (395, 252, 395 + 21, 252 + 39) == 1) { iKidHover = 14; }
					}
					if (iNrPlayers == 8)
					{
						if (InArea (372, 353, 372 + 21, 353 + 39) == 1) { iKidHover = 15; }
						if (InArea (395, 353, 395 + 21, 353 + 39) == 1) { iKidHover = 16; }
					}
					if (iKidHoverOld != iKidHover) { ShowKid (screen); }

					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1)
						{
							if (iCloseKidOn != 1) { iCloseKidOn = 1; }
							ShowKid (screen);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseKidOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** number of players ***/
						for (iLoopPlayer = 1; iLoopPlayer <= 8; iLoopPlayer++)
						{
							if (InArea (139 + (iLoopPlayer * 15), 13,
								139 + (iLoopPlayer * 15) + 14, 13 + 14) == 1)
							{
								if (iNrPlayers != iLoopPlayer)
								{
									iNrPlayers = iLoopPlayer;
									if (iKidHover > (iNrPlayers * 2)) { iKidHover = 1; }
									iChanged++;
									PlaySound ("wav/check_box.wav");
								}
							}
						}

						/*** hovering kid ***/
						for (iLoopPlayer = 1; iLoopPlayer <= iNrPlayers; iLoopPlayer++)
						{
							switch (iLoopPlayer)
							{
								case 1: iHoverSX = 50; iHoverSY = 48; break;
								case 2: iHoverSX = 50; iHoverSY = 149; break;
								case 3: iHoverSX = 50; iHoverSY = 250; break;
								case 4: iHoverSX = 50; iHoverSY = 351; break;
								case 5: iHoverSX = 370; iHoverSY = 48; break;
								case 6: iHoverSX = 370; iHoverSY = 149; break;
								case 7: iHoverSX = 370; iHoverSY = 250; break;
								case 8: iHoverSX = 370; iHoverSY = 351; break;
							}
							if (InArea (iHoverSX, iHoverSY,
								iHoverSX + 48, iHoverSY + 43) == 1)
							{
								KidAction ("apply", iLocation);
								iChanged++; iKid = 0; iChanging = 0;
							}
						}

						/*** color ****/
						if (iNrPlayers >= 2)
						{
							PlusMinus (&arKidClr[1], 50, 117, 0, 63, -10, 1);
							PlusMinus (&arKidClr[1], 65, 117, 0, 63, -1, 1);
							PlusMinus (&arKidClr[1], 135, 117, 0, 63, +1, 1);
							PlusMinus (&arKidClr[1], 150, 117, 0, 63, +10, 1);
							/***/
							PlusMinus (&arKidClr[2], 50, 218, 0, 63, -10, 1);
							PlusMinus (&arKidClr[2], 65, 218, 0, 63, -1, 1);
							PlusMinus (&arKidClr[2], 135, 218, 0, 63, +1, 1);
							PlusMinus (&arKidClr[2], 150, 218, 0, 63, +10, 1);
						}
						if (iNrPlayers >= 3)
						{
							PlusMinus (&arKidClr[3], 50, 319, 0, 63, -10, 1);
							PlusMinus (&arKidClr[3], 65, 319, 0, 63, -1, 1);
							PlusMinus (&arKidClr[3], 135, 319, 0, 63, +1, 1);
							PlusMinus (&arKidClr[3], 150, 319, 0, 63, +10, 1);
						}
						if (iNrPlayers >= 4)
						{
							PlusMinus (&arKidClr[4], 50, 420, 0, 63, -10, 1);
							PlusMinus (&arKidClr[4], 65, 420, 0, 63, -1, 1);
							PlusMinus (&arKidClr[4], 135, 420, 0, 63, +1, 1);
							PlusMinus (&arKidClr[4], 150, 420, 0, 63, +10, 1);
						}
						if (iNrPlayers >= 5)
						{
							PlusMinus (&arKidClr[5], 370, 117, 0, 63, -10, 1);
							PlusMinus (&arKidClr[5], 385, 117, 0, 63, -1, 1);
							PlusMinus (&arKidClr[5], 455, 117, 0, 63, +1, 1);
							PlusMinus (&arKidClr[5], 470, 117, 0, 63, +10, 1);
						}
						if (iNrPlayers >= 6)
						{
							PlusMinus (&arKidClr[6], 370, 218, 0, 63, -10, 1);
							PlusMinus (&arKidClr[6], 385, 218, 0, 63, -1, 1);
							PlusMinus (&arKidClr[6], 455, 218, 0, 63, +1, 1);
							PlusMinus (&arKidClr[6], 470, 218, 0, 63, +10, 1);
						}
						if (iNrPlayers >= 7)
						{
							PlusMinus (&arKidClr[7], 370, 319, 0, 63, -10, 1);
							PlusMinus (&arKidClr[7], 385, 319, 0, 63, -1, 1);
							PlusMinus (&arKidClr[7], 455, 319, 0, 63, +1, 1);
							PlusMinus (&arKidClr[7], 470, 319, 0, 63, +10, 1);
						}
						if (iNrPlayers == 8)
						{
							PlusMinus (&arKidClr[8], 370, 420, 0, 63, -10, 1);
							PlusMinus (&arKidClr[8], 385, 420, 0, 63, -1, 1);
							PlusMinus (&arKidClr[8], 455, 420, 0, 63, +1, 1);
							PlusMinus (&arKidClr[8], 470, 420, 0, 63, +10, 1);
						}

						/*** CLOSE ***/
						if (InArea (656, 0, 692, 455) == 1) { iKid = 0; }
					}
					ShowKid (screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowKid (screen); break;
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
	if (iChanging == 1) { PlaySound ("wav/ok_close.wav"); }

	return (iChanging);
}
/*****************************************************************************/
void ShowKid (SDL_Renderer *screen)
/*****************************************************************************/
{
	int iHoverSX, iHoverSY;
	int iPosKX, iPosKY;

	/*** Used for looping. ***/
	int iLoopPlayer;

	ShowImageBasic (imgkid, 0, 0, "imgkid", screen, iScale, 1);

	switch (iCloseKidOn)
	{
		case 0: /*** off ***/
			ShowImageBasic (imgclosebig_0, 656, 0, "imgclosebig_0",
				screen, iScale, 1); break;
		case 1: /*** on ***/
			ShowImageBasic (imgclosebig_1, 656, 0, "imgclosebig_1",
				screen, iScale, 1); break;
	}

	/*** number of players ***/
	ShowImageBasic (imgchkg, 139 + (iNrPlayers * 15), 13, "imgchkg",
		screen, iScale, 1);

	/*** live ***/
	for (iLoopPlayer = 1; iLoopPlayer <= 8; iLoopPlayer++)
	{
		if (arLiveX[iLoopPlayer] != 0)
		{
			ShowImageBasic (imgkidbl, arLiveX[iLoopPlayer] - 2,
				arLiveY[iLoopPlayer] - 2, "imgkidbl", screen, iScale, 1);
		}
	}

	/*** hover ***/
	switch (iKidHover)
	{
		/*** P1 ***/
		case 1: iHoverSX = 52; iHoverSY = 50; break; /*** facing right ***/
		case 2: iHoverSX = 75; iHoverSY = 50; break; /*** facing left ***/
		/*** P2 ***/
		case 3: iHoverSX = 52; iHoverSY = 151; break; /*** facing right ***/
		case 4: iHoverSX = 75; iHoverSY = 151; break; /*** facing left ***/
		/*** P3 ***/
		case 5: iHoverSX = 52; iHoverSY = 252; break; /*** facing right ***/
		case 6: iHoverSX = 75; iHoverSY = 252; break; /*** facing left ***/
		/*** P4 ***/
		case 7: iHoverSX = 52; iHoverSY = 353; break; /*** facing right ***/
		case 8: iHoverSX = 75; iHoverSY = 353; break; /*** facing left ***/
		/*** P5 ***/
		case 9: iHoverSX = 372; iHoverSY = 50; break; /*** facing right ***/
		case 10: iHoverSX = 395; iHoverSY = 50; break; /*** facing left ***/
		/*** P6 ***/
		case 11: iHoverSX = 372; iHoverSY = 151; break; /*** facing right ***/
		case 12: iHoverSX = 395; iHoverSY = 151; break; /*** facing left ***/
		/*** P7 ***/
		case 13: iHoverSX = 372; iHoverSY = 252; break; /*** facing right ***/
		case 14: iHoverSX = 395; iHoverSY = 252; break; /*** facing left ***/
		/*** P8 ***/
		case 15: iHoverSX = 372; iHoverSY = 353; break; /*** facing right ***/
		case 16: iHoverSX = 395; iHoverSY = 353; break; /*** facing left ***/
		/***/
		default:
			printf ("[ WARN ] Invalid iKidHover: %i\n", iKidHover);
			iKidHover = 1; iHoverSX = 52; iHoverSY = 50; break; /*** Fallback. ***/
	}
	ShowImageBasic (imgkidb, iHoverSX - 2, iHoverSY - 2, "imgkidb",
		screen, iScale, 1);

	/*** room ***/
	CenterNumber (screen, arKidRoom[1], 78, 94, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[2], 78, 195, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[3], 78, 296, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[4], 78, 397, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[5], 398, 94, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[6], 398, 195, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[7], 398, 296, color_g8, color_bl, 0);
	CenterNumber (screen, arKidRoom[8], 398, 397, color_g8, color_bl, 0);

	/*** pos ***/
	for (iLoopPlayer = 1; iLoopPlayer <= 8; iLoopPlayer++)
	{
		switch (arKidPos[iLoopPlayer])
		{
			case 1: iPosKX = 1; iPosKY = 1; break;
			case 2: iPosKX = 7; iPosKY = 1; break;
			case 3: iPosKX = 13; iPosKY = 1; break;
			case 4: iPosKX = 19; iPosKY = 1; break;
			case 5: iPosKX = 25; iPosKY = 1; break;
			case 6: iPosKX = 31; iPosKY = 1; break;
			case 7: iPosKX = 37; iPosKY = 1; break;
			case 8: iPosKX = 43; iPosKY = 1; break;
			case 9: iPosKX = 49; iPosKY = 1; break;
			case 10: iPosKX = 55; iPosKY = 1; break;
			case 11: iPosKX = 1; iPosKY = 15; break;
			case 12: iPosKX = 7; iPosKY = 15; break;
			case 13: iPosKX = 13; iPosKY = 15; break;
			case 14: iPosKX = 19; iPosKY = 15; break;
			case 15: iPosKX = 25; iPosKY = 15; break;
			case 16: iPosKX = 31; iPosKY = 15; break;
			case 17: iPosKX = 37; iPosKY = 15; break;
			case 18: iPosKX = 43; iPosKY = 15; break;
			case 19: iPosKX = 49; iPosKY = 15; break;
			case 20: iPosKX = 55; iPosKY = 15; break;
			case 21: iPosKX = 1; iPosKY = 29; break;
			case 22: iPosKX = 7; iPosKY = 29; break;
			case 23: iPosKX = 13; iPosKY = 29; break;
			case 24: iPosKX = 19; iPosKY = 29; break;
			case 25: iPosKX = 25; iPosKY = 29; break;
			case 26: iPosKX = 31; iPosKY = 29; break;
			case 27: iPosKX = 37; iPosKY = 29; break;
			case 28: iPosKX = 43; iPosKY = 29; break;
			case 29: iPosKX = 49; iPosKY = 29; break;
			case 30: iPosKX = 55; iPosKY = 29; break;
			default:
				printf ("[ WARN ] Strange pos: %i\n", arKidPos[iLoopPlayer]);
				iPosKX = 1; iPosKY = 1; break; /*** Fallback. ***/
		}
		switch (iLoopPlayer)
		{
			case 1: iPosKX+=102; iPosKY+=48; break;
			case 2: iPosKX+=102; iPosKY+=149; break;
			case 3: iPosKX+=102; iPosKY+=250; break;
			case 4: iPosKX+=102; iPosKY+=351; break;
			case 5: iPosKX+=422; iPosKY+=48; break;
			case 6: iPosKX+=422; iPosKY+=149; break;
			case 7: iPosKX+=422; iPosKY+=250; break;
			case 8: iPosKX+=422; iPosKY+=351; break;
		}
		ShowImageBasic (imgkidp, iPosKX, iPosKY, "imgkidp", screen, iScale, 1);
	}

	/*** color ***/
	CenterNumber (screen, arKidClr[1], 78, 117, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[1] & 0x3F)], 15, 69,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[2], 78, 218, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[2] & 0x3F)], 15, 170,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[3], 78, 319, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[3] & 0x3F)], 15, 271,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[4], 78, 420, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[4] & 0x3F)], 15, 372,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[5], 398, 117, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[5] & 0x3F)], 335, 69,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[6], 398, 218, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[6] & 0x3F)], 335, 170,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[7], 398, 319, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[7] & 0x3F)], 335, 271,
		"six_bit_rgb[...]", screen, iScale, 1);
	CenterNumber (screen, arKidClr[8], 398, 420, color_wh, color_bl, 0);
	ShowImageBasic (six_bit_rgb[(arKidClr[8] & 0x3F)], 335, 372,
		"six_bit_rgb[...]", screen, iScale, 1);

	/*** unused 1 ***/
	CenterNumber (screen, arKidU1[1], 237, 48, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[2], 237, 149, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[3], 237, 250, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[4], 237, 351, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[5], 557, 48, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[6], 557, 149, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[7], 557, 250, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU1[8], 557, 351, color_g8, color_bl, 0);

	/*** unused 2 ***/
	CenterNumber (screen, arKidU2[1], 237, 71, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[2], 237, 172, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[3], 237, 273, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[4], 237, 374, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[5], 557, 71, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[6], 557, 172, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[7], 557, 273, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU2[8], 557, 374, color_g8, color_bl, 0);

	/*** unused 3 ***/
	CenterNumber (screen, arKidU3[1], 237, 94, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[2], 237, 195, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[3], 237, 296, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[4], 237, 397, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[5], 557, 94, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[6], 557, 195, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[7], 557, 296, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU3[8], 557, 397, color_g8, color_bl, 0);

	/*** unused 4 ***/
	CenterNumber (screen, arKidU4[1], 237, 117, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[2], 237, 218, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[3], 237, 319, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[4], 237, 420, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[5], 557, 117, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[6], 557, 218, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[7], 557, 319, color_g8, color_bl, 0);
	CenterNumber (screen, arKidU4[8], 557, 420, color_g8, color_bl, 0);

	/*** faded ***/
	if (iNrPlayers == 1)
		{ ShowImageBasic (imgkidfp1, 9, 43, "imgkidfp1", screen, iScale, 1); }
	if (iNrPlayers < 2)
		{ ShowImageBasic (imgkidf, 9, 144, "imgkidf", screen, iScale, 1); }
	if (iNrPlayers < 3)
		{ ShowImageBasic (imgkidf, 9, 245, "imgkidf", screen, iScale, 1); }
	if (iNrPlayers < 4)
		{ ShowImageBasic (imgkidf, 9, 346, "imgkidf", screen, iScale, 1); }
	if (iNrPlayers < 5)
		{ ShowImageBasic (imgkidf, 329, 43, "imgkidf", screen, iScale, 1); }
	if (iNrPlayers < 6)
		{ ShowImageBasic (imgkidf, 329, 144, "imgkidf", screen, iScale, 1); }
	if (iNrPlayers < 7)
		{ ShowImageBasic (imgkidf, 329, 245, "imgkidf", screen, iScale, 1); }
	if (iNrPlayers < 8)
		{ ShowImageBasic (imgkidf, 329, 346, "imgkidf", screen, iScale, 1); }

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
void GetHorVer (int iLocation, int *iHor, int *iVer)
/*****************************************************************************/
{
	switch (iLocation)
	{
		case -1: *iHor = iHor0; *iVer = iVer1; break;
		case -2: *iHor = iHor0; *iVer = iVer2; break;
		case -3: *iHor = iHor0; *iVer = iVer3; break;
		case -4: *iHor = iHor0; *iVer = iVer4; break;
		case -5: *iHor = iHor1; *iVer = iVer4; break;
		case -6: *iHor = iHor2; *iVer = iVer4; break;
		case -7: *iHor = iHor3; *iVer = iVer4; break;
		case -8: *iHor = iHor4; *iVer = iVer4; break;
		case -9: *iHor = iHor5; *iVer = iVer4; break;
		case -10: *iHor = iHor6; *iVer = iVer4; break;
		case -11: *iHor = iHor7; *iVer = iVer4; break;
		case -12: *iHor = iHor8; *iVer = iVer4; break;
		case -13: *iHor = iHor9; *iVer = iVer4; break;
		case -14: *iHor = iHor10; *iVer = iVer4; break;
		case 1: *iHor = iHor1; *iVer = iVer1; break;
		case 2: *iHor = iHor2; *iVer = iVer1; break;
		case 3: *iHor = iHor3; *iVer = iVer1; break;
		case 4: *iHor = iHor4; *iVer = iVer1; break;
		case 5: *iHor = iHor5; *iVer = iVer1; break;
		case 6: *iHor = iHor6; *iVer = iVer1; break;
		case 7: *iHor = iHor7; *iVer = iVer1; break;
		case 8: *iHor = iHor8; *iVer = iVer1; break;
		case 9: *iHor = iHor9; *iVer = iVer1; break;
		case 10: *iHor = iHor10; *iVer = iVer1; break;
		case 11: *iHor = iHor1; *iVer = iVer2; break;
		case 12: *iHor = iHor2; *iVer = iVer2; break;
		case 13: *iHor = iHor3; *iVer = iVer2; break;
		case 14: *iHor = iHor4; *iVer = iVer2; break;
		case 15: *iHor = iHor5; *iVer = iVer2; break;
		case 16: *iHor = iHor6; *iVer = iVer2; break;
		case 17: *iHor = iHor7; *iVer = iVer2; break;
		case 18: *iHor = iHor8; *iVer = iVer2; break;
		case 19: *iHor = iHor9; *iVer = iVer2; break;
		case 20: *iHor = iHor10; *iVer = iVer2; break;
		case 21: *iHor = iHor1; *iVer = iVer3; break;
		case 22: *iHor = iHor2; *iVer = iVer3; break;
		case 23: *iHor = iHor3; *iVer = iVer3; break;
		case 24: *iHor = iHor4; *iVer = iVer3; break;
		case 25: *iHor = iHor5; *iVer = iVer3; break;
		case 26: *iHor = iHor6; *iVer = iVer3; break;
		case 27: *iHor = iHor7; *iVer = iVer3; break;
		case 28: *iHor = iHor8; *iVer = iVer3; break;
		case 29: *iHor = iHor9; *iVer = iVer3; break;
		case 30: *iHor = iHor10; *iVer = iVer3; break;
	}
}
/*****************************************************************************/
int FixDir (int iDir)
/*****************************************************************************/
{
	/* In some levels of PoP1 for DOS, the prince doesn't turn around
	 * on start, because he does something else (1 = fall, 13 = run).
	 */

	if ((iEditPoP == 1) && (((int)luLevelNr == 1) || ((int)luLevelNr == 13)))
	{
		if (iDir == 0) { return (255); } else { return (0); }
	} else { return (iDir); }
}
/*****************************************************************************/
void RemoveSpaces (char *sString, int iToUpper)
/*****************************************************************************/
{
	int iPos;

	/*** Used for looping ***/
	int iLoopChar;

	iPos = 0;
	for (iLoopChar = 0; iLoopChar < (int)strlen (sString); iLoopChar++)
	{
		if (sString[iLoopChar] != ' ')
		{
			if (iToUpper == 0)
				{ sString[iPos] = sString[iLoopChar]; }
					else { sString[iPos] = toupper (sString[iLoopChar]); }
			iPos++;
		}
	}
	sString[iPos] = '\0';
}
/*****************************************************************************/
void HexEditorAction (char *sAction, int iFileSize, int iFdEXE)
/*****************************************************************************/
{
	int iEOF;
	int iHexOffsetCurrent;
	int iCharsFound;
	int iRead;
	char sRead[1 + 2];
	char sSearchH[MAX_TEXT + 2], sSearchD[MAX_TEXT + 2];
	int iPos;
	char sS[10 + 2];
	int iS;
	char sToWrite[MAX_TOWRITE + 2];

	/*** Used for looping. ***/
	int iLoopHex;
	int iLoopByte;

	if (strcmp (sAction, "jump") == 0)
	{
		if ((arTextH[1][0] == '0') &&
			((arTextH[1][1] == 'x') || (arTextH[1][1] == 'X')))
		{
			iHexOffset = strtoul (arTextH[1], NULL, 16);
		} else {
			iHexOffset = atoi (arTextH[1]);
		}
		if (iHexOffset < 0)
			{ iHexOffset = 0; }
		if (iHexOffset > (iFileSize - 64))
			{ iHexOffset = (iFileSize - 64); }
		LSeek (iFdEXE, iHexOffset);
		ReadFromFile (iFdEXE, "", 64, sHexBytes);
		cHexInput = ' ';
		/*** stop input ***/
		iTextHover = 0;
		SDL_StopTextInput();
		SDL_SetCursor (curArrow);
		/***/
		iHexCursor = 0;
		/***/
		PlaySound ("wav/extras.wav");
	}

	if (strcmp (sAction, "up") == 0)
	{
		if (iTextHover == 0)
		{
			if (iHexCursor > 15)
			{
				iHexCursor-=16;
			} else {
				iHexOffset-=16;
				if (iHexOffset < 0)
					{ iHexOffset = 0; }
				LSeek (iFdEXE, iHexOffset);
				ReadFromFile (iFdEXE, "", 64, sHexBytes);
			}
			cHexInput = ' ';
		}
	}

	if (strcmp (sAction, "down") == 0)
	{
		if (iTextHover == 0)
		{
			if (iHexCursor < 48)
			{
				iHexCursor+=16;
			} else {
				iHexOffset+=16;
				if (iHexOffset > (iFileSize - 64))
					{ iHexOffset = (iFileSize - 64); }
				LSeek (iFdEXE, iHexOffset);
				ReadFromFile (iFdEXE, "", 64, sHexBytes);
			}
			cHexInput = ' ';
		}
	}

	if (strcmp (sAction, "next") == 0)
	{
		/*** sSearchH, sSearchD ***/
		snprintf (sSearchH, MAX_TEXT, "%s", arTextH[2]);
		RemoveSpaces (sSearchH, 0);
		if (strlen (sSearchH) == 0) { return; }
		iPos = 0;
		for (iLoopHex = 0; iLoopHex < (int)strlen (sSearchH); iLoopHex+=2)
		{
			snprintf (sS, 10, "%c%c", sSearchH[iLoopHex], sSearchH[iLoopHex + 1]);
			iS = (int)strtol (sS, NULL, 16);
			sSearchD[iPos] = iS;
			iPos++;
		}
		sSearchD[iPos] = '\0';

		/*** iHexOffset ***/
		iHexOffsetCurrent = iHexOffset;
		/*** We may be AT a match, and we want the NEXT. ***/
		iHexOffset = iHexOffset + iHexCursor + 1;
		LSeek (iFdEXE, iHexOffset);
		iEOF = 0;
		iCharsFound = 0;
		do {
			iRead = read (iFdEXE, sRead, 1);
			iHexOffset++;
			switch (iRead)
			{
				case -1:
					printf ("[FAILED] Could not read (3): %s!\n", strerror (errno));
					exit (EXIT_ERROR);
					break;
				case 0: iEOF = 1; break;
				default:
					if (sSearchD[iCharsFound] == sRead[0])
					{
						iCharsFound++;
					} else {
						/*** Do not miss a hit that started INSIDE the FAILED hit. ***/
						iHexOffset-=iCharsFound;
						LSeek (iFdEXE, iHexOffset);
						iCharsFound = 0;
					}
					break;
			}
		/* In C, 0 is the same as '\0'. One char in sSearchD may be 0. Therefore,
		 * instead of "(int)strlen (sSearchD)", iPos is used.
		 */
		} while ((iEOF == 0) && (iCharsFound < iPos));
		if (iEOF == 1)
		{
			iHexOffset = iHexOffsetCurrent;
		} else {
			iHexOffset-=iPos;
			iHitOffset = iHexOffset;
			iHitNrChars = iPos;
			/***/
			if (iHexOffset > (iFileSize - 64))
				{ iHexOffset = (iFileSize - 64); }
		}

		LSeek (iFdEXE, iHexOffset);
		ReadFromFile (iFdEXE, "", 64, sHexBytes);
		cHexInput = ' ';
		/*** stop input ***/
		iTextHover = 0;
		SDL_StopTextInput();
		SDL_SetCursor (curArrow);
		/***/
		iHexCursor = 0;
		/***/
		PlaySound ("wav/extras.wav");
	}

	if (strcmp (sAction, "save") == 0)
	{
		cHexInput = ' ';
		/***/
		LSeek (iFdEXE, iHexOffset);
		for (iLoopByte = 0; iLoopByte < 64; iLoopByte++)
		{
			snprintf (sToWrite, MAX_TOWRITE, "%c", sHexBytes[iLoopByte]);
			write (iFdEXE, sToWrite, 1);
		}
		/***/
		PlaySound ("wav/save.wav");
		/***/
		saved = SDL_GetTicks();
	}
}
/*****************************************************************************/
void HexEditor (void)
/*****************************************************************************/
{
	SDL_Event event;
	int iHexEditor;
	struct stat stStatus;
	int iFileSize;
	int iFdEXE;
	char cAdd;
	char sTempLine[MAX_DATA + 2];

	/*** Used for looping. ***/
	int iLoopX, iLoopY;

	iHexEditor = 1;

	stat (sHexPathFile, &stStatus);
	iFileSize = (int)stStatus.st_size;
	/***/
	iFdEXE = open (sHexPathFile, O_RDWR|O_BINARY);
	if (iFdEXE == -1)
	{
		printf ("[FAILED] Error opening %s: %s!\n", sHexPathFile,
			strerror (errno));
		exit (EXIT_ERROR);
	}
	/***/
	LSeek (iFdEXE, iHexOffset);
	ReadFromFile (iFdEXE, "", 64, sHexBytes);
	cHexInput = ' ';

	iTextHover = 0;

	PlaySound ("wav/popup.wav");
	ShowHexEditor();
	while (iHexEditor == 1)
	{
		if (iNoAnim == 0)
		{
			/*** We use the global REFRESH. No need for newticks/oldticks. ***/
			iStatusBarFrame++;
			if (iStatusBarFrame == 19) { iStatusBarFrame = 1; }
			ShowHexEditor();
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
						case SDL_CONTROLLER_BUTTON_B:
							iHexEditor = 0; break;
					}
					break;
				case SDL_KEYDOWN:
					switch (event.key.keysym.sym)
					{
						case SDLK_ESCAPE:
							if (iTextHover == 0)
							{
								iHexEditor = 0;
							} else {
								/*** stop input ***/
								iTextHover = 0;
								SDL_StopTextInput();
								SDL_SetCursor (curArrow);
							}
							break;
						case SDLK_LEFT:
							if (iTextHover == 0)
							{
								switch (iHexCursor)
								{
									case 0: case 16: case 32: case 48: break;
									default: iHexCursor--; break;
								}
								cHexInput = ' ';
							}
							break;
						case SDLK_RIGHT:
							if (iTextHover == 0)
							{
								switch (iHexCursor)
								{
									case 15: case 31: case 47: case 63: break;
									default: iHexCursor++; break;
								}
								cHexInput = ' ';
							}
							break;
						case SDLK_UP:
							HexEditorAction ("up", iFileSize, iFdEXE);
							break;
						case SDLK_DOWN:
							HexEditorAction ("down", iFileSize, iFdEXE);
							break;
						case SDLK_HOME:
							if (iTextHover == 0)
							{
								iHexOffset = 0;
								LSeek (iFdEXE, iHexOffset);
								ReadFromFile (iFdEXE, "", 64, sHexBytes);
								iHexCursor = 0;
								cHexInput = ' ';
							}
							break;
						case SDLK_END:
							if (iTextHover == 0)
							{
								iHexOffset = (iFileSize - 64);
								LSeek (iFdEXE, iHexOffset);
								ReadFromFile (iFdEXE, "", 64, sHexBytes);
								iHexCursor = 63;
								cHexInput = ' ';
							}
							break;
						case SDLK_0: case SDLK_KP_0: HexEditorKey ('0'); break;
						case SDLK_1: case SDLK_KP_1: HexEditorKey ('1'); break;
						case SDLK_2: case SDLK_KP_2: HexEditorKey ('2'); break;
						case SDLK_3: case SDLK_KP_3: HexEditorKey ('3'); break;
						case SDLK_4: case SDLK_KP_4: HexEditorKey ('4'); break;
						case SDLK_5: case SDLK_KP_5: HexEditorKey ('5'); break;
						case SDLK_6: case SDLK_KP_6: HexEditorKey ('6'); break;
						case SDLK_7: case SDLK_KP_7: HexEditorKey ('7'); break;
						case SDLK_8: case SDLK_KP_8: HexEditorKey ('8'); break;
						case SDLK_9: case SDLK_KP_9: HexEditorKey ('9'); break;
						case SDLK_a: HexEditorKey ('a'); break;
						case SDLK_b: HexEditorKey ('b'); break;
						case SDLK_c:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								iHexEditor = 0;
							} else {
								HexEditorKey ('c');
							}
							break;
						case SDLK_d: HexEditorKey ('d'); break;
						case SDLK_e: HexEditorKey ('e'); break;
						case SDLK_f:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								/*** start input ***/
								iTextHover = 2; /*** Search hex: ***/
								SDL_StartTextInput();
							} else {
								HexEditorKey ('f');
							}
							break;
						case SDLK_j:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								/*** start input ***/
								iTextHover = 1; /*** Go to offset: ***/
								SDL_StartTextInput();
							}
							break;
						case SDLK_s:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								HexEditorAction ("save", iFileSize, iFdEXE);
							}
							break;
						case SDLK_BACKSPACE:
							if ((iTextHover != 0) &&
								(strlen (arTextH[iTextHover]) > 0))
							{
								arTextH[iTextHover][strlen (arTextH[iTextHover]) - 1] = '\0';
								PlaySound ("wav/hum_adj.wav");
							}
							if ((iTextHover == 0) &&
								(cHexInput != ' '))
							{
								cHexInput = ' ';
							}
							break;
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
							if (iTextHover == 1)
							{
								HexEditorAction ("jump", iFileSize, iFdEXE);
							}
							if (iTextHover == 2)
							{
								HexEditorAction ("next", iFileSize, iFdEXE);
							}
							break;
						case SDLK_v:
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								if ((iTextHover == 1) && (strlen (arTextH[1]) < MAX_TEXT_JUMP))
								{
									snprintf (sTempLine, MAX_DATA, "%s", arTextH[1]);
									snprintf (arTextH[1], MAX_TEXT_JUMP + 1,
										"%s%s", sTempLine, SDL_GetClipboardText());
								}
								if ((iTextHover == 2) && (strlen (arTextH[2]) < MAX_TEXT_FIND))
								{
									snprintf (sTempLine, MAX_DATA, "%s", arTextH[2]);
									snprintf (arTextH[2], MAX_TEXT_FIND + 1,
										"%s%s", sTempLine, SDL_GetClipboardText());
								}
							}
							break;
						default: break;
					}
					ShowHexEditor();
					break;
				case SDL_MOUSEMOTION:
					iXPos = event.motion.x;
					iYPos = event.motion.y;

					/*** Go to offset: & Search hex: ***/
					if (((InArea (281, 267, 281 + 181, 267 + 18) == 1) &&
						(iTextHover == 1)) ||
						((InArea (281, 318, 281 + 375, 318 + 18) == 1) &&
						(iTextHover == 2)))
					{
						SDL_SetCursor (curText);
					} else {
						SDL_SetCursor (curArrow);
					}

					UpdateStatusBar_F12_All();
					break;
				case SDL_MOUSEBUTTONDOWN:
					if (event.button.button == 1)
					{
						if (InArea (590, 405, 674, 436) == 1) /*** Close ***/
						{
							if (iCloseHexEditorOn != 1) { iCloseHexEditorOn = 1; }
							ShowHexEditor();
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseHexEditorOn = 0;
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** The 64 bytes block. ***/
						if (InArea (153, 165, 153 + 385, 165 + 77) == 1)
						{
							/*** stop input ***/
							iTextHover = 0;
							SDL_StopTextInput();
							SDL_SetCursor (curArrow); /*** Already arrow. Consistency. ***/

							/*** The individual rectangles. ***/
							for (iLoopX = 1; iLoopX <= 16; iLoopX++)
							{
								for (iLoopY = 1; iLoopY <= 4; iLoopY++)
								{
									if (InArea (130 + (iLoopX * 24), 147 + (iLoopY * 19),
										130 + (iLoopX * 24) + 23, 147 + (iLoopY * 19) + 18) == 1)
									{
										iHexCursor = ((iLoopY - 1) * 16) + (iLoopX - 1);
										cHexInput = ' ';
									}
								}
							}

							UpdateStatusBar_F12_All();
						}

						/*** Go to offset: ***/
						if (InArea (281, 267, 281 + 181, 267 + 18) == 1)
						{
							/*** start input ***/
							iTextHover = 1;
							SDL_StartTextInput();
							SDL_SetCursor (curText);
						}

						/*** Search hex: ***/
						if (InArea (281, 318, 281 + 375, 318 + 18) == 1)
						{
							/*** start input ***/
							iTextHover = 2;
							SDL_StartTextInput();
							SDL_SetCursor (curText);
						}

						/*** Close ***/
						if (InArea (590, 405, 674, 436) == 1)
							{ iHexEditor = 0; }

						/*** Jump ***/
						if (InArea (474, 260, 474 + 63, 260 + 25) == 1)
						{
							HexEditorAction ("jump", iFileSize, iFdEXE);
						}

						/*** Find next ***/
						if (InArea (491, 346, 491 + 99, 346 + 25) == 1)
						{
							HexEditorAction ("next", iFileSize, iFdEXE);
						}

						/*** Save ***/
						if (InArea (594, 191, 594 + 61, 191 + 25) == 1)
						{
							HexEditorAction ("save", iFileSize, iFdEXE);
						}
					}
					ShowHexEditor(); break;
				case SDL_MOUSEWHEEL:
					if (event.wheel.y > 0) /*** scroll wheel up ***/
					{
						/*** The 64 bytes block. ***/
						if (InArea (153, 165, 153 + 385, 165 + 77) == 1)
						{
							if (iTextHover == 0)
							{
								HexEditorAction ("up", iFileSize, iFdEXE);
							} else {
								/*** stop input ***/
								iTextHover = 0;
								SDL_StopTextInput();
								SDL_SetCursor (curArrow);
							}
						}
					}
					if (event.wheel.y < 0) /*** scroll wheel down ***/
					{
						/*** The 64 bytes block. ***/
						if (InArea (153, 165, 153 + 385, 165 + 77) == 1)
						{
							if (iTextHover == 0)
							{
								HexEditorAction ("down", iFileSize, iFdEXE);
							} else {
								/*** stop input ***/
								iTextHover = 0;
								SDL_StopTextInput();
								SDL_SetCursor (curArrow);
							}
						}
					}
					ShowHexEditor();
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowHexEditor(); break;
						case SDL_WINDOWEVENT_CLOSE:
							Quit(); break;
						case SDL_WINDOWEVENT_FOCUS_GAINED:
							iActiveWindowID = iWindowID; break;
					}
					break;
				case SDL_QUIT:
					Quit(); break;
				case SDL_TEXTINPUT:
					if (((iTextHover == 1) && (strlen (arTextH[1]) < MAX_TEXT_JUMP)) ||
						((iTextHover == 2) && (strlen (arTextH[2]) < MAX_TEXT_FIND)))
					{
						cAdd = event.text.text[0];
						if (((cAdd >= 'a') && (cAdd <= 'f')) ||
							((cAdd >= 'A') && (cAdd <= 'F')) ||
							((cAdd >= '0') && (cAdd <= '9')) ||
							(cAdd == ' ') || (cAdd == 'x'))
						{
							snprintf (sTempLine, MAX_DATA, "%s", arTextH[iTextHover]);
							snprintf (arTextH[iTextHover], MAX_DATA,
								"%s%c", sTempLine, cAdd);
							PlaySound ("wav/hum_adj.wav");
						}
					}
					ShowHexEditor();
					break;
			}
		}
		PreventCPUEating();
		UpdateStatusBar_F12_All(); /*** For "Saved.", partic. its removal. ***/
	}

	close (iFdEXE);

	PlaySound ("wav/popup_close.wav");
	SDL_SetCursor (curArrow);
	SDL_StopTextInput();
	ShowScreen (iScreen, ascreen);
}
/*****************************************************************************/
void ShowHexEditor (void)
/*****************************************************************************/
{
	/*** Before calling this function, make sure to set sHexPathFile. ***/

	int iByteX, iByteY;
	char arText[9 + 2][MAX_TEXT + 2];

	/*** Used for looping. ***/
	int iLoopByte;

	ShowImageBasic (imghexeditor, 0, 0, "imghexeditor", ascreen, iScale, 1);

	/*** status bar ***/
	if (strcmp (sStatus, "") != 0)
	{
		/*** bulb ***/
		ShowImage (-9, (int[]){25, 0, 0, 0}, ascreen, 209, 0, 0, 20, 20);
		/*** text ***/
		DisplayTextLine (50, 415, sStatus, font2, color_bl, color_f4, 0);
	}

	/*** Close button. ***/
	switch (iCloseHexEditorOn)
	{
		case 0: /*** Close up ***/
			ShowImageBasic (imgclosea[1], 590, 405, "imgclosea[1]",
				ascreen, iScale, 1); break;
		case 1: /*** Close down ***/
			ShowImageBasic (imgclosea[2], 590, 405, "imgclosea[2]",
				ascreen, iScale, 1); break;
	}

	/*** type text ***/
	snprintf (arText[0], MAX_TEXT, "Executable type is: %s (%i)",
		sEXEType, iEXEType);
	DisplayText (33, 32, FONT_SIZE_15, arText, 1, font1);

	/*** file text ***/
	snprintf (arText[0], MAX_TEXT, "This basic hex editor modifies: %s",
		sHexPathFile);
	DisplayText (34, 91, FONT_SIZE_15, arText, 1, font1);

	/*** Byte values. ***/
	for (iLoopByte = 0; iLoopByte < 64; iLoopByte++)
	{
		iByteX = 158 + ((iLoopByte % 16) * 24);
		iByteY = 168 + ((int)(iLoopByte / 16) * 19);
		if ((iLoopByte == iHexCursor) && (cHexInput != ' '))
		{
			snprintf (arText[0], MAX_TEXT, "%c", cHexInput);
		} else {
			snprintf (arText[0], MAX_TEXT, "%02X", sHexBytes[iLoopByte]);
		}
		DisplayText (iByteX, iByteY, 14, arText, 1, font5);

		/*** Found bytes (hit). ***/
		if (iHitNrChars > 0)
		{
			if ((iHexOffset + iLoopByte >= iHitOffset) &&
				(iHexOffset + iLoopByte <= (iHitOffset + iHitNrChars - 1)))
			{
				ShowImageBasic (imgshb, iByteX - 5, iByteY - 3, "imgshb",
					ascreen, iScale, 1);
			}
		}

		/*** Active byte. ***/
		if ((iTextHover == 0) && (iLoopByte == iHexCursor))
		{
			ShowImageBasic (imgshg, iByteX - 5, iByteY - 3, "imgshg",
				ascreen, iScale, 1);
		}
	}

	/*** Offsets. ***/
	snprintf (arText[0], MAX_TEXT, "0x%02X", iHexOffset);
	DisplayText (64, 166, FONT_SIZE_15, arText, 1, font1);
	snprintf (arText[0], MAX_TEXT, "0x%02X", iHexOffset + 16);
	DisplayText (64, 185, FONT_SIZE_15, arText, 1, font1);
	snprintf (arText[0], MAX_TEXT, "0x%02X", iHexOffset + 32);
	DisplayText (64, 204, FONT_SIZE_15, arText, 1, font1);
	snprintf (arText[0], MAX_TEXT, "0x%02X", iHexOffset + 48);
	DisplayText (64, 223, FONT_SIZE_15, arText, 1, font1);

	/*** Cursor offset. ***/
	snprintf (arText[0], MAX_TEXT, "Cursor offset: 0x%02X (%i)",
		iHexOffset + iHexCursor, iHexOffset + iHexCursor);
	DisplayText (152, 134, FONT_SIZE_15, arText, 1, font1);

	/*** Go to offset: ***/
	if (iTextHover == 1)
	{
		ShowImageBasic (imgshj, 281, 267, "imgshj", ascreen, iScale, 1);
	}
	snprintf (arText[0], MAX_TEXT, "%s", arTextH[1]);
	DisplayText (285, 269, 14, arText, 1, font5);

	/*** Search hex: ***/
	if (iTextHover == 2)
	{
		ShowImageBasic (imgshf, 281, 318, "imgshf", ascreen, iScale, 1);
	}
	snprintf (arText[0], MAX_TEXT, "%s", arTextH[2]);
	DisplayText (285, 320, 14, arText, 1, font5);

	/*** refresh screen ***/
	SDL_RenderPresent (ascreen);
}
/*****************************************************************************/
void HexEditorKey (char cAdd)
/*****************************************************************************/
{
	char sString[MAX_DATA + 2];
	unsigned long luAdd;

	if (iTextHover == 0)
	{
		if (cHexInput == ' ')
		{
			cHexInput = toupper (cAdd);
		} else {
			snprintf (sString, MAX_DATA, "%c%c", cHexInput, toupper (cAdd));
			luAdd = strtoul (sString, NULL, 16);
			sHexBytes[iHexCursor] = luAdd;
			/***/
			if (iHexCursor < 63) { iHexCursor++; }
			cHexInput = ' ';
		}
		PlaySound ("wav/hum_adj.wav");
	}
}
/*****************************************************************************/
int GetMapSelTileXY (int iAxis)
/*****************************************************************************/
{
	int iX, iY;

	iX = 0; iY = 0; /*** Fallback. ***/
	if ((iMapSelTile >= 1) && (iMapSelTile <= 13))
	{
		iX = 16 + ((iMapSelTile - 0) * 17);
		iY = 484 + (1 * 32);
	}
	if ((iMapSelTile >= 14) && (iMapSelTile <= 26))
	{
		iX = 16 + ((iMapSelTile - 13) * 17);
		iY = 484 + (2 * 32);
	}
	if ((iMapSelTile >= 27) && (iMapSelTile <= 39))
	{
		iX = 16 + ((iMapSelTile - 26) * 17);
		iY = 484 + (3 * 32);
	}
	if ((iMapSelTile >= 40) && (iMapSelTile <= 52))
	{
		iX = 16 + ((iMapSelTile - 39) * 17);
		iY = 484 + (4 * 32);
	}
	if ((iMapSelTile >= 53) && (iMapSelTile <= 65))
	{
		iX = 16 + ((iMapSelTile - 52) * 17);
		iY = 484 + (5 * 32);
	}
	if ((iMapSelTile >= 66) && (iMapSelTile <= 72))
	{
		iX = 16 + ((iMapSelTile - 65) * 17);
		iY = 484 + (6 * 32);
	}

	if (iAxis == 1) { return (iX); } else { return (iY); }
}
/*****************************************************************************/
void SetMapSelTile (void)
/*****************************************************************************/
{
	int iTileOld, iTile;

	iTileOld = iMapSelTile;
	for (iTile = 1; iTile <= 13; iTile++)
	{
		if (InAreaMap (18 + ((iTile - 0) * 17), 486 + (1 * 32),
			18 + ((iTile - 0) * 17) + 15, 486 + (1 * 32) + 30) == 1)
			{ iMapSelTile = iTile; }
	}
	for (iTile = 14; iTile <= 26; iTile++)
	{
		if (InAreaMap (18 + ((iTile - 13) * 17), 486 + (2 * 32),
			18 + ((iTile - 13) * 17) + 15, 486 + (2 * 32) + 30) == 1)
			{ iMapSelTile = iTile; }
	}
	for (iTile = 27; iTile <= 39; iTile++)
	{
		if (InAreaMap (18 + ((iTile - 26) * 17), 486 + (3 * 32),
			18 + ((iTile - 26) * 17) + 15, 486 + (3 * 32) + 30) == 1)
			{ iMapSelTile = iTile; }
	}
	for (iTile = 40; iTile <= 52; iTile++)
	{
		if (InAreaMap (18 + ((iTile - 39) * 17), 486 + (4 * 32),
			18 + ((iTile - 39) * 17) + 15, 486 + (4 * 32) + 30) == 1)
			{ iMapSelTile = iTile; }
	}
	for (iTile = 53; iTile <= 65; iTile++)
	{
		if (InAreaMap (18 + ((iTile - 52) * 17), 486 + (5 * 32),
			18 + ((iTile - 52) * 17) + 15, 486 + (5 * 32) + 30) == 1)
			{ iMapSelTile = iTile; }
	}
	for (iTile = 66; iTile <= 72; iTile++)
	{
		if (InAreaMap (18 + ((iTile - 65) * 17), 486 + (6 * 32),
			18 + ((iTile - 65) * 17) + 15, 486 + (6 * 32) + 30) == 1)
			{ iMapSelTile = iTile; }
	}
	if (iMapSelTile != iTileOld) { PlaySound ("wav/hum_adj.wav"); }
}
/*****************************************************************************/
