/*
 * Regress test for XDG Base Directory resolution helpers.
 *
 * Placed in the public domain.
 */

#include "includes.h"

#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../test_helper/test_helper.h"

#include "log.h"
#include "misc.h"
#include "xmalloc.h"
#include "xdg.h"

void test_xdg(void);

static void
test_ssh_user_dir(void)
{
	char *p;

	TEST_START("ssh_user_dir returns non-NULL");
	p = ssh_user_dir();
	ASSERT_PTR_NE(p, NULL);
	free(p);
	TEST_DONE();

	TEST_START("ssh_user_dir ends with ssh or .ssh");
	p = ssh_user_dir();
	ASSERT_PTR_NE(p, NULL);
	if (getenv("XDG_CONFIG_HOME") != NULL &&
	    getenv("XDG_CONFIG_HOME")[0] == '/')
		ASSERT_STRING_ENDS_WITH(p, "/ssh");
	else
		ASSERT_STRING_ENDS_WITH(p, "/.ssh");
	free(p);
	TEST_DONE();
}

static void
test_ssh_user_file(void)
{
	char *p;

	TEST_START("ssh_user_file returns non-NULL");
	p = ssh_user_file("config");
	ASSERT_PTR_NE(p, NULL);
	free(p);
	TEST_DONE();

	TEST_START("ssh_user_file ends with filename");
	p = ssh_user_file("known_hosts");
	ASSERT_PTR_NE(p, NULL);
	ASSERT_STRING_ENDS_WITH(p, "/known_hosts");
	free(p);
	TEST_DONE();
}

static void
test_ssh_keys_dir(void)
{
	char *p;

	TEST_START("ssh_keys_dir returns non-NULL");
	p = ssh_keys_dir();
	ASSERT_PTR_NE(p, NULL);
	free(p);
	TEST_DONE();

	TEST_START("ssh_keys_dir starts with /var/lib/ssh-keys");
	p = ssh_keys_dir();
	ASSERT_PTR_NE(p, NULL);
	ASSERT_STRING_STARTS_WITH(p, "/var/lib/ssh-keys/");
	free(p);
	TEST_DONE();
}

static void
test_ssh_keys_file(void)
{
	char *p;

	TEST_START("ssh_keys_file returns non-NULL");
	p = ssh_keys_file("id_rsa");
	ASSERT_PTR_NE(p, NULL);
	free(p);
	TEST_DONE();

	TEST_START("ssh_keys_file ends with filename");
	p = ssh_keys_file("id_ed25519");
	ASSERT_PTR_NE(p, NULL);
	ASSERT_STRING_ENDS_WITH(p, "/id_ed25519");
	free(p);
	TEST_DONE();
}

void
test_xdg(void)
{
	test_ssh_user_dir();
	test_ssh_user_file();
	test_ssh_keys_dir();
	test_ssh_keys_file();
}
