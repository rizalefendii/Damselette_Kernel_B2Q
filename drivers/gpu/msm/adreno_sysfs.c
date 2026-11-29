// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2014-2020, The Linux Foundation. All rights reserved.
 * Copyright (c) 2022 Qualcomm Innovation Center, Inc. All rights reserved.
 */

#include <dt-bindings/regulator/qcom,rpmh-regulator-levels.h>
#include <linux/devfreq.h>
#include <linux/mutex.h>
#include <linux/pm_opp.h>
#include <linux/sysfs.h>

#include "adreno.h"
#include "adreno_a6xx_gmu.h"
#include "adreno_sysfs.h"

static int _ft_policy_store(struct adreno_device *adreno_dev,
		unsigned int val)
{
	adreno_dev->ft_policy = val & KGSL_FT_POLICY_MASK;
	return 0;
}

static unsigned int _ft_policy_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->ft_policy;
}

static int _ft_pagefault_policy_store(struct adreno_device *adreno_dev,
		unsigned int val)
{
	struct kgsl_device *device = KGSL_DEVICE(adreno_dev);
	int ret = 0;

	mutex_lock(&device->mutex);
	val &= KGSL_FT_PAGEFAULT_MASK;

	if (device->state == KGSL_STATE_ACTIVE)
		ret = kgsl_mmu_set_pagefault_policy(&device->mmu,
			(unsigned long) val);

	if (ret == 0)
		adreno_dev->ft_pf_policy = val;

	mutex_unlock(&device->mutex);

	return 0;
}

static unsigned int _ft_pagefault_policy_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->ft_pf_policy;
}

static int _gpu_llc_slice_enable_store(struct adreno_device *adreno_dev,
		bool val)
{
	if (!IS_ERR_OR_NULL(adreno_dev->gpu_llc_slice))
		adreno_dev->gpu_llc_slice_enable = val;
	return 0;
}

static bool _gpu_llc_slice_enable_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->gpu_llc_slice_enable;
}

static int _gpuhtw_llc_slice_enable_store(struct adreno_device *adreno_dev,
		bool val)
{
	if (!IS_ERR_OR_NULL(adreno_dev->gpuhtw_llc_slice))
		adreno_dev->gpuhtw_llc_slice_enable = val;
	return 0;
}

static bool _gpuhtw_llc_slice_enable_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->gpuhtw_llc_slice_enable;
}

static int _ft_long_ib_detect_store(struct adreno_device *adreno_dev, bool val)
{
	adreno_dev->long_ib_detect = val ? true : false;
	return 0;
}

static bool _ft_long_ib_detect_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->long_ib_detect;
}

static bool _ft_hang_intr_status_show(struct adreno_device *adreno_dev)
{
	/* Hang interrupt is always on on all targets */
	return true;
}

static int _hwcg_store(struct adreno_device *adreno_dev, bool val)
{
	if (adreno_dev->hwcg_enabled == val)
		return 0;

	return adreno_power_cycle_bool(adreno_dev, &adreno_dev->hwcg_enabled,
		val);
}

static bool _hwcg_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->hwcg_enabled;
}

static int _throttling_store(struct adreno_device *adreno_dev, bool val)
{
	if (!adreno_is_a540(adreno_dev) ||
		adreno_dev->throttling_enabled == val)
		return 0;

	return adreno_power_cycle_bool(adreno_dev,
		&adreno_dev->throttling_enabled, val);
}

static bool _throttling_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->throttling_enabled;
}

static int _sptp_pc_store(struct adreno_device *adreno_dev, bool val)
{
	if (!ADRENO_FEATURE(adreno_dev, ADRENO_SPTP_PC) ||
		adreno_dev->sptp_pc_enabled == val)
		return 0;

	return adreno_power_cycle_bool(adreno_dev, &adreno_dev->sptp_pc_enabled,
		val);
}

static bool _sptp_pc_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->sptp_pc_enabled;
}

static int _lm_store(struct adreno_device *adreno_dev, bool val)
{
	if (!ADRENO_FEATURE(adreno_dev, ADRENO_LM) ||
		adreno_dev->lm_enabled == val)
		return 0;

	return adreno_power_cycle_bool(adreno_dev, &adreno_dev->lm_enabled,
		val);
}

static bool _lm_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->lm_enabled;
}

static int _ifpc_store(struct adreno_device *adreno_dev, bool val)
{
	return gmu_core_dev_ifpc_store(KGSL_DEVICE(adreno_dev), val);
}

