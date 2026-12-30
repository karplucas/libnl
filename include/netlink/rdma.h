/* SPDX-License-Identifier: LGPL-2.1-only */

#ifndef NETLINK_RDMA_H_
#define NETLINK_RDMA_H_

#include <netlink/netlink.h>

#ifdef __cplusplus
extern "C" {
#endif

int rdma_nl_link_restore(struct nl_sock *sk, const char *name,
			 const char *type, const char *netdev, int image_fd);

#ifdef __cplusplus
}
#endif

#endif
