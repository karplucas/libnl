/* SPDX-License-Identifier: LGPL-2.1-only */

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <netlink/rdma.h>

int main(int argc, char *argv[])
{
	struct nl_sock *sk;
	int fd, err;

	if (argc != 5) {
		fprintf(stderr, "Usage: %s RDMA_DEVICE TYPE NETDEVICE IMAGE\n", argv[0]);
		return EXIT_FAILURE;
	}

	fd = open(argv[4], O_RDONLY | O_CLOEXEC);
	if (fd < 0) {
		perror(argv[4]);
		return EXIT_FAILURE;
	}

	sk = nl_socket_alloc();
	if (!sk) {
		fprintf(stderr, "Could not allocate an RDMA netlink socket\n");
		close(fd);
		return EXIT_FAILURE;
	}

	err = nl_connect(sk, NETLINK_RDMA);
	if (!err)
		err = rdma_nl_link_restore(sk, argv[1], argv[2], argv[3], fd);
	if (err)
		fprintf(stderr, "Could not restore RDMA link %s: %s\n", argv[1],
			nl_geterror(err));

	nl_socket_free(sk);
	close(fd);
	return err ? EXIT_FAILURE : EXIT_SUCCESS;
}