static bool _ifpc_show(struct adreno_device *adreno_dev)
{
	return gmu_core_dev_ifpc_show(KGSL_DEVICE(adreno_dev));
}

static unsigned int _ifpc_count_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->ifpc_count;
}

static bool _acd_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->acd_enabled;
}

static int _acd_store(struct adreno_device *adreno_dev, bool val)
{
	return gmu_core_dev_acd_set(KGSL_DEVICE(adreno_dev), val);
}

static bool _bcl_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->bcl_enabled;
}

static int _bcl_store(struct adreno_device *adreno_dev, bool val)
{
	if (!ADRENO_FEATURE(adreno_dev, ADRENO_BCL) ||
				adreno_dev->bcl_enabled == val)
		return 0;

	return adreno_power_cycle_bool(adreno_dev, &adreno_dev->bcl_enabled,
					val);
}

static bool _perfcounter_show(struct adreno_device *adreno_dev)
{
	return adreno_dev->perfcounter;
}

static int _perfcounter_store(struct adreno_device *adreno_dev, bool val)
{
	if (adreno_dev->perfcounter == val)
		return 0;

	return adreno_power_cycle_bool(adreno_dev, &adreno_dev->perfcounter, val);
}

ssize_t adreno_sysfs_store_u32(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	struct adreno_device *adreno_dev = ADRENO_DEVICE(dev_get_drvdata(dev));
	const struct adreno_sysfs_attribute_u32 *_attr =
		container_of(attr, struct adreno_sysfs_attribute_u32, attr);
	u32 val;
	int ret;

	ret = kstrtou32(buf, 0, &val);
	if (ret)
		return ret;

	ret = _attr->store(adreno_dev, val);
	if (ret)
		return ret;

	return count;
}

ssize_t adreno_sysfs_show_u32(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct adreno_device *adreno_dev = ADRENO_DEVICE(dev_get_drvdata(dev));
	const struct adreno_sysfs_attribute_u32 *_attr =
		container_of(attr, struct adreno_sysfs_attribute_u32, attr);

	return scnprintf(buf, PAGE_SIZE, "0x%X\n", _attr->show(adreno_dev));
}

ssize_t adreno_sysfs_store_bool(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	struct adreno_device *adreno_dev = ADRENO_DEVICE(dev_get_drvdata(dev));
	const struct adreno_sysfs_attribute_bool *_attr =
		container_of(attr, struct adreno_sysfs_attribute_bool, attr);
	bool val;
	int ret;

	ret = kstrtobool(buf, &val);
	if (ret)
		return ret;

	ret = _attr->store(adreno_dev, val);
	if (ret)
		return ret;

	return count;
}

ssize_t adreno_sysfs_show_bool(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct adreno_device *adreno_dev = ADRENO_DEVICE(dev_get_drvdata(dev));
	const struct adreno_sysfs_attribute_bool *_attr =
		container_of(attr, struct adreno_sysfs_attribute_bool, attr);

	return scnprintf(buf, PAGE_SIZE, "%d\n", _attr->show(adreno_dev));
}

static ADRENO_SYSFS_U32(ft_policy);
static ADRENO_SYSFS_U32(ft_pagefault_policy);
static ADRENO_SYSFS_BOOL(ft_long_ib_detect);
static ADRENO_SYSFS_RO_BOOL(ft_hang_intr_status);
static ADRENO_SYSFS_BOOL(gpu_llc_slice_enable);
static ADRENO_SYSFS_BOOL(gpuhtw_llc_slice_enable);

static DEVICE_INT_ATTR(wake_nice, 0644, adreno_wake_nice);
static DEVICE_INT_ATTR(wake_timeout, 0644, adreno_wake_timeout);

static ADRENO_SYSFS_BOOL(sptp_pc);
static ADRENO_SYSFS_BOOL(lm);
static ADRENO_SYSFS_BOOL(hwcg);
static ADRENO_SYSFS_BOOL(throttling);
static ADRENO_SYSFS_BOOL(ifpc);
static ADRENO_SYSFS_RO_U32(ifpc_count);
static ADRENO_SYSFS_BOOL(acd);
static ADRENO_SYSFS_BOOL(bcl);
static ADRENO_SYSFS_BOOL(perfcounter);

#define ADRENO_TUNE_MAX_PCT		25U
#define ADRENO_TUNE_MAX_UV_STEPS	4U
#define ADRENO_TUNE_MAX_CORNERS		32U

