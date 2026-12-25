/*
 * Parts of the L4T r36.5 nvgpu interface that differ from r35.7, so that one
 * driver can serve userspace from both releases. Layouts are taken from
 * NVIDIA's r36.5.2 nvgpu headers.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms and conditions of the GNU General Public License,
 * version 2, as published by the Free Software Foundation.
 */
#ifndef _UAPI__LINUX_NVGPU_R36_H
#define _UAPI__LINUX_NVGPU_R36_H

#include <linux/nvgpu.h>
#include <linux/nvgpu-ctrl.h>

/*
 * struct nvgpu_gpu_characteristics gained numa_domain_id (and padding) after
 * num_gpc, and device_instance_id at the end. The ioctl number is unchanged;
 * the size of the user buffer tells the two layouts apart.
 */
#define NVGPU_R36_CHARACTERISTICS_SIZE \
	(sizeof(struct nvgpu_gpu_characteristics) + 16U)

/* NVGPU_GPU_IOCTL_VSMS_MAPPING: larger entries, same ioctl number */
struct nvgpu_r36_gpu_vsms_mapping_entry {
	__u8 gpc_logical_index;
	__u8 gpc_virtual_index;
	__u8 tpc_local_logical_index;
	__u8 tpc_global_logical_index;
	__u8 sm_local_id;
	__u8 tpc_migratable_index;
};

struct nvgpu_r36_gpu_open_tsg_args {
	__u32 tsg_fd;		/* out */
	__u32 flags;		/* in: 1 = open a shared TSG, not supported */
	__u64 source_device_instance_id;
	__u64 share_token;
};

/* GPC_LOCAL_TO_PHYSICAL_MAP and GPC_LOCAL_TO_LOGICAL_MAP */
struct nvgpu_r36_gpu_get_gpc_map_args {
	__u32 map_buf_size;	/* in: sizeof(__u32) * number of GPCs */
	__u32 reserved;
	__u64 map_buf_addr;	/* in: array of __u32 to fill */
};

#define NVGPU_R36_GPU_IOCTL_OPEN_TSG \
	_IOWR(NVGPU_GPU_IOCTL_MAGIC, 9, struct nvgpu_r36_gpu_open_tsg_args)
#define NVGPU_R36_GPU_IOCTL_GET_GPC_LOCAL_TO_PHYSICAL_MAP \
	_IOWR(NVGPU_GPU_IOCTL_MAGIC, 43, struct nvgpu_r36_gpu_get_gpc_map_args)
#define NVGPU_R36_GPU_IOCTL_GET_GPC_LOCAL_TO_LOGICAL_MAP \
	_IOWR(NVGPU_GPU_IOCTL_MAGIC, 44, struct nvgpu_r36_gpu_get_gpc_map_args)
#define NVGPU_R36_GPU_IOCTL_LAST	44

struct nvgpu_r36_tsg_create_subcontext_args {
	__u32 type;
	__s32 as_fd;
	__u32 veid;		/* out */
	__u32 reserved;
};

struct nvgpu_r36_tsg_delete_subcontext_args {
	__u32 veid;
	__u32 reserved;
};

#define NVGPU_R36_TSG_IOCTL_CREATE_SUBCONTEXT \
	_IOWR(NVGPU_TSG_IOCTL_MAGIC, 18, \
			struct nvgpu_r36_tsg_create_subcontext_args)
#define NVGPU_R36_TSG_IOCTL_DELETE_SUBCONTEXT \
	_IOW(NVGPU_TSG_IOCTL_MAGIC, 19, \
			struct nvgpu_r36_tsg_delete_subcontext_args)
#define NVGPU_R36_TSG_IOCTL_LAST	19

/* Same as r35.7 up to gpfifo_dmabuf_offset, then three output addresses */
struct nvgpu_r36_channel_setup_bind_args {
	__u32 num_gpfifo_entries;
	__u32 num_inflight_jobs;
#define NVGPU_R36_CHANNEL_SETUP_BIND_FLAGS_USERMODE_GPU_MAP_RESOURCES	(1 << 4)
	__u32 flags;
	__s32 userd_dmabuf_fd;
	__s32 gpfifo_dmabuf_fd;
	__u32 work_submit_token;
	__u64 userd_dmabuf_offset;
	__u64 gpfifo_dmabuf_offset;
	__u64 gpfifo_gpu_va;
	__u64 userd_gpu_va;
	__u64 usermode_mmio_gpu_va;
	__u32 reserved[9];
};

#define NVGPU_R36_IOCTL_CHANNEL_SETUP_BIND \
	_IOWR(NVGPU_IOCTL_MAGIC, 128, struct nvgpu_r36_channel_setup_bind_args)

struct nvgpu_r36_profiler_free_pma_stream_args {
	__u32 pma_channel_id;
	__u32 reserved[2];
};

#define NVGPU_R36_PROFILER_IOCTL_FREE_PMA_STREAM \
	_IOW(NVGPU_PROFILER_IOCTL_MAGIC, 5, \
			struct nvgpu_r36_profiler_free_pma_stream_args)

#endif
