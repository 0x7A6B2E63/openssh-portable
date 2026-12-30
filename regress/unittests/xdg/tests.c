/* 	$OpenBSD: tests.c,v 1.1 2026/06/14 04:08:05 djm Exp $ */
/*
 * Regress test for XDG resolution helpers.
 *
 * Placed in the public domain.
 */

#include "includes.h"

#include <sys/types.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "../test_helper/test_helper.h"

#include "log.h"
#include "misc.h"
#include "xdg.h"

void test_xdg(void);

void
tests(void)
{
	test_xdg();
}

void
benchmarks(void)
{
	printf("no benchmarks\n");
}
