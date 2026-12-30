/*
 * xdg.c - XDG Base Directory resolution helpers for SSH artifacts.
 *
 * Copyright (c) 2025. All rights reserved.
 *
 * Permission to use, copy, modify, and distribute this software for any
 * purpose with or without fee is hereby granted, provided that the above
 * copyright notice and this permission notice appear in all copies.
 *
 * THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES
 * WITH REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF
 * MERCHANTABILITY AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR
 * ANY SPECIAL, DIRECT, INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES
 * WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS, WHETHER IN AN
 * ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION, ARISING OUT OF
 * OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THIS SOFTWARE.
 */

#include "includes.h"

#include <sys/types.h>
#include <sys/stat.h>

#include <pwd.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "xmalloc.h"
#include "log.h"
#include "misc.h"	/* mkdir_path */
#include "pathnames.h"
#include "xdg.h"

/**
 * @brief Resolve the user's SSH configuration directory.
 *
 * Uses $XDG_CONFIG_HOME/ssh when set and absolute; otherwise falls back to
 * ~/.ssh so existing installations keep working (compatibility mode).
 *
 * @return A freshly allocated path that the caller must free.
 */
char *
ssh_user_dir(void)
{
	const char *xdg, *home;
	struct passwd *pw;
	char *dir;

	xdg = getenv("XDG_CONFIG_HOME");
	if (xdg != NULL && *xdg != '\0' && xdg[0] == '/') {
		if (xasprintf(&dir, "%s/ssh", xdg) == -1)
			fatal("ssh_user_dir: xasprintf");
		return dir;
	}

	if ((pw = getpwuid(getuid())) == NULL)
		fatal("ssh_user_dir: getpwuid failed");
	home = pw->pw_dir;
	if (home == NULL || *home == '\0')
		fatal("ssh_user_dir: no home directory");

	if (xasprintf(&dir, "%s/" _PATH_SSH_USER_DIR, home) == -1)
		fatal("ssh_user_dir: xasprintf");
	return dir;
}

/**
 * @brief Resolve <file> inside the user's SSH configuration directory.
 *
 * @param file Bare filename (e.g. "config", "known_hosts").
 * @return A freshly allocated path that the caller must free.
 */
char *
ssh_user_file(const char *file)
{
	char *dir, *path;

	dir = ssh_user_dir();
	if (xasprintf(&path, "%s/%s", dir, file) == -1)
		fatal("ssh_user_file: xasprintf");
	free(dir);
	return path;
}

/**
 * @brief Resolve the user's key directory (outside $HOME).
 *
 * Default: /var/lib/ssh-keys/<username>. The directory is created with mode
 * 0700 if it does not exist, so callers can write keys there directly.
 *
 * @return A freshly allocated path that the caller must free.
 */
char *
ssh_data_dir(void)
{
	const char *xdg, *home;
	struct passwd *pw;
	char *dir;

	xdg = getenv("XDG_DATA_HOME");
	if (xdg != NULL && *xdg != '\0' && xdg[0] == '/') {
		if (xasprintf(&dir, "%s/ssh", xdg) == -1)
			fatal("ssh_data_dir: xasprintf");
	} else {
		if ((pw = getpwuid(getuid())) == NULL)
			fatal("ssh_data_dir: getpwuid failed");
		home = pw->pw_dir;
		if (home == NULL || *home == '\0')
			fatal("ssh_data_dir: no home directory");
		if (xasprintf(&dir, "%s/.local/share/ssh", home) == -1)
			fatal("ssh_data_dir: xasprintf");
	}
	if (mkdir_path(dir, 0700) != 0)
		error("Could not create data directory '%s'", dir);
	return dir;
}

char *
ssh_data_file(const char *name)
{
	char *dir, *path;
	dir = ssh_data_dir();
	if (xasprintf(&path, "%s/%s", dir, name) == -1)
		fatal("ssh_data_file: xasprintf");
	free(dir);
	return path;
}

char *
ssh_cache_dir(void)
{
	const char *xdg, *home;
	struct passwd *pw;
	char *dir;

	xdg = getenv("XDG_CACHE_HOME");
	if (xdg != NULL && *xdg != '\0' && xdg[0] == '/') {
		if (xasprintf(&dir, "%s/ssh", xdg) == -1)
			fatal("ssh_cache_dir: xasprintf");
	} else {
		if ((pw = getpwuid(getuid())) == NULL)
			fatal("ssh_cache_dir: getpwuid failed");
		home = pw->pw_dir;
		if (home == NULL || *home == '\0')
			fatal("ssh_cache_dir: no home directory");
		if (xasprintf(&dir, "%s/.cache/ssh", home) == -1)
			fatal("ssh_cache_dir: xasprintf");
	}
	if (mkdir_path(dir, 0700) != 0)
		error("Could not create cache directory '%s'", dir);
	return dir;
}

char *
ssh_cache_file(const char *name)
{
	char *dir, *path;
	dir = ssh_cache_dir();
	if (xasprintf(&path, "%s/%s", dir, name) == -1)
		fatal("ssh_cache_file: xasprintf");
	free(dir);
	return path;
}

char *
ssh_keys_dir(void)
{
	char *dir, *path;

	dir = ssh_data_dir();
	if (xasprintf(&path, "%s/keys", dir) == -1)
		fatal("ssh_keys_dir: xasprintf");
	free(dir);
	if (mkdir_path(path, 0700) != 0)
		error("Could not create key directory '%s'", path);
	return path;
}

/**
 * @brief Resolve <name> inside the user's key directory.
 *
 * @param name Bare filename (e.g. "id_rsa").
 * @return A freshly allocated path that the caller must free.
 */
char *
ssh_keys_file(const char *name)
{
	char *dir, *path;

	dir = ssh_keys_dir();
	if (xasprintf(&path, "%s/%s", dir, name) == -1)
		fatal("ssh_keys_file: xasprintf");
	free(dir);
	return path;
}