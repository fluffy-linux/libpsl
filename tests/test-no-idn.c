/*
 * SPDX-License-Identifier: MIT
 *
 * See the LICENSE file in the root directory for details and copyrights.
 *
 * This file is part of libpsl.
 *
 * libpsl without its module for libidn2 (src/idn.c): a name that isn't ASCII
 * isn't put in lowercase, and says so; a list with such names is read, and
 * their punycode is found in it.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <libpsl.h>

static int failed;

static void check(int ok, const char *what)
{
	printf("%s: %s\n", ok ? "ok" : "FAILED", what);
	failed += !ok;
}

int main(void)
{
	static char list[] = "de\n\303\266rtchen.de\n";
	char *lower = NULL;
	FILE *fp = fmemopen(list, sizeof(list) - 1, "r");
	psl_ctx_t *psl = psl_load_fp(fp);

	fclose(fp);

	check(strstr(psl_get_version(), "no IDNA support") != NULL, "the version names no libidn2");
	check(psl_str_to_utf8lower("\303\226rtchen.de", "utf-8", NULL, &lower) == PSL_ERR_CONVERTER && !lower, "no lowercase of a name that isn't ASCII");
	check(psl_str_to_utf8lower("EXAMPLE.de", NULL, NULL, &lower) == PSL_SUCCESS && !strcmp(lower, "example.de"), "lowercase of an ASCII name");
	check(psl_is_public_suffix(psl, "\303\266rtchen.de"), "a suffix in UTF-8");
	check(psl_is_public_suffix(psl, "xn--rtchen-vxa.de"), "a suffix in punycode");
	check(!psl_is_public_suffix(psl, "a.xn--rtchen-vxa.de"), "no suffix");

	psl_free_string(lower);
	psl_free(psl);

	return failed;
}