struct adreno_tune_ctx {
	unsigned int num;
	unsigned int new_freq[KGSL_MAX_PWRLEVELS];
	unsigned int old_freq[KGSL_MAX_PWRLEVELS];
	u32 new_vlvl[KGSL_MAX_PWRLEVELS];
	u32 old_vlvl[KGSL_MAX_PWRLEVELS];
	int ret;
};

static DEFINE_MUTEX(adreno_tune_lock);
static bool adreno_tune_init;
static unsigned int adreno_stock_num;
static unsigned int adreno_stock_freq[KGSL_MAX_PWRLEVELS];
static u32 adreno_stock_vlvl[KGSL_MAX_PWRLEVELS];
static u16 adreno_gfx_corners[ADRENO_TUNE_MAX_CORNERS];
static unsigned int adreno_gfx_corner_cnt;
static unsigned int adreno_cur_oc_mhz;
static unsigned int adreno_cur_uv_pct;
static struct adreno_tune_ctx adreno_tune_scratch;

static int adreno_tune_ensure_init(struct kgsl_device *device)
{
	struct kgsl_pwrctrl *pwr = &device->pwrctrl;
	unsigned int i, num;
	int corners;

	if (adreno_tune_init)
		return 0;

	num = pwr->num_pwrlevels;
	if (!num || num > KGSL_MAX_PWRLEVELS)
		return -EINVAL;

	for (i = 0; i < num; i++) {
		adreno_stock_freq[i] = pwr->pwrlevels[i].gpu_freq;
		adreno_stock_vlvl[i] = pwr->pwrlevels[i].voltage_level;
	}
	adreno_stock_num = num;
	adreno_cur_oc_mhz = adreno_stock_freq[0] / 1000000U;
	adreno_cur_uv_pct = 0;

	corners = a6xx_get_gfx_voltage_corners(adreno_gfx_corners,
			ARRAY_SIZE(adreno_gfx_corners));
	adreno_gfx_corner_cnt = (corners > 0) ? (unsigned int)corners : 0;
	adreno_tune_init = true;

	return 0;
}

static unsigned int adreno_tune_uv_steps(unsigned int uv_pct)
{
	if (!uv_pct)
		return 0;

	return min_t(unsigned int, ADRENO_TUNE_MAX_UV_STEPS,
			(uv_pct + 5U) / 6U);
}

static u32 adreno_tune_calc_vlvl(unsigned int idx_lvl, bool is_oc,
		unsigned int uv_steps)
{
	unsigned int idx, k;
	u32 stock_v = adreno_stock_vlvl[idx_lvl];

	if (!adreno_gfx_corner_cnt)
		return stock_v;

	idx = adreno_gfx_corner_cnt - 1U;
	for (k = 0; k < adreno_gfx_corner_cnt; k++) {
		if (adreno_gfx_corners[k] >= stock_v) {
			idx = k;
			break;
		}
	}

	if (idx_lvl == 0 && is_oc && uv_steps == 0 &&
			idx + 1U < adreno_gfx_corner_cnt &&
			adreno_gfx_corners[idx + 1U] <=
				RPMH_REGULATOR_LEVEL_TURBO_L2) {
		idx++;
	} else if (uv_steps > 0U) {
		idx = (idx > uv_steps) ? (idx - uv_steps) : 0U;
	}

	return adreno_gfx_corners[idx];
}

static void adreno_tune_apply_cb(struct adreno_device *adreno_dev, void *priv)
{
	struct kgsl_device *device = KGSL_DEVICE(adreno_dev);
	struct kgsl_pwrctrl *pwr = &device->pwrctrl;
	struct adreno_tune_ctx *ctx = priv;
	unsigned int i;

	for (i = 0; i < ctx->num; i++) {
		ctx->old_freq[i] = pwr->pwrlevels[i].gpu_freq;
		ctx->old_vlvl[i] = pwr->pwrlevels[i].voltage_level;
		pwr->pwrlevels[i].gpu_freq = ctx->new_freq[i];
		pwr->pwrlevels[i].voltage_level = ctx->new_vlvl[i];
	}

	ctx->ret = a6xx_rebuild_dcvs_table(adreno_dev);
	if (ctx->ret) {
		for (i = 0; i < ctx->num; i++) {
			pwr->pwrlevels[i].gpu_freq = ctx->old_freq[i];
			pwr->pwrlevels[i].voltage_level = ctx->old_vlvl[i];
		}
		a6xx_rebuild_dcvs_table(adreno_dev);
		return;
	}

	for (i = 0; i < ctx->num; i++)
		device->pwrscale.freq_table[i] = ctx->new_freq[i];
}

