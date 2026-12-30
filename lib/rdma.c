/* SPDX-License-Identifier: LGPL-2.1-only */

#include "nl-default.h"

#include <netlink/attr.h>
#include <netlink/msg.h>
#include <netlink/rdma.h>
#include <rdma/rdma_netlink.h>

/* UAPI values from rdma_netlink.h in kernels with NEWLINK_RESTORE. */
enum {
	NL_RDMA_NLDEV_CMD_NEWLINK_RESTORE = 31,
	NL_RDMA_NLDEV_ATTR_RESTORE_IMAGE_FD = 123,
};

/**
 * Create an RDMA link with its provider migration image already loaded.
 * @arg sk        Socket connected to NETLINK_RDMA with auto ACK enabled.
 * @arg name      Name of the RDMA device to create.
 * @arg type      RDMA link provider, such as "rxe".
 * @arg netdev    Name of the backing network device.
 * @arg image_fd  Readable regular-file descriptor for the provider image.
 *
 * The kernel reads the file from offset zero without changing its position.
 * The caller retains ownership of the descriptor and must keep it open until
 * this call returns.
 *
 * @return 0 on success or a negative libnl error code.
 */
int rdma_nl_link_restore(struct nl_sock *sk, const char *name,
			 const char *type, const char *netdev, int image_fd)
{
	struct nl_msg *msg;
	int command = RDMA_NL_GET_TYPE(RDMA_NL_NLDEV, NL_RDMA_NLDEV_CMD_NEWLINK_RESTORE);

	if (!sk || !name || !*name || !type || !*type || !netdev || !*netdev || image_fd < 0)
		return -NLE_INVAL;

	msg = nlmsg_alloc_simple(command, NLM_F_ACK);
	if (!msg)
		return -NLE_NOMEM;

	NLA_PUT_STRING(msg, RDMA_NLDEV_ATTR_DEV_NAME, name);
	NLA_PUT_STRING(msg, RDMA_NLDEV_ATTR_LINK_TYPE, type);
	NLA_PUT_STRING(msg, RDMA_NLDEV_ATTR_NDEV_NAME, netdev);
	NLA_PUT_S32(msg, NL_RDMA_NLDEV_ATTR_RESTORE_IMAGE_FD, image_fd);

	return nl_send_sync(sk, msg);

nla_put_failure:
	nlmsg_free(msg);
	return -NLE_MSGSIZE;
}
