/*
 * xdg.h - XDG Base Directory resolution helpers for SSH artifacts.
 *
 * Centralizes resolution of user-facing SSH paths (config, keys, runtime)
 * according to the XDG Base Directory Specification, with fallback to the
 * legacy ~/.ssh location for backward compatibility.
 */
#ifndef XDG_H
#define XDG_H

/*
 * Resolve the user's SSH configuration directory.
 * Returns a freshly allocated path that the caller must free.
 * Uses $XDG_CONFIG_HOME/ssh when set (and absolute), otherwise ~/.ssh.
 */
char	*ssh_user_dir(void);

/*
 * Resolve <file> inside the user's SSH configuration directory.
 * Returns a freshly allocated path that the caller must free.
 */
char	*ssh_user_file(const char *file);

/*
 * Resolve the user's key directory (outside $HOME).
 * Returns a freshly allocated path that the caller must free.
 * Default: /var/lib/ssh-keys/<username>.
 */
char	*ssh_data_dir(void);
char	*ssh_data_file(const char *name);
char	*ssh_cache_dir(void);
char	*ssh_cache_file(const char *name);
char	*ssh_keys_dir(void);

/*
 * Resolve <name> inside the user's key directory.
 * Returns a freshly allocated path that the caller must free.
 */
char	*ssh_keys_file(const char *name);

#endif /* XDG_H */