static void adreno_tune_sync_opp_dev(struct device *dev,
		const unsigned int *old_f, const unsigned int *new_f,
		unsigned int num)
{
	unsigned int i, j;

	if (!dev)
		return;

	for (i = 0; i < num; i++) {
		bool exists = false;

		if (!new_f[i])
			continue;
		for (j = 0; j < num; j++) {
			if (old_f[j] == new_f[i]) {
				exists = true;
				break;
			}
		}
		if (!exists)
			dev_pm_opp_add(dev, new_f[i], 0);
	}

	for (i = 0; i < num; i++) {
		bool keep = false;

		if (!old_f[i])
			continue;
		for (j = 0; j < num; j++) {
			if (new_f[j] == old_f[i]) {
				keep = true;
				break;
			}
		}
		if (!keep)
			dev_pm_opp_remove(dev, old_f[i]);
	}
}

static void adreno_tune_sync_devfreq(struct devfreq *df,
		unsigned int min_f, unsigned int max_f)
{
	if (!df)
		return;

	mutex_lock(&df->lock);
	df->scaling_min_freq = min_f;
	df->scaling_max_freq = max_f;
	df->min_freq = min_f;
	df->max_freq = max_f;
	mutex_unlock(&df->lock);
}

static int adreno_tune_commit(struct kgsl_device *device,
		unsigned int req_mhz, unsigned int req_uv_pct)
{
	struct adreno_device *adreno_dev = ADRENO_DEVICE(device);
	struct adreno_tune_ctx *ctx = &adreno_tune_scratch;
	unsigned int stock_max_mhz, min_mhz, max_mhz, target_mhz, uv_pct;
	unsigned int uv_steps, i, prev_mhz = 0, min_f = 0, max_f = 0;
	bool have_prev = false, is_oc;
	int ret;

	stock_max_mhz = adreno_stock_freq[0] / 1000000U;
	if (!stock_max_mhz || !adreno_stock_num ||
			adreno_stock_num > KGSL_MAX_PWRLEVELS)
		return -EINVAL;

	min_mhz = (stock_max_mhz * (100U - ADRENO_TUNE_MAX_PCT) + 99U) / 100U;
	max_mhz = (stock_max_mhz * (100U + ADRENO_TUNE_MAX_PCT)) / 100U;
	target_mhz = (req_mhz == 0U) ? stock_max_mhz :
		clamp_t(unsigned int, req_mhz, min_mhz, max_mhz);
	uv_pct = clamp_t(unsigned int, req_uv_pct, 0U, ADRENO_TUNE_MAX_PCT);

	if (target_mhz == adreno_cur_oc_mhz && uv_pct == adreno_cur_uv_pct)
		return 0;

	memset(ctx, 0, sizeof(*ctx));
	ctx->num = adreno_stock_num;
	uv_steps = adreno_tune_uv_steps(uv_pct);
	is_oc = (target_mhz > stock_max_mhz);

	for (i = 0; i < ctx->num; i++) {
		unsigned int stock_mhz, mhz;

		ctx->new_vlvl[i] = adreno_tune_calc_vlvl(i, is_oc, uv_steps);
		if (!adreno_stock_freq[i]) {
			ctx->new_freq[i] = 0;
			continue;
		}

		if (target_mhz == stock_max_mhz) {
			ctx->new_freq[i] = adreno_stock_freq[i];
		} else if (target_mhz > stock_max_mhz) {
			ctx->new_freq[i] = (i == 0U) ?
				(target_mhz * 1000000U) : adreno_stock_freq[i];
		} else {
			stock_mhz = adreno_stock_freq[i] / 1000000U;
			mhz = (stock_mhz * target_mhz) / stock_max_mhz;
			if (mhz < 180U)
				mhz = 180U;
			if (have_prev && mhz >= prev_mhz)
				mhz = (prev_mhz > 180U) ? (prev_mhz - 1U) : 180U;
			ctx->new_freq[i] = mhz * 1000000U;
			prev_mhz = mhz;
			have_prev = true;
		}
	}

	ret = adreno_power_cycle(adreno_dev, adreno_tune_apply_cb, ctx);
	if (ret)
		return ret;
	if (ctx->ret)
		return ctx->ret;

	max_f = ctx->new_freq[0];
	for (i = ctx->num; i > 0; i--) {
		if (ctx->new_freq[i - 1U]) {
			min_f = ctx->new_freq[i - 1U];
			break;
		}
	}
	if (!min_f)
		min_f = max_f;

	adreno_tune_sync_opp_dev(&device->pdev->dev, ctx->old_freq,
			ctx->new_freq, ctx->num);
	adreno_tune_sync_devfreq(device->pwrscale.devfreqptr, min_f, max_f);

	if (device->pwrscale.gpu_profile.bus_devfreq) {
		adreno_tune_sync_opp_dev(&device->pwrscale.busmondev,
				ctx->old_freq, ctx->new_freq, ctx->num);
		adreno_tune_sync_devfreq(
				device->pwrscale.gpu_profile.bus_devfreq,
				min_f, max_f);
	}

	adreno_cur_oc_mhz = target_mhz;
	adreno_cur_uv_pct = uv_pct;

	return 0;
}

