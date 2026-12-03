/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _LINUX_NABU_CHARGE_LIMIT_H
#define _LINUX_NABU_CHARGE_LIMIT_H

#include <linux/kconfig.h>
#include <linux/types.h>

enum nabu_charge_path {
	NABU_CHARGE_PATH_PPS,
	NABU_CHARGE_PATH_QC,
};

#if IS_REACHABLE(CONFIG_QPNP_SMB5_NABU)
bool nabu_charge_limit_requested(void);
void nabu_charge_limit_path_ready(enum nabu_charge_path path, bool ready);
#else
static inline bool nabu_charge_limit_requested(void)
{
	return false;
}

static inline void nabu_charge_limit_path_ready(enum nabu_charge_path path,
						bool ready)
{
}
#endif

#endif
