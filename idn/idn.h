/*
 * SPDX-License-Identifier: MIT
 *
 * The functions of the module libpsl-idn.so (idn.c).
 */

#ifndef PSL_IDN_H
#define PSL_IDN_H

#include <stddef.h>

#pragma GCC visibility push(default)

/* libidn2's version */
extern const char psl_idn_version[];

/* 0: *ascii is the name in punycode, to be freed */
int psl_idn_toASCII(const char *utf8, char **ascii);

/* in lowercase and NFKC, to be freed, or NULL; len counts a final 0 to have one in the result */
char *psl_idn_tolower(const char *utf8, size_t len);

#pragma GCC visibility pop

#endif