static ssize_t gpu_oc_mhz_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct kgsl_device *device = dev_get_drvdata(dev);
	unsigned int cur_mhz;
	int ret;

	if (!device)
		return -ENODEV;
	if (!adreno_is_a6xx(ADRENO_DEVICE(device)) ||
			!gmu_core_isenabled(device))
		return -EOPNOTSUPP;

	mutex_lock(&adreno_tune_lock);
	ret = adreno_tune_ensure_init(device);
	cur_mhz = adreno_cur_oc_mhz;
	mutex_unlock(&adreno_tune_lock);

	if (ret)
		return ret;

	return scnprintf(buf, PAGE_SIZE, "%u\n", cur_mhz);
}

static ssize_t gpu_oc_mhz_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	struct kgsl_device *device = dev_get_drvdata(dev);
	unsigned int val, uv_pct;
	int ret;

	if (!device)
		return -ENODEV;
	if (!adreno_is_a6xx(ADRENO_DEVICE(device)) ||
			!gmu_core_isenabled(device))
		return -EOPNOTSUPP;

	ret = kstrtouint(buf, 0, &val);
	if (ret)
		return ret;

	mutex_lock(&adreno_tune_lock);
	ret = adreno_tune_ensure_init(device);
	if (!ret) {
		uv_pct = adreno_cur_uv_pct;
		ret = adreno_tune_commit(device, val, uv_pct);
	}
	mutex_unlock(&adreno_tune_lock);

	if (ret)
		return ret;

	return count;
}

static ssize_t gpu_uv_pct_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct kgsl_device *device = dev_get_drvdata(dev);
	unsigned int uv_pct;
	int ret;

	if (!device)
		return -ENODEV;
	if (!adreno_is_a6xx(ADRENO_DEVICE(device)) ||
			!gmu_core_isenabled(device))
		return -EOPNOTSUPP;

	mutex_lock(&adreno_tune_lock);
	ret = adreno_tune_ensure_init(device);
	uv_pct = adreno_cur_uv_pct;
	mutex_unlock(&adreno_tune_lock);

	if (ret)
		return ret;

	return scnprintf(buf, PAGE_SIZE, "%u\n", uv_pct);
}

static ssize_t gpu_uv_pct_store(struct device *dev,
		struct device_attribute *attr, const char *buf, size_t count)
{
	struct kgsl_device *device = dev_get_drvdata(dev);
	unsigned int val, oc_mhz;
	int ret;

	if (!device)
		return -ENODEV;
	if (!adreno_is_a6xx(ADRENO_DEVICE(device)) ||
			!gmu_core_isenabled(device))
		return -EOPNOTSUPP;

	ret = kstrtouint(buf, 0, &val);
	if (ret)
		return ret;

	mutex_lock(&adreno_tune_lock);
	ret = adreno_tune_ensure_init(device);
	if (!ret) {
		oc_mhz = adreno_cur_oc_mhz;
		ret = adreno_tune_commit(device, oc_mhz, val);
	}
	mutex_unlock(&adreno_tune_lock);

	if (ret)
		return ret;

	return count;
}

