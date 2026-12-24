/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "../formats/snes_bytes.h"

#include <stdio.h>

int main (void)
{
	int iRight;
	int iLeft;
	int iExpected;
	int iValue;
	int iOutRight;
	int iOutLeft;

	for (iRight = 0; iRight <= 255; iRight++)
	{
		for (iLeft = 0; iLeft <= 255; iLeft++)
		{
			iExpected = (iRight << 8) | iLeft;
			if (iExpected >= 32768) { iExpected -= 65536; }
			iValue = IntsToHexToSSLittleEndian (iRight, iLeft);
			if (iValue != iExpected)
			{
				fprintf (stderr, "encode mismatch for %02x %02x\n",
					(unsigned int)iRight, (unsigned int)iLeft);
				return (1);
			}

			SSLittleEndianToHexToInts (iValue, &iOutRight, &iOutLeft);
			if ((iOutRight != iRight) || (iOutLeft != iLeft))
			{
				fprintf (stderr, "round-trip mismatch for %02x %02x\n",
					(unsigned int)iRight, (unsigned int)iLeft);
				return (1);
			}
		}
	}

	printf ("SNES signed-word conversions: all 65536 values passed.\n");
	return (0);
}
