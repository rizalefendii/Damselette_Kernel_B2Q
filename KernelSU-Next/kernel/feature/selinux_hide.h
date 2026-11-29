#ifndef __KSU_H_SELINUX_HIDE
#define __KSU_H_SELINUX_HIDE

#include <linux/types.h>

int sepol_expected_argc(u32 cmd);

void ksu_selinux_hide_init(void);
void ksu_selinux_hide_exit(void);
void ksu_selinux_hide_handle_second_stage(void);
void ksu_selinux_hide_handle_post_fs_data(void);

bool ksu_selinux_hide_is_enabled(void);
bool ksu_selinux_hide_is_hidden_type(const char *type_name);
bool ksu_selinux_hide_is_dirty_type_pair(const char *stype, const char *ttype);

#endif
