#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <linux/if.h>
#include <linux/if_tun.h>
#include <errno.h>

static int tunFd = -1;

int TapOpen(char const *const dev)
{
    struct ifreq ifr = {
        .ifr_flags = IFF_TAP | IFF_NO_PI,
        .ifr_name = "",
    };
    strncpy(ifr.ifr_name, dev, IFNAMSIZ);
    const int fd = open("/dev/net/tun", O_RDWR);
    if (fd < 0)
    {
        return -1;
    }
    const int err = ioctl(fd, TUNSETIFF, (void *)&ifr);
    if (err < 0)
    {
        fprintf(stderr, "ERR: Could not ioctl tun: %s\n", strerror(errno));
        close(fd);
        return err;
    }
    tunFd = fd;
    return 0;
}

int TapRead(void *buffer, size_t bufferSize)
{
    const int nread = read(tunFd, buffer, bufferSize);
    printf("Read %d bytes from TUN/TAP device\n", nread);
    return nread;
}

int TapWrite(void const *const buffer, size_t bufferSize)
{
    const int nwrite = write(tunFd, buffer, bufferSize);
    printf("Wrote %d b to TUN/TAP device\n", nwrite);
    return nwrite;
}