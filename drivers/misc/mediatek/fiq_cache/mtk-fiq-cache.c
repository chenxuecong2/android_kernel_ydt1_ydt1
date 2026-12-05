/*
 * Copyright (C) 2016 MediaTek Inc.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/printk.h>
#include <linux/kernel.h>
#include <mt-plat/mtk_secure_api.h>

unsigned long *aee_rr_rec_fiq_cache_step_pa(void);

static DEFINE_MUTEX(cache_mutex);

void mt_fiq_cache_flush_all(void)
{
	mutex_lock(&cache_mutex);
	trace_printk("[FIQ_CACHE] starts\n");
	mt_secure_call(MTK_SIP_KERNEL_CACHE_FLUSH_FIQ, 0, 0, 0, 0);
	trace_printk("[FIQ_CACHE] done\n");
	mutex_unlock(&cache_mutex);
}

static int __init fiq_cache_init(void)
{
	unsigned long *step_pa = aee_rr_rec_fiq_cache_step_pa();

	/* ydt1: ram_console 未初始化时该函数返回 NULL（本机 mrdump 因 LK 版本
	 * 不匹配失败），原来直接把 NULL 传下去，随后在 aee_rr 里空指针 panic。 */
	if (!step_pa)
		return 0;

	mt_secure_call(MTK_SIP_KERNEL_CACHE_FLUSH_INIT, (unsigned long)step_pa,
		0, 0, 0);

	return 0;
}
module_init(fiq_cache_init);
