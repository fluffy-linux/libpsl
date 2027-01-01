/*
 * SPDX-License-Identifier: MIT
 *
 * See the LICENSE file in the root directory for details and copyrights.
 *
 * This file is part of libpsl.
 *
 * What needs libidn2 and libunistring: names that aren't ASCII.  A module of
 * its own, which libpsl opens at the first such name (psl.c, idn_open), so
 * that libpsl can be installed without either library.
 */

#include "idn.h"

#include <idn2.h>
#include <unicase.h>

const char psl_idn_version[] = IDN2_VERSION;

/* IDN2_NONTRANSITIONAL converts to lowercase, IDN2_NFC_INPUT to NFC. */
int psl_idn_toASCII(const char *utf8, char **ascii)
{
	return idn2_lookup_u8((const uint8_t *)utf8, (uint8_t **)ascii, IDN2_NFC_INPUT | IDN2_NONTRANSITIONAL) == IDN2_OK ? 0 : -1;
}

char *psl_idn_tolower(const char *utf8, size_t len)
{
	return (char *)u8_tolower((const uint8_t *)utf8, len, 0, UNINORM_NFKC, NULL, &len);
}
