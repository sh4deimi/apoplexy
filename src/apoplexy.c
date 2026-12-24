/* SPDX-License-Identifier: GPL-3.0-or-later */
/* apoplexy v3.18 (May 2023)
 * Copyright (C) 2008-2023 The apoplexy Team (see credits.txt)
 *
 * This program is free software: you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the Free
 * Software Foundation, either version 3 of the License, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along with
 * this program. If not, see [ www.gnu.org/licenses/ ].
 *
 * To properly read this code, set your program's tab stop to: 2.
 */

/*========== Includes ==========*/
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
#include <time.h>
#include <errno.h>
#include <dirent.h>
#include <stdint.h>
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
#include <windows.h>
#undef PlaySound
#endif

#include <curl/curl.h>
#include <zip.h>

#include <SDL.h>
#include <SDL_audio.h>
#include <SDL_thread.h>
#include <SDL_ttf.h>
#include <SDL_image.h>
#include "rendering/cache.h"
/*========== Includes ==========*/

/*========== Defines ==========*/
#define EXIT_NORMAL 0
#define EXIT_ERROR 1
#define MAX_DATA 720
#define MAX_TEXT 100
#define ROOMS 32 /*** PoP1 only uses 24. ***/
#define USER_DATA 2000
#define WINDOW_WIDTH 642 + 50
#define WINDOW_HEIGHT 380 + 75
#define EDITOR_NAME "apoplexy"
#define EDITOR_VERSION "v3.18 (May 2023)" /*** Modify? Also _MINOR! ***/
#define EDITOR_VERSION_MAJOR 3
#define EDITOR_VERSION_MINOR 18
#define EDITOR_VERSION_PATCH 0
#define COPYRIGHT "Copyright (C) 2023 The apoplexy Team"
#define COMPATIBLE_NATIVE "SDLPoP 1.23, MININIM 0.10"
#define REFRESH 30 /*** That is 33 frames per second, 1000/30. ***/
#define MAX_FILE 600
#define MAX_ADJ 10
#define MAX_GRID 10
#define FONT_SIZE_15 15
#define FONT_SIZE_11 11
#define FONT_SIZE_20 20
#define MAX_TOWRITE 720
#define NUM_SOUNDS 20 /*** Sounds that may play at the same time. ***/
#define MAX_OPTION 100
#define MAX_CUSTOM 100
#define MAX_DATETIME 50
#define MAX_IMG 200
#define MAX_CON 30
#define MAX_EXETYPE 10
#define MAX_TILES 1000
#define MAX_CURDIR 100
#define MAX_GUARDNAME 100
#define GUARD_TABS 9
#define MAX_STATUS 100 /*** Cannot be more than MAX_TEXT. ***/
#define MAX_LEVELNAME 20
#define MAX_INFO 200
#define MAX_LOCATION 500
#define MAX_ERROR 100
#define AUTOMATIC_SNES 459
#define MAX_WARNING 500
#define END_SHADOW 65534
#define END_PRINCE 65535
#define URL_CUSPOP "https://www.popot.org/other_useful_tools.php?tool=CusPop"
#define URL_THREAD "https://forum.princed.org/viewtopic.php?t=3099"
#define URL_LATEST "https://apoplexy.github.io/apoplexysite/latest_release.xml"
#define MAX_TEXT_JUMP 20
#define MAX_TEXT_FIND 44

/*** Map window ***/
#define MAP_BIG_AREA_W 1225
#define MAP_BIG_AREA_H 745 /*** With the edit panel open, visible u/i 477. ***/
#define MAX_ZOOM 7
#define DEFAULT_ZOOM 4

/*** DOS ***/
#define OFFSETD_X 25 /*** Pixels from the left, where tiles are visible. ***/
#define OFFSETD_Y 50 /*** Pixels from the top, where tiles are visible. ***/
#define TTPD_1 27 /*** Top row, pixels behind interface. ***/
#define TTPD_O 27 /*** Other rows, pixels behind superjacent rows. ***/
#define DD_X 64 /*** Horizontal distance between (overlapping) tiles. ***/
#define DD_Y 126 /*** Vertical distance between (overlapping) tiles. ***/

/*** SNES ***/
#define OFFSETS_X 105
#define OFFSETS_Y 50
#define TTPS_1 5
#define TTPS_O 0
#define DS_X 48
#define DS_Y 128

#define BROKEN_ROOM_X 438
#define BROKEN_ROOM_Y 76
#define BROKEN_LEFT_X 423
#define BROKEN_LEFT_Y 76
#define BROKEN_RIGHT_X 453
#define BROKEN_RIGHT_Y 76
#define BROKEN_UP_X 438
#define BROKEN_UP_Y 61
#define BROKEN_DOWN_X 438
#define BROKEN_DOWN_Y 91
#define ADJ_BASE_X 422
#define ADJ_BASE_Y 60
#define STATIC 5
#define DYNAMIC 3
#define TILESX1 2
#define TILESX2 52
#define TILESX3 102
#define TILESX4 152
#define TILESX5 202
#define TILESX6 252
#define TILESX7 302
#define TILESX8 352
#define TILESX9 402
#define TILESX10 452
#define TILESX11 502
#define TILESX12 552
#define TILESX13 602
#define TILESY1 2
#define TILESY15 46
#define TILESY2 66
#define TILESY25 120
#define TILESY3 130
#define TILESY4 194
#define TILESY5 258
#define TILESY6 322
#define TILESY7 386
#define TILEWIDTH 48
#define TILEHEIGHT 62
#define BAR_FULL 432
#define MAX_HEX 100

#define G1RIGHT 38
#define G2RIGHT 80
#define G3RIGHT 122
#define G4RIGHT 164
#define G5RIGHT 206
#define G1LEFT 19
#define G2LEFT 61
#define G3LEFT 103
#define G4LEFT 145
#define G5LEFT 187
#define GTYPE1 48
#define GTYPE2 83
#define GTYPE3 130
#define GTYPE4 166
#define GTYPE5 200
#define GTYPE6 227
#define GTYPE7 246
#define GTYPE8 274
#define GTYPE9 300
#define GTYPE10 318
#define GTYPE11 349
#define GTYPE12 377
#define GTYPE13 405
#define ROWW 33
#define ROWH 6

#ifndef O_BINARY
#define O_BINARY 0
#endif

#if defined WIN32 || _WIN32 || WIN64 || _WIN64
#define SLASH "\\"
#define HERE ""
#define DEVNULL "NUL"
#define COPY "copy"
#define PR_EXECUTABLE "pr" SLASH "pr.exe"
#define BATCH_FILE_NATIVE "apoplexy.bat"
#else
#define SLASH "/"
#define HERE "./"
#define DEVNULL "/dev/null"
#define COPY "cp"
#define PR_EXECUTABLE "pr" SLASH "pr"
#define BATCH_FILE_NATIVE "apoplexy.sh"
#endif

#define POP1_EXECUTABLE "prince" SLASH "PRINCE.EXE"
#define POP1_DIR "prince" SLASH
#define POP2_EXECUTABLE "prince2" SLASH "PRINCE.EXE"
#define POP2_DIR "prince2" SLASH
#define LEVELS_DAT "prince" SLASH "LEVELS.DAT"
#define LEVELS_BAK "prince" SLASH "LEVELS.BAK"
#define PRINCE_DAT "prince2" SLASH "PRINCE.DAT"
#define PRINCE_BAK "prince2" SLASH "PRINCE.BAK"
#define SNES_DIR "snes" SLASH
#define SNES_BAK "snes" SLASH "PRINCE.BAK"
#define PR_RESOURCES "pr" SLASH "resources.xml"
#define PR_POP2 "pr" SLASH "pop2.xml"
#define IN_DIR "levels" SLASH
#define OUT_DIR "levels" SLASH
#define IN_DIR_POP2 "levels2" SLASH "PRINCE" SLASH
#define OUT_DIR_POP2 "levels2" SLASH "PRINCE" SLASH
#define XML_DIR "xml" SLASH
#define SDLPOP_DIR "SDLPoP" SLASH
#define MININIM_DIR "MININIM" SLASH
#define BATCH_FILE "prince" SLASH "apoplexy.bat"
#define BATCH_FILE_POP2 "prince2" SLASH "apoplexy.bat"
#define TEMPLATES_SNES "templates" SLASH "snes" SLASH
/***/
#define PNG_DUNGEON "png" SLASH "dungeon" SLASH
#define PNG_PALACE "png" SLASH "palace" SLASH
#define PNG_OTH "png" SLASH "oth" SLASH
#define PNG_CAVERNS "png" SLASH "caverns" SLASH
#define PNG_CAVERNSD "png" SLASH "caverns_details" SLASH
#define PNG_RUINS "png" SLASH "ruins" SLASH
#define PNG_RUINSD "png" SLASH "ruins_details" SLASH
#define PNG_RUINSB "png" SLASH "ruins_back" SLASH
#define PNG_TEMPLE "png" SLASH "temple" SLASH
#define PNG_TEMPLEB "png" SLASH "temple_back" SLASH
#define PNG_BLUE "png" SLASH "blue" SLASH
#define PNG_BLUEB "png" SLASH "blue_back" SLASH
#define PNG_FAWN "png" SLASH "fawn" SLASH
#define PNG_FAWNB "png" SLASH "fawn_back" SLASH
#define PNG_SILVER "png" SLASH "silver" SLASH
#define PNG_SILVERB "png" SLASH "silver_back" SLASH
#define PNG_LAVA "png" SLASH "lava" SLASH
#define PNG_LAVAB "png" SLASH "lava_back" SLASH
#define PNG_GREEN "png" SLASH "green" SLASH
#define PNG_GREENB "png" SLASH "green_back" SLASH
#define PNG_UMBER "png" SLASH "umber" SLASH
#define PNG_UMBERB "png" SLASH "umber_back" SLASH
#define PNG_MARBLE "png" SLASH "marble" SLASH
#define PNG_MARBLEB "png" SLASH "marble_back" SLASH
#define PNG_HALLWAY "png" SLASH "hallway" SLASH
#define PNG_HALLWAYB "png" SLASH "hallway_back" SLASH
#define PNG_JAFFAR "png" SLASH "jaffar" SLASH
#define PNG_JAFFARB "png" SLASH "jaffar_back" SLASH
#define PNG_INTRO "png" SLASH "intro" SLASH
#define PNG_INTROB "png" SLASH "intro_back" SLASH
#define PNG_ROOMS "png" SLASH "rooms" SLASH
#define PNG_EXTRAS "png" SLASH "extras" SLASH
#define PNG_VARIOUS "png" SLASH "various" SLASH
#define PNG_BACKSS "png" SLASH "backgrounds_snes" SLASH
#define PNG_TEMPS "png" SLASH "templates_snes" SLASH
#define PNG_LIVING1 "png" SLASH "living_pop1" SLASH
#define PNG_LIVING2 "png" SLASH "living_pop2" SLASH
#define PNG_LIVING3 "png" SLASH "living_pop1snes" SLASH
#define PNG_BUTTONS "png" SLASH "buttons" SLASH
#define PNG_BACK "png" SLASH "back" SLASH
#define PNG_INCOMING "png" SLASH "incoming" SLASH
#define PNG_MUSIC "png" SLASH "music" SLASH
#define PNG_CONTROLLER "png" SLASH "controller" SLASH
#define PNG_NATIVE "png" SLASH "native" SLASH
#define PNG_PLAYTEST "png" SLASH "playtest" SLASH
#define PNG_MINI1 "png" SLASH "mini_pop1" SLASH
#define PNG_MINI3 "png" SLASH "mini_pop1snes" SLASH
#define PNG_MINIM "png" SLASH "mini_misc" SLASH
#define PNG_SIXBITRGB "png" SLASH "six_bit_rgb" SLASH
#define PNG_AUTOMATIC "png" SLASH "automatic" SLASH
/*========== Defines ==========*/

int iDX, iDY, iTTP1, iTTPO;
int iHor0, iHor1, iHor2, iHor3, iHor4, iHor5;
int iHor6, iHor7, iHor8, iHor9, iHor10;
int iVer1, iVer2, iVer3, iVer4;

/*** for text ***/
SDL_Color color_bl = {0x00, 0x00, 0x00, 255};
SDL_Color color_wh = {0xff, 0xff, 0xff, 255};
SDL_Color color_red = {0xff, 0x00, 0x00, 255};
SDL_Color color_blue = {0x00, 0x00, 0xff, 255};
SDL_Color color_mag = {0xff, 0x00, 0xff, 255};
SDL_Color color_g3 = {0x33, 0x33, 0x33, 255};
SDL_Color color_g8 = {0x88, 0x88, 0x88, 255};
SDL_Color color_gb = {0xbb, 0xbb, 0xbb, 255};
SDL_Color color_f4 = {0xf4, 0xf4, 0xf4, 255};
SDL_Color color_tooltip = {0xc7, 0xff, 0xc7, 255};
SDL_Color color_cc = {0xcc, 0xcc, 0xcc, 255};
SDL_Color color_melrose = {0x99, 0x99, 0xff, 255};
SDL_Rect offset;
SDL_Texture *messaget;

/* Text. The magic identifier "POP_LVL" text distinguishes a POP
 * level file from other file formats.
 */
unsigned char sMagicID[7 + 2];

/*** UC. 01 = POP1, 02 = POP2 ***/
unsigned char sPOPVersion[1 + 2];

/*** UC. Level version. ***/
unsigned char sPLVVersion[1 + 2];

/*** UC. Level number. ***/
unsigned char sLevelNumber[1 + 2];

/*** UL. Number of fields. ***/
unsigned char sNumberOfFields[4 + 2];

/* UL. Size of the level in bytes. All PoP1 levels are 2305, except
 * the potions level, which is 2304. All PoP2 levels are 12025.
 */
unsigned char sLevelSize[4 + 2];

/*** The checksum. ***/
unsigned char sChecksum[1 + 2];

/*** The first and second door events. ***/
unsigned char sFirstDoorEvents[256 + 2];
unsigned char sSecondDoorEvents[256 + 2];
unsigned char sPoP2DoorEvents[1280 + 2];
int iPoP2DoorLocation[256 + 2];
int iPoP2DoorRoom[256 + 2];
int iPoP2DoorType[256 + 2];
int iPoP2DoorLeft[256 + 2];
int iPoP2DoorRight[256 + 2];

unsigned char sRoomLinks[128 + 2]; /*** PoP1 is only 96. ***/
unsigned char sUnknownI[64 + 2]; /*** PoP2 and PoP1 for SNES are only 1. ***/
unsigned char sStartPosition[3 + 2];
unsigned char sUnknownIIandIII[4 + 2];
unsigned char sGuardLocations[ROOMS + 2];
unsigned char sGuardDirections[ROOMS + 2];
unsigned char sUnknownIVaandIVb[48 + 2];
unsigned char sGuardSkills[ROOMS + 2];
unsigned char sUnknownIVc[24 + 2];
unsigned char sGuardColors[ROOMS + 2];
unsigned char sUnknownIVd[16 + 2];
unsigned char sEndCode[2 + 2];
unsigned char sUserDataCount[4 + 2];
unsigned char sUserData[USER_DATA + 2];
unsigned char sLastRoom[1 + 2];
unsigned char sJEFF[4 + 2];
unsigned char sLevelTypeC[1 + 2];
unsigned char sLevelInit[1 + 2];
unsigned char sExtraImgResources[24 + 2];
unsigned char sUnknownII[72 + 2]; /*** PoP2 is only 3. ***/
unsigned char sLevelGuardTypeC[1 + 2];
unsigned char sStaticGuards[3712 + 2];
unsigned char sCheckPoints[18 + 2];
unsigned char sDynamicGuards[1088 + 2];
unsigned char sMusic[960 + 2];
unsigned char sGuardTypesDirections[ROOMS + 2]; /*** PoP1 for SNES only. ***/
unsigned char sGuardTypes[ROOMS + 2]; /*** PoP1 for SNES only. ***/