static ssize_t gpu_tune_info_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	struct kgsl_device *device = dev_get_drvdata(dev);
	struct kgsl_pwrctrl *pwr;
	unsigned int stock_mhz, min_mhz, max_mhz, uv_steps, i;
	int oc_pct, n = 0, ret;

	if (!device)
		return -ENODEV;
	if (!adreno_is_a6xx(ADRENO_DEVICE(device)) ||
			!gmu_core_isenabled(device))
		return -EOPNOTSUPP;

	mutex_lock(&adreno_tune_lock);
	ret = adreno_tune_ensure_init(device);
	if (ret) {
		mutex_unlock(&adreno_tune_lock);
		return ret;
	}

	pwr = &device->pwrctrl;
	stock_mhz = adreno_stock_freq[0] / 1000000U;
	min_mhz = (stock_mhz * (100U - ADRENO_TUNE_MAX_PCT) + 99U) / 100U;
	max_mhz = (stock_mhz * (100U + ADRENO_TUNE_MAX_PCT)) / 100U;
	oc_pct = stock_mhz ? (int)(((long)adreno_cur_oc_mhz -
			(long)stock_mhz) * 100L / (long)stock_mhz) : 0;
	uv_steps = adreno_tune_uv_steps(adreno_cur_uv_pct);

	n += scnprintf(buf + n, PAGE_SIZE - n,
			"stock_max_mhz=%u\nmin_allowed_mhz=%u\nmax_allowed_mhz=%u\n"
			"cur_max_mhz=%u\noc_pct=%d\nuv_pct=%u\nuv_steps=%u\ncorners=",
			stock_mhz, min_mhz, max_mhz, adreno_cur_oc_mhz,
			oc_pct, adreno_cur_uv_pct, uv_steps);

	for (i = 0; i < adreno_gfx_corner_cnt && n < PAGE_SIZE; i++) {
		n += scnprintf(buf + n, PAGE_SIZE - n, "%s%u",
				i ? " " : "", adreno_gfx_corners[i]);
	}

	if (n < PAGE_SIZE)
		n += scnprintf(buf + n, PAGE_SIZE - n, "\ntable=");

	for (i = 0; i < pwr->num_pwrlevels && n < PAGE_SIZE; i++) {
		n += scnprintf(buf + n, PAGE_SIZE - n, "%s%u:%u",
				i ? " " : "",
				pwr->pwrlevels[i].gpu_freq / 1000000U,
				pwr->pwrlevels[i].voltage_level);
	}

	if (n < PAGE_SIZE)
		n += scnprintf(buf + n, PAGE_SIZE - n, "\n");

	mutex_unlock(&adreno_tune_lock);
	return n;
}

static DEVICE_ATTR_RW(gpu_oc_mhz);
static DEVICE_ATTR_RW(gpu_uv_pct);
static DEVICE_ATTR_RO(gpu_tune_info);


static const struct attribute *_attr_list[] = {
	&adreno_attr_ft_policy.attr.attr,
	&adreno_attr_ft_pagefault_policy.attr.attr,
	&adreno_attr_ft_long_ib_detect.attr.attr,
	&adreno_attr_ft_hang_intr_status.attr.attr,
	&dev_attr_wake_nice.attr.attr,
	&dev_attr_wake_timeout.attr.attr,
	&adreno_attr_sptp_pc.attr.attr,
	&adreno_attr_lm.attr.attr,
	&adreno_attr_hwcg.attr.attr,
	&adreno_attr_throttling.attr.attr,
	&adreno_attr_gpu_llc_slice_enable.attr.attr,
	&adreno_attr_gpuhtw_llc_slice_enable.attr.attr,
	&adreno_attr_ifpc.attr.attr,
	&adreno_attr_ifpc_count.attr.attr,
	&adreno_attr_acd.attr.attr,
	&adreno_attr_bcl.attr.attr,
	&adreno_attr_perfcounter.attr.attr,
	&dev_attr_gpu_oc_mhz.attr,
	&dev_attr_gpu_uv_pct.attr,
	&dev_attr_gpu_tune_info.attr,
	NULL,
};

/**
 * adreno_sysfs_close() - Take down the adreno sysfs files
 * @adreno_dev: Pointer to the adreno device
 *
 * Take down the sysfs files on when the device goes away
 */
void adreno_sysfs_close(struct adreno_device *adreno_dev)
{
	struct kgsl_device *device = KGSL_DEVICE(adreno_dev);

	sysfs_remove_files(&device->dev->kobj, _attr_list);
}

/**
 * adreno_sysfs_init() - Initialize adreno sysfs files
 * @adreno_dev: Pointer to the adreno device
 *
 * Initialize many of the adreno specific sysfs files especially for fault
 * tolerance and power control
 */
int adreno_sysfs_init(struct adreno_device *adreno_dev)
{
	struct kgsl_device *device = KGSL_DEVICE(adreno_dev);
	int ret;

	ret = sysfs_create_files(&device->dev->kobj, _attr_list);

	/* Notify userspace */
	if (!ret)
		kobject_uevent(&device->dev->kobj, KOBJ_ADD);

	return ret;
}

