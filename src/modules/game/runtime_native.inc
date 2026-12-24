/* Runtime state and native compatibility. */
/*****************************************************************************/
int OnKid (int iKOld)
/*****************************************************************************/
{
	int iK;

	iK = iKOld;

	/*** top row ***/
	if (InArea (6 + (36 * 1), 164, 6 + (36 * 1) + 34, 236) == 1) { iK = 0; }
	if (InArea (6 + (36 * 2), 164, 6 + (36 * 2) + 34, 236) == 1) { iK = 1; }
	if (InArea (6 + (36 * 3), 164, 6 + (36 * 3) + 34, 236) == 1) { iK = 2; }
	if (InArea (6 + (36 * 4), 164, 6 + (36 * 4) + 34, 236) == 1) { iK = 3; }
	if (InArea (6 + (36 * 5), 164, 6 + (36 * 5) + 34, 236) == 1) { iK = 8; }
	if (InArea (6 + (36 * 6), 164, 6 + (36 * 6) + 34, 236) == 1) { iK = 9; }
	if (InArea (6 + (36 * 7), 164, 6 + (36 * 7) + 34, 236) == 1) { iK = 10; }
	if (InArea (6 + (36 * 8), 164, 6 + (36 * 8) + 34, 236) == 1) { iK = 11; }
	if (InArea (6 + (36 * 9), 164, 6 + (36 * 9) + 34, 236) == 1) { iK = 12; }
	if (InArea (6 + (36 * 10), 164, 6 + (36 * 10) + 34, 236) == 1) { iK = 13; }
	if (InArea (6 + (36 * 11), 164, 6 + (36 * 11) + 34, 236) == 1) { iK = 15; }
	if (InArea (6 + (36 * 12), 164, 6 + (36 * 12) + 34, 236) == 1) { iK = 16; }
	if (InArea (6 + (36 * 13), 164, 6 + (36 * 13) + 34, 236) == 1) { iK = 17; }
	if (InArea (6 + (36 * 14), 164, 6 + (36 * 14) + 34, 236) == 1) { iK = 18; }
	if (InArea (6 + (36 * 15), 164, 6 + (36 * 15) + 34, 236) == 1) { iK = 20; }
	if (InArea (6 + (36 * 16), 164, 6 + (36 * 16) + 34, 236) == 1) { iK = 23; }
	if (InArea (6 + (36 * 17), 164, 6 + (36 * 17) + 34, 236) == 1) { iK = 25; }

	/*** middle row ***/
	if (InArea (6 + (36 * 1), 238, 6 + (36 * 1) + 34, 310) == 1) { iK = 35; }
	if (InArea (6 + (36 * 2), 238, 6 + (36 * 2) + 34, 310) == 1) { iK = 39; }
	if (InArea (6 + (36 * 3), 238, 6 + (36 * 3) + 34, 310) == 1) { iK = 41; }
	if (InArea (6 + (36 * 4), 238, 6 + (36 * 4) + 34, 310) == 1) { iK = 43; }
	if (InArea (6 + (36 * 5), 238, 6 + (36 * 5) + 34, 310) == 1) { iK = 44; }
	if (InArea (6 + (36 * 6), 238, 6 + (36 * 6) + 34, 310) == 1) { iK = 47; }
	if (InArea (6 + (36 * 7), 238, 6 + (36 * 7) + 34, 310) == 1) { iK = 49; }
	if (InArea (6 + (36 * 8), 238, 6 + (36 * 8) + 34, 310) == 1) { iK = 53; }
	if (InArea (6 + (36 * 9), 238, 6 + (36 * 9) + 34, 310) == 1) { iK = 56; }
	if (InArea (6 + (36 * 10), 238, 6 + (36 * 10) + 34, 310) == 1) { iK = 57; }
	if (InArea (6 + (36 * 11), 238, 6 + (36 * 11) + 34, 310) == 1) { iK = 58; }
	if (InArea (6 + (36 * 12), 238, 6 + (36 * 12) + 34, 310) == 1) { iK = 59; }
	if (InArea (6 + (36 * 13), 238, 6 + (36 * 13) + 34, 310) == 1) { iK = 63; }
	if (InArea (6 + (36 * 14), 238, 6 + (36 * 14) + 34, 310) == 1) { iK = 74; }
	if (InArea (6 + (36 * 15), 238, 6 + (36 * 15) + 34, 310) == 1) { iK = 92; }
	if (InArea (6 + (36 * 16), 238, 6 + (36 * 16) + 34, 310) == 1) { iK = 101; }
	if (InArea (6 + (36 * 17), 238, 6 + (36 * 17) + 34, 310) == 1) { iK = 107; }

	/*** bottom row ***/
	if (InArea (6 + (36 * 1), 312, 6 + (36 * 1) + 34, 384) == 1) { iK = 113; }
	if (InArea (6 + (36 * 2), 312, 6 + (36 * 2) + 34, 384) == 1) { iK = 115; }
	if (InArea (6 + (36 * 3), 312, 6 + (36 * 3) + 34, 384) == 1) { iK = 122; }
	if (InArea (6 + (36 * 4), 312, 6 + (36 * 4) + 34, 384) == 1) { iK = 123; }
	if (InArea (6 + (36 * 5), 312, 6 + (36 * 5) + 34, 384) == 1) { iK = 124; }
	if (InArea (6 + (36 * 6), 312, 6 + (36 * 6) + 34, 384) == 1) { iK = 146; }
	if (InArea (6 + (36 * 7), 312, 6 + (36 * 7) + 34, 384) == 1) { iK = 155; }
	if (InArea (6 + (36 * 8), 312, 6 + (36 * 8) + 34, 384) == 1) { iK = 161; }
	if (InArea (6 + (36 * 9), 312, 6 + (36 * 9) + 34, 384) == 1) { iK = 162; }
	if (InArea (6 + (36 * 10), 312, 6 + (36 * 10) + 34, 384) == 1) { iK = 173; }
	if (InArea (6 + (36 * 11), 312, 6 + (36 * 11) + 34, 384) == 1) { iK = 184; }
	if (InArea (6 + (36 * 12), 312, 6 + (36 * 12) + 34, 384) == 1) { iK = 187; }
	if (InArea (6 + (36 * 13), 312, 6 + (36 * 13) + 34, 384) == 1) { iK = 188; }
	if (InArea (6 + (36 * 14), 312, 6 + (36 * 14) + 34, 384) == 1) { iK = 192; }
	if (InArea (6 + (36 * 15), 312, 6 + (36 * 15) + 34, 384) == 1) { iK = 207; }
	if (InArea (6 + (36 * 16), 312, 6 + (36 * 16) + 34, 384) == 1) { iK = 229; }
	if (InArea (6 + (36 * 17), 312, 6 + (36 * 17) + 34, 384) == 1)
	{
		do {
			iK = 0 + (int) (255.0 * rand() / (RAND_MAX + 1.0));
		} while (iK == iKOld);
	}

	if (iK != iKOld) { PlaySound ("wav/plus_minus.wav"); }

	return (iK);
}
/*****************************************************************************/
void GiveAnimationGroups (void)
/*****************************************************************************/
{
	int iBack;

	for (iBack = 0; iBack < 256; iBack++)
	{
		if (cCurType == 'b')
		{
			switch (iBack)
			{
				case 0x47: case 0x48: case 0x49:
					arAnim[iBack] = 5; break; /*** 1; not 2/3/23 ***/
				case 0x4a: case 0x4b: case 0x4c:
					arAnim[iBack] = 6; break; /*** 1; not 2/3/23 ***/
				case 0x4d: case 0x4e: case 0x4f:
					arAnim[iBack] = 7; break; /*** 1; not 2/3/23 ***/
				case 0x50: case 0x51: case 0x52:
					arAnim[iBack] = 8; break; /*** 1; not 2/3/23 ***/
/***
We are not using this, because it shows no animation. background 0xff was
originally only used in levels 3 and 23.

				case 0x02: case 0x04: case 0xff:
					arAnim[iBack] = 18; break;
				case 0x03: case 0x53:
					arAnim[iBack] = 19; break;
***/
				default:
					arAnim[iBack] = 0x00; break;
			}
		}

		if (cCurType == 'f')
		{
			arAnim[iBack] = 0x00; /*** Default. ***/
			switch (iBack)
			{
/***
We are not using this, for various reasons. The clouds already use animation
group 25, but more importantly, other animation groups already use the
backgrounds 0x5d, 0x5e, 0x5f and 0x60. This was originally used in level 4.

				case 0x57: case 0x5d: case 0x5e: case 0x5f: case 0x60:
				case 0x61: case 0x62:
					arAnim[iBack] = 25; break;
***/
/***
We are not using this, because it shows no animation. Possibly because
0x1b is just one background? This was originally used in level 5.

				case 0x1b:
					arAnim[iBack] = 41; break;
***/
				case 0x49: case 0x4c: case 0x4e:
					arAnim[iBack] = 42; break; /*** 4; not 5/6/24 ***/
				case 0x4a: case 0x4d: case 0x4f:
					arAnim[iBack] = 43; break; /*** 4; not 5/6/24 ***/
				case 0x4b: case 0x50: case 0x51:
					arAnim[iBack] = 44; break; /*** 5; not 4/6/24 ***/
				case 0x53: case 0x5d:
					arAnim[iBack] = 45; break; /*** 6/24; not 4/5 ***/
				case 0x54: case 0x5e:
					arAnim[iBack] = 46; break; /*** 6/24; not 4/5 ***/
				case 0x56: case 0x5f:
					arAnim[iBack] = 47; break; /*** 6/24; not 4/5 ***/
				case 0x59: case 0x60:
					arAnim[iBack] = 48; break; /*** 6/24; not 4/5 ***/
			}
			if ((iEXEType == 0) && (iBack >= 0x2b) && (iBack <= 0x42)) /*** JP ***/
			{
				arAnim[iBack] = 25; /*** 4/5; not 6/24 ***/
			}
			if (((iEXEType == 1) || (iEXEType == 2)) &&
				(iBack >= 0x80) && (iBack <= 0x97)) /*** US or EU ***/
			{
				arAnim[iBack] = 25; /*** 4/5; not 6/24 ***/
			}
		}

		if (cCurType == 's')
		{
			switch (iBack)
			{
				case 0x14: case 0x34:
					arAnim[iBack] = 22; break; /*** 9/25; not 7/8 ***/
				case 0x17: case 0x35:
					arAnim[iBack] = 23; break; /*** 9/25; not 7/8 ***/
				case 0x18: case 0x36:
					arAnim[iBack] = 24; break; /*** 9/25; not 7/8 ***/
				default:
					arAnim[iBack] = 0x00; break;
			}
		}

		if (cCurType == 'l')
		{
			if ((iBack >= 0x01) && (iBack <= 0x20))
			{
				arAnim[iBack] = 38; /*** 10; not 11/12 ***/
			} else {
				arAnim[iBack] = 0x00;
			}
		}

		if (cCurType == 'g')
		{
			switch (iBack)
			{
				case 0x31: case 0x33: case 0x35: case 0x37: case 0x39:
				case 0x3b: case 0x3d: case 0x3f: case 0x42: case 0x44:
				case 0x46: case 0x48: case 0x4a: case 0x4c: case 0x4e:
				case 0x50:
					arAnim[iBack] = 1; break; /*** 15; not 13/14 ***/
				case 0x32: case 0x34: case 0x36: case 0x38: case 0x3a:
				case 0x3c: case 0x3e: case 0x40: case 0x43: case 0x45:
				case 0x47: case 0x49: case 0x4b: case 0x4d: case 0x4f:
				case 0x51:
					arAnim[iBack] = 2; break; /*** 15; not 13/14 ***/
				case 0x10: case 0x12: case 0x14: case 0x16: case 0x18:
				case 0x1a: case 0x1c: case 0x1e: case 0x21: case 0x23:
				case 0x25: case 0x27: case 0x29: case 0x2b: case 0x2d:
				case 0x2f:
				case 0x82: /*** Weird. ***/
					arAnim[iBack] = 3; break; /*** 15; not 13/14 ***/
				case 0x11: case 0x13: case 0x15: case 0x17: case 0x19:
				case 0x1b: case 0x1d: case 0x1f: case 0x22: case 0x24:
				case 0x26: case 0x28: case 0x2a: case 0x2c: case 0x2e:
				case 0x30:
					arAnim[iBack] = 4; break; /*** 15; not 13/14 ***/
				case 0x54: case 0x5c:
					arAnim[iBack] = 9; break; /*** 15; not 13/14 ***/
				case 0x57: case 0x5d:
					arAnim[iBack] = 10; break; /*** 15; not 13/14 ***/
				case 0x59: /*** Weird. ***/
					arAnim[iBack] = 11; break; /*** 15; not 13/14 ***/
				default:
					arAnim[iBack] = 0x00; break;
			}
		}

		if (cCurType == 'u')
		{
			arAnim[iBack] = 0x00;
		}

		if (cCurType == 'm')
		{
			switch (iBack)
			{
				case 0x52: /*** Weird. ***/
					arAnim[iBack] = 2; break; /*** 19/27 ***/
				default:
					arAnim[iBack] = 0x00; break;
			}
		}

		if (cCurType == 'h')
		{
			switch (iBack)
			{
/***
We are not using this, because 0x52 is outside the regular range (and it is
just one background?).

				case 0x52:
					arAnim[iBack] = 2; break;
***/
				case 0x09: case 0x1d:
					arAnim[iBack] = 13; break;
				case 0x0b: case 0x1e:
					arAnim[iBack] = 14; break;
				case 0x0c: case 0x1f:
					arAnim[iBack] = 15; break;
				case 0x0e: case 0x20:
					arAnim[iBack] = 16; break;
				case 0x10: case 0x21:
					arAnim[iBack] = 17; break;
				default:
					arAnim[iBack] = 0x00; break;
			}
		}

		if (cCurType == 'j')
		{
			arAnim[iBack] = 0x00;
		}

		if (cCurType == 'i')
		{
			switch (iBack)
			{
				case 0x59: case 0x60: arAnim[iBack] = 49; break;
				case 0x5a: case 0x61: arAnim[iBack] = 50; break;
				case 0x5b: case 0x62: arAnim[iBack] = 51; break;
				case 0x5c: case 0x63: arAnim[iBack] = 52; break;
				case 0x5d: case 0x64: arAnim[iBack] = 53; break;
				case 0x5e: case 0x65: arAnim[iBack] = 54; break;
				default: arAnim[iBack] = 0x00; break;
			}
		}
	}
}
/*****************************************************************************/
void UpdateStatusBar_F2_1 (void)
/*****************************************************************************/
{
	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	if ((InArea (361, 236, 455, 255) == 1) && /*** strike prob. ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of striking from a ready position.");
	}
	if ((InArea (463, 236, 557, 255) == 1) && /*** re-strike prob. ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of re-striking after blocking.");
	}
	if ((InArea (565, 236, 659, 255) == 1) && /*** block prob. ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of blocking the opponent's strike.");
	}
	if ((InArea (361, 263, 455, 282) == 1) && /*** imp. block prob. ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of impaired blocking.");
	}
	if ((InArea (463, 263, 557, 282) == 1) && /*** advance prob. ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of advancing to within"
			" striking range.");
	}
	if ((InArea (565, 263, 659, 282) == 1) && /*** refractory timer ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Time in 1/12 seconds (= 1 frame) the guard waits after"
			" being hit.");
	}
	if ((InArea (361, 290, 455, 309) == 1) && /*** extra hit points ***/
		(iEXEDetails == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Health added to this level's base HP.");
	}
	if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s", URL_CUSPOP);
	}
	if (InArea (102, 152, 332, 168) == 1) /*** sword ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"D(efault) = Not in level 1. | N(o) = Never. |"
			" Y(es) = Always.");
	}
	if ((InArea (34, 240, 65, 375) == 1) ||
		(InArea (207, 240, 238, 375) == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"D = dungeon | P = palace");
	}
	if ((InArea (68, 240, 159, 375) == 1) ||
		(InArea (241, 240, 332, 375) == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"G = guard | F = fat | S = skeleton | J = Jaffar | M = mirror |"
			" N = no enemies");
	}
	if (InArea (42, 128, 332, 144) == 1) /*** Allow triggering of any tile ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"If this is enabled, you can point raise/drop buttons to loose floors.");
	}
	if (InArea (373, 331, 373 + 125, 331 + 20) == 1) /*** Base speed. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"The game speed when not fighting.");
	}
	if (InArea (374, 355, 374 + 124, 355 + 20) == 1) /*** Fight speed. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"The game speed when fighting.");
	}
	if (InArea (506, 331, 506 + 153, 331 + 20) == 1) /*** Chomper speed. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"The chomper speed is also impacted by the base/fight speed.");
	}
	if (strcmp (sStatus, sStatusOld) != 0) { ShowEXE(); }
}
/*****************************************************************************/
void UpdateStatusBar_F3_1 (void)
/*****************************************************************************/
{
	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s", URL_CUSPOP);
	}
	if ((InArea (241, 177, 241 + 136, 177 + 16) == 1) ||
		(InArea (241, 316, 241 + 136, 316 + 16) == 1) ||
		(InArea (241, 359, 241 + 136, 359 + 16) == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"0=stand 1=rjump 2=hclimb 3=midair 4=freefall"
			" 5=bump 6=hang 7=turn 99=hurt");
	}
	if ((InArea (34, 197, 34 + 113, 197 + 92) == 1) ||
		(InArea (169, 197, 169 + 113, 197 + 68) == 1) ||
		(InArea (393, 76, 393 + 113, 76 + 284) == 1) ||
		(InArea (528, 76, 528 + 113, 76 + 284) == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s", "Time in ticks.");
	}
	if ((InArea (149, 199, 149 + 16, 199 + 88) == 1) ||
		(InArea (284, 199, 284 + 16, 199 + 64) == 1) ||
		(InArea (508, 78, 508 + 16, 78 + 280) == 1) ||
		(InArea (643, 78, 643 + 16, 78 + 280) == 1))
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"[R]elease-all [F]orw [B]ackw [U]p [D]own"
			" [J]ump-forw [S]hift-dn s[H]ift-up [E]nd");
	}
	if (strcmp (sStatus, sStatusOld) != 0) { ShowEXE_F3(); }
}
/*****************************************************************************/
void UpdateStatusBar_F4_1 (void)
/*****************************************************************************/
{
	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s", URL_CUSPOP);
	}
	if (InArea (267, 218, 267 + 14, 218 + 14) == 1) /*** Disable 5? ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Use the green-colored cross to only allow sheathing.");
	}
	if (strcmp (sStatus, sStatusOld) != 0) { ShowEXE_F4(); }
}
/*****************************************************************************/
void UpdateStatusBar_F5_1 (void)
/*****************************************************************************/
{
	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	if (InArea (608, 35, 656, 51) == 1) /*** CusPop ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s", URL_CUSPOP);
	}
	if (strcmp (sStatus, sStatusOld) != 0) { ShowEXE_F5(); }
}
/*****************************************************************************/
void UpdateStatusBar_F2_3 (void)
/*****************************************************************************/
{
	int iMusicSwitch;

	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	if (InArea (361, 302, 455, 321) == 1) /*** strike prob. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of striking from a ready position.");
	}
	if (InArea (463, 302, 557, 321) == 1) /*** re-strike prob. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of re-striking after blocking.");
	}
	if (InArea (565, 302, 659, 321) == 1) /*** block prob. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of blocking the opponent's strike.");
	}
	if (InArea (361, 329, 455, 348) == 1) /*** imp. block prob. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of impaired blocking.");
	}
	if (InArea (463, 329, 557, 348) == 1) /*** advance prob. ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Probability (out of 255) of advancing to within"
			" striking range.");
	}
	if (InArea (565, 329, 659, 348) == 1) /*** refractory timer ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Time in 1/12 seconds (= 1 frame) the guard waits after"
			" being hit.");
	}
	if (InArea (361, 356, 455, 375) == 1) /*** hit points ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Health.");
	}
	if (InArea (463, 356, 557, 375) == 1) /*** palette ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"In-game colors.");
	}
	if (InArea (565, 356, 659, 375) == 1) /*** sprite ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"In-game shape.");
	}
	if (InArea (34, 314, 332, 375) == 1) /*** warp potion target ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"Target destination of the warp potion.");
	}
	if (InArea (614, 35, 655, 51) == 1) /*** thread ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s", URL_THREAD);
	}
	if (InArea (102, 246, 332, 262) == 1) /*** sword ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s",
			"D(efault) = Not in level 1. | N(o) = Never. |"
			" Y(es) = Always.");
	}
	if ((InArea (54, 76, 332, 118) == 1) && /*** music ***/
		(iEXEMusicSNESOnOff == 1))
	{
		iMusicSwitch = iEXEMusicSNESValue;
		if (iEXEType == 0) { iMusicSwitch++; }
		if (iMusicSwitch <= 33)
		{
			snprintf (sStatus, MAX_STATUS, "%i = %s",
				iEXEMusicSNESValue, sSongNames[iMusicSwitch]);
		}
	}
	if (iEXETab == 7)
	{
		if (InArea (361, 76, 503, 96) == 1) /*** silver skel ***/
		{
			snprintf (sStatus, MAX_STATUS, "%s",
				"Silver skeletons always have infinite hit points.");
		}
		if (InArea (517, 76, 659, 96) == 1) /*** bronze skel ***/
		{
			snprintf (sStatus, MAX_STATUS, "%s",
				"Bronze skeletons always fall after one hit, revive"
				" after a short time.");
		}
	}
	if (strcmp (sStatus, sStatusOld) != 0) { ShowEXE(); }
}
/*****************************************************************************/
void UpdateStatusBar_F3_3 (void)
/*****************************************************************************/
{
	int iTextX, iTextY;

	/*** Used for looping. ***/
	int iLoopText;

	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");

	if (InArea (19, -11 + (1 * 30), 19 + 14, -11 + (1 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Intro"); }
	if (InArea (19, -11 + (2 * 30), 19 + 14, -11 + (2 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Outro"); }
	if (InArea (19, -11 + (3 * 30), 19 + 14, -11 + (3 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Credits (I)"); }
	if (InArea (19, -11 + (4 * 30), 19 + 14, -11 + (4 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Credits (II)"); }
	if (InArea (19, -11 + (5 * 30), 19 + 14, -11 + (5 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Menus"); }
	if (InArea (19, -11 + (6 * 30), 19 + 14, -11 + (6 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Continue"); }
	if (InArea (19, -11 + (7 * 30), 19 + 14, -11 + (7 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Best"); }
	if (InArea (19, -11 + (8 * 30), 19 + 14, -11 + (8 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Option"); }
	if (InArea (19, -11 + (9 * 30), 19 + 14, -11 + (9 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Cheat"); }
	if (InArea (19, -11 + (10 * 30), 19 + 14, -11 + (10 * 30) + 14) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Various"); }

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
			if (InArea (iTextX, iTextY, iTextX + 295, iTextY + 15) == 1)
			{
				snprintf (sStatus, MAX_STATUS, "\"%s\"",
					arTextTab[iTextTab - 1][iLoopText - 1]);
			}
		}
	}

	if (InArea (590, 405, 674, 436) == 1)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Saves the strings of ALL ten"
			" screens."); }

	if (strcmp (sStatus, sStatusOld) != 0) { ShowText(); }
}
/*****************************************************************************/
void UpdateStatusBar_F5_3 (void)
/*****************************************************************************/
{
	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	if (InArea (614, 35, 655, 51) == 1) /*** thread ***/
	{
		snprintf (sStatus, MAX_STATUS, "%s", URL_THREAD);
	}
	if (strcmp (sStatus, sStatusOld) != 0) { ShowEXE_F5(); }
}
/*****************************************************************************/
void UpdateStatusBar_F12_All (void)
/*****************************************************************************/
{
	snprintf (sStatusOld, MAX_STATUS, "%s", sStatus);
	snprintf (sStatus, MAX_STATUS, "%s", "");
	/*** The 64 bytes block. ***/
	if (InArea (153, 165, 153 + 385, 165 + 77) == 1)
	{
		if (iTextHover != 0)
		{
			snprintf (sStatus, MAX_STATUS, "%s", "First, select a byte.");
		} else {
			snprintf (sStatus, MAX_STATUS, "%s", "Type (00-FF) to modify.");
		}
	}
	if (SDL_GetTicks() < saved + 2000)
		{ snprintf (sStatus, MAX_STATUS, "%s", "Saved."); }
	if (strcmp (sStatus, sStatusOld) != 0) { ShowHexEditor(); }
}
/*****************************************************************************/
int OnLevelBar (void)
/*****************************************************************************/
{
	if (InArea (28, 3, 602, 22) == 1) { return (1); } else { return (0); }
}
/*****************************************************************************/
void AlwaysJumpThroughMirror (void)
/*****************************************************************************/
{
	int iFdEXE;
	unsigned char sBytes[3 + 2];

	iFdEXE = open (sSNESFile, O_RDWR|O_BINARY);

	/*** Disable the level and room check. ***/
	LSeek (iFdEXE, ulMirrorLevelRoomChk);
	sBytes[0] = 0x4c;
	sBytes[1] = 0x90;
	sBytes[2] = 0x9a;
	WriteCharByChar (iFdEXE, sBytes, 3);

	/*** Disable the row and column check. ***/
	LSeek (iFdEXE, ulMirrorRowColumnChk);
	sBytes[0] = 0x4c;
	sBytes[1] = 0x90;
	sBytes[2] = 0x9a;
	WriteCharByChar (iFdEXE, sBytes, 3);

	close (iFdEXE);
}
/*****************************************************************************/
void StringToLower (char *sInput, char *sOutput)
/*****************************************************************************/
{
	int iLoop;

	for (iLoop = 0; sInput[iLoop] != '\0'; iLoop++)
	{
		sOutput[iLoop] = tolower (sInput[iLoop]);
	}
	sOutput[iLoop] = '\0';
}
/*****************************************************************************/
int UsesNative (int iDir, char *sNameWithoutExtension)
/*****************************************************************************/
{
	/* Return values:
	 * 0 = Not found
	 * 1 = Linux
	 * 2 = MS Windows: i386 32-bit
	 * 3 = Linux + MS Windows: i386 32-bit
	 * 4 = MS Windows: AMD64 64-bit
	 * 5 = Linux + MS Windows: AMD64 64-bit
	 * 8 = MS Windows: Other
	 * 9 = Linux + MS Windows: Other
	 */

	DIR *dDir;
	struct dirent *stDirent;
	char sFileName[MAX_FILE + 2];
	int iFd;
	char sRegular[MAX_FILE + 2];
	char sToLower[MAX_FILE + 2];
	unsigned char sCheck[14 + 2];
	int ii386, iAMD64, i32bit, i64bit;
	int iReturn;
	char sDir[MAX_FILE + 2];
	char sNameWithExtension[MAX_FILE + 2];

	switch (iDir)
	{
		case 1: snprintf (sDir, MAX_FILE, "%s", POP1_DIR); break;
		case 2: snprintf (sDir, MAX_FILE, "%s", SDLPOP_DIR); break;
		case 3: snprintf (sDir, MAX_FILE, "%s", MININIM_DIR); break;
	}

	iReturn = 0; /*** Not found ***/

	dDir = opendir (sDir);
	if (dDir == NULL)
	{
		printf ("[ WARN ] %s: %s!\n", sDir, strerror (errno));
	} else {
		snprintf (sNameWithExtension, MAX_FILE, "%s.exe", sNameWithoutExtension);

		while ((stDirent = readdir (dDir)) != NULL)
		{
			snprintf (sRegular, MAX_FILE, "%s", stDirent->d_name);
			StringToLower (sRegular, sToLower);

			if ((strcmp (sToLower, sNameWithoutExtension) == 0) || /*** Linux ***/
				(strcmp (sToLower, sNameWithExtension) == 0)) /*** Windows ***/
			{
				snprintf (sFileName, MAX_FILE, "%s%s", sDir, sRegular);
				if (access (sFileName, R_OK) == -1)
				{
					printf ("[ WARN ] %s: %s!\n", sFileName, strerror (errno));
				} else {
					iFd = open (sFileName, O_RDONLY|O_BINARY);
					if (iFd == -1)
					{
						printf ("[ WARN ] Could not open %s: %s!\n",
							sFileName, strerror (errno));
					} else {
						/*** Linux? ***/
						if (strcmp (sToLower, sNameWithoutExtension) == 0)
						{
							ReadFromFile (iFd, "7F E L F", 4, sCheck);
							if ((sCheck[0] == 0x7f) && (sCheck[1] == 0x45) &&
								(sCheck[2] == 0x4c) && (sCheck[3] == 0x46))
							{
								/*** It is a Linux executable. ***/
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
#else
snprintf (sNativeFile[iDir], MAX_FILE, "%s", sRegular);
#endif
								iReturn+=1; /*** Linux ***/
							}
						}

						/*** MS Windows? ***/
						if (strcmp (sToLower, sNameWithExtension) == 0)
						{
							ReadFromFile (iFd, "M Z", 2, sCheck);
							if ((sCheck[0] != 0x4d) || (sCheck[1] != 0x5a))
							{
								printf ("[ WARN ] EXE not for DOS or Windows: %s!\n",
									sFileName);
							} else {
								LSeek (iFd, 0x3c);
								ReadFromFile (iFd, "PE offset", 1, sCheck);
								LSeek (iFd, sCheck[0]);
								ReadFromFile (iFd, "P E \0 \0", 4, sCheck);
								if ((sCheck[0] != 0x50) || (sCheck[1] != 0x45) ||
									(sCheck[2] != 0x00) || (sCheck[3] != 0x00))
								{
									/*** It is probably just an MS DOS executable. ***/
								} else {
									/*** It is an MS Windows executable. ***/
#if defined WIN32 || _WIN32 || WIN64 || _WIN64
snprintf (sNativeFile[iDir], MAX_FILE, "%s", sRegular);
#endif
									ii386 = 0; iAMD64 = 0;
									ReadFromFile (iFd, "Machine", 2, sCheck);
									if ((sCheck[0] == 0x4c) && (sCheck[1] == 0x01))
										{ ii386 = 1; }
									if ((sCheck[0] == 0x64) && (sCheck[1] == 0x86))
										{ iAMD64 = 1; }
									ReadFromFile (iFd, "(ignore)", 14, sCheck);
									ReadFromFile (iFd, "Header size", 2, sCheck);
									if ((sCheck[0] == 0x00) && (sCheck[1] == 0x00))
									{
										iReturn+=8; /*** Other ***/
									} else {
										i32bit = 0; i64bit = 0;
										ReadFromFile (iFd, "(ignore)", 2, sCheck);
										ReadFromFile (iFd, "Architecture", 2, sCheck);
										if ((sCheck[0] == 0x0b) && (sCheck[1] == 0x01))
											{ i32bit = 1; }
										if ((sCheck[0] == 0x0b) && (sCheck[1] == 0x02))
											{ i64bit = 1; }

										if ((ii386 == 1) && (i32bit == 1))
											{ iReturn+=2; } /*** i386 32-bit ***/
										else if ((iAMD64 == 1) && (i32bit == 1))
										{
											printf ("[ WARN ] Strange executable: AMD64 32-bit!\n");
											iReturn+=8; /*** Fallback. ***/
										}
										else if ((iAMD64 == 1) && (i64bit == 1))
											{ iReturn+=4; } /*** AMD64 64-bit ***/
										else
											{ iReturn+=8; } /*** Other ***/
									}
								}
							}
						}
					}
					close (iFd);
				}
			}
		}
	}
	closedir (dDir);

	return (iReturn);
}
/*****************************************************************************/
void NativeAction (char *sAction)
/*****************************************************************************/
{
	if (strcmp (sAction, "left") == 0)
	{
		iOnTileNative--;
		switch (iOnTileNative)
		{
			case 0: iOnTileNative = 10; break;
			case 13: iOnTileNative = 23; break;
			case 26: iOnTileNative = 36; break;
			case 39: iOnTileNative = 49; break;
		}
	}

	if (strcmp (sAction, "right") == 0)
	{
		iOnTileNative++;
		switch (iOnTileNative)
		{
			case 11: iOnTileNative = 1; break;
			case 24: iOnTileNative = 14; break;
			case 37: iOnTileNative = 27; break;
			case 50: iOnTileNative = 40; break;
		}
	}

	if (strcmp (sAction, "up") == 0)
	{
		if ((iOnTileNative >= 1) && (iOnTileNative <= 10))
			{ iOnTileNative+=39; } else { iOnTileNative-=13; }
	}

	if (strcmp (sAction, "down") == 0)
	{
		if ((iOnTileNative >= 40) && (iOnTileNative <= 49))
			{ iOnTileNative-=39; } else { iOnTileNative+=13; }
	}
}
/*****************************************************************************/
void NativeOldTile (void)
/*****************************************************************************/
{
	int iTile, iMod1;

	iIsCustom = 0;
	iNativeOldTab = -1; iNativeOldX = -1; iNativeOldY = -1;
	iTile = iThingA[iCurRoom][iSelected - 1];
	iMod1 = iModifierA[iCurRoom][iSelected - 1][1];

	/*** native, tab 01/12 ***/
	if ((iTile == 0) && (iMod1 == 4))
		{ iNativeOldTab = 1; iNativeOldX = TILESX2; iNativeOldY = TILESY1; }
	if ((iTile == 0) && (iMod1 == 5))
		{ iNativeOldTab = 1; iNativeOldX = TILESX4; iNativeOldY = TILESY1; }
	if ((iTile == 0) && (iMod1 == 12))
		{ iNativeOldTab = 1; iNativeOldX = TILESX1; iNativeOldY = TILESY1; }
	if ((iTile == 0) && (iMod1 == 13))
		{ iNativeOldTab = 1; iNativeOldX = TILESX3; iNativeOldY = TILESY1; }
	if ((iTile == 1) && (iMod1 == 5))
		{ iNativeOldTab = 1; iNativeOldX = TILESX4; iNativeOldY = TILESY2; }
	if ((iTile == 1) && (iMod1 == 6))
		{ iNativeOldTab = 1; iNativeOldX = TILESX1; iNativeOldY = TILESY2; }
	if ((iTile == 1) && (iMod1 == 13))
		{ iNativeOldTab = 1; iNativeOldX = TILESX3; iNativeOldY = TILESY2; }
	if ((iTile == 1) && (iMod1 == 14))
		{ iNativeOldTab = 1; iNativeOldX = TILESX2; iNativeOldY = TILESY2; }
	if ((iTile == 20) && (iMod1 == 4))
		{ iNativeOldTab = 1; iNativeOldX = TILESX4; iNativeOldY = TILESY3; }
	if ((iTile == 20) && (iMod1 == 6))
		{ iNativeOldTab = 1; iNativeOldX = TILESX1; iNativeOldY = TILESY3; }
	if ((iTile == 20) && (iMod1 == 12))
		{ iNativeOldTab = 1; iNativeOldX = TILESX3; iNativeOldY = TILESY3; }
	if ((iTile == 20) && (iMod1 == 14))
		{ iNativeOldTab = 1; iNativeOldX = TILESX2; iNativeOldY = TILESY3; }

	/*** native, tab 02/12 ***/
	if ((iTile == 19) && (iMod1 != 0))
	{
		iNativeOldTab = 2; iNativeOldX = TILESX1; iNativeOldY = TILESY1;
		iNativeColor = (iMod1 & 0x3F);
	}
	if ((iTile == 30) && (iMod1 != 0))
	{
		iNativeOldTab = 2; iNativeOldX = TILESX2; iNativeOldY = TILESY1;
		iNativeColor = (iMod1 & 0x3F);
	}

	/*** native, tab 03/12 ***/
	if ((iTile == 23) && (iMod1 != 0))
	{
		iNativeOldTab = 3; iNativeOldX = TILESX1; iNativeOldY = TILESY1;
		iNativeMod = iMod1;
	}
	if ((iTile == 24) && (iMod1 == 1))
	{
		iNativeOldTab = 3; iNativeOldX = TILESX2; iNativeOldY = TILESY1;
		/*** No need to set iNativeMod. ***/
	}

	/*** native, tab 12/12 ***/
	if ((iTile == 1) && (iMod1 == 4))
		{ iNativeOldTab = 12; iNativeOldX = TILESX1; iNativeOldY = TILESY1; }
	if ((iTile == 1) && (iMod1 == 7))
		{ iNativeOldTab = 12; iNativeOldX = TILESX2; iNativeOldY = TILESY1; }
	if ((iTile == 1) && (iMod1 == 8))
		{ iNativeOldTab = 12; iNativeOldX = TILESX3; iNativeOldY = TILESY1; }
	if ((iTile == 1) && (iMod1 == 9))
		{ iNativeOldTab = 12; iNativeOldX = TILESX4; iNativeOldY = TILESY1; }
	if ((iTile == 31) && (iMod1 == 0))
		{ iNativeOldTab = 12; iNativeOldX = TILESX5; iNativeOldY = TILESY1; }

	if ((iNativeOldX == -1) || (iNativeOldY == -1)) { iIsCustom = 1; }
		else { iNativeTab = iNativeOldTab; }
}
/*****************************************************************************/
int Native (int iLocation, SDL_Renderer *screen, int iViaCustom)
/*****************************************************************************/
{
	SDL_Event event;
	int iNativeW;
	int iTemp;
	int iTemp2;
	int iNowOn;
	int iOldXPos;
	int iOldYPos;
	int iUseTile;
	int iChangingCustom;
	int iButton;
	int iUsed;
	int iXJoy1, iXJoy2;

	/*** Used for looping. ***/
	int iColorLoop;

	iChangingCustom = iViaCustom;
	iNativeW = 1;

	NativeOldTile();

	ShowNative (screen);
	while (iNativeW == 1)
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
							iUsed = 0;
							if (iOnTileNative != 0) {
								iUsed+=UseTileNative (iOnTileNative, iLocation, iCurRoom);
							}
							if (iUsed != 0)
							{
								iNativeW = 0;
								if (iChangingCustom == 1)
								{
									iChangingCustom = 0;
								} else {
									PlaySound ("wav/ok_close.wav");
								}
								iChanged++;
							}
							break;
						case SDL_CONTROLLER_BUTTON_B:
						case SDL_CONTROLLER_BUTTON_BACK:
							PlaySound ("wav/ok_close.wav"); iNativeW = 0; break;
						case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
							NativeAction ("left"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
							NativeAction ("right"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_UP:
							NativeAction ("up"); break;
						case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
							NativeAction ("down"); break;
					}
					ShowNative (screen);
					break;
				case SDL_CONTROLLERAXISMOTION: /*** triggers and analog sticks ***/
					iXJoy1 = SDL_JoystickGetAxis (joystick, 0);
					iXJoy2 = SDL_JoystickGetAxis (joystick, 3);
					if ((iXJoy1 < -30000) || (iXJoy2 < -30000)) /*** left ***/
					{
						if ((SDL_GetTicks() - joyleft) > 300)
						{
							PlaySound ("wav/screen2or3.wav");
							iNativeTab--;
							if (iNativeTab < 1) { iNativeTab = 12; }
							joyleft = SDL_GetTicks();
						}
					}
					if ((iXJoy1 > 30000) || (iXJoy2 > 30000)) /*** right ***/
					{
						if ((SDL_GetTicks() - joyright) > 300)
						{
							PlaySound ("wav/screen2or3.wav");
							iNativeTab++;
							if (iNativeTab > 12) { iNativeTab = 1; }
							joyright = SDL_GetTicks();
						}
					}
					ShowNative (screen);
					break;
				case SDL_KEYDOWN:
					iTemp = 0;
					switch (event.key.keysym.sym)
					{
						case SDLK_KP_ENTER:
						case SDLK_RETURN:
						case SDLK_SPACE:
							iUsed = 0;
							if ((event.key.keysym.mod & KMOD_LCTRL) ||
								(event.key.keysym.mod & KMOD_RCTRL))
							{
								for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
								{
									for (iTemp = 1; iTemp <= 30; iTemp++)
										{ iUsed+=UseTileNative (iOnTileNative, iTemp, iTemp2); }
								}
							} else if ((event.key.keysym.mod & KMOD_LSHIFT) ||
								(event.key.keysym.mod & KMOD_RSHIFT))
							{
								for (iTemp = 1; iTemp <= 30; iTemp++)
									{ iUsed+=UseTileNative (iOnTileNative, iTemp, iCurRoom); }
							} else if (iOnTileNative != 0) {
								iUsed+=UseTileNative (iOnTileNative, iLocation, iCurRoom);
							}
							if (iUsed != 0)
							{
								iNativeW = 0;
								if (iChangingCustom == 1)
								{
									iChangingCustom = 0;
								} else {
									PlaySound ("wav/ok_close.wav");
								}
								iChanged++;
							}
							break;
						case SDLK_ESCAPE:
						case SDLK_q:
						case SDLK_c:
							PlaySound ("wav/ok_close.wav"); iNativeW = 0; break;
						case SDLK_LEFT: NativeAction ("left"); break;
						case SDLK_RIGHT: NativeAction ("right"); break;
						case SDLK_UP: NativeAction ("up"); break;
						case SDLK_DOWN: NativeAction ("down"); break;
						case SDLK_LEFTBRACKET:
							PlaySound ("wav/screen2or3.wav");
							iNativeTab--;
							if (iNativeTab < 1) { iNativeTab = 12; }
							break;
						case SDLK_RIGHTBRACKET:
							PlaySound ("wav/screen2or3.wav");
							iNativeTab++;
							if (iNativeTab > 12) { iNativeTab = 1; }
							break;
						default: break;
					}
					ShowNative (screen);
					break;
				case SDL_MOUSEMOTION:
					iOldXPos = iXPos;
					iOldYPos = iYPos;
					iXPos = event.motion.x;
					iYPos = event.motion.y;
					if ((iOldXPos == iXPos) && (iOldYPos == iYPos)) { break; }

					iNowOn = OnTileNative();
					if ((iOnTileNative != iNowOn) && (iNowOn != 0))
					{
						iOnTileNative = iNowOn;
						ShowNative (screen);
					}
					break;
				case SDL_MOUSEBUTTONDOWN: /*** ChangePos ***/
					if (event.button.button == 1) /*** left mouse button ***/
					{
						/*** tabs ***/
						for (iButton = 1; iButton <= 12; iButton++)
						{
							if (InArea (-21 + (iButton * 50), 385,
								-21 + (iButton * 50) + 48, 385 + 62) == 1)
							{
								if (iNativeTabOn != iButton)
								{
									iNativeTabOn = iButton;
									ShowNative (screen);
								}
							}
						}

						if (InArea (656, 0, 692, 455) == 1) /*** close ***/
						{
							if (iCloseNativeOn != 1) { iCloseNativeOn = 1; }
							ShowNative (screen);
						}
					}
					break;
				case SDL_MOUSEBUTTONUP:
					iCloseNativeOn = 0;
					iNativeTabOn = 0;

					/*** tile ***/
					iUseTile = 0;
					if (InArea (2, 2, 654, 260) == 1) { iUseTile = 1; }

					/*** tabs ***/
					for (iButton = 1; iButton <= 12; iButton++)
					{
						if (InArea (-21 + (iButton * 50), 385,
							-21 + (iButton * 50) + 48, 385 + 62) == 1)
						{
							if (iNativeTab != iButton)
							{
								PlaySound ("wav/screen2or3.wav");
								iNativeTab = iButton;
							}
						}
					}

					/*** tab arrows ***/
					if (InArea (7, 385, 27, 447) == 1)
					{
						PlaySound ("wav/screen2or3.wav");
						iNativeTab--;
						if (iNativeTab < 1) { iNativeTab = 12; }
					}
					if (InArea (629, 385, 649, 447) == 1)
					{
						PlaySound ("wav/screen2or3.wav");
						iNativeTab++;
						if (iNativeTab > 12) { iNativeTab = 1; }
					}

					iUsed = 0;

					if (event.button.button == 1) /*** left mouse button, tile ***/
					{
						/*** On close: exit native. ***/
						if (InArea (656, 0, 692, 455) == 1)
							{ PlaySound ("wav/ok_close.wav"); iNativeW = 0; }

						/*** color ***/
						if (iNativeTab == 2)
						{
							/*** Start at 0x01, NOT 0x00. ***/
							for (iColorLoop = 0x01; iColorLoop <= 0x0f; iColorLoop++)
							{
								if (InArea (5 + (15 * (iColorLoop - 0x00)), 262,
									5 + (15 * (iColorLoop - 0x00)) + 14, 262 + 14) == 1)
									{ if (iNativeColor != iColorLoop) { iNativeColor =
									iColorLoop; PlaySound ("wav/check_box.wav"); } }
							}
							for (iColorLoop = 0x10; iColorLoop <= 0x1f; iColorLoop++)
							{
								if (InArea (5 + (15 * (iColorLoop - 0x10)), 277,
									5 + (15 * (iColorLoop - 0x10)) + 14, 277 + 14) == 1)
									{ if (iNativeColor != iColorLoop) { iNativeColor =
									iColorLoop; PlaySound ("wav/check_box.wav"); } }
							}
							for (iColorLoop = 0x20; iColorLoop <= 0x2f; iColorLoop++)
							{
								if (InArea (5 + (15 * (iColorLoop - 0x20)), 292,
									5 + (15 * (iColorLoop - 0x20)) + 14, 292 + 14) == 1)
									{ if (iNativeColor != iColorLoop) { iNativeColor =
									iColorLoop; PlaySound ("wav/check_box.wav"); } }
							}
							for (iColorLoop = 0x30; iColorLoop <= 0x3f; iColorLoop++)
							{
								if (InArea (5 + (15 * (iColorLoop - 0x30)), 307,
									5 + (15 * (iColorLoop - 0x30)) + 14, 307 + 14) == 1)
									{ if (iNativeColor != iColorLoop) { iNativeColor =
									iColorLoop; PlaySound ("wav/check_box.wav"); } }
							}
						}

						/*** mod ***/
						if (iNativeTab == 3)
						{
							iTemp = 0;
							if (PlusMinus (&iNativeMod, 25, 281, 1, 255, -10, 0))
								{ iTemp = 1; }
							if (PlusMinus (&iNativeMod, 40, 281, 1, 255, -1, 0))
								{ iTemp = 1; }
							if (PlusMinus (&iNativeMod, 110, 281, 1, 255, +1, 0))
								{ iTemp = 1; }
							if (PlusMinus (&iNativeMod, 125, 281, 1, 255, +10, 0))
								{ iTemp = 1; }
							if (iTemp == 1)
							{
								if ((iThingA[iCurRoom][iSelected - 1] == 23) &&
									(iModifierA[iCurRoom][iSelected - 1][1] != 0x00) &&
									(iModifierA[iCurRoom][iSelected - 1][1] != iNativeMod))
								{
									iModifierA[iCurRoom][iSelected - 1][1] = iNativeMod;
									iChanged++;
								}
							}
						}

						if (iUseTile == 1)
						{
							iUsed+=UseTileNative (iOnTileNative, iLocation, iCurRoom);
						}
					}

					if (event.button.button == 2)
					{
						if (iUseTile == 1)
						{
							for (iTemp = 1; iTemp <= 30; iTemp++)
							{
								iUsed+=UseTileNative (iOnTileNative, iTemp, iCurRoom);
							}
						}
					}

					if (event.button.button == 3)
					{
						if (iUseTile == 1)
						{
							for (iTemp2 = 1; iTemp2 <= iRooms; iTemp2++)
							{
								for (iTemp = 1; iTemp <= 30; iTemp++)
								{
									iUsed+=UseTileNative (iOnTileNative, iTemp, iTemp2);
								}
							}
						}
					}

					if (iUsed != 0)
					{
						iNativeW = 0;
						if (iChangingCustom == 1)
						{
							iChangingCustom = 0;
						} else {
							PlaySound ("wav/ok_close.wav");
						}
						iChanged++;
					}

					ShowNative (screen);
					break;
				case SDL_WINDOWEVENT:
					switch (event.window.event)
					{
						case SDL_WINDOWEVENT_EXPOSED:
							ShowNative (screen); break;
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

	return (iChangingCustom);
}
/*****************************************************************************/
void ShowNative (SDL_Renderer *screen)
/*****************************************************************************/
{
	int iMod;
	int iButton;
	int iThing, iMod1;
	char sText[MAX_TEXT + 2];

	/*** main ***/
	ShowImage (-3, (int[]){7, 0, 0, 0}, screen, 31, 0, 0, 692, 455);

	/*** compatibility ***/
	DisplayTextLine (368, 366, COMPATIBLE_NATIVE,
		font2, color_mag, color_wh, 0);

	/*** tiles ***/
	if (cCurType == 'd') { iMod = 10; } else { iMod = 11; }
	ShowImage (-3, (int[]){iMod, iNativeTab, 0, 0},
		screen, 137, 0, 0, 648, 318);

	switch (iNativeTab)
	{
		case 2:
			/*** 6-bit color X ***/
			ShowImage (-12, (int[]){12, 0, 0, 0}, screen, 220, 0, 0, 14, 14);
			break;
		case 3:
			/*** mod ***/
			CenterNumber (screen, iNativeMod, 53, 281, color_bl, color_wh, 0);
			break;
	}

	/*** tabs ***/
	for (iButton = 1; iButton <= 12; iButton++)
	{
		if (iButton == iNativeTab)
		{
			/*** up; current ***/
			ShowImageBasic (imgnativetab_0a[iButton],
				-21 + (iButton * 50), 385,
				"imgnativetab_0a[iButton]",
				ascreen, iScale, 1);
		} else {
			if (iButton != iNativeTabOn)
			{
				/*** up ***/
				ShowImageBasic (imgnativetab_0[iButton],
					-21 + (iButton * 50), 385,
					"imgnativetab_0[iButton]",
					ascreen, iScale, 1);
			} else {
				/*** down ***/
				ShowImageBasic (imgnativetab_1[iButton],
					-21 + (iButton * 50), 385,
					"imgnativetab_1[iButton]",
					ascreen, iScale, 1);
			}
		}
	}

	/*** close ***/
	switch (iCloseNativeOn)
	{
		case 0: /*** off ***/
			ShowImage (-12, (int[]){31, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
		case 1: /*** on ***/
			ShowImage (-12, (int[]){32, 0, 0, 0}, screen, 47, 0, 0, 36, 455); break;
	}

	/*** old tile ***/
	if (iNativeTab == iNativeOldTab)
	{
		ShowImage (-3, (int[]){9, 0, 0, 0}, screen, 217, 0, 0, 52, 66);
	}

	/*** bright magenta border ***/
	if (iOnTileNative != 0)
		{ ShowImage (-3, (int[]){8, 0, 0, 0}, screen, 216, 0, 0, 52, 66); }

	/*** preview ***/
	iThing = -1; iMod1 = -1;
	switch (iNativeTab)
	{
		case 1:
			switch (iOnTileNative)
			{
				/*** First row. ***/
				case 1: iThing = 0; iMod1 = 12; break;
				case 2: iThing = 0; iMod1 = 4; break;
				case 3: iThing = 0; iMod1 = 13; break;
				case 4: iThing = 0; iMod1 = 5; break;
				/*** Second row. ***/
				case 14: iThing = 1; iMod1 = 6; break;
				case 15: iThing = 1; iMod1 = 14; break;
				case 16: iThing = 1; iMod1 = 13; break;
				case 17: iThing = 1; iMod1 = 5; break;
				/*** Third row. ***/
				case 27: iThing = 20; iMod1 = 6; break;
				case 28: iThing = 20; iMod1 = 14; break;
				case 29: iThing = 20; iMod1 = 12; break;
				case 30: iThing = 20; iMod1 = 4; break;
			}
			break;
		case 2:
			switch (iOnTileNative)
			{
				/*** First row. ***/
				case 1: iThing = 19; iMod1 = iNativeColor; break;
				case 2: iThing = 30; iMod1 = iNativeColor; break;
			}
			break;
		case 3:
			switch (iOnTileNative)
			{
				/*** First row. ***/
				case 1: iThing = 23; iMod1 = iNativeMod; break;
				case 2: iThing = 24; iMod1 = 0x01; break;
			}
			break;
		case 12:
			switch (iOnTileNative)
			{
				/*** First row. ***/
				case 1: iThing = 1; iMod1 = 4; break;
				case 2: iThing = 1; iMod1 = 7; break;
				case 3: iThing = 1; iMod1 = 8; break;
				case 4: iThing = 1; iMod1 = 9; break;
				case 5: iThing = 31; iMod1 = 0; break;
			}
			break;
	}
	if ((iThing != -1) && (iMod1 != -1))
	{
		/*** preview image ***/
		ShowImage (iThing, (int[]){iMod1, 0, 0, 0},
			screen, 219, 0, 0, iTileW, iTileH);

		/*** preview text ***/
		snprintf (sText, MAX_TEXT, "%i", iThing);
		DisplayTextLine (526, 196, sText, font1, color_wh, color_g8, 0);
		snprintf (sText, MAX_TEXT, "%i", iMod1);
		DisplayTextLine (526, 221, sText, font1, color_wh, color_g8, 0);
	}

	/*** refresh screen ***/
	SDL_RenderPresent (screen);
}
/*****************************************************************************/
int OnTileNative (void)
/*****************************************************************************/
{
	int iTempX, iTempY;
	int iTempOn;

	for (iTempY = 0; iTempY < 4; iTempY++)
	{
		for (iTempX = 0; iTempX < 10; iTempX++)
		{
			if (InArea (4 + (iTempX * (TILEWIDTH + 2)),
				4 + (iTempY * (TILEHEIGHT + 2)),
				2 + ((iTempX + 1) * (TILEWIDTH + 2)),
				2 + ((iTempY + 1) * (TILEHEIGHT + 2))) == 1)
			{
				iTempOn = (iTempY * 13) + iTempX + 1;
				return (iTempOn);
			}
		}
	}

	return (0);
}
/*****************************************************************************/
int UseTileNative (int iTile, int iLocation, int iRoom)
/*****************************************************************************/
{
	int iUsed;

	iUsed = 1;

	switch (iNativeTab)
	{
		case 1:
			switch (iTile)
			{
				/*** First row. ***/
				case 1: SetLocation (iRoom, iLocation, 0, 12, -1, -1, -1); break;
				case 2: SetLocation (iRoom, iLocation, 0, 4, -1, -1, -1); break;
				case 3: SetLocation (iRoom, iLocation, 0, 13, -1, -1, -1); break;
				case 4: SetLocation (iRoom, iLocation, 0, 5, -1, -1, -1); break;
				/*** Second row. ***/
				case 14: SetLocation (iRoom, iLocation, 1, 6, -1, -1, -1); break;
				case 15: SetLocation (iRoom, iLocation, 1, 14, -1, -1, -1); break;
				case 16: SetLocation (iRoom, iLocation, 1, 13, -1, -1, -1); break;
				case 17: SetLocation (iRoom, iLocation, 1, 5, -1, -1, -1); break;
				/*** Third row. ***/
				case 27: SetLocation (iRoom, iLocation, 20, 6, -1, -1, -1); break;
				case 28: SetLocation (iRoom, iLocation, 20, 14, -1, -1, -1); break;
				case 29: SetLocation (iRoom, iLocation, 20, 12, -1, -1, -1); break;
				case 30: SetLocation (iRoom, iLocation, 20, 4, -1, -1, -1); break;
				/***/
				default: iUsed = 0; break;
			}
			break;
		case 2:
			switch (iTile)
			{
				/*** First row. ***/
				case 1: SetLocation (iRoom, iLocation,
					19, iNativeColor, -1, -1, -1); break;
				case 2: SetLocation (iRoom, iLocation,
					30, iNativeColor, -1, -1, -1); break;
				/***/
				default: iUsed = 0; break;
			}
			break;
		case 3:
			switch (iTile)
			{
				/*** First row. ***/
				case 1: SetLocation (iRoom, iLocation,
					23, iNativeMod, -1, -1, -1); break;
				case 2: SetLocation (iRoom, iLocation,
					24, 0x01, -1, -1, -1); break;
				/***/
				default: iUsed = 0; break;
			}
			break;
		case 12:
			switch (iTile)
			{
				/*** First row. ***/
				case 1: SetLocation (iRoom, iLocation, 1, 4, -1, -1, -1); break;
				case 2: SetLocation (iRoom, iLocation, 1, 7, -1, -1, -1); break;
				case 3: SetLocation (iRoom, iLocation, 1, 8, -1, -1, -1); break;
				case 4: SetLocation (iRoom, iLocation, 1, 9, -1, -1, -1); break;
				case 5: SetLocation (iRoom, iLocation, 31, 0, -1, -1, -1); break;
				/***/
				default: iUsed = 0; break;
			}
			break;
		default:
			iUsed = 0;
			break;
	}

	return (iUsed);
}
