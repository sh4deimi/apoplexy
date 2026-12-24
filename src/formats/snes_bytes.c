/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "snes_bytes.h"

int IntsToHexToSSLittleEndian (int iHexRight, int iHexLeft)
{
	unsigned int iValue;

	iValue = (((unsigned int)iHexRight & 0xffu) << 8) |
		((unsigned int)iHexLeft & 0xffu);
	if (iValue <= 0x7fffu)
	{
		return ((int)iValue);
	} else {
		return ((int)iValue - 0x10000);
	}
}

void SSLittleEndianToHexToInts (int iValue, int *iHexRight, int *iHexLeft)
{
	unsigned int iUnsignedValue;

	iUnsignedValue = (unsigned int)iValue & 0xffffu;
	*iHexRight = (int)((iUnsignedValue >> 8) & 0xffu);
	*iHexLeft = (int)(iUnsignedValue & 0xffu);
}
