/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "snes_bytes.h"

#include <stdio.h>
#include <stdlib.h>

#define SNES_HEX_LENGTH 100

int IntsToHexToSSLittleEndian (int iHexRight, int iHexLeft)
{
	char sHex[SNES_HEX_LENGTH];
	int iValue;

	snprintf (sHex, sizeof (sHex), "%02x%02x", iHexRight, iHexLeft);
	iValue = (int)strtol (sHex, NULL, 16);
	if (iValue <= 32767)
	{
		return (iValue);
	} else {
		return ((65535 - iValue + 1) * -1);
	}
}

void SSLittleEndianToHexToInts (int iValue, int *iHexRight, int *iHexLeft)
{
	char sHex[SNES_HEX_LENGTH];
	char sHexRight[SNES_HEX_LENGTH];
	char sHexLeft[SNES_HEX_LENGTH];

	snprintf (sHex, sizeof (sHex), "%04x", iValue);
	snprintf (sHexRight, sizeof (sHexRight), "%c%c", sHex[0], sHex[1]);
	snprintf (sHexLeft, sizeof (sHexLeft), "%c%c", sHex[2], sHex[3]);
	*iHexLeft = (int)strtol (sHexLeft, NULL, 16);
	*iHexRight = (int)strtol (sHexRight, NULL, 16);
}