int iStaticGuards_Amount[ROOMS + 2];
int iStaticGuards_1_Locations[ROOMS + 2][STATIC + 2];
int iStaticGuards_2_Offsets1[ROOMS + 2][STATIC + 2];
int iStaticGuards_3_Offsets2[ROOMS + 2][STATIC + 2];
int iStaticGuards_4_Directions[ROOMS + 2][STATIC + 2];
int iStaticGuards_5_Skills[ROOMS + 2][STATIC + 2];
int iStaticGuards_6_Mod[ROOMS + 2][STATIC + 2];
int iStaticGuards_7_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_8_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_9_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_10_Colors[ROOMS + 2][STATIC + 2];
int iStaticGuards_11_Number[ROOMS + 2][STATIC + 2];
int iStaticGuards_12_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_13_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_14_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_15_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_16_Type[ROOMS + 2][STATIC + 2];
int iStaticGuards_17_Hitpoints[ROOMS + 2][STATIC + 2];
int iStaticGuards_18_SkelAct1[ROOMS + 2][STATIC + 2];
int iStaticGuards_19_SkelAct2[ROOMS + 2][STATIC + 2];
int iStaticGuards_20_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_21_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_22_Unknown[ROOMS + 2][STATIC + 2];
int iStaticGuards_23_Unknown[ROOMS + 2][STATIC + 2];
int iDynamicGuards_Sets[ROOMS + 2];
int iDynamicGuards_Skill[ROOMS + 2];
int iDynamicGuards_Unknown1[ROOMS + 2];
int iDynamicGuards_Unknown2[ROOMS + 2];
int iDynamicGuards_1_SetNr[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_2_MaxTog[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_3_Row[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_4_Column[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_5_LatBefore[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_6_LatBetween[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_7_CanJump[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_8_PrinceRow[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_9_Amount[ROOMS + 2][DYNAMIC + 2];
int iDynamicGuards_10_Hitpoints[ROOMS + 2][DYNAMIC + 2];
int iCheckPoints[18 + 2];

unsigned int gamespeed;
Uint32 looptime;

int iDebug;
int iNoAudio;
int iNoChomp;
int iNoAnim;
int iNoController;
int iNoSave;
int iScreen;
char cCurType;
int iCurGuard;
int iCurRoom;
int iDownAt;
int iDownAtMap;
int iSelected;
int iOnTile;
int iOnTileNative;
int iOKOn;
int iYesOn;
int iNoOn;
int iCloseOn;
int iCloseCustomOn;
int iCloseGuardsOn;
int iCloseMusicOn;
int iCloseBackgroundOn;
int iCloseTemplateOn;
int iBackgroundOn;
int iTemplatesOn;
int iColorsOn;
int iKidOn;
int iCloseKidOn;
int iGuardsOn;
int iCustomOn;
int iCustomUseOn;
int iMusicOn;
int iEditLeftOn;
int iEndLeftOn;
int iEditRightOn;
int iEndRightOn;
int iMAllOn;
int iMNoneOn;
int iMLeftOn;
int iMRightOn;
int iMTopOn;
int iMMiddleOn;
int iMBottomOn;
int iMInvertOn;
int iNativeOn;
int iCloseNativeOn;
int iNativeTabOn;
int iHelpOK;
int iEXESave;
int iEXEDetails;
int iEXETab;
int iKidColorsSave;
int iKidColorsBW;
unsigned long luLevelSize;
unsigned long luLevelNr;
/***/
int arKidU1[8 + 2];
int arKidU2[8 + 2];
int arKidU3[8 + 2];
int arKidU4[8 + 2];
int arKidClr[8 + 2];
int arKidRoom[8 + 2];
int arKidPos[8 + 2];
int arKidDir[8 + 2];
/***/
unsigned long luNumberOfFields;
int iRoomConnections[32 + 2][4 + 2]; /*** PoP1 only uses 24. ***/
int iRoomConnectionsBroken[32 + 2][4 + 2]; /*** PoP1 only uses 24. ***/
int iBrokenRoomLinks;
int iBackA[24 + 2][30 + 2]; /*** Only for SNES. ***/
int iThingA[32 + 2][30 + 2]; /*** PoP1 only uses 24. ***/
int iModifierA[32 + 2][30 + 2][4 + 2]; /*** PoP1 only uses 24 and 1. ***/
unsigned char sBlock1[256 + 2];
unsigned char sBlock2[256 + 2];
unsigned char sBlock3[256 + 2];
unsigned char sBlock4[256 + 2];
int iBlock1A[32 + 2][30 + 2];
int iBlock2A[32 + 2][30 + 2];
int iBlock3A[32 + 2][30 + 2];
int iBlock4A[32 + 2][30 + 2];
int arSpecial254[3 + 2];
int arSpecial255[3 + 2];
int arAnim[255 + 2];
char sInformation[20 + 2][2 + 2][100 + 2]; /*** 20 times User Data ***/
int iInformationNr;
TTF_Font *font1;
TTF_Font *font2;
TTF_Font *font3;
TTF_Font *font4;
TTF_Font *font5;
SDL_Window *window;
SDL_Window *windowmap;
unsigned int iWindowID;
unsigned int iWindowMapID;
SDL_Renderer *ascreen;
SDL_Renderer *mscreen;
int iXPos, iYPos;
int iXPosMap, iYPosMap;
int iXPosMapMoveStart, iYPosMapMoveStart;
int iXPosMapMoveOffset, iYPosMapMoveOffset;
int iMovingMap;
int iDrawingOnMap;
int iMapMoved;
int iChanged;
int iChangeEvent;
int iChangeStuck;
int iChangeMarker;
int iChangeJumps;
int iChangeFrame;
int iChangePercent;
int iChangeWall;
int iChangeStal;
int iChangeBot;
int iChangeSym;
int iChangeCrk;
int iGuardSkill;
char sAuthor[MAX_OPTION];
char sStartLevel[MAX_OPTION];
char sCheat1[MAX_OPTION];
char sCheat2[MAX_OPTION];
int iRoomArray[32 + 1 + 2][32 + 2]; /*** PoP1 only uses 24. ***/
int iMovingRoom;
int iMovingOldX;
int iMovingOldY;
int iMovingNewX;
int iMovingNewY;
int iMovingNewBusy;
int iChangingBrokenRoom;
int iChangingBrokenSide;
int iScale;
int iZoom; /*** For the big area on the Map window. ***/
int iFullscreen;
int iChangeForeRand;
int iChangeForeMod;
int iChangeFore;
int iChangeBlock[4 + 2]; /*** PoP1 for SNES ***/
int iChangeMod[4 + 2]; /*** PoP1 only uses 1. ***/
int iIsCustom;
int iExtras;
int iLastThing;
int iLastModifier[4 + 2];
int iLastThingSNES[4 + 2];
int iLastModifierSNES;
int iThingACopyPaste[30 + 2];
int iModifierACopyPaste[30 + 2][4 + 2];
int iGuardACopyPaste[4 + 2];
unsigned char sMusicACopyPaste[30 + 2];
int iStaticGuardsACopyPaste[116 + 2];
int iDynamicGuardsACopyPaste[34 + 2];
int iBlockACopyPaste[30 + 2][4 + 2];
int iBackACopyPaste[30 + 2];
int iCopied;
int iStartLevel;
int iPoP1;
int iPoP2;
int iPoP1SNES;
int iPR;
int iOnPoP1;
int iOnPoP2;
int iOnPoP1SNES;
int iPoP1OrPoP2;
int iUsesNative;
int iEditPoP;
int iRooms;
int iRoomLinks;
int iTileW;
int iTileH;
int iPosShown;
int iPreLoaded;
int iNrToPreLoad;
int iCurrentBarHeight;
int iStartMilli;
int iHourglassFrame;
int iSandFrame;
int iStatusBarFrame;
int iFlameFrameDP;
int iChomperFrameDP;
int iChomped;
int iSwordFrameDP;
int iFlameFrameC;
int iFlameFrameT;
int iGuardTooltip, iGuardTooltipOld;
int iLvlWarning;
int iZSNES;
int iSkillTooltip, iSkillTooltipOld;
int iJaffarTooltip, iJaffarTooltipOld;
int iMod3Hi, iMod4Hi, iModHi, iTempHi;
SDL_Cursor *curArrow;
SDL_Cursor *curWait;
SDL_Cursor *curHand;
SDL_Cursor *curText;
int iEditNote;
int iEditGuardNr;
int iEditGuardDir;
int iEditGuardType;
int iLoadXML;
int iInfo;
int iSMCHeader;
int iModified;
int iReadFromFile;
unsigned char sStoredLevels[27 + 2][5000 + 2];
int iStoredLevelsSizes[27 + 2];
char sSNESFile[MAX_FILE + 2];
char sStatus[MAX_STATUS + 2], sStatusOld[MAX_STATUS + 2];
int iTooltip, iTooltipHeight;
char sNativeFile[3 + 2][MAX_FILE + 2];
int iNativeTab;
int iNativeOldTab, iNativeOldX, iNativeOldY;
int iNativeColor;
int iNativeMod;
char cStore[3 + 2];
unsigned int iActiveWindowID;
int iMapOpen;
int iMapHoverYes;
int iMapHoverRoom;
int iMapHoverTile;
int iMapShowNumbers;
int iMapEditPanel;
int iMapSelTile;
int iFoundDOSBox, iOnDOSBox;
int iFoundSDLPoP, iOnSDLPoP;
int iFoundMININIM, iOnMININIM;
int iPlaytest;
int iAutoUse, iAutoUseChk;
int iTextSave;
char arTextS[10 + 2][30 + 2][MAX_DATA + 2];
int iTextTab;
int iTextHover;
int iAutomaticSave;
int iAutomaticSel;
int iJumpTo;
int iJumpSel;
char sLatest[MAX_TEXT + 2];
int iEventHover;
int iUserCode;
int iIgnoreTab;

/*** controller ***/
SDL_GameController *controller;
SDL_Joystick *joystick;
SDL_Haptic *haptic;
char sControllerName[MAX_CON + 2];
int iController;
Uint32 joyleft;
Uint32 joyright;
Uint32 joyup;
Uint32 joydown;
Uint32 trigleft;
Uint32 trigright;

/*** multiplayer ***/
int iNrPlayers;
int iKidHover;
int arLiveX[8 + 2];
int arLiveY[8 + 2];

/*** hex editor ***/
char sHexPathFile[MAX_FILE + 2];
int iCloseHexEditorOn;
int iHexOffset;
int iHitOffset;
int iHitNrChars;
int iHexCursor;
unsigned char sHexBytes[64 + 2];
char arTextH[2 + 2][MAX_DATA + 2];
char cHexInput;
Uint32 saved;

/*** exe ***/
char sEXEType[MAX_EXETYPE + 2];
int iEXEType;
int iEXEPacked;
/*** The order is always: p0, u0, p3, u3, p4, u4 ***/
static const unsigned long arStartTimeHit[6] =
	{ 0X04A1F, 0X060CF, 0X04E9F, 0X055DF, 0X0495B, 0X05A8B };
int iEXEMinutesLeft;
int iEXEHitPoints;
static const unsigned long arAllowTr[6] =
	{ 0X0910D, 0X0A7BD, 0X095BA, 0X09CFA, 0X09076, 0X0A1A6 };
int iEXETriggering;
static const unsigned long arGuardHit[6] =
	{ 0X1B8A8, 0X1D46A, 0X1C6C5, 0X1D35C, 0X18A97, 0X19D06 };
int iEXEGuard[16 + 2];
static const unsigned long arSword[6] =
	{ 0X04B25, 0X061D5, 0X04FA5, 0X056E5, 0X04A61, 0X05B91 };
int iEXESword;
static const unsigned long arWin[6] =
	{ 0X011D8, 0X02888, 0X01393, 0X01AD3, 0X01323, 0X02453 };
int iEXEWinLevel;
int iEXEWinRoom;
static const unsigned long arBaseSpeed[6] =
	{ 0X4F01, 0X65B1, 0X5389, 0X5AC9, 0X4E45, 0X5F75 };
int iEXEBaseSpeed;
static const unsigned long arFightSpeed[6] =
	{ 0X4EF9, 0X65A9, 0X5381, 0X5AC1, 0X4E3D, 0X5F6D };
int iEXEFightSpeed;
static const unsigned long arChomperSpeed[6] =
	{ 0X8BBD, 0XA26D, 0X906D, 0X97AD, 0X8B29, 0X9C59 };
int iEXEChomperSpeed;
static const unsigned long arEnvironment[6] =
	{ 0X1ACE8, 0X1C840, 0X1B9AC, 0X1C5C4, 0X17D4A, 0X18F3A };
static const int arDefaultEnv[16] =
	{ 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0 };
int iEXEEnv[16 + 2];
static const unsigned long arGuardRes[6] =
	{ 0X00000, 0X1C964, 0X00000, 0X1C702, 0X00000, 0X1905E };
int iEXEGRes[16 + 2];
static const int arDefaultGRes[16] =
	{ 0, 0, 0, 2, 0, 0, 1, 0, 0, 0, 0, 0, 4, 3, 65535, 65535 };
static const unsigned long arImmortal[6] =
	{ 0X03A16, 0X050C6, 0X00000, 0X00000, 0X00000, 0X00000 };
static const unsigned long arResources[6] =
	{ 0X00000, 0X1C782, 0X00000, 0X1C4F6, 0X00000, 0X18E70 };
/***/
static const unsigned long ulGuardSNES[GUARD_TABS] =
	{ 0X8022, 0X8035, 0X8048, 0X805B, 0X806E, 0X8081, 0X80A7, 0X75A0, 0XBF84 };
int iEXEGuardSNES[GUARD_TABS + 2][18 + 2];
static const unsigned long ulMusicSNES = 0X1145C;
int iEXEMusicSNESValue;
int iEXEMusicSNESOnOff;
static const unsigned long arDefaultMusicValuesJP[27] =
	{ 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x03, 0x04, 0x04, 0x05, 0x05, 0x05, 0x06, 0x07, 0x06, 0x08, 0x09, 0x0D, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const unsigned long arDefaultMusicValuesUSandEU[27] =
	{ 0x01, 0x01, 0x01, 0x02, 0x02, 0x02, 0x03, 0x03, 0x03, 0x04, 0x05, 0x05, 0x06, 0x06, 0x06, 0x07, 0x08, 0x07, 0x09, 0x0A, 0x0E, 0xFF, 0x01, 0x01, 0x01, 0x01, 0x01 };
static const unsigned long ulHazeSNES = 0X4DEF;
int iEXEHazeSNESValue;
int iEXEHazeSNESOnOff;
static const unsigned long ulDefaultHazeValue = 0x09;
static const unsigned long ulHitSNES = 0XED4B;
static const unsigned long ulSwordSNES = 0XEE0D;
int iEXEDemoPlayableS;
static const unsigned long ulMirrorLevelRoomChk = 0X9A79;
static const unsigned long ulMirrorRowColumnChk = 0X9A87;
/***/
static const unsigned long ulEnvL = 0X36EE; /*** Level type. ***/
static const unsigned long ulEnvO = 0XED08; /*** Loose, buttons, doors. ***/
static const unsigned long ulEnvF = 0XC54E; /*** Flame addresses. ***/
int iEXEEnvL[27 + 2];
int iEXEEnvO[27 + 2];
int iEXEEnvF[27 + 2];
/***/
static const unsigned long ulWarpRoom = 0X856E;
static const unsigned long ulWarpFace = 0X8573;
static const unsigned long ulWarpCol = 0X8578;
static const unsigned long ulWarpRow = 0X8586;
int iEXEWarpRoom;
int iEXEWarpFace;
int iEXEWarpCol;
int iEXEWarpRow;
/***/
static const unsigned long ulKidColorNormal = 0X73E6;
static const unsigned long ulKidColorLava = 0X73EB;
static const unsigned long ulKidColorFloat = 0X7443;
int iKidColorNormal;
int iKidColorLava;
int iKidColorFloat;
/***/
static const char *sSongNames[34] = { "Konami logo", "blue and training (levels 1-3 and 23-27)", "fawn (levels 4-6)", "silver (levels 7-9)", "lava with heat haze (level 10)", "lava without heat haze (levels 11 and 12)", "green (levels 13-15)", "umber without boss (levels 16 and 18)", "umber with boss (level 17)", "marble (level 19)", "hallway (level 20)", "kali idol battle", "guard battle", "boss battle", "jaffar (level 21)", "title screen", "menu", "princess", "ending", "memories", "credits", "death, by sword", "death, not by sword", "sword pickup", "life potion", "girl and shadow intro", "?", "level exit open", "level cleared", "guard defeated", "jaffar intro", "heal potion", "too late", "boss intro" };

/*** exe, F3 ***/
static const unsigned long arLooseDelayA[6] =
	{ 0X9536, 0XABE6, 0X00000, 0X00000, 0X00000, 0X00000 };
static const unsigned long arLooseDelayB[6] =
	{ 0XAE1D, 0XC4CD, 0XB2C9, 0XBA09, 0XAD85, 0XBEB5 };
int iEXELooseDelayA;
int iEXELooseDelayB;
static const unsigned long arLooseClimbing[6] =
	{ 0X7E4D, 0X94FD, 0X82F1, 0X8A31, 0X7DAD, 0X8EDD };
int iEXELooseClimbing;
/***/
static const unsigned long arShadowStart[6] =
	{ 0X1B8B8, 0X1D47A, 0X1C6D5, 0X1D36C, 0X18AA7, 0X19D16 };
int iEXEShadowStartF5, iEXEShadowStartF6, iEXEShadowStartF12;
int iEXEShadowStartX5, iEXEShadowStartX6, iEXEShadowStartX12;
int iEXEShadowStartY5, iEXEShadowStartY6, iEXEShadowStartY12;
int iEXEShadowStartD5, iEXEShadowStartD6, iEXEShadowStartD12;
int iEXEShadowStartC5, iEXEShadowStartC6, iEXEShadowStartC12;
int iEXEShadowStartR5, iEXEShadowStartR6, iEXEShadowStartR12;
int iEXEShadowStartA5, iEXEShadowStartA6, iEXEShadowStartA12;
int iEXEShadowStartN5, iEXEShadowStartN6, iEXEShadowStartN12;
static const unsigned long arShadowMoves[6] =
	{ 0X1DB82, 0X1D496, 0X1C6EF, 0X1D388, 0X18AC1, 0X19D32 };
int iEXEShadowMovesTime[7 + 2];
int iEXEShadowMovesAction[7 + 2];
static const unsigned long arPrinceMoves[6] =
	{ 0X1B8F2, 0X1D4B6, 0X1C70F, 0X1D3A8, 0X18AE1, 0X19D52 };
int iEXEPrinceMovesTime[24 + 2];
int iEXEPrinceMovesAction[24 + 2];

/*** exe, F4 ***/
static const unsigned long arDemoPlayableD1[6] =
	{ 0X7BAA, 0X925A, 0X804E, 0X878E, 0X7B0A, 0X8C3A };
static const unsigned long arDemoPlayableD2[6] =
	{ 0X6E2, 0X1D92, 0X7B6, 0XEF6, 0X77A, 0X18AA };
int iEXEDemoPlayableD;
static const unsigned long arDemoPrinceHP[6] =
	{ 0X4C28, 0X62D8, 0X50B0, 0X57F0, 0X4B6C, 0X5C9C };
int iEXEDemoPrinceHP;
static const unsigned long arDemoEndingRoom[6] =
	{ 0XB40, 0X21F0, 0XC25, 0X1365, 0XBE9, 0X1D19 };
int iEXEDemoEndingRoom;
static const unsigned long arDemoPrinceSkill[6] =
	{ 0x7C1C, 0x92CC, 0x80C0, 0x8800, 0x7B7C, 0x8CAC };
int iEXEDemoPrinceSkill;
static const unsigned long arDemoGuardSkill[6] =
	{ 0x7C27, 0x92D7, 0x80CB, 0x880B, 0x7B87, 0x8CB7 };
int iEXEDemoGuardSkill;
/***/
static const unsigned long arDisable2[6] =
	{ 0X0, 0X2DD5, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable2;
static const unsigned long arDisable4[6] =
	{ 0X0, 0X2DE1, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable4;
static const unsigned long arDisable5[6] =
	{ 0X0, 0X2DCE, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable5;
static const unsigned long arDisable6[6] =
	{ 0X0, 0X2DF6, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable6;
static const unsigned long arDisable7A[6] =
	{ 0X0, 0X2DB9, 0X0, 0X0, 0X0, 0X0 };
static const unsigned long arDisable7B[6] =
	{ 0X0, 0X2DE8, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable7;
static const unsigned long arDisable8[6] =
	{ 0X0, 0X2DB2, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable8;
static const unsigned long arDisable9A[6] =
	{ 0X0, 0X2DC0, 0X0, 0X0, 0X0, 0X0 };
static const unsigned long arDisable9B[6] =
	{ 0X0, 0X2DFD, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisable9;
static const unsigned long arDisableS[6] =
	{ 0X0, 0X2E17, 0X0, 0X0, 0X0, 0X0 };
int iEXEDisableS;
static const unsigned long arAutorun[6] =
	{ 0X0, 0X2DE4, 0X0, 0X0, 0X0, 0X0 };
int iEXEAutorun;
static const unsigned long arQuicker[6] =
	{ 0X0, 0X7818, 0X0, 0X0, 0X0, 0X0 };
int iEXEQuicker;

/*** exe, F5 ***/
static const unsigned long ulSkelCont = 0x85A9;
int iEXESkelCont;

/*** exe, PoP2 ***/
static const int arDefaultEnvPoP2[29] =
	{ -1, 5, 1, 3, 3, 3, 4, 4, 4, 4, 2, 2, 2, 2, 6, 5, 1, 3, 3, 3, 4, 4, 4, 4, 2, 2, 2, 2, 6 };
int iEXEEnvPoP2;
static const int arDefaultGuardTypePoP2[29] =
	{ -1, 0, 255, 2, 2, 2, 5, 5, 5, 5, 7, 7, 7, 7, 0, 0, 255, 2, 255, 2, 5, 5, 5, 5, 7, 7, 255, 255, 255 };
int iEXEGuardTypePoP2;

/*** smc ***/
/*** The order is always: JP, US, EU ***/
/***
static const unsigned long arSkipIntro[3] =
	{ 0X00000, 0X1801C, 0X1801C };
***/
static const unsigned long arSkipToDemo[3] =
	{ 0X18018, 0X18018, 0X18018 };
/***
static const unsigned long arCurrentLevel[3] =
	{ 0X00000, 0X19C3A, 0X19C3A };
static const unsigned long arCurrentTraining[3] =
	{ 0X00000, 0X011AC, 0X011AC };
***/
static const unsigned long arDemoLevel[3] =
	{ 0X18072, 0X1806C, 0X1806C };
static const unsigned long arDemoPlayableS1[3] =
	{ 0X0A0A2, 0X0A0A2, 0X0A0A2 };
static const unsigned long arDemoPlayableS2[3] =
	{ 0X0E835, 0X0E835, 0X0E835 };

/*** SNES guard defaults. ***/
static const char *sGuardNamesSNES[18] =
	{ "dead pink guard", "silver skeleton", "bronze skeleton", "golden skeleton", "female", "fat", "shadow", "green guard", "greenish blue guard", "blue guard", "red guard", "purple guard", "blue faced guard", "red knight", "blue knight", "sinbad kali idol", "jaffar", "dead white guard" };
static const int arDefaultGuard[][18] = {
	{ 0x00, 0x4B, 0x4B, 0x4B, 0x3C, 0x3C, 0xDC, 0x4B, 0x64, 0x4B, 0x4B, 0x4B, 0x32, 0x3C, 0x3C, 0x00, 0x28, 0x00 },
	{ 0x00, 0x05, 0x05, 0x05, 0xFF, 0xFF, 0x0A, 0x00, 0x00, 0x00, 0x05, 0x05, 0xAF, 0xFF, 0xFF, 0x00, 0xFF, 0x00 },
	{ 0x00, 0xC8, 0xC8, 0xC8, 0xFF, 0xFF, 0xFA, 0x00, 0x96, 0x96, 0xC8, 0xC8, 0xFF, 0xFF, 0xFF, 0x00, 0xFF, 0x00 },
	{ 0x00, 0x64, 0x64, 0x64, 0x91, 0x91, 0xFA, 0x00, 0x4B, 0x4B, 0x64, 0x64, 0x91, 0x91, 0xAF, 0x00, 0xFF, 0x00 },
	{ 0x00, 0xC8, 0xC8, 0xC8, 0xFF, 0xFF, 0x00, 0xFF, 0xC8, 0xC8, 0xC8, 0xFF, 0xFF, 0xFF, 0x64, 0x00, 0x64, 0x00 },
	{ 0x00, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x14, 0x00, 0x14, 0x00 },
	{ 0x00, 0xFF, 0x01, 0x09, 0x06, 0x08, 0x04, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x0A, 0x0C, 0x0D, 0x0F, 0x00 },
	{ 0x03, 0x04, 0x05, 0x06, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15 },
	{ 1, 2, 2, 2, 3, 4, 5, 1, 1, 1, 1, 1, 1, 6, 6, 7, 8, 1 }
};

/*** PoP1 for DOS guard details. ***/
static const unsigned long arGuardDetails[][6] = {
	{ 0X1B80E, 0X1D3C2, 0X1C62B, 0X1D2B4, 0X189FD, 0X19C5E }, /*** strike prob. ***/
	{ 0X1B826, 0X1D3DA, 0X1C643, 0X1D2CC, 0X18A15, 0X19C76 }, /*** re-strike prob. ***/
	{ 0X1B83E, 0X1D3F2, 0X1C65B, 0X1D2E4, 0X18A2D, 0X19C8E }, /*** block prob. ***/
	{ 0X1B856, 0X1D40A, 0X1C673, 0X1D2FC, 0X18A45, 0X19CA6 }, /*** imp. block prob. ***/
	{ 0X1B86E, 0X1D422, 0X1C68B, 0X1D314, 0X18A5D, 0X19CBE }, /*** advance prob. ***/
	{ 0X00000, 0X1D43A, 0X00000, 0X1D32C, 0X00000, 0X19CD6 }, /*** refractory timer ***/
	{ 0X00000, 0X1D452, 0X00000, 0X1D344, 0X00000, 0X19CEE } /*** extra hit points ***/
};
int iEXEGuardD[7 + 2][12 + 2];
static const int arDefaultGuardD0[][12] = {
	{ 61, 100, 61, 61, 61, 40, 100, 220, 0, 48, 32, 48 },
	{ 0, 0, 0, 5, 5, 175, 16, 8, 0, 255, 255, 150 },
	{ 0, 150, 150, 200, 200, 255, 200, 250, 0, 255, 255, 255 },
	{ 0, 61, 61, 100, 100, 145, 100, 250, 0, 145, 255, 175 },
	{ 255, 200, 200, 200, 255, 255, 200, 0, 0, 255, 100, 100 },
	{ 16, 16, 16, 16, 8, 8, 8, 8, 0, 8, 0, 0 },
	{ 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 }
};
static const int arDefaultGuardD1[][12] = {
	{ 75, 100, 75, 75, 75, 50, 100, 220, 0, 60, 40, 60 },
	{ 0, 0, 0, 5, 5, 175, 20, 10, 0, 255, 255, 150 },
	{ 0, 150, 150, 200, 200, 255, 200, 250, 0, 255, 255, 255 },
	{ 0, 75, 75, 100, 100, 145, 100, 250, 0, 145, 255, 175 },
	{ 255, 200, 200, 200, 255, 255, 200, 0, 0, 255, 100, 100 },
	{ 20, 20, 20, 20, 10, 10, 10, 10, 0, 10, 0, 0 },
	{ 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 }
};

static const char *arTextTab[][30] = {
	{
		" In the Sultan's absence the   ",
		" Grand Vizier JAFFAR rules with",
		" an iron fist of tyranny.",
		"",
		" Only one obstacle remains     ",
		" between Jaffar and the throne,",
		" the Sultan's beautiful young  ",
		" daughter...",
		"",
		" An adventurer from a foreign  ",
		" land has won the Princess's   ",
		" heart.",
		"",
		"  On Jaffar's orders, he is    ",
		"  arrested and thrown into the ",
		"  Sultan's dungeons.",
		"",
		" Jaffar gives her a choice and ",
		" two hours to decide.          ",
		" Marry him ... or die.         ",
		"",
		" Locked in her room high in    ",
		" the palace tower,the Princess ",
		" rests all her hopes on the    ",
		" brave youth she loves.",
		"",
		"  Little does she know that   ",
		"  he is already a prisoner in ",
		"  Jaffar's dungeons...",
		""
	},
	{
		" The tyrant Jaffar lies        ",
		" defeated, his power shattered.",
		" Throughout the land the people",
		" of Persia hail their Princess ",
		" ... and the brave youth who   ",
		" saved her from the force of   ",
		" darkness.",
		" No longer a stranger,he shall ",
		" from this day forth be known  ",
		" as ... PRINCE OF PERSIA.",
		"", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", ""
	},
	{
		"           Producer",
		"       Keiichi Onogi",
		"",
		"           Director",
		"       Keisuke Yasaka",
		"",
		"          Programming",
		"       Seiichi Ikiuo",
		"                (Arsys)",
		"     Katsunori Yoshimura",
		"                (Arsys)",
		"", "", "", "",
		"      Art and Animations",
		"      Takaharu Matsuo",
		"                (Arsys)",
		"       Kenichi Yaguchi",
		"                (Arsys)",
		"",
		"             Music",
		"       Toshiya Yamanaka",
		"                (Arsys)",
		"       Tetsuya Nakano",
		"                (Arsys)",
		"", "", "", ""
	},
	{
		"         Thanks to ....",
		"          Akio Matsuda",
		"         Taiji Hida",
		"   and all staffs of ",
		"",
		"",
		"     Nippon Imageworks Inc.",
		"",
		"            Marketing",
		"        Masaki Uchida",
		"        Kyohko Katagiri",
		"       Yasuaki Yokoe",
		"           Jun Mimura",
		"", "",
		"       Exective Producer",
		"      Yasumasa Shirakura",
		"",
		"         Original Game",
		"        Jordan Mechner",
		"", "", "", "", "", "", "", "", "", ""
	},
	{
		"   MENU",
		" GAME START",
		" CONTINUE",
		" TRAINING",
		" BEST TIME",
		" OPTION",
		"",
		"   MENU   ",
		" BEST TIME",
		" PASSWORD ",
		" GAME END ",
		" OPTION   ",
		"", "", "",
		" STATUS  ",
		"LV  TIME ",
		"00 ---:--",
		"", "", "", "", "", "", "", "", "", "", "", ""
	},
	{
		"   ENTER PASSWORD",
		"  PASSWORD:        ",
		"  1 2 3 4 5 6 7 8 9",
		"  B C D F G H J K L",
		"  M N P Q R S T V W",
		"  X Y Z + ! - - - -",
		" CANCEL  OK",
		"", "", "", "", "", "", "", "",
		"123456789BCDFGHJKLMNPQRSTVWXYZ+!----",
		"BTL3GY7Q9CVM4HZ8R+DWN5J12S!FXP6K",
		"", "", "", "", "", "", "", "", "", "", "", "", ""
	},
	{
		"     BEST TIME     ",
		"LV  TIME  LV  TIME ",
		" 1 ---:-- 11 ---:--",
		" 2 ---:-- 12 ---:--",
		" 3 ---:-- 13 ---:--",
		" 4 ---:-- 14 ---:--",
		" 5 ---:-- 15 ---:--",
		" 6 ---:-- 16 ---:--",
		" 7 ---:-- 17 ---:--",
		" 8 ---:-- 18 ---:--",
		" 9 ---:-- 19 ---:--",
		"10 ---:-- 20 ---:--",
		"", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", "", ""
	},
	{
		"        OPTION",
		"      SOUND ",
		"     REPEAT ",
		" OK  CANCEL  INITIALIZE",
		"",
		"------------",
		"CROUCH      ",
		"SPECIAL     ",
		"JUMP FORWARD",
		"HANG        ",
		"TIME        ",
		"KILL        ",
		"", "", "",
		"------",
		"STRIKE",
		"BLOCK ",
		"STEREO",
		"MONO  ",
		"",
		"ON ",
		"OFF",
		"", "", "", "", "", "", ""
	},
	{
		"SPCCMD!",
		"",
		" LEVEL SELECT",
		" SOUND SELECT",
		" BOOST METER",
		"",
		" LEVEL ",
		"",
		" SOUND ",
		"", "", "", "", "", "",
		"BRNGBB9",
		"",
		"A",
		"B",
		"X",
		"Y",
		"L",
		"R  345678901234  789012",
		"", "", "", "", "", "", ""
	},
	{
		"LEVEL ",
		"TRAINING ",
		"",
		"TRAINING !!",
		"",
		"TRAINING MODE !!",
		"",
		"Press button to continue",
		"",
		"TIME UP",
		"",
		"GAME OVER",
		"",
		"CLEAR TIME  ---:--",
		"PASSWORD   ",
		"",
		"PASSWORD  ",
		"",
		"PRINCE OF PERSIA      ",
		"",
		"\x80\x81\x82\x83\x84\x85\x86\x87\x88\x89\x8A\x00", /*** MINUTES LEFT ***/
		"\x90\x91\x92\x93\x94\x95\x96\x97\x98\x99\x9A\x9B\x00", /*** SEC. LEFT ***/
		"\x84\x20\x1E\x1F", /*** THE END ***/
		"", "", "", "", "", "", ""
	}
};

static const int arTextOffsets[][30] = {
	{ 0x18258, 0x18279, 0x1829A, 0x00, 0x182B6, 0x182D7, 0x182F8, 0x18319, 0x00, 0x18659, 0x1867A, 0x1869B, 0x00, 0x189C9, 0x189EA, 0x18A0B, 0x00, 0x194AC, 0x194CD, 0x194EE, 0x00, 0x19511, 0x19532, 0x19553, 0x19574, 0x00, 0x1958E, 0x195AE, 0x195CE, 0x00 },
	{ 0x1BD36, 0x1BD58, 0x1BD7A, 0x1BD9C, 0x1BDBE, 0x1BDE0, 0x1BE02, 0x1BE0F, 0x1BE31, 0x1BE53, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0x1B863, 0x1B87A, 0x00, 0x1B896, 0x1B8AD, 0x00, 0x1B8CA, 0x1B8E3, 0x1B8F9, 0x1B914, 0x1B92E, 0x00, 0x00, 0x00, 0x00, 0x1B94D, 0x1B969, 0x1B980, 0x1B99B, 0x1B9B3, 0x00, 0x1B9D2, 0x1B9E8, 0x1BA01, 0x1BA1C, 0x1BA33, 0x00, 0x00, 0x00, 0x00 },
	{ 0x1BA52, 0x1BA6D, 0x1BA87, 0x1BA9E, 0x00, 0x00, 0x1BAC7, 0x00, 0x1BAEA, 0x1BB03, 0x1BB1C, 0x1BB37, 0x1BB4F, 0x00, 0x00, 0x1BB6C, 0x1BB88, 0x00, 0x1BBA6, 0x1BBC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0x125F, 0x1269, 0x1277, 0x1283, 0x128F, 0x129C, 0x00, 0x1109, 0x1116, 0x1123, 0x1130, 0x113D, 0x00, 0x00, 0x00, 0x10A5, 0x10B1, 0x10BD, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0x154DA, 0x154EE, 0x1551A, 0x15530, 0x15546, 0x1555C, 0x15577, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x15583, 0x15C38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0x156DF, 0x156F5, 0x1570B, 0x15721, 0x15737, 0x1574D, 0x15763, 0x15779, 0x1578F, 0x157A5, 0x157BB, 0x157D1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0x161E0, 0x1621F, 0x1622E, 0x1623D, 0x00, 0x16255, 0x16262, 0x1626F, 0x1627C, 0x16289, 0x16296, 0x162A3, 0x00, 0x00, 0x00, 0x162B0, 0x162B7, 0x162BE, 0x162C8, 0x162D2, 0x00, 0x162DC, 0x162E3, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0x15497, 0x00, 0x16615, 0x16625, 0x16635, 0x00, 0x16768, 0x00, 0x16966, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x15DF2, 0x00, 0x161F1, 0x161F5, 0x161F9, 0x161FD, 0x16201, 0x16205, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
	{ 0xCAE8, 0xCAEF, 0x00, 0xCA2F, 0x00, 0x10F5, 0x00, 0xCB1D, 0x00, 0xCA27, 0x00, 0x14B9A, 0x00, 0x15D0E, 0x15D23, 0x00, 0x15D7F, 0x00, 0x7FC0, 0x00, 0xCA0E, 0xCA1A, 0x1BC01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 }
};

/*** automatic ***/
int iAutomaticSNESKeys[459 + 2];
int iAutomaticSNESFrames[459 + 2];
static const int arAutomaticXY[][2] = {
	              {  49,  26 }, {  75,  26 }, { 101,  26 }, { 127,  26 },
	{ 153,  26 }, { 179,  26 }, { 205,  26 }, { 231,  26 }, { 257,  26 },
	{ 283,  26 }, { 309,  26 }, { 335,  26 }, { 361,  26 }, { 387,  26 },
	{ 413,  26 }, { 439,  26 }, { 465,  26 }, { 491,  26 }, { 517,  26 },
	{ 543,  26 }, { 569,  26 }, { 595,  26 }, { 621,  26 }, { 647,  26 },

	{  23,  46 }, {  49,  46 }, {  75,  46 }, { 101,  46 }, { 127,  46 },
	{ 153,  46 }, { 179,  46 }, { 205,  46 }, { 231,  46 }, { 257,  46 },
	{ 283,  46 }, { 309,  46 }, { 335,  46 }, { 361,  46 }, { 387,  46 },
	{ 413,  46 }, { 439,  46 }, { 465,  46 }, { 491,  46 }, { 517,  46 },
	{ 543,  46 }, { 569,  46 }, { 595,  46 }, { 621,  46 }, { 647,  46 },

	{  23,  66 }, {  49,  66 }, {  75,  66 }, { 101,  66 }, { 127,  66 },
	{ 153,  66 }, { 179,  66 }, { 205,  66 }, { 231,  66 }, { 257,  66 },
	{ 283,  66 }, { 309,  66 }, { 335,  66 }, { 361,  66 }, { 387,  66 },
	{ 413,  66 }, { 439,  66 }, { 465,  66 }, { 491,  66 }, { 517,  66 },
	{ 543,  66 }, { 569,  66 }, { 595,  66 }, { 621,  66 }, { 647,  66 },

	{  23,  86 }, {  49,  86 }, {  75,  86 }, { 101,  86 }, { 127,  86 },
	{ 153,  86 }, { 179,  86 }, { 205,  86 }, { 231,  86 }, { 257,  86 },
	{ 283,  86 }, { 309,  86 }, { 335,  86 }, { 361,  86 }, { 387,  86 },
	{ 413,  86 }, { 439,  86 }, { 465,  86 }, { 491,  86 }, { 517,  86 },
	{ 543,  86 }, { 569,  86 }, { 595,  86 }, { 621,  86 }, { 647,  86 },

	{  23, 106 }, {  49, 106 }, {  75, 106 }, { 101, 106 }, { 127, 106 },
	{ 153, 106 }, { 179, 106 }, { 205, 106 }, { 231, 106 }, { 257, 106 },
	{ 283, 106 }, { 309, 106 }, { 335, 106 }, { 361, 106 }, { 387, 106 },
	{ 413, 106 }, { 439, 106 }, { 465, 106 }, { 491, 106 }, { 517, 106 },
	{ 543, 106 }, { 569, 106 }, { 595, 106 }, { 621, 106 }, { 647, 106 },

	{  23, 126 }, {  49, 126 }, {  75, 126 }, { 101, 126 }, { 127, 126 },
	{ 153, 126 }, { 179, 126 }, { 205, 126 }, { 231, 126 }, { 257, 126 },
	{ 283, 126 }, { 309, 126 }, { 335, 126 }, { 361, 126 }, { 387, 126 },
	{ 413, 126 }, { 439, 126 }, { 465, 126 }, { 491, 126 }, { 517, 126 },
	{ 543, 126 }, { 569, 126 }, { 595, 126 }, { 621, 126 }, { 647, 126 },

	{  23, 146 }, {  49, 146 }, {  75, 146 }, { 101, 146 }, { 127, 146 },
	{ 153, 146 }, { 179, 146 }, { 205, 146 }, { 231, 146 }, { 257, 146 },
	{ 283, 146 }, { 309, 146 }, { 335, 146 }, { 361, 146 }, { 387, 146 },
	{ 413, 146 }, { 439, 146 }, { 465, 146 }, { 491, 146 }, { 517, 146 },
	{ 543, 146 }, { 569, 146 }, { 595, 146 }, { 621, 146 }, { 647, 146 },

	{  23, 166 }, {  49, 166 }, {  75, 166 }, { 101, 166 }, { 127, 166 },
	{ 153, 166 }, { 179, 166 }, { 205, 166 }, { 231, 166 }, { 257, 166 },
	{ 283, 166 }, { 309, 166 }, { 335, 166 }, { 361, 166 }, { 387, 166 },
	{ 413, 166 }, { 439, 166 }, { 465, 166 }, { 491, 166 }, { 517, 166 },
	{ 543, 166 }, { 569, 166 }, { 595, 166 }, { 621, 166 }, { 647, 166 },

	{  23, 186 }, {  49, 186 }, {  75, 186 }, { 101, 186 }, { 127, 186 },
	{ 153, 186 }, { 179, 186 }, { 205, 186 }, { 231, 186 }, { 257, 186 },
	{ 283, 186 }, { 309, 186 }, { 335, 186 }, { 361, 186 }, { 387, 186 },
	{ 413, 186 }, { 439, 186 }, { 465, 186 }, { 491, 186 }, { 517, 186 },
	{ 543, 186 }, { 569, 186 }, { 595, 186 }, { 621, 186 }, { 647, 186 },

	{  23, 206 }, {  49, 206 }, {  75, 206 }, { 101, 206 }, { 127, 206 },
	{ 153, 206 }, { 179, 206 }, { 205, 206 }, { 231, 206 }, { 257, 206 },
	{ 283, 206 }, { 309, 206 }, { 335, 206 }, { 361, 206 }, { 387, 206 },
	{ 413, 206 }, { 439, 206 }, { 465, 206 }, { 491, 206 }, { 517, 206 },
	{ 543, 206 }, { 569, 206 }, { 595, 206 }, { 621, 206 }, { 647, 206 },

	{  23, 226 }, {  49, 226 }, {  75, 226 }, { 101, 226 }, { 127, 226 },
	{ 153, 226 }, { 179, 226 }, { 205, 226 }, { 231, 226 }, { 257, 226 },
	{ 283, 226 }, { 309, 226 }, { 335, 226 }, { 361, 226 }, { 387, 226 },
	{ 413, 226 }, { 439, 226 }, { 465, 226 }, { 491, 226 }, { 517, 226 },
	{ 543, 226 }, { 569, 226 }, { 595, 226 }, { 621, 226 }, { 647, 226 },

	{  23, 246 }, {  49, 246 }, {  75, 246 }, { 101, 246 }, { 127, 246 },
	{ 153, 246 }, { 179, 246 }, { 205, 246 }, { 231, 246 }, { 257, 246 },
	{ 283, 246 }, { 309, 246 }, { 335, 246 }, { 361, 246 }, { 387, 246 },
	{ 413, 246 }, { 439, 246 }, { 465, 246 }, { 491, 246 }, { 517, 246 },
	{ 543, 246 }, { 569, 246 }, { 595, 246 }, { 621, 246 }, { 647, 246 },

	{  23, 266 }, {  49, 266 }, {  75, 266 }, { 101, 266 }, { 127, 266 },
	{ 153, 266 }, { 179, 266 }, { 205, 266 }, { 231, 266 }, { 257, 266 },
	{ 283, 266 }, { 309, 266 }, { 335, 266 }, { 361, 266 }, { 387, 266 },
	{ 413, 266 }, { 439, 266 }, { 465, 266 }, { 491, 266 }, { 517, 266 },
	{ 543, 266 }, { 569, 266 }, { 595, 266 }, { 621, 266 }, { 647, 266 },

	{  23, 286 }, {  49, 286 }, {  75, 286 }, { 101, 286 }, { 127, 286 },
	{ 153, 286 }, { 179, 286 }, { 205, 286 }, { 231, 286 }, { 257, 286 },
	{ 283, 286 }, { 309, 286 }, { 335, 286 }, { 361, 286 }, { 387, 286 },
	{ 413, 286 }, { 439, 286 }, { 465, 286 }, { 491, 286 }, { 517, 286 },
	{ 543, 286 }, { 569, 286 }, { 595, 286 }, { 621, 286 }, { 647, 286 },

	{  23, 306 }, {  49, 306 }, {  75, 306 },               { 127, 306 },
	{ 153, 306 }, { 179, 306 }, { 205, 306 }, { 231, 306 },
	{ 283, 306 }, { 309, 306 }, { 335, 306 }, { 361, 306 }, { 387, 306 },
	{ 413, 306 },               { 465, 306 }, { 491, 306 }, { 517, 306 },
	{ 543, 306 }, { 569, 306 }, { 595, 306 }, { 621, 306 }, { 647, 306 },

	{  23, 326 }, {  49, 326 }, {  75, 326 }, { 101, 326 }, { 127, 326 },
	{ 153, 326 },               { 205, 326 }, { 231, 326 },
	{ 283, 326 }, { 309, 326 }, { 335, 326 }, { 361, 326 }, { 387, 326 },
	{ 413, 326 }, { 439, 326 }, { 465, 326 }, { 491, 326 }, { 517, 326 },
	{ 543, 326 }, { 569, 326 }, { 595, 326 }, { 621, 326 }, { 647, 326 },

	{  23, 346 }, {  49, 346 }, {  75, 346 }, { 101, 346 }, { 127, 346 },
	{ 153, 346 },               { 205, 346 }, { 231, 346 }, { 257, 346 },
	{ 283, 346 }, { 309, 346 }, { 335, 346 }, { 361, 346 }, { 387, 346 },
	{ 413, 346 }, { 439, 346 }, { 465, 346 },               { 517, 346 },
	{ 543, 346 }, { 569, 346 }, { 595, 346 }, { 621, 346 }, { 647, 346 },

	{  23, 366 }, {  49, 366 }, {  75, 366 }, { 101, 366 }, { 127, 366 },
	{ 153, 366 }, { 179, 366 }, { 205, 366 }, { 231, 366 }, { 257, 366 },
	              { 309, 366 }, { 335, 366 }, { 361, 366 }, { 387, 366 },
	{ 413, 366 }, { 439, 366 }, { 465, 366 }, { 491, 366 }, { 517, 366 },
	{ 543, 366 }, { 569, 366 }, { 595, 366 }, { 621, 366 }, { 647, 366 },

	{  23, 386 }, {  49, 386 },               { 101, 386 }, { 127, 386 },
	{ 153, 386 }, { 179, 386 }, { 205, 386 }, { 231, 386 }, { 257, 386 },
	{ 283, 386 }, { 309, 386 }, { 335, 386 }, { 361, 386 }, { 387, 386 },
	{ 413, 386 }, { 439, 386 },               { 491, 386 }, { 517, 386 }
};

/*** Used with CurTypeBlocks(). ***/
int iPillarOne;
int iWallOne;
int iGateOne;
int iLavaOne;
int iDoorTopOne;
int iTorchOnSpaceOne;
int iTorchOnSpaceTwo;
int iTorchOnSpaceThree;
int iTorchOFThree;
int iSpaceTwo[5 + 2];
int iFloorTwo[5 + 2];
int iPillarTwo[5 + 2];
int iWallTwo[5 + 2];
int iGateTwo[5 + 2];
int iTorchOFTwo[5 + 2];
int iDoorTopTwo[5 + 2];

/*** locations; PoP1 ***/
SDL_Texture *imgd0_0[2 + 2];
SDL_Texture *imgp0_0[2 + 2];
SDL_Texture *imgd0_1[2 + 2];
SDL_Texture *imgp0_1[2 + 2];
SDL_Texture *imgd0_2[2 + 2];
SDL_Texture *imgp0_2[2 + 2];
SDL_Texture *imgd0_3[2 + 2];
SDL_Texture *imgp0_3[2 + 2];
SDL_Texture *imgd0_255[2 + 2];
SDL_Texture *imgp0_255[2 + 2];
SDL_Texture *imgd1_0[2 + 2];
SDL_Texture *imgp1_0[2 + 2];
SDL_Texture *imgd1_1[2 + 2];
SDL_Texture *imgp1_1[2 + 2];
SDL_Texture *imgd1_2[2 + 2];
SDL_Texture *imgp1_2[2 + 2];
SDL_Texture *imgd1_3[2 + 2];
SDL_Texture *imgp1_3[2 + 2];
SDL_Texture *imgd1_255[2 + 2];
SDL_Texture *imgp1_255[2 + 2];
SDL_Texture *imgd2_0[2 + 2];
SDL_Texture *imgp2_0[2 + 2];
SDL_Texture *imgd2_1[2 + 2];
SDL_Texture *imgp2_1[2 + 2];
SDL_Texture *imgd2_2[2 + 2];
SDL_Texture *imgp2_2[2 + 2];
SDL_Texture *imgd2_3[2 + 2];
SDL_Texture *imgp2_3[2 + 2];
SDL_Texture *imgd2_4[2 + 2];
SDL_Texture *imgp2_4[2 + 2];
SDL_Texture *imgd2_5[2 + 2];
SDL_Texture *imgp2_5[2 + 2];
SDL_Texture *imgd2_6[2 + 2];
SDL_Texture *imgp2_6[2 + 2];
SDL_Texture *imgd2_7[2 + 2];
SDL_Texture *imgp2_7[2 + 2];
SDL_Texture *imgd2_8[2 + 2];
SDL_Texture *imgp2_8[2 + 2];
SDL_Texture *imgd2_9[2 + 2];
SDL_Texture *imgp2_9[2 + 2];
SDL_Texture *imgd3_0[2 + 2];
SDL_Texture *imgp3_0[2 + 2];
SDL_Texture *imgd4_0[2 + 2];
SDL_Texture *imgp4_0[2 + 2];
SDL_Texture *imgd4_1[2 + 2];
SDL_Texture *imgp4_1[2 + 2];
SDL_Texture *imgd5_0[2 + 2];
SDL_Texture *imgp5_0[2 + 2];
SDL_Texture *imgd6[2 + 2];
SDL_Texture *imgp6[2 + 2];
SDL_Texture *imgd7_0[2 + 2];
SDL_Texture *imgp7_0[2 + 2];
SDL_Texture *imgd7_1[2 + 2];
SDL_Texture *imgp7_1[2 + 2];
SDL_Texture *imgd7_2[2 + 2];
SDL_Texture *imgp7_2[2 + 2];
SDL_Texture *imgd7_3[2 + 2];
SDL_Texture *imgp7_3[2 + 2];
SDL_Texture *imgd8_0[2 + 2];
SDL_Texture *imgp8_0[2 + 2];
SDL_Texture *imgd9_0[2 + 2];
SDL_Texture *imgp9_0[2 + 2];
SDL_Texture *imgd10_0[2 + 2];
SDL_Texture *imgp10_0[2 + 2];
SDL_Texture *imgd10_1[2 + 2];
SDL_Texture *imgp10_1[2 + 2];
SDL_Texture *imgd10_2[2 + 2];
SDL_Texture *imgp10_2[2 + 2];
SDL_Texture *imgd10_3[2 + 2];
SDL_Texture *imgp10_3[2 + 2];
SDL_Texture *imgd10_4[2 + 2];
SDL_Texture *imgp10_4[2 + 2];
SDL_Texture *imgd10_5[2 + 2];
SDL_Texture *imgp10_5[2 + 2];
SDL_Texture *imgd10_6[2 + 2];
SDL_Texture *imgp10_6[2 + 2];
SDL_Texture *imgd11_0[2 + 2];
SDL_Texture *imgp11_0[2 + 2];
SDL_Texture *imgd12_0[2 + 2];
SDL_Texture *imgp12_0[2 + 2];
SDL_Texture *imgd12_1[2 + 2];
SDL_Texture *imgp12_1[2 + 2];
SDL_Texture *imgd12_2[2 + 2];
SDL_Texture *imgp12_2[2 + 2];
SDL_Texture *imgd12_3[2 + 2];
SDL_Texture *imgp12_3[2 + 2];
SDL_Texture *imgd12_4[2 + 2];
SDL_Texture *imgp12_4[2 + 2];
SDL_Texture *imgd12_5[2 + 2];
SDL_Texture *imgp12_5[2 + 2];
SDL_Texture *imgd12_6[2 + 2];
SDL_Texture *imgp12_6[2 + 2];
SDL_Texture *imgd12_7[2 + 2];
SDL_Texture *imgp12_7[2 + 2];
SDL_Texture *imgd13_0[2 + 2];
SDL_Texture *imgp13_0[2 + 2];
SDL_Texture *imgd14_0[2 + 2];
SDL_Texture *imgp14_0[2 + 2];
SDL_Texture *imgd15[2 + 2];
SDL_Texture *imgp15[2 + 2];
SDL_Texture *imgd16_0[2 + 2];
SDL_Texture *imgp16_0[2 + 2];
SDL_Texture *imgd17_0[2 + 2];
SDL_Texture *imgp17_0[2 + 2];
SDL_Texture *imgd18_0[2 + 2];
SDL_Texture *imgp18_0[2 + 2];
SDL_Texture *imgd18_1[2 + 2];
SDL_Texture *imgp18_1[2 + 2];
SDL_Texture *imgd18_2[2 + 2];
SDL_Texture *imgp18_2[2 + 2];
SDL_Texture *imgd18_3[2 + 2];
SDL_Texture *imgp18_3[2 + 2];
SDL_Texture *imgd18_4[2 + 2];
SDL_Texture *imgp18_4[2 + 2];
SDL_Texture *imgd18_5[2 + 2];
SDL_Texture *imgp18_5[2 + 2];
SDL_Texture *imgd19_0[2 + 2];
SDL_Texture *imgp19_0[2 + 2];
SDL_Texture *imgd20_0[2 + 2];
SDL_Texture *imgp20_0[2 + 2];
SDL_Texture *imgd20_1[2 + 2];
SDL_Texture *imgp20_1[2 + 2];
SDL_Texture *imgd21_0[2 + 2];
SDL_Texture *imgp21_0[2 + 2];
SDL_Texture *imgd22_0[2 + 2];
SDL_Texture *imgp22_0[2 + 2];
SDL_Texture *imgd23_0[2 + 2];
SDL_Texture *imgp23_0[2 + 2];
SDL_Texture *imgd24_0[2 + 2];
SDL_Texture *imgp24_0[2 + 2];
SDL_Texture *imgd25_0[2 + 2];
SDL_Texture *imgp25_0[2 + 2];
SDL_Texture *imgd26_0[2 + 2];
SDL_Texture *imgp26_0[2 + 2];
SDL_Texture *imgd27_0[2 + 2];
SDL_Texture *imgp27_0[2 + 2];
SDL_Texture *imgd28_0[2 + 2];
SDL_Texture *imgp28_0[2 + 2];
SDL_Texture *imgd29_0[2 + 2];
SDL_Texture *imgp29_0[2 + 2];
SDL_Texture *imgd30_0[2 + 2];
SDL_Texture *imgp30_0[2 + 2];
SDL_Texture *imgd43_0[2 + 2];
SDL_Texture *imgp43_0[2 + 2];
SDL_Texture *spriteflamed1;
SDL_Texture *spriteflamed2;
SDL_Texture *spriteflamed3;
SDL_Texture *spriteflamed4;
SDL_Texture *spriteflamep1;
SDL_Texture *spriteflamep2;
SDL_Texture *spriteflamep3;
SDL_Texture *spriteflamep4;
SDL_Texture *spritechomperd;
SDL_Texture *spritechomperdsel;
SDL_Texture *spritechomperp;
SDL_Texture *spritechomperpsel;
SDL_Texture *spriteswordd;
SDL_Texture *spritesworddsel;
SDL_Texture *spriteswordp;
SDL_Texture *spriteswordpsel;
SDL_Texture *imgp26_0_wl[2 + 2];

/*** locations; native ***/
SDL_Texture *imgd0_4[2 + 2];
SDL_Texture *imgp0_4[2 + 2];
SDL_Texture *imgd0_5[2 + 2];
SDL_Texture *imgp0_5[2 + 2];
SDL_Texture *imgd0_12[2 + 2];
SDL_Texture *imgp0_12[2 + 2];
SDL_Texture *imgd0_13[2 + 2];
SDL_Texture *imgp0_13[2 + 2];
SDL_Texture *imgd0_50[2 + 2];
SDL_Texture *imgp0_50[2 + 2];
SDL_Texture *imgd0_51[2 + 2];
SDL_Texture *imgp0_51[2 + 2];
SDL_Texture *imgd0_52[2 + 2];
SDL_Texture *imgp0_52[2 + 2];
SDL_Texture *imgd0_53[2 + 2];
SDL_Texture *imgp0_53[2 + 2];
SDL_Texture *imgd1_4[2 + 2];
SDL_Texture *imgp1_4[2 + 2];
SDL_Texture *imgd1_5[2 + 2];
SDL_Texture *imgp1_5[2 + 2];
SDL_Texture *imgd1_6[2 + 2];
SDL_Texture *imgp1_6[2 + 2];
SDL_Texture *imgd1_7[2 + 2];
SDL_Texture *imgp1_7[2 + 2];
SDL_Texture *imgd1_8[2 + 2];
SDL_Texture *imgp1_8[2 + 2];
SDL_Texture *imgd1_9[2 + 2];
SDL_Texture *imgp1_9[2 + 2];
SDL_Texture *imgd1_13[2 + 2];
SDL_Texture *imgp1_13[2 + 2];
SDL_Texture *imgd1_14[2 + 2];
SDL_Texture *imgp1_14[2 + 2];
SDL_Texture *imgd1_50[2 + 2];
SDL_Texture *imgp1_50[2 + 2];
SDL_Texture *imgd1_51[2 + 2];
SDL_Texture *imgp1_51[2 + 2];
SDL_Texture *imgd1_52[2 + 2];
SDL_Texture *imgp1_52[2 + 2];
SDL_Texture *imgd1_53[2 + 2];
SDL_Texture *imgp1_53[2 + 2];
SDL_Texture *imgd19[2 + 2];
SDL_Texture *imgp19[2 + 2];
SDL_Texture *imgd20_4[2 + 2];
SDL_Texture *imgp20_4[2 + 2];
SDL_Texture *imgd20_6[2 + 2];
SDL_Texture *imgp20_6[2 + 2];
SDL_Texture *imgd20_12[2 + 2];
SDL_Texture *imgp20_12[2 + 2];
SDL_Texture *imgd20_14[2 + 2];
SDL_Texture *imgp20_14[2 + 2];
SDL_Texture *imgd23[2 + 2];
SDL_Texture *imgp23[2 + 2];
SDL_Texture *imgd24[2 + 2];
SDL_Texture *imgp24[2 + 2];
SDL_Texture *imgd30[2 + 2];
SDL_Texture *imgp30[2 + 2];
SDL_Texture *imgd31_0[2 + 2];
SDL_Texture *imgp31_0[2 + 2];

/*** locations; rooftops, desert, final ***/
SDL_Texture *imgo0[2 + 2];
SDL_Texture *imgo1[2 + 2];
SDL_Texture *imgo20[2 + 2];
SDL_Texture *imgo3[2 + 2];
SDL_Texture *imgo37[2 + 2];
SDL_Texture *imgo38[2 + 2];
SDL_Texture *imgo39[2 + 2];
SDL_Texture *imgo4[2 + 2];
SDL_Texture *imgo28[2 + 2];
SDL_Texture *imgo29[2 + 2];
SDL_Texture *imgo30[2 + 2];
SDL_Texture *imgo10_32[2 + 2];
SDL_Texture *imgo31[2 + 2];
SDL_Texture *imgo40[2 + 2];
SDL_Texture *imgo41[2 + 2];
SDL_Texture *imgo2[2 + 2];
SDL_Texture *imgo5[2 + 2];
SDL_Texture *imgo6[2 + 2];
SDL_Texture *imgo7_0[2 + 2];
SDL_Texture *imgo7_1[2 + 2];
SDL_Texture *imgo7_2[2 + 2];
SDL_Texture *imgo7_3[2 + 2];
SDL_Texture *imgo8[2 + 2];
SDL_Texture *imgo9[2 + 2];
SDL_Texture *imgo10_0[2 + 2];
SDL_Texture *imgo10_64[2 + 2];
SDL_Texture *imgo10_96[2 + 2];
SDL_Texture *imgo10_128[2 + 2];
SDL_Texture *imgo10_160[2 + 2];
SDL_Texture *imgo10_192[2 + 2];
SDL_Texture *imgo10_224[2 + 2];
SDL_Texture *imgo11[2 + 2];
SDL_Texture *imgo12[2 + 2];
SDL_Texture *imgo13[2 + 2];
SDL_Texture *imgo14[2 + 2];
SDL_Texture *imgo15[2 + 2];
SDL_Texture *imgo16[2 + 2];
SDL_Texture *imgo17[2 + 2];
SDL_Texture *imgo18[2 + 2];
SDL_Texture *imgo19[2 + 2];
SDL_Texture *imgo21[2 + 2];
SDL_Texture *imgo22_0[2 + 2];
SDL_Texture *imgo22_1[2 + 2];
SDL_Texture *imgo23[2 + 2];
SDL_Texture *imgo24[2 + 2];
SDL_Texture *imgo25[2 + 2];
SDL_Texture *imgo26[2 + 2];
SDL_Texture *imgo27[2 + 2];
SDL_Texture *imgo32[2 + 2];
SDL_Texture *imgo33[2 + 2];
SDL_Texture *imgo34[2 + 2];
SDL_Texture *imgo35[2 + 2];
SDL_Texture *imgo36[2 + 2];
SDL_Texture *imgo43[2 + 2];
SDL_Texture *imgo44[2 + 2];

/*** locations; caverns ***/
SDL_Texture *imgc0_0[2 + 2];
SDL_Texture *imgc0_1[2 + 2];
SDL_Texture *imgc0_2[2 + 2];
SDL_Texture *imgc0_3[2 + 2];
SDL_Texture *imgc0_4[2 + 2];
SDL_Texture *imgc1_0[2 + 2];
SDL_Texture *imgc1_1[2 + 2];
SDL_Texture *imgc1_2[2 + 2];
SDL_Texture *imgc2_0[2 + 2];
SDL_Texture *imgc2_5[2 + 2];
SDL_Texture *imgc3[2 + 2];
SDL_Texture *imgc4_0[2 + 2];
SDL_Texture *imgc4_100[2 + 2];
SDL_Texture *imgc4_200[2 + 2];
SDL_Texture *imgc8_0[2 + 2];
SDL_Texture *imgc8_1[2 + 2];
SDL_Texture *imgc8_2[2 + 2];
SDL_Texture *imgc9[2 + 2];
SDL_Texture *imgc10_0[2 + 2];
SDL_Texture *imgc10_128[2 + 2];
SDL_Texture *imgc10_160[2 + 2];
SDL_Texture *imgc10_192[2 + 2];
SDL_Texture *imgc10_224[2 + 2];
SDL_Texture *imgc10_32[2 + 2];
SDL_Texture *imgc10_64[2 + 2];
SDL_Texture *imgc10_96[2 + 2];
SDL_Texture *imgc11_0[2 + 2];
SDL_Texture *imgc11_128[2 + 2];
SDL_Texture *imgc14_0[2 + 2];
SDL_Texture *imgc14_1[2 + 2];
SDL_Texture *imgc14_2[2 + 2];
SDL_Texture *imgc16[2 + 2];
SDL_Texture *imgc17_0[2 + 2];
SDL_Texture *imgc17_21[2 + 2];
SDL_Texture *imgc17_42[2 + 2];
SDL_Texture *imgc18[2 + 2];
SDL_Texture *imgc19[2 + 2];
SDL_Texture *imgc20_0[2 + 2];
SDL_Texture *imgc20_1[2 + 2];
SDL_Texture *imgc20_2[2 + 2];
SDL_Texture *imgc20_3[2 + 2];
SDL_Texture *imgc20_4[2 + 2];
SDL_Texture *imgc20_5[2 + 2];
SDL_Texture *imgc20_6[2 + 2];
SDL_Texture *imgc20_7[2 + 2];
SDL_Texture *imgc20_8[2 + 2];
SDL_Texture *imgc20_9[2 + 2];
SDL_Texture *imgc20_10[2 + 2];
SDL_Texture *imgc20_128[2 + 2];
SDL_Texture *imgc20_129[2 + 2];
SDL_Texture *imgc20_130[2 + 2];
SDL_Texture *imgc20_131[2 + 2];
SDL_Texture *imgc20_132[2 + 2];
SDL_Texture *imgc20_133[2 + 2];
SDL_Texture *imgc20_134[2 + 2];
SDL_Texture *imgc20_135[2 + 2];
SDL_Texture *imgc20_136[2 + 2];
SDL_Texture *imgc20_137[2 + 2];
SDL_Texture *imgc20_138[2 + 2];
SDL_Texture *imgc23[2 + 2];
SDL_Texture *imgc24[2 + 2];
SDL_Texture *imgc28[2 + 2];
SDL_Texture *imgc32[2 + 2];
SDL_Texture *imgc33[2 + 2];
SDL_Texture *imgc34_E_0[2 + 2];
SDL_Texture *imgc34_E_8[2 + 2];
SDL_Texture *imgc35[2 + 2];
SDL_Texture *imgc36[2 + 2];
SDL_Texture *imgc44[2 + 2];
SDL_Texture *spriteflamec1;
SDL_Texture *spriteflamec2;

/*** locations; ruins ***/
SDL_Texture *imgr0[2 + 2];
SDL_Texture *imgr1_0[2 + 2];
SDL_Texture *imgr1_1[2 + 2];
SDL_Texture *imgr1_2[2 + 2];
SDL_Texture *imgr1_3[2 + 2];
SDL_Texture *imgr2[2 + 2];
SDL_Texture *imgr3_0[2 + 2];
SDL_Texture *imgr3_1[2 + 2];
SDL_Texture *imgr3_2[2 + 2];
SDL_Texture *imgr4_0[2 + 2];
SDL_Texture *imgr4_100[2 + 2];
SDL_Texture *imgr4_200[2 + 2];
SDL_Texture *imgr5_E_0[2 + 2];
SDL_Texture *imgr5_E_8[2 + 2];
SDL_Texture *imgr6_E_0[2 + 2];
SDL_Texture *imgr6_E_8[2 + 2];
SDL_Texture *imgr7_0[2 + 2];
SDL_Texture *imgr7_1[2 + 2];
SDL_Texture *imgr7_2[2 + 2];
SDL_Texture *imgr7_3[2 + 2];
SDL_Texture *imgr8[2 + 2];
SDL_Texture *imgr9[2 + 2];
SDL_Texture *imgr10_0[2 + 2];
SDL_Texture *imgr10_128[2 + 2];
SDL_Texture *imgr10_160[2 + 2];
SDL_Texture *imgr10_192[2 + 2];
SDL_Texture *imgr10_224[2 + 2];
SDL_Texture *imgr10_32[2 + 2];
SDL_Texture *imgr10_64[2 + 2];
SDL_Texture *imgr10_96[2 + 2];
SDL_Texture *imgr11[2 + 2];
SDL_Texture *imgr12_0[2 + 2];
SDL_Texture *imgr12_128[2 + 2];
SDL_Texture *imgr12_160[2 + 2];
SDL_Texture *imgr12_32[2 + 2];
SDL_Texture *imgr13_0[2 + 2];
SDL_Texture *imgr13_32[2 + 2];
SDL_Texture *imgr14_16[2 + 2];
SDL_Texture *imgr14_32[2 + 2];
SDL_Texture *imgr14_64[2 + 2];
SDL_Texture *imgr15_0[2 + 2];
SDL_Texture *imgr15_1[2 + 2];
SDL_Texture *imgr15_2[2 + 2];
SDL_Texture *imgr15_3[2 + 2];
SDL_Texture *imgr16[2 + 2];
SDL_Texture *imgr17_0[2 + 2];
SDL_Texture *imgr17_21[2 + 2];
SDL_Texture *imgr17_42[2 + 2];
SDL_Texture *imgr18[2 + 2];
SDL_Texture *imgr20_0[2 + 2];
SDL_Texture *imgr20_1[2 + 2];
SDL_Texture *imgr20_2[2 + 2];
SDL_Texture *imgr20_4[2 + 2];
SDL_Texture *imgr20_5[2 + 2];
SDL_Texture *imgr20_6[2 + 2];
SDL_Texture *imgr20_8[2 + 2];
SDL_Texture *imgr20_9[2 + 2];
SDL_Texture *imgr20_10[2 + 2];
SDL_Texture *imgr20_12[2 + 2];
SDL_Texture *imgr20_13[2 + 2];
SDL_Texture *imgr20_14[2 + 2];
SDL_Texture *imgr21[2 + 2];
SDL_Texture *imgr22_1[2 + 2];
SDL_Texture *imgr22_2[2 + 2];

/*** locations; temple ***/
SDL_Texture *imgt0[2 + 2];
SDL_Texture *imgt1_0[2 + 2];
SDL_Texture *imgt1_1[2 + 2];
SDL_Texture *imgt2_0[2 + 2];
SDL_Texture *imgt2_5[2 + 2];
SDL_Texture *imgt3_0[2 + 2];
SDL_Texture *imgt3_1[2 + 2];
SDL_Texture *imgt4_0[2 + 2];
SDL_Texture *imgt4_100[2 + 2];
SDL_Texture *imgt4_200[2 + 2];
SDL_Texture *imgt5_E_0[2 + 2];
SDL_Texture *imgt5_E_8[2 + 2];
SDL_Texture *imgt6_E_0[2 + 2];
SDL_Texture *imgt6_E_8[2 + 2];
SDL_Texture *imgt8[2 + 2];
SDL_Texture *imgt9[2 + 2];
SDL_Texture *imgt10_0[2 + 2];
SDL_Texture *imgt10_128[2 + 2];
SDL_Texture *imgt10_160[2 + 2];
SDL_Texture *imgt10_192[2 + 2];
SDL_Texture *imgt10_224[2 + 2];
SDL_Texture *imgt10_32[2 + 2];
SDL_Texture *imgt10_64[2 + 2];
SDL_Texture *imgt10_96[2 + 2];
SDL_Texture *imgt11[2 + 2];
SDL_Texture *imgt12_0[2 + 2];
SDL_Texture *imgt12_128[2 + 2];
SDL_Texture *imgt12_160[2 + 2];
SDL_Texture *imgt12_32[2 + 2];
SDL_Texture *imgt13_0[2 + 2];
SDL_Texture *imgt13_32[2 + 2];
SDL_Texture *imgt14_0[2 + 2];
SDL_Texture *imgt14_1[2 + 2];
SDL_Texture *imgt16[2 + 2];
SDL_Texture *imgt17_0[2 + 2];
SDL_Texture *imgt17_21[2 + 2];
SDL_Texture *imgt17_42[2 + 2];
SDL_Texture *imgt18[2 + 2];
SDL_Texture *imgt19[2 + 2];
SDL_Texture *imgt20_0[2 + 2];
SDL_Texture *imgt20_1[2 + 2];
SDL_Texture *imgt20_2[2 + 2];
SDL_Texture *imgt25_0[2 + 2];
SDL_Texture *imgt25_1[2 + 2];
SDL_Texture *imgt25_2[2 + 2];
SDL_Texture *imgt26[2 + 2];
SDL_Texture *imgt32[2 + 2];
SDL_Texture *spriteflamet1;
SDL_Texture *spriteflamet2;

/*** locations; PoP1 for SNES ***/
SDL_Texture *imgtilesblue[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilesfawn[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilessilver[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtileslava[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilesgreen[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilesumber[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilesmarble[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtileshallway[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilesjaffar[MAX_TILES + 2][2 + 2];
SDL_Texture *imgtilesintro[MAX_TILES + 2][2 + 2];
char sTileBlocksBlue[MAX_TILES + 2][20 + 2];
char sTileBlocksFawn[MAX_TILES + 2][20 + 2];
char sTileBlocksSilver[MAX_TILES + 2][20 + 2];
char sTileBlocksLava[MAX_TILES + 2][20 + 2];
char sTileBlocksGreen[MAX_TILES + 2][20 + 2];
char sTileBlocksUmber[MAX_TILES + 2][20 + 2];
char sTileBlocksMarble[MAX_TILES + 2][20 + 2];
char sTileBlocksHallway[MAX_TILES + 2][20 + 2];
char sTileBlocksJaffar[MAX_TILES + 2][20 + 2];
char sTileBlocksIntro[MAX_TILES + 2][20 + 2];
int iTilesBlue;
int iTilesFawn;
int iTilesSilver;
int iTilesLava;
int iTilesGreen;
int iTilesUmber;
int iTilesMarble;
int iTilesHallway;
int iTilesJaffar;
int iTilesIntro;

/*** PoP1 guards ***/
SDL_Texture *imggdb[2 + 2];
SDL_Texture *imgggy[2 + 2];
SDL_Texture *imgglp[2 + 2];
SDL_Texture *imggoy[2 + 2];
SDL_Texture *imggpb[2 + 2];
SDL_Texture *imggrp[2 + 2];
SDL_Texture *imggyo[2 + 2];
SDL_Texture *imgguc[2 + 2];
SDL_Texture *imgskel[2 + 2];
SDL_Texture *imgfat[2 + 2];
SDL_Texture *imgjaffar[2 + 2];
SDL_Texture *imgshadow[2 + 2];

/*** PoP1 guards, selected ***/
SDL_Texture *imggsel[2 + 2];
SDL_Texture *imgskelsel[2 + 2];
SDL_Texture *imgfatsel[2 + 2];
SDL_Texture *imgjaffarsel[2 + 2];
SDL_Texture *imgshadowsel[2 + 2];

/*** PoP2 guards ***/
SDL_Texture *imgbirdman[2 + 2];
SDL_Texture *imgfakeprince[2 + 2];
SDL_Texture *imgguardblack[2 + 2];
SDL_Texture *imgguardblue[2 + 2];
SDL_Texture *imgguardred[2 + 2];
SDL_Texture *imgheadlong[2 + 2];
SDL_Texture *imgheadshort[2 + 2];
SDL_Texture *imgskelawake[2 + 2];
SDL_Texture *imgskelawakes[2 + 2];
SDL_Texture *imgskelawakessws[2 + 2];
SDL_Texture *imgskelsleeps[2 + 2];
SDL_Texture *imgsnake[2 + 2];
SDL_Texture *imgsword[2 + 2];

/*** PoP1 for SNES guards (regular and selected) ***/
SDL_Texture *imgsg02[2 + 2], *imgsg02sel[2 + 2];
SDL_Texture *imgsg03[2 + 2], *imgsg03sel[2 + 2];
SDL_Texture *imgsg04[2 + 2], *imgsg04sel[2 + 2];
SDL_Texture *imgsg05[2 + 2], *imgsg05sel[2 + 2];
SDL_Texture *imgsg06[2 + 2], *imgsg06sel[2 + 2];
SDL_Texture *imgsg07[2 + 2], *imgsg07sel[2 + 2];
SDL_Texture *imgsg08[2 + 2], *imgsg08sel[2 + 2];
SDL_Texture *imgsg09[2 + 2], *imgsg09sel[2 + 2];
SDL_Texture *imgsg0a[2 + 2], *imgsg0asel[2 + 2];
SDL_Texture *imgsg0b[2 + 2], *imgsg0bsel[2 + 2];
SDL_Texture *imgsg0c[2 + 2], *imgsg0csel[2 + 2];
SDL_Texture *imgsg0d[2 + 2], *imgsg0dsel[2 + 2];
SDL_Texture *imgsg0e[2 + 2], *imgsg0esel[2 + 2];
SDL_Texture *imgsg0f[2 + 2], *imgsg0fsel[2 + 2];
SDL_Texture *imgsg10[2 + 2], *imgsg10sel[2 + 2];
SDL_Texture *imgsg11[2 + 2], *imgsg11sel[2 + 2];
SDL_Texture *imgsg12[2 + 2], *imgsg12sel[2 + 2];
SDL_Texture *imgsg13[2 + 2], *imgsg13sel[2 + 2];

/*** various ***/
SDL_Texture *imgunk[2 + 2], *imgup_0, *imgup_1, *imgdown_0, *imgdown_1;
SDL_Texture *imgleft_0, *imgleft_1, *imgright_0, *imgright_1, *imgroomson_0;
SDL_Texture *imgroomson_1, *imgroomsoff, *imgeventson_0, *imgeventson_1;
SDL_Texture *imgeventsoff, *imgsaveoff, *imgsoffp, *imgsaveon_0, *imgsaveon_1;
SDL_Texture *imgquit_0, *imgquit_1, *imgevents, *imgeventu;
SDL_Texture *imgchkb, *imgchkg;
SDL_Texture *imgblack, *imghourglass, *imgprevon_0, *imgprevon_1;
SDL_Texture *imghourglasssprite, *imgsandsprite, *imgstatusbarsprite;
SDL_Texture *imgnexton_0, *imgnexton_1, *imgbar;
SDL_Texture *extras_0, *extras_1, *extras_2, *extras_3, *extras_4;
SDL_Texture *extras_5, *extras_6, *extras_7, *extras_8;
SDL_Texture *extras_9, *extras_10;
SDL_Texture *imgudno, *imglrno, *imgudnonfo, *imgkidr[2 + 2], *imgkidl[2 + 2];
SDL_Texture *imgkidrr[2 + 2], *imgkidlr[2 + 2], *imggs[2 + 2];
SDL_Texture *imgprevoff, *imgnextoff, *imgrl, *imgrl2, *imgbrl3;
SDL_Texture *imgsrc, *imgsrs, *imgsrm, *imgsrp, *imgsrb, *imgsro;
SDL_Texture *imgfadedl, *imgfadeds, *imgpopup, *imgok[2 + 2], *imgsave[2 + 2];
SDL_Texture *imgpopup_yn, *imgyes[2 + 2], *imgno[2 + 2], *imghelp, *imgexe;
SDL_Texture *imgexepacked, *imgexemusicyes, *imgexemusicno;
SDL_Texture *imgexehazeyes, *imgexehazeno, *imgexeskeldis, *imgexetab;
SDL_Texture *imgexedetails, *imgexepacked2, *imgexef3, *imgexepacked3;
SDL_Texture *imgexef4, *imgexef5;
SDL_Texture *imgexeactionr, *imgexeactionf, *imgexeactionb;
SDL_Texture *imgexeactionu, *imgexeactiond, *imgexeactionj;
SDL_Texture *imgexeactions, *imgexeactionh, *imgexeactione;
SDL_Texture *imgnomarker, *imgredp, *imgkcolors, *imgkcolorsb, *imgkcolorsw;
SDL_Texture *imgkcolorsr, *imgkcolorsl, *imgkcolorsf;
SDL_Texture *imgdungeon, *imgpalace, *imgeventh, *imgclose_0, *imgclose_1;
SDL_Texture *imgback_0, *imgback_1, *imgguards_0, *imgguards_1;
SDL_Texture *imgborderr, *imgborderb, *imgborders, *imgborderbl, *imgbordersl;
SDL_Texture *imgdother, *imgdjaffar, *imgdguards, *imgprincew;
SDL_Texture *imgbroomson_0, *imgbroomson_1, *imgbroomsoff, *imgbrl, *imgbrl2;
SDL_Texture *imgcustoma0, *imgcustomi0, *imgcustoma1, *imgcustomi1, *imgcustom;
SDL_Texture *imgcustoms, *imgl21warn, *imgstooltip, *imgzsnes, *imgjtooltip;
SDL_Texture *imgcustom_0, *imgcustom_1, *imgclosebig_0, *imgclosebig_1;
SDL_Texture *imgoth, *imgcaverns, *imgruins, *imgruins_back;
SDL_Texture *imgtemple, *imgtemple_back, *imgguards;
SDL_Texture *imgguard_row, *imgguard_entry;
SDL_Texture *imgfadeddg, *imgfadedsgl, *imgfadedsgr, *imgxtooltip, *imgl10warn;
SDL_Texture *imggw_255, *imggw_2;
SDL_Texture *imggw_5, *imggw_7, *imggw_0, *imggw_dynamic;
SDL_Texture *imgsb, *imgsbs, *imghb, *imghc;
SDL_Texture *imgincomingl[10 + 2], *imgincomingr[10 + 2];
SDL_Texture *imgmusic_0, *imgmusic_1, *imgmusic, *imgmusic_note;
SDL_Texture *imgm_all_0, *imgm_all_1, *imgm_none_0, *imgm_none_1;
SDL_Texture *imgm_left_0, *imgm_left_1, *imgm_right_0, *imgm_right_1;
SDL_Texture *imgm_top_0, *imgm_top_1, *imgm_middle_0, *imgm_middle_1;
SDL_Texture *imgm_bottom_0, *imgm_bottom_1, *imgm_invert_0, *imgm_invert_1;
SDL_Texture *imgee_0, *imgee_1, *imgec_0, *imgec_1, *imgdistort, *imgtooltip;
SDL_Texture *imgblue, *imgfawn, *imgsilver, *imglava, *imggreen;
SDL_Texture *imgumber, *imgmarble, *imghallway, *imgjaffart, *imgintro;
SDL_Texture *imgsnesback, *imganimback;
SDL_Texture *imgblueb, *imgfawnb, *imgsilverb, *imglavab, *imggreenb;
SDL_Texture *imgumberb, *imgmarbleb, *imghallwayb, *imgjaffarb, *imgintrob;
SDL_Texture *imgsnestemp, *imgtemp_0, *imgtemp_1, *imgcolor_0, *imgcolor_1;
SDL_Texture *imgtempb, *imgtempf, *imgtemps, *imgtempl, *imgtempg;
SDL_Texture *imgtempu, *imgtempm, *imgtemph, *imgtempj, *imgtempi;
SDL_Texture *imgautomatic, *imgautomaticsel;
SDL_Texture *imgautof[15 + 2], *imgautok[255 + 2], *imgautokunk;
SDL_Texture *imgjump, *imgjumpdis16, *imgjumpdis25, *imgjumpdis28;
SDL_Texture *imgjumpdis29, *imgseljump;
SDL_Texture *imghexeditor, *imgshb, *imgshg, *imgshj, *imgshf;
SDL_Texture *imgclosea[2 + 2];

/*** the rooms ***/
SDL_Texture *imgroom1, *imgroom2, *imgroom3, *imgroom4, *imgroom5, *imgroom6;
SDL_Texture *imgroom7, *imgroom8, *imgroom9, *imgroom10, *imgroom11;
SDL_Texture *imgroom12, *imgroom13, *imgroom14, *imgroom15, *imgroom16;
SDL_Texture *imgroom17, *imgroom18, *imgroom19, *imgroom20, *imgroom21;
SDL_Texture *imgroom22, *imgroom23, *imgroom24, *imgroom25, *imgroom26;
SDL_Texture *imgroom27, *imgroom28, *imgroom29, *imgroom30, *imgroom31;
SDL_Texture *imgroom32;

/*** PoP select ***/
SDL_Texture *imgpop, *imgpop1dis, *imgpop1off, *imgpop1on;
SDL_Texture *imgpop2dis, *imgpop2off, *imgpop2on, *imgprprob;
SDL_Texture *imgcontroller, *imgpop1snesdis, *imgpop1snesoff, *imgpop1sneson;
SDL_Texture *imgupgrade;

/*** PoP2 backgrounds ***/
SDL_Texture *backl1r1, *backl1r2, *backl1r3, *backl1r4, *backl1r5, *backl1r10;
SDL_Texture *backl1r11, *backl1r12, *backl1r15, *backl1r16, *backl1r19;
SDL_Texture *backl2r1, *backl2r2, *backl2r3, *backl14r1, *backl14r2;
SDL_Texture *backl14r3, *backl14r4, *backl14r5, *backl14r6, *backl14r7;
SDL_Texture *backl14r8, *backl6r27, *backl9r2, *backl9r11, *backl9r12;
SDL_Texture *backl9r13, *backl9r14, *backl9r15, *backl9r16, *backl13r4;
SDL_Texture *backl8r9;

SDL_Texture *crack1[2 + 2], *crack3[2 + 2], *crack4[2 + 2], *crack5[2 + 2];
SDL_Texture *crack6[2 + 2], *crack7[2 + 2], *crack8[2 + 2], *crack9[2 + 2];
SDL_Texture *crack10[2 + 2], *crack11[2 + 2], *crack12[2 + 2];
SDL_Texture *symbol16[2 + 2], *symbol32[2 + 2], *symbol48[2 + 2];

SDL_Texture *bottom1[2 + 2], *bottom2[2 + 2], *bottom3[2 + 2];
SDL_Texture *bottom4[2 + 2], *bottom5[2 + 2], *bottom6[2 + 2];
SDL_Texture *bottom7[2 + 2], *stalactite8[2 + 2], *stalactite16[2 + 2];
SDL_Texture *stalactite24[2 + 2], *stalactite32[2 + 2], *stalactite40[2 + 2];
SDL_Texture *stalactite48[2 + 2], *stalactite56[2 + 2];

SDL_Texture *templeb[31 + 2];
int iTempleBHeight[31 + 2];
SDL_Texture *ruinsb[31 + 2];
int iRuinsBHeight[31 + 2];
SDL_Texture *imghorse;
SDL_Texture *imgarrow;
SDL_Texture *imginvisible;
SDL_Texture *imgcurtainl, *imgcurtainr;
SDL_Texture *imggates;
SDL_Texture *imgexitl, *imgexitr, *imgexitu, *imgexitd;
SDL_Texture *imgcheckpl, *imgcheckpr, *imgcheckpu, *imgcheckpd;

/*** PoP1 for SNES backgrounds ***/
SDL_Texture *blueb[0x53 + 2];
SDL_Texture *fawnb[0x60 + 2];
SDL_Texture *silverb[0x36 + 2];
SDL_Texture *lavab[0x36 + 2];
SDL_Texture *greenb[0x62 + 2];
SDL_Texture *umberb[0x59 + 2];
SDL_Texture *marbleb[0x75 + 2];
SDL_Texture *hallwayb[0x21 + 2];
SDL_Texture *jaffarb[0x0f + 2];
SDL_Texture *introb[0x65 + 2];

/*** native ***/
SDL_Texture *imgnativeoff, *imgnativeon_0, *imgnativeon_1, *imgnative_f;
SDL_Texture *imgnativetab_0[12 + 2], *imgnativetab_1[12 + 2];
SDL_Texture *imgnativetab_0a[12 + 2], *imgnative;
SDL_Texture *imgnative_bb, *imgnative_bbl;
SDL_Texture *imgnative_d[12 + 2], *imgnative_p[12 + 2];
SDL_Texture *imgnative_s, *imgnative_m, *imgnative_b, *imgnative_y;
SDL_Texture *six_bit_rgb[0x3f + 2];

/*** playtest ***/
SDL_Texture *imgpt;
SDL_Texture *imgptdosboxdis, *imgptdosboxoff, *imgptdosboxon;
SDL_Texture *imgptsdlpopdis, *imgptsdlpopoff, *imgptsdlpopon;
SDL_Texture *imgptmininimdis, *imgptmininimoff, *imgptmininimon;
SDL_Texture *imgptnativeoff, *imgptnativeon;
SDL_Texture *imgptdosboxkey, *imgptsdlpopkey, *imgptmininimkey;

/*** Map window ***/
SDL_Texture *imgmapon_0, *imgmapon_1, *imgmapoff;
SDL_Texture *imggrid;
SDL_Texture *imgmap, *imgmapgrid, *imgmapseltile, *imgmappanel;
SDL_Texture *imgmini1[63 + 2][255 + 2]; /*** PoP1 for DOS ***/
SDL_Texture *imgmini3[48 + 2][255 + 2]; /*** PoP1 for SNES ***/
SDL_Texture *imgminiguard, *imgminiprince, *imgminihover, *imgminirelated;
SDL_Texture *imgminiunknown;
SDL_Texture *imgclosem[2 + 2];
SDL_Texture *imgzoom1on_0, *imgzoom1on_1, *imgzoom1off;
SDL_Texture *imgzoomfiton_0, *imgzoomfiton_1, *imgzoomfitoff;
SDL_Texture *imgzoominon_0, *imgzoominon_1, *imgzoominoff;
SDL_Texture *imgzoomouton_0, *imgzoomouton_1, *imgzoomoutoff;
SDL_Texture *imgarrowdoff, *imgarrowdon_0, *imgarrowdon_1;
SDL_Texture *imgarrowloff, *imgarrowlon_0, *imgarrowlon_1;
SDL_Texture *imgarrowroff, *imgarrowron_0, *imgarrowron_1;
SDL_Texture *imgarrowuoff, *imgarrowuon_0, *imgarrowuon_1;
SDL_Texture *imgbmrooma, *imgbmroomh;
SDL_Texture *imgchkbmap;

/*** Download ***/
SDL_Texture *imgdownload1[2 + 2];
SDL_Texture *imgdownload2[2 + 2];
SDL_Texture *imgdownload3[2 + 2];
SDL_Texture *imgdownloads[2 + 2];
SDL_Texture *imgdownloadm[2 + 2];

/*** text ***/
SDL_Texture *imgtext;
SDL_Texture *imgtextnone;
SDL_Texture *imgtexthover;

/*** kid button and screen ***/
SDL_Texture *imgkid;
SDL_Texture *imgkidp;
SDL_Texture *imgkidf;
SDL_Texture *imgkidfp1;
SDL_Texture *imgkidb;
SDL_Texture *imgkidbl;
SDL_Texture *imgkidbb;
SDL_Texture *imgkid0;
SDL_Texture *imgkid1;

int iMinX, iMaxX, iMinY, iMaxY, iStartRoomsX, iStartRoomsY;
int iDone[32 + 2]; /*** PoP1 only uses 24. ***/

struct sample {
	Uint8 *data;
	Uint32 dpos;
	Uint32 dlen;
} sounds[NUM_SOUNDS];

void CheckSSE (void);
void CheckLatest (void);
void CheckRequiredFiles (void);
void LoadPLV (char *sFileName);
void LoadXML (char *sFileName);
int GetResourceAddress (int iFd, int iResource);
void LoadSMC (int iLevel);
void SaveSMC (int iLevel);
void CreateVariousSNES (unsigned char *sVariousS);
void Decompress (int iFd, char *sWhat, int iNeed,
	unsigned char *sDecompressed);
int Compress (char *sWhat, int iNeed, unsigned char *sToCompress,
	unsigned char *sCompressed);
int EventInfo (int iNr, int iType);
int ReadFromFile (int iFd, char *sWhat, int iSize, unsigned char *sRetString);
int ReadLineFromFile (int iFd, char *sRetString, int iLtrim);
void GetAsEightBits (unsigned char cChar, char *sBinary);
int BitsToInt (char *sString);
void IntToBits (int iInt, char *sOutput, int iBits);
void GetForegroundAsName (char *sBinaryFore, char *sName);
void GetModifierAsName (int iFore, int iMod, char *sName);
char cShowDirection (int iDirection);
void ShowImage (int iThingOrRoom, int iModifier[], SDL_Renderer *screen,
	int iLocation, int iFromImageX, int iFromImageY,
	int iFromImageWidth, int iFromImageHeight);
void ShowImageBasic (SDL_Texture *img, int iX, int iY, char *sImageInfo,
	SDL_Renderer *screen, float fMultiply, int iXYScale);
void CmpPrep (char *sBlock, char *sCompare, SDL_Texture **imgcmp,
	SDL_Texture **imgshow);
int InArea (int iUpperLeftX, int iUpperLeftY,
	int iLowerRightX, int iLowerRightY);
int InAreaMap (int iUpperLeftX, int iUpperLeftY,
	int iLowerRightX, int iLowerRightY);
void PreventCPUEating (void);
void InitScreenAction (char *sAction);
void InitScreen (void);
void EventDoor (int iX, int iY);
void EventNext (int iNoNext);
void RunLevel (int iLevel);
void RunLevelS (int iLevel);
void RunLevelM (int iLevel);
void EventRoom (int iRoom);
void RemoveOldRoom (void);
void AddNewRoom (int iX, int iY, int iRoom);
void InitRooms (void);
int StartGame (void *unused);
int StartGameS (void *unused);
int StartGameM (void *unused);
int UPack (void *unused);
void Quit (void);
void ShowScreen (int iScreenS, SDL_Renderer *screen);
void Prev (int iCurLevel);
void Next (int iCurLevel);
void WhereToStart (void);
void CheckSides (int iRoom, int iX, int iY);
void ShowRooms (int iRoom, int iX, int iY, int iNext);
void SetMapHover (int iRoom, int iX, int iY);
void ShowRoomsMap (int iRoom, int iX, int iY);
void InitPopUp (void);
void ShowPopUp (void);
int InitPopUpYN (int iYNText);
void ShowPopUpYN (int iYNText);
void DisplayText (int iStartX, int iStartY, int iFontSize,
	char arText[9 + 2][MAX_TEXT + 2], int iLines, TTF_Font *font);
void DisplayTextLine (int iStartX, int iStartY, const char *sText,
	TTF_Font *font, SDL_Color fore, SDL_Color back, int iOnMap);
void ShowPos (SDL_Rect loc, SDL_Rect dest, int iLocation,
	SDL_Texture *img_first[2 + 2], SDL_Texture *img_second[2 + 2], char *sLbl);
void ShowPosPoP2 (SDL_Rect loc, SDL_Rect dest, int iLocation,
	SDL_Texture *img[2 + 2], char *sLbl);
void ShowPosSNES (SDL_Rect loc, SDL_Rect dest, int iLocation,
	SDL_Texture *img[2 + 2], char *sLbl);
void ShowDetail (SDL_Texture *img[2 + 2], SDL_Rect loc,
	SDL_Renderer *screen, SDL_Rect dest, int iLocation);
void ChangePosAction (char *sAction, int iLocation);
void ChangePos (int iLocation, SDL_Renderer *screen);
void ChangePosCustomAction (char *sAction, int iLocation);
int ChangePosCustom (int iLocation, SDL_Renderer *screen);
void ApplyNewGuardType (int iGuardNr, int iGuardType);
void ChangeGuards (SDL_Renderer *screen);
void ChangeMusicAction (char *sAction);
void ChangeMusic (SDL_Renderer *screen);
void ChangeBackgroundAction (char *sAction, int iLocation);
int ChangeBackground (int iLocation, SDL_Renderer *screen);
void PickTemplateAction (char *sAction);
int PickTemplate (SDL_Renderer *screen);
void ChangeEvent (int iAmount, int iChangePos);
void ChangeCustom (int iAmount, int iForeModi, int iArNr);
int IsDisabled (int iTile);
void UseTile (int iTile, int iLocation, int iRoom, int iTileUnderMe);
void SetGuard (int iLoc, int iDirection, int iSkill, int iColor);
void SetGuardSNES (int iLoc, int iDirection, int iSkill, int iType);
void ShowChange (int iLocation, SDL_Renderer *screen);
void ShowChangeCustom (SDL_Renderer *screen);
void ShowChangeGuards (SDL_Renderer *screen);
void ShowChangeMusic (SDL_Renderer *screen);
void ShowChangeBackground (int iLocation, SDL_Renderer *screen);
void ShowPickTemplate (SDL_Renderer *screen);
void DisableSome (void);
int OnTile (void);
int Modulo (long lOne, long lTwo, int iType);
void SetLocation (int iRoom, int iLocation, int iThing, int iModifier1,
	int iModifier2, int iModifier3, int iModifier4);
void SetLocationSNES (int iRoom, int iLocation, int iBlock1, int iBlock2,
	int iBlock3, int iBlock4, int iModifier, int iTileUnderMe);
void CallSave (int iJustXML);
int ChecksumOrWrite (int iFd);
void SavePLV (char *sFileName);
int WriteUserData (int iFd, int iType);
void WriteCharByChar (int iFd, unsigned char *sString, int iLength);
int AddCharByChar (unsigned char *sTo, int iToSize,
	unsigned char *sString, int iLength);
void ShowUsage (void);
void PrIfDe (char *sString);
void MixAudio (void *unused, Uint8 *stream, int iLen);
void PlaySound (char *sFile);
int BrokenRoomLinks (int iPrint);
int BrokenRoomChange (int iRoom, int iSide);
int MouseSelectAdj (void);
void CustomRenderCopy (SDL_Texture* src, char *srcn, SDL_Rect* srcrect,
	SDL_Renderer* dst, SDL_Rect *dstrect);
void LoadFonts (void);
void CustomTile (int iThing, int iModifier[], char *sRetString);
void ShowCurrentCustom (SDL_Renderer *screen);
void CreateBAK (void);
void Help (void);
void ShowHelp (void);
unsigned long BytesAsLU (unsigned char *sData, int iBytes);
void EXECheckbox (int iX, int iY17, int *iChange, int iTo);
void EXELoad_F2_1 (void);
void EXELoad_F3_1 (void);
void EXELoad_F4_1 (void);
void EXELoad_F5_1 (void);
void EXELoad_F2_2 (void);
void EXELoad_F2_3 (void);
void EXELoad_F5_3 (void);
void EXESave_F2_1 (void);
void EXESave_F3_1 (void);
void EXESave_F4_1 (void);
void EXESave_F5_1 (void);
void EXESave_F2_2 (void);
void EXESave_F2_3 (void);
void EXESave_F5_3 (void);
void EXE (void);
void ShowEXE (void);
void EXE_F3 (void); /*** SNES: See Text(). ***/
void ShowEXE_F3 (void);
void EXE_F4 (void); /*** SNES: See Automatic(). ***/
void ShowEXE_F4 (void);
void EXE_F5 (void);
void ShowEXE_F5 (void);
void KidColorsLoad (void);
void KidColorsSave (void);
void KidColors (void);
void ShowKidColors (void);
void CheckCodes (char *sHex, int iFdEXE);
void Zoom (int iToggleFull);
void Sprinkle (void);
void LoadLevel (int iLevel);
void GetOptionValue (char *sArgv, char *sValue);
void FlipRoom (int iRoom, int iAxis);
void CopyPaste (int iRoom, int iAction);
void DateTime (char *sDateTime);
void SaveXML (char *sFileName);
void PoP1OrPoP2Action (char *sAction);
void PoP1OrPoP2 (void);
void ShowPoP1OrPoP2 (SDL_Renderer *screen);
void PreLoad (char *sPath, char *sPNG, SDL_Texture **imgImage);
void PreLoadMap (char *sPath, char *sPNG, SDL_Texture **imgImage);
void PreLoadSet (char *sPath, char cType, char *sTile, SDL_Texture **img);
void LoadingBar (SDL_Renderer *screen, int iBarHeight);
void CenterNumber (SDL_Renderer *screen, int iNumber, int iX, int iY,
	SDL_Color fore, SDL_Color back, int iHex);
int IntsToHexToSSLittleEndian (int iHexRight, int iHexLeft);
void SSLittleEndianToHexToInts (int iValue, int *iHexRight, int *iHexLeft);
int PlusMinus (int *iWhat, int iX, int iY,
	int iMin, int iMax, int iChange, int iAddChanged);
int WhichStaticGuard (int iGuardNr);
void Backgrounds (void);
void ShowBackground (int iModifier[], int iLoc);
void StrangeBack (int iModifier, int iLoc);
void OpenURL (char *sURL);
int ModAsJumps (int iModifier);
int JumpsAsMod (int iJumps);
int ModAsFrame (int iModifier);
int FrameAsMod (int iFrame);
int ModAsPercent (int iModifier, int iThing);
int PercentAsMod (int iPercent, int iThing);
int ModAsWall (int iModifier);
int WallAsMod (int iWall, int iModifier);
int ModAsStuck (int iModifier, int iType);
int StuckAsMod (int iStuck, int iType);
void PoP1Basics (void);
void PoP2Basics (void);
void PoP1SNESBasics (void);
int HiSetBackArea (int iX, int iY, int iLoc, int iMod3, int iMod4, int iType);
int HiSetBack (int iLoc, int iType);
int BackKey (SDL_Event event, char cKey, int iLoc);
void ApplyJumpsFrameIfNecessary (int iLoc);
void ApplyPercentIfNecessary (int iLoc);
void ApplyWallIfNecessary (int iLoc);
void ApplySkillIfNecessary (int iLoc);
void ApplyStuckIfNecessary (int iLoc);
void ApplyMarkerIfNecessary (int iLoc);
void ExtractFromMod2 (int iMod2, char cCrackBot, char cSymbolStal);
int ExtractedAsMod2 (char cCrackBot, char cSymbolStal);
void UpdateMod2IfNecessary (int iLoc);
void substr (char *sString, int iStart, int iLength, char *sOutput);
void substru (unsigned char *sString, int iStart,
	int iLength, unsigned char *sOutput);
int strpos (char *sHaystack, char *sNeedle, int iOffset);
void XMLValue (char *sLine, char *sKey, char *sValue);
void XMLTag (char *sLine, char *sTag);
int Block (int iRoom, int iLocation, char *sBlock);
void ModifyForZSNES (int iLevel);
void ModifyBack (void);
int TileUnderMe (int iRoom, int iLocation, int iTileUnderMe);
int BackOutOfBounds (int iV);
int MaxBackSNES (void);
void BackRowAndColumnSNES (int *iBackRow, int *iBackColumn);
void LinkPlus (void);
void LinkMinus (void);
void CurTypeBlocks (void);
void ClearRoom (void);
void ShowArrow (char *sWhat, char cDir);
void PreLoadTilesSNES (char cType);
void GetCurDir (char cType, char *sCurDir);
void UpdateTileAboveMe (int iRoom, int iLocation);
int GetTileNr (int iTileC, int iMod1);
int GetTileNrSNES (int iB1, int iB2, int iB3, int iB4, int iMod1);
int GetTileNrSNESApprox (int iB3, int iB4, int iMod1);
int CompressedLevelSize (int iFd, int iLevel);
void LSeek (int iFd, int iOffset);
void EnvNrAsName (int iEnvNr, char *sLevelName);
void ForceSpecialsToMatchEnv (void);
int OnKid (int iKOld);
void GiveAnimationGroups (void);
void UpdateStatusBar_F2_1 (void);
void UpdateStatusBar_F3_1 (void);
void UpdateStatusBar_F4_1 (void);
void UpdateStatusBar_F5_1 (void);
void UpdateStatusBar_F2_3 (void);
void UpdateStatusBar_F3_3 (void);
void UpdateStatusBar_F5_3 (void);
void UpdateStatusBar_F12_All (void);
int OnLevelBar (void);
void AlwaysJumpThroughMirror (void);
void StringToLower (char *sInput, char *sOutput);
int UsesNative (int iDir, char *sNameWithoutExtension);
void NativeAction (char *sAction);
void NativeOldTile (void);
int Native (int iLocation, SDL_Renderer *screen, int iViaCustom);
void ShowNative (SDL_Renderer *screen);
int OnTileNative (void);
int UseTileNative (int iTile, int iLocation, int iRoom);
void MapAction (char *sAction);
int MapEvents (SDL_Event event);
void MapControllerDown (SDL_Event event);
void MapControllerUp (SDL_Event event);
void MapControllerMotion (SDL_Event event);
void MapButtonDown (SDL_Event event);
void MapButtonUp (SDL_Event event);
void MapKeyDown (SDL_Event event);
void MapKeyUp (SDL_Event event);
void MapMouseMotion (SDL_Event event);
void MapMouseWheel (SDL_Event event);
void MapShow (void);
void MapHide (void);
void ShowMap (void);
int MapGridStartX (void);
int MapGridStartY (void);
float ZoomGet (void);
void ZoomIncrease (void);
void ZoomDecrease (void);
int RelatedToHover1 (int iRoom, int iTile);
int RelatedToHover3 (int iRoom, int iTile);
size_t WriteData (void *ptr, size_t size, size_t nmemb, FILE *stream);
int DownloadAndUnzipTo (char *sURLBase, char *sURLFile, char *sDir);
void CreateDir (char *sDir);
void PlaytestAction (char *sAction, int iLevel);
void Playtest (int iLevel);
void ShowPlaytest (void);
void CheckPlaytestFiles (void);
void AutoUse (int iLevel);
/***/
void Text (void);
void TextLoadSNES (void);
void TextSaveSNES (void);
void ShowText (void);
/***/
void AutomaticLoadSNES (void);
void AutomaticSaveSNES (void);
void AutomaticAction (char *sAction);
void Automatic (void);
void ShowAutomatic (void);
/***/
void JumpToAction (int iType, char *sAction);
void JumpTo (int iType);
void ShowJumpTo (int iType);
int JumpLoc (int iNr, int iAxis);
int JumpAllowed (int iType, int iNr);
void JumpDo (int iType, int iNr);
void ShowAction (int iAction, int iX, int iY);
void Move (int *iTime, int *iAction, int iX, int iY, int iEnd);
void KidAction (char *sAction, int iLocation);
int Kid (int iLocation, SDL_Renderer *screen);
void ShowKid (SDL_Renderer *screen);
void GetHorVer (int iLocation, int *iHor, int *iVer);
int FixDir (int iDir);
void RemoveSpaces (char *sString, int iToUpper);
void HexEditorAction (char *sAction, int iFileSize, int iFdEXE);
void HexEditor (void);
void ShowHexEditor (void);
void HexEditorKey (char cAdd);
int GetMapSelTileXY (int iAxis);
void SetMapSelTile (void);

/* Implementations are unity-included to preserve shared legacy state. */
#include "modules/app/application.inc"
#include "modules/formats/load.inc"
#include "modules/rendering/image_display.inc"
#include "modules/ui/window_input.inc"
#include "modules/levels/room_navigation.inc"
#include "modules/editor/editing_dialogs.inc"
#include "modules/formats/save_assets.inc"
#include "modules/editor/exe_editor.inc"
#include "modules/levels/level_actions.inc"
#include "modules/rendering/background_tiles.inc"
#include "modules/game/runtime_native.inc"
#include "modules/ui/map_text_tools.inc"
