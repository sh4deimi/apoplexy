/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef APOPLEXY_FORMATS_SNES_BYTES_H
#define APOPLEXY_FORMATS_SNES_BYTES_H

int IntsToHexToSSLittleEndian (int iHexRight, int iHexLeft);
void SSLittleEndianToHexToInts (int iValue, int *iHexRight, int *iHexLeft);

#endif
