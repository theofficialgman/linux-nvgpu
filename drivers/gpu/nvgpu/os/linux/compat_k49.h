/*
 * Compatibility helpers for running the r35 nvgpu on the L4T r32 4.9 kernel.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 */
#ifndef NVGPU_COMPAT_K49_H
#define NVGPU_COMPAT_K49_H

#include <linux/version.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 14, 0)

#include <linux/nvhost.h>
#include <uapi/linux/nvhost_ioctl.h>
#include "../drivers/staging/android/sync.h"

/* struct nvhost_fence is an opaque struct sync_fence here, as in r35 nvhost. */
struct nvhost_fence;

static inline struct nvhost_fence *nvhost_fence_get(int fd)
{
	return (struct nvhost_fence *)nvhost_sync_fdget(fd);
}

static inline struct nvhost_fence *nvhost_fence_dup(struct nvhost_fence *fence)
{
	sync_fence_get((struct sync_fence *)fence);
	return fence;
}

static inline void nvhost_fence_put(struct nvhost_fence *fence)
{
	sync_fence_put((struct sync_fence *)fence);
}

static inline int nvhost_fence_install(struct nvhost_fence *fence, int fd)
{
	struct sync_fence *f = (struct sync_fence *)fence;

	sync_fence_get(f);
	sync_fence_install(f, fd);
	return 0;
}

static inline struct nvhost_fence *nvhost_fence_create(
		struct platform_device *pdev,
		struct nvhost_ctrl_sync_fence_info *pts,
		u32 num_pts, const char *name)
{
	return (struct nvhost_fence *)
		nvhost_sync_create_fence(pdev, pts, num_pts, name);
}

static inline int nvhost_fence_num_pts(struct nvhost_fence *fence)
{
	return nvhost_sync_num_pts((struct sync_fence *)fence);
}

static inline int nvhost_fence_foreach_pt(struct nvhost_fence *fence,
		int (*iter)(struct nvhost_ctrl_sync_fence_info, void *),
		void *data)
{
	struct sync_fence *f = (struct sync_fence *)fence;
	int i, err;

	for (i = 0; i < f->num_fences; i++) {
		struct sync_pt *pt = sync_pt_from_fence(f->cbs[i].sync_pt);
		struct nvhost_ctrl_sync_fence_info info;

		if (pt == NULL)
			return -EINVAL;

		info.id = nvhost_sync_pt_id(pt);
		info.thresh = nvhost_sync_pt_thresh(pt);

		err = iter(info, data);
		if (err != 0)
			return err;
	}

	return 0;
}

#endif /* < 4.14 */
#endif /* NVGPU_COMPAT_K49_H */